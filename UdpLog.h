///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


#pragma once


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include <csignal>
#include <cstdio>
#include <cstring>


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    const    char*    const     LOG_MCAST_GROUP    =    "239.255.0.1";
static    const    uint16_t     LOG_MCAST_PORT    =    61484;


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    void*    udpLogForwarderLoop(    void*     arg    )
{
	int     readFd    =    static_cast<int>(    reinterpret_cast<intptr_t>(    arg    )    );

	int     udpSock    =    socket(    AF_INET,    SOCK_DGRAM,    0    );
	if(    udpSock < 0    )
	{
		close(    readFd    );
		return(    nullptr    );
	}

	in_addr     localInterface{};
	localInterface  .  s_addr    =    inet_addr(    "127.0.0.1"    );
	setsockopt(    udpSock,    IPPROTO_IP,    IP_MULTICAST_IF,    &localInterface,    sizeof(    localInterface    )    );

	unsigned    char     ttl    =    0;
	setsockopt(    udpSock,    IPPROTO_IP,    IP_MULTICAST_TTL,    &ttl,    sizeof(    ttl    )    );

	sockaddr_in     destAddr{};
	destAddr  .  sin_family    =    AF_INET;
	destAddr  .  sin_port    =    htons(    LOG_MCAST_PORT    );
	destAddr  .  sin_addr  .  s_addr    =    inet_addr(    LOG_MCAST_GROUP    );

	char     buffer[1400];
	while(    true    )
	{
		ssize_t     bytesRead    =    read(    readFd,    buffer,    sizeof(    buffer    )    );
		if(    bytesRead <= 0    )
		{
			break;
		}
		sendto(    udpSock,    buffer,    static_cast<size_t>(    bytesRead    ),    MSG_DONTWAIT,    reinterpret_cast<sockaddr*>(    &destAddr    ),    sizeof(    destAddr    )    );
	}

	close(    udpSock    );
	close(    readFd    );
	return(    nullptr    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    bool    initUdpLogRedirect()
{
	int     pipeFds[2];
	if(    pipe(    pipeFds    ) != 0    )
	{
		return(    false    );
	}

	std  ::  setvbuf(    stdout,    nullptr,    _IONBF,    0    );
	std  ::  setvbuf(    stderr,    nullptr,    _IONBF,    0    );

	dup2(    pipeFds[1],    STDOUT_FILENO    );
	dup2(    pipeFds[1],    STDERR_FILENO    );
	close(    pipeFds[1]    );

	pthread_t     logThread;
	pthread_attr_t     attr;
	pthread_attr_init(    &attr    );
	pthread_attr_setstacksize(    &attr,    128 * 1024    );

	int     res    =    pthread_create(    &logThread,    &attr,    udpLogForwarderLoop,    reinterpret_cast<void*>(    static_cast<intptr_t>(    pipeFds[0]    )    )    );
	pthread_attr_destroy(    &attr    );

	if(    res != 0    )
	{
		close(    pipeFds[0]    );
		return(    false    );
	}

	pthread_detach(    logThread    );
	return(    true    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    volatile    sig_atomic_t     g_monitorActive    =    1;


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    void    monitorExitSignalHandler(    int    )
{

	g_monitorActive    =    0;

}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    int    Install_And_Supervise_Daemon()
{

	std  ::  signal(    SIGINT ,    monitorExitSignalHandler    );
	std  ::  signal(    SIGTERM,    monitorExitSignalHandler    );
	std  ::  signal(    SIGHUP ,    monitorExitSignalHandler    );

	int     sock    =    socket(    AF_INET,    SOCK_DGRAM,    0    );
	if(    sock < 0    )
	{
		std  ::  perror(    "Ошибка создания UDP-сокета монитора"    );
		return(    1    );
	}

	int     reuse    =    1;
	setsockopt(    sock,    SOL_SOCKET,    SO_REUSEADDR,    &reuse,    sizeof(    reuse    )    );

	timeval     rcvTimeout{};
	rcvTimeout  .  tv_sec    =    0;
	rcvTimeout  .  tv_usec    =    200000;
	setsockopt(    sock,    SOL_SOCKET,    SO_RCVTIMEO,    &rcvTimeout,    sizeof(    rcvTimeout    )    );

	sockaddr_in     bindAddr{};
	bindAddr  .  sin_family    =    AF_INET;
	bindAddr  .  sin_port    =    htons(    LOG_MCAST_PORT    );
	bindAddr  .  sin_addr  .  s_addr    =    htonl(    INADDR_ANY    );

	if(    bind(    sock,    reinterpret_cast<sockaddr*>(    &bindAddr    ),    sizeof(    bindAddr    )    ) < 0    )
	{
		std  ::  perror(    "Ошибка привязки порта монитора"    );
		close(    sock    );
		return(    1    );
	}

	ip_mreq     mreq{};
	mreq  .  imr_multiaddr  .  s_addr    =    inet_addr(    LOG_MCAST_GROUP    );
	mreq  .  imr_interface  .  s_addr    =    inet_addr(    "127.0.0.1"    );

	if(    setsockopt(    sock,    IPPROTO_IP,    IP_ADD_MEMBERSHIP,    &mreq,    sizeof(    mreq    )    ) < 0    )
	{
		std  ::  perror(    "Ошибка подписки на multicast группу логов"    );
		close(    sock    );
		return(    1    );
	}

	// Сокет полностью готов к приёму — теперь регистрируем и запускаем демона
	if(    installAndStartDaemon()    ==    false    )
	{
		close(    sock    );
		return(    1    );
	}

	std  ::  printf(    "=== Демон запущен. Вывод логов в терминал (Ctrl+C или закрытие окна завершат только просмотр) ===\n"    );
	std  ::  fflush(    stdout    );

	char     buffer[2048];
	while(    g_monitorActive    )
	{
		ssize_t     len    =    recvfrom(    sock,    buffer,    sizeof(    buffer    ),    0,    nullptr,    nullptr    );
		if(    len > 0    )
		{
			std  ::  fwrite(    buffer,    1,    static_cast<size_t>(    len    ),    stdout    );
			std  ::  fflush(    stdout    );
		}
	}

	close(    sock    );
	std  ::  printf(    "\n=== Просмотр логов завершён (демон продолжает работу в фоне) ===\n"    );
	return(    0    );


}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
