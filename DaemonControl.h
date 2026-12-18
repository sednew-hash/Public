///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


#pragma once


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


#include <arpa/inet.h>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    const    char*    const     SERVICE_NAME    =    "my_opcua_server";
static    const    uint16_t     OPCUA_PORT    =    4840;


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


// Проверка запуска под отладчиком (gdb)


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    bool    isUnderDebugger()
{

	FILE*     statusFile    =    std  ::  fopen(    "/proc/self/status",    "r"    );
	if(    !statusFile    )
	{
		return(    false    );
	}

	char     line[256];
	int     tracerPid    =    0;

	while(    std  ::  fgets(    line,    sizeof(    line    ),    statusFile    )    )
	{
		if(    std  ::  strncmp(    line,    "TracerPid:",    10    ) == 0    )
		{
			tracerPid    =    std  ::  atoi(    line + 10    );
			break;
		}
	}

	std  ::  fclose(    statusFile    );
	return(    tracerPid > 0    );

}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


// Проверка запуска в режиме демона (systemd)


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    bool    isDaemonMode()
{


	return(    std  ::  getenv(    "OPCUA_DAEMON_MODE"    ) != nullptr    );


}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


// Проверка, свободен ли порт OPC UA сервера (127.0.0.1:4840)


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    bool    isOpcUaPortFree()
{
	int     sock    =    socket(    AF_INET,    SOCK_STREAM,    0    );
	if(    sock < 0    )
	{
		return(    false    );
	}

	int     reuse    =    1;
	setsockopt(    sock,    SOL_SOCKET,    SO_REUSEADDR,    &reuse,    sizeof(    reuse    )    );

	sockaddr_in     addr{};
	addr  .  sin_family    =    AF_INET;
	addr  .  sin_port    =    htons(    OPCUA_PORT    );
	addr  .  sin_addr  .  s_addr    =    inet_addr(    "127.0.0.1"    );

	int     res    =    bind(    sock,    reinterpret_cast<sockaddr*>(    &addr    ),    sizeof(    addr    )    );
	close(    sock    );
	return(    res == 0    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


// Мягкая остановка всех запущенных ядер OPC UA сервера с ожиданием освобождения порта до timeoutSec


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    bool    stopRunningServerCoresSoftly(    bool     useSudo,    int     timeoutSec    )
{
	if(    isOpcUaPortFree()    )
	{
		return(    true    );
	}

	std  ::  printf(    "Обнаружено работающее ядро OPC UA сервера. Выполняется мягкая остановка...\n"    );

	std  ::  string     prefix    =    useSudo ? "sudo " : "";
	std  ::  string     stopServiceCmd    =    prefix + "systemctl stop " + SERVICE_NAME + " 2>/dev/null || true";
	std  ::  string     stopDebugCmd    =    prefix + "killall -INT daemon_debug 2>/dev/null || true";

	int     r1    =    std  ::  system(    stopServiceCmd  .  c_str()    );
	int     r2    =    std  ::  system(    stopDebugCmd  .  c_str()    );
	(    void    )r1;
	(    void    )r2;

	// Ждём освобождения порта 4840 с шагом 200 мс
	int     maxIterations    =    timeoutSec * 5;
	for(    int     i    =    0; i < maxIterations; ++i    )
	{
		if(    isOpcUaPortFree()    )
		{
			std  ::  printf(    "Предыдущее ядро OPC UA сервера мягко остановлено.\n"    );
			return(    true    );
		}
		usleep(    200000    );
	}

	std  ::  fprintf(    stderr,    "ОШИБКА: Не удалось мягко остановить работающее ядро OPC UA сервера за %d секунд (порт %u занят).\n",    timeoutSec,    OPCUA_PORT    );
	return(    false    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


// Регистрация и запуск службы systemd (требуются права root)


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    bool    installAndStartDaemon()
{
	if(    geteuid() != 0    )
	{
		std  ::  fprintf(    stderr,    "ОШИБКА: Для регистрации и запуска демона требуются права суперпользователя (запустите через sudo).\n"    );
		return(    false    );
	}

	char     exePath[PATH_MAX];
	ssize_t     len    =    readlink(    "/proc/self/exe",    exePath,    sizeof(    exePath    ) - 1    );
	if(    len <= 0    )
	{
		std  ::  perror(    "Ошибка определения пути к исполняемому файлу"    );
		return(    false    );
	}
	exePath[len]    =    '\0';

	// Определяем рабочую директорию из пути к файлу
	std  ::  string     fullPath(    exePath    );
	std  ::  string     workDir    =    "/";
	size_t     slashPos    =    fullPath  .  find_last_of(    '/'    );
	if(    slashPos != std  ::  string  ::  npos && slashPos > 0    )
	{
		workDir    =    fullPath  .  substr(    0,    slashPos    );
	}

	std  ::  string     unitPath    =    std  ::  string(    "/etc/systemd/system/"    ) + SERVICE_NAME + ".service";
	FILE*     unitFile    =    std  ::  fopen(    unitPath  .  c_str(),    "w"    );
	if(    !unitFile    )
	{
		std  ::  perror(    "Ошибка создания файла службы systemd"    );
		return(    false    );
	}

	std  ::  fprintf(    unitFile,
		"[Unit]\n"
		"Description=OPC UA Binary Server Daemon\n"
		"After=network.target\n\n"
		"[Service]\n"
		"Type=simple\n"
		"ExecStart=%s\n"
		"WorkingDirectory=%s\n"
		"Environment=OPCUA_DAEMON_MODE=1\n"
		"LimitNOFILE=16384\n"
		"Restart=always\n"
		"RestartSec=3\n\n"
		"[Install]\n"
		"WantedBy=multi-user.target\n",
		exePath,
		workDir  .  c_str()
	);
	std  ::  fclose(    unitFile    );

	if(    std  ::  system(    "systemctl daemon-reload"    ) != 0    )
	{
		std  ::  fprintf(    stderr,    "ОШИБКА: Сбой при выполнении systemctl daemon-reload.\n"    );
		return(    false    );
	}

	std  ::  string     enableCmd    =    std  ::  string(    "systemctl enable "    ) + SERVICE_NAME;
	if(    std  ::  system(    enableCmd  .  c_str()    ) != 0    )
	{
		std  ::  fprintf(    stderr,    "ОШИБКА: Сбой при выполнении %s.\n",    enableCmd  .  c_str()    );
		return(    false    );
	}

	std  ::  string     startCmd    =    std  ::  string(    "systemctl start "    ) + SERVICE_NAME;
	if(    std  ::  system(    startCmd  .  c_str()    ) != 0    )
	{
		std  ::  fprintf(    stderr,    "ОШИБКА: Сбой при запуске службы %s.\n",    SERVICE_NAME    );
		return(    false    );
	}

	return(    true    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
