///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


#pragma once


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


#include "open62541.h"

#include <atomic>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>

using namespace std;


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


struct     DeviceStateData
{

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


UA_Int32     StatusCode;
UA_Double     Value1;
UA_String     Message;


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


};


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


struct     SetupParametersData
{

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


UA_Int32     ParamInt;
UA_Double     ParamDouble;
UA_String     ParamString;


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


};


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    UA_DataTypeMember     g_deviceStateMembers[3]    =
{
	{
		UA_TYPENAME(    "StatusCode"    )
		&UA_TYPES[UA_TYPES_INT32],
		0,
		false,
		false
	},
	{
		UA_TYPENAME(    "Value1"    )
		&UA_TYPES[UA_TYPES_DOUBLE],
		offsetof(    DeviceStateData,    Value1    ) - offsetof(    DeviceStateData,    StatusCode    ) - sizeof(    UA_Int32    ),
		false,
		false
	},
	{
		UA_TYPENAME(    "Message"    )
		&UA_TYPES[UA_TYPES_STRING],
		offsetof(    DeviceStateData,    Message    ) - offsetof(    DeviceStateData,    Value1    ) - sizeof(    UA_Double    ),
		false,
		false
	}
};


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    UA_DataTypeMember     g_setupParamsMembers[3]    =
{
	{
		UA_TYPENAME(    "ParamInt"    )
		&UA_TYPES[UA_TYPES_INT32],
		0,
		false,
		false
	},
	{
		UA_TYPENAME(    "ParamDouble"    )
		&UA_TYPES[UA_TYPES_DOUBLE],
		offsetof(    SetupParametersData,    ParamDouble    ) - offsetof(    SetupParametersData,    ParamInt    ) - sizeof(    UA_Int32    ),
		false,
		false
	},
	{
		UA_TYPENAME(    "ParamString"    )
		&UA_TYPES[UA_TYPES_STRING],
		offsetof(    SetupParametersData,    ParamString    ) - offsetof(    SetupParametersData,    ParamDouble    ) - sizeof(    UA_Double    ),
		false,
		false
	}
};


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    UA_DataType     g_customDataTypes[2]    =
{
	{
		UA_TYPENAME(    "DeviceStateData"    )
		UA_NODEID_NUMERIC(    1,    5001    ),
		UA_NODEID_NUMERIC(    1,    5002    ),
		UA_NODEID_NUMERIC(    1,    5005    ),
		sizeof(    DeviceStateData    ),
		UA_DATATYPEKIND_STRUCTURE,
		false,
		false,
		3,
		g_deviceStateMembers
	},
	{
		UA_TYPENAME(    "SetupParametersData"    )
		UA_NODEID_NUMERIC(    1,    5003    ),
		UA_NODEID_NUMERIC(    1,    5004    ),
		UA_NODEID_NUMERIC(    1,    5006    ),
		sizeof(    SetupParametersData    ),
		UA_DATATYPEKIND_STRUCTURE,
		false,
		false,
		3,
		g_setupParamsMembers
	}
};


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    UA_DataTypeArray     g_customDataTypeArray    =
{
	nullptr,
	2,
	g_customDataTypes,
	UA_FALSE,
	UA_TRUE
};


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


struct     TimestampedStatePacket
{

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


DeviceStateData     data;
UA_DateTime     timestamp;


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


};


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


struct     TimestampedStatusPacket
{

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


string     text;
UA_DateTime     timestamp;


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


};


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


struct     SessionContext
{

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


UA_Server*     server;
UA_NodeId     sessionId;
uint64_t     internalId;

string     phoneNumber;

string     scanStatusText;
string     tuneStatusText;
SetupParametersData     cachedSetupParams;

deque<TimestampedStatePacket>     pendingStateQueue;
deque<TimestampedStatusPacket>     pendingScanStatusQueue;
deque<TimestampedStatusPacket>     pendingTuneStatusQueue;

uint64_t     tuneGeneration;
atomic<bool>     isAlive;

// TODO: Сюда встраиваются экземпляры ваших конечных автоматов (GPRS FSM, CSD Scan/Tune FSM)


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


SessionContext(    UA_Server*     srv,    const    UA_NodeId*     sessId,    uint64_t     intId,    const    string&     phone    )
	: server(    srv    )
	, internalId(    intId    )
	, phoneNumber(    phone    )
	, scanStatusText(    ""    )
	, tuneStatusText(    ""    )
	, tuneGeneration(    0    )
	, isAlive(    true    )
{
	UA_NodeId_copy(    sessId,    &sessionId    );
	memset(    &cachedSetupParams,    0,    sizeof(    SetupParametersData    )    );
	cachedSetupParams  .  ParamString    =    UA_STRING_ALLOC(    ""    );

	pendingScanStatusQueue  .  push_back(    {    "",    UA_DateTime_now()    }    );
	pendingTuneStatusQueue  .  push_back(    {    "",    UA_DateTime_now()    }    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


~SessionContext()
{
	UA_NodeId_clear(    &sessionId    );
	UA_clear(    &cachedSetupParams,    &g_customDataTypes[1]    );

	for(    size_t     i    =    0; i < pendingStateQueue  .  size(); ++i    )
	{
		UA_clear(    &pendingStateQueue[i]  .  data,    &g_customDataTypes[0]    );
	}
	pendingStateQueue  .  clear();
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


};


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    volatile    UA_Boolean     g_running    =    true;
static    atomic<uint64_t>     g_nextSessionInternalId{    1    };
static    mutex     g_registryMutex;
static    unordered_map<uint64_t, shared_ptr<SessionContext>>     g_sessionRegistry;


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    void    signalHandler(    int    )
{
	g_running    =    false;
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////

/*
static    shared_ptr<SessionContext>    Find_Session_By_Internal_Id(    uint64_t     internalId    )
{
	lock_guard<mutex>     lock(    g_registryMutex    );
	auto     it    =    g_sessionRegistry  .  find(    internalId    );
	if(    it != g_sessionRegistry  .  end()    )
	{
		return(    it->second    );
	}
	return(    nullptr    );
}
*/

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////

/*
static    void    Enqueue_Device_State_For_Session(    SessionContext*     ctx,    const    DeviceStateData*     newState    )
{
	if(    !ctx || !ctx->isAlive  .  load()    )
	{
		return;
	}

	if(    ctx->pendingStateQueue  .  size() >= 64    )
	{
		UA_clear(    &ctx->pendingStateQueue  .  front()  .  data,    &g_customDataTypes[0]    );
		ctx->pendingStateQueue  .  pop_front();
	}

	TimestampedStatePacket     pkt{};
	UA_copy(    newState,    &pkt  .  data,    &g_customDataTypes[0]    );
	pkt  .  timestamp    =    UA_DateTime_now();

	ctx->pendingStateQueue  .  push_back(    pkt    );
}
*/

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    void    Enqueue_Scan_Status_For_Session(    SessionContext*     ctx,    const    string&     newText    )
{
	if(    !ctx || !ctx->isAlive  .  load()    )
	{
		return;
	}

	ctx->scanStatusText    =    newText;
	if(    ctx->pendingScanStatusQueue  .  size() >= 32    )
	{
		ctx->pendingScanStatusQueue  .  pop_front();
	}
	ctx->pendingScanStatusQueue  .  push_back(    {    newText,    UA_DateTime_now()    }    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    void    Enqueue_Tune_Status_For_Session(    SessionContext*     ctx,    const    string&     newText    )
{
	if(    !ctx || !ctx->isAlive  .  load()    )
	{
		return;
	}

	ctx->tuneStatusText    =    newText;
	if(    ctx->pendingTuneStatusQueue  .  size() >= 32    )
	{
		ctx->pendingTuneStatusQueue  .  pop_front();
	}
	ctx->pendingTuneStatusQueue  .  push_back(    {    newText,    UA_DateTime_now()    }    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


struct     CrossThreadDispatchPayload
{

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


uint64_t     targetSessionInternalId;
DeviceStateData     stateData;
bool     hasStateData;


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


};


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////

/*
static    void    On_Dispatched_From_Worker_Thread(    UA_Server*     server,    void*     data    )
{
	(    void    )server;
	CrossThreadDispatchPayload*     payload    =    static_cast<CrossThreadDispatchPayload*>(    data    );
	if(    !payload    )
	{
		return;
	}

	shared_ptr<SessionContext>     ctx    =    Find_Session_By_Internal_Id(    payload->targetSessionInternalId    );
	if(    ctx && ctx->isAlive  .  load()    )
	{
		if(    payload->hasStateData    )
		{
			Enqueue_Device_State_For_Session(    ctx  .  get(),    &payload->stateData    );
		}
		// TODO: Передача события в соответствующий конечный автомат внутри ctx
	}

	if(    payload->hasStateData    )
	{
		UA_clear(    &payload->stateData,    &g_customDataTypes[0]    );
	}
	delete     payload;
}
*/

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////

/*
static    void    Post_Event_To_OpcUa_Thread(    UA_Server*     server,    CrossThreadDispatchPayload*     payload    )
{
	UA_StatusCode     res    =    UA_Server_addTimedCallback(
		server,
		On_Dispatched_From_Worker_Thread,
		payload,
		UA_DateTime_nowMonotonic(),
		nullptr
	);

	if(    res != UA_STATUSCODE_GOOD    )
	{
		if(    payload->hasStateData    )
		{
			UA_clear(    &payload->stateData,    &g_customDataTypes[0]    );
		}
		delete     payload;
	}
}
*/

///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    UA_StatusCode    On_Read_Device_State(    UA_Server*,    const    UA_NodeId*,    void*     sessionContext,    const    UA_NodeId*,    void*,    UA_Boolean     includeSourceTimeStamp,    const    UA_NumericRange*,    UA_DataValue*     value    )
{
	if(    sessionContext == nullptr    )
	{
		DeviceStateData     emptyState{};
		UA_Variant_setScalarCopy(    &value->value,    &emptyState,    &g_customDataTypes[0]    );
		value->hasValue    =    true;
		return(    UA_STATUSCODE_GOOD    );
	}

	SessionContext*     ctx    =    static_cast<SessionContext*>(    sessionContext    );
	if(    !ctx->isAlive  .  load()    )
	{
		return(    UA_STATUSCODE_BADSESSIONIDINVALID    );
	}

	if(    ctx->pendingStateQueue  .  empty()    )
	{
		return(    UA_STATUSCODE_BADNOTHINGTODO    );
	}

	TimestampedStatePacket     pkt    =    ctx->pendingStateQueue  .  front();
	ctx->pendingStateQueue  .  pop_front();

	UA_Variant_setScalarCopy(    &value->value,    &pkt  .  data,    &g_customDataTypes[0]    );
	value->hasValue    =    true;
	value->status    =    UA_STATUSCODE_GOOD;
	value->hasStatus    =    true;

	if(    includeSourceTimeStamp    )
	{
		value->sourceTimestamp    =    pkt  .  timestamp;
		value->hasSourceTimestamp    =    true;
	}

	UA_clear(    &pkt  .  data,    &g_customDataTypes[0]    );

	return(    UA_STATUSCODE_GOOD    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    UA_StatusCode    On_Read_Scan_Status(    UA_Server*,    const    UA_NodeId*,    void*     sessionContext,    const    UA_NodeId*,    void*,    UA_Boolean     includeSourceTimeStamp,    const    UA_NumericRange*,    UA_DataValue*     value    )
{
	if(    sessionContext == nullptr    )
	{
		UA_String     emptyStr    =    UA_STRING(    const_cast<char*>(    ""    )    );
		UA_Variant_setScalarCopy(    &value->value,    &emptyStr,    &UA_TYPES[UA_TYPES_STRING]    );
		value->hasValue    =    true;
		return(    UA_STATUSCODE_GOOD    );
	}

	SessionContext*     ctx    =    static_cast<SessionContext*>(    sessionContext    );
	if(    !ctx->isAlive  .  load()    )
	{
		return(    UA_STATUSCODE_BADSESSIONIDINVALID    );
	}

	if(    !ctx->pendingScanStatusQueue  .  empty()    )
	{
		TimestampedStatusPacket     pkt    =    ctx->pendingScanStatusQueue  .  front();
		ctx->pendingScanStatusQueue  .  pop_front();

		UA_String     tmp    =    UA_STRING(    const_cast<char*>(    pkt  .  text  .  c_str()    )    );
		UA_Variant_setScalarCopy(    &value->value,    &tmp,    &UA_TYPES[UA_TYPES_STRING]    );
		value->hasValue    =    true;

		if(    includeSourceTimeStamp    )
		{
			value->sourceTimestamp    =    pkt  .  timestamp;
			value->hasSourceTimestamp    =    true;
		}
		return(    UA_STATUSCODE_GOOD    );
	}

	UA_String     tmp    =    UA_STRING(    const_cast<char*>(    ctx->scanStatusText  .  c_str()    )    );
	UA_Variant_setScalarCopy(    &value->value,    &tmp,    &UA_TYPES[UA_TYPES_STRING]    );
	value->hasValue    =    true;
	return(    UA_STATUSCODE_GOOD    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    UA_StatusCode    On_Write_Scan_Trigger(    UA_Server*,    const    UA_NodeId*,    void*     sessionContext,    const    UA_NodeId*,    void*,    const    UA_NumericRange*,    const    UA_DataValue*    )
{
	if(    sessionContext == nullptr    )
	{
		return(    UA_STATUSCODE_GOOD    );
	}

	SessionContext*     ctx    =    static_cast<SessionContext*>(    sessionContext    );
	if(    !ctx->isAlive  .  load()    )
	{
		return(    UA_STATUSCODE_BADSESSIONIDINVALID    );
	}

	// TODO: Запуск/перезапуск CSD Scan FSM на номер ctx->phoneNumber
	Enqueue_Scan_Status_For_Session(    ctx,    "В очереди дозвона на " + ctx->phoneNumber + "..."    );

	return(    UA_STATUSCODE_GOOD    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    UA_StatusCode    On_Read_Tune_Status(    UA_Server*,    const    UA_NodeId*,    void*     sessionContext,    const    UA_NodeId*,    void*,    UA_Boolean     includeSourceTimeStamp,    const    UA_NumericRange*,    UA_DataValue*     value    )
{
	if(    sessionContext == nullptr    )
	{
		UA_String     emptyStr    =    UA_STRING(    const_cast<char*>(    ""    )    );
		UA_Variant_setScalarCopy(    &value->value,    &emptyStr,    &UA_TYPES[UA_TYPES_STRING]    );
		value->hasValue    =    true;
		return(    UA_STATUSCODE_GOOD    );
	}

	SessionContext*     ctx    =    static_cast<SessionContext*>(    sessionContext    );
	if(    !ctx->isAlive  .  load()    )
	{
		return(    UA_STATUSCODE_BADSESSIONIDINVALID    );
	}

	if(    !ctx->pendingTuneStatusQueue  .  empty()    )
	{
		TimestampedStatusPacket     pkt    =    ctx->pendingTuneStatusQueue  .  front();
		ctx->pendingTuneStatusQueue  .  pop_front();

		UA_String     tmp    =    UA_STRING(    const_cast<char*>(    pkt  .  text  .  c_str()    )    );
		UA_Variant_setScalarCopy(    &value->value,    &tmp,    &UA_TYPES[UA_TYPES_STRING]    );
		value->hasValue    =    true;

		if(    includeSourceTimeStamp    )
		{
			value->sourceTimestamp    =    pkt  .  timestamp;
			value->hasSourceTimestamp    =    true;
		}
		return(    UA_STATUSCODE_GOOD    );
	}

	UA_String     tmp    =    UA_STRING(    const_cast<char*>(    ctx->tuneStatusText  .  c_str()    )    );
	UA_Variant_setScalarCopy(    &value->value,    &tmp,    &UA_TYPES[UA_TYPES_STRING]    );
	value->hasValue    =    true;
	return(    UA_STATUSCODE_GOOD    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    UA_StatusCode    On_Write_Tune_Trigger(    UA_Server*,    const    UA_NodeId*,    void*     sessionContext,    const    UA_NodeId*,    void*,    const    UA_NumericRange*,    const    UA_DataValue*    )
{
	if(    sessionContext == nullptr    )
	{
		return(    UA_STATUSCODE_GOOD    );
	}

	SessionContext*     ctx    =    static_cast<SessionContext*>(    sessionContext    );
	if(    !ctx->isAlive  .  load()    )
	{
		return(    UA_STATUSCODE_BADSESSIONIDINVALID    );
	}

	ctx->tuneGeneration++;

	// TODO: Взвод/перезапуск CSD Tune FSM на номер ctx->phoneNumber
	Enqueue_Tune_Status_For_Session(    ctx,    "Ожидание окна записи для " + ctx->phoneNumber + "..."    );

	return(    UA_STATUSCODE_GOOD    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    UA_StatusCode    On_Read_Setup_Params(    UA_Server*,    const    UA_NodeId*,    void*     sessionContext,    const    UA_NodeId*,    void*,    UA_Boolean,    const    UA_NumericRange*,    UA_DataValue*     value    )
{
	if(    sessionContext == nullptr    )
	{
		SetupParametersData     emptySetup{};
		UA_Variant_setScalarCopy(    &value->value,    &emptySetup,    &g_customDataTypes[1]    );
		value->hasValue    =    true;
		return(    UA_STATUSCODE_GOOD    );
	}

	SessionContext*     ctx    =    static_cast<SessionContext*>(    sessionContext    );
	if(    !ctx->isAlive  .  load()    )
	{
		return(    UA_STATUSCODE_BADSESSIONIDINVALID    );
	}

	UA_Variant_setScalarCopy(    &value->value,    &ctx->cachedSetupParams,    &g_customDataTypes[1]    );
	value->hasValue    =    true;
	return(    UA_STATUSCODE_GOOD    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    UA_StatusCode    On_Write_Setup_Params(    UA_Server*     server,    const    UA_NodeId*     sessionId,    void*     sessionContext,    const    UA_NodeId*     nodeId,    void*     nodeContext,    const    UA_NumericRange*     range,    const    UA_DataValue*     value    )
{
	if(    sessionContext == nullptr    )
	{
		return(    UA_STATUSCODE_GOOD    );
	}

	SessionContext*     ctx    =    static_cast<SessionContext*>(    sessionContext    );
	if(    !ctx->isAlive  .  load()    )
	{
		return(    UA_STATUSCODE_BADSESSIONIDINVALID    );
	}

	if(    !value->hasValue || !UA_Variant_hasScalarType(    &value->value,    &g_customDataTypes[1]    )    )
	{
		return(    UA_STATUSCODE_BADTYPEMISMATCH    );
	}

	UA_clear(    &ctx->cachedSetupParams,    &g_customDataTypes[1]    );
	UA_copy(    value->value  .  data,    &ctx->cachedSetupParams,    &g_customDataTypes[1]    );

	Enqueue_Tune_Status_For_Session(    ctx,    ""    );

	On_Write_Tune_Trigger(    server,    sessionId,    sessionContext,    nodeId,    nodeContext,    range,    nullptr    );

	return(    UA_STATUSCODE_GOOD    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    void    Register_Static_Address_Space(    UA_Server*     server    )
{
	UA_StatusCode     res    =    UA_STATUSCODE_GOOD;

	// 1. Device_State (внутри Root.Objects.Server)
	DeviceStateData     initState{};
	UA_VariableAttributes     attrState    =    UA_VariableAttributes_default;
	attrState  .  displayName    =    UA_LOCALIZEDTEXT(    const_cast<char*>(    "en-US"    ),    const_cast<char*>(    "Device_State"    )    );
	attrState  .  dataType    =    g_customDataTypes[0]  .  typeId;
	attrState  .  valueRank    =    UA_VALUERANK_SCALAR;
	attrState  .  accessLevel    =    UA_ACCESSLEVELMASK_READ;
	attrState  .  userAccessLevel    =    UA_ACCESSLEVELMASK_READ;
	UA_Variant_setScalar(    &attrState  .  value,    &initState,    &g_customDataTypes[0]    );

	UA_DataSource     dsState    =    {    On_Read_Device_State,    nullptr    };
	res    =    UA_Server_addDataSourceVariableNode(
		server,
		UA_NODEID_STRING(    1,    const_cast<char*>(    "Device_State"    )    ),
		UA_NODEID_NUMERIC(    0,    UA_NS0ID_SERVER    ),
		UA_NODEID_NUMERIC(    0,    UA_NS0ID_HASCOMPONENT    ),
		UA_QUALIFIEDNAME(    1,    const_cast<char*>(    "Device_State"    )    ),
		UA_NODEID_NUMERIC(    0,    UA_NS0ID_BASEDATAVARIABLETYPE    ),
		attrState,
		dsState,
		nullptr,
		nullptr
	);
	if(    res != UA_STATUSCODE_GOOD    )
	{
		fprintf(    stderr,    "ОШИБКА добавления Device_State: %s\n",    UA_StatusCode_name(    res    )    );
	}

	// 2. scan_this_device (внутри Root.Objects.Server)
	UA_String     emptyStr    =    UA_STRING(    const_cast<char*>(    ""    )    );
	UA_VariableAttributes     attrScan    =    UA_VariableAttributes_default;
	attrScan  .  displayName    =    UA_LOCALIZEDTEXT(    const_cast<char*>(    "en-US"    ),    const_cast<char*>(    "scan_this_device"    )    );
	attrScan  .  dataType    =    UA_TYPES[UA_TYPES_STRING]  .  typeId;
	attrScan  .  valueRank    =    UA_VALUERANK_SCALAR;
	attrScan  .  accessLevel    =    UA_ACCESSLEVELMASK_READ | UA_ACCESSLEVELMASK_WRITE;
	attrScan  .  userAccessLevel    =    UA_ACCESSLEVELMASK_READ | UA_ACCESSLEVELMASK_WRITE;
	UA_Variant_setScalar(    &attrScan  .  value,    &emptyStr,    &UA_TYPES[UA_TYPES_STRING]    );

	UA_DataSource     dsScan    =    {    On_Read_Scan_Status,    On_Write_Scan_Trigger    };
	res    =    UA_Server_addDataSourceVariableNode(
		server,
		UA_NODEID_STRING(    1,    const_cast<char*>(    "scan_this_device"    )    ),
		UA_NODEID_NUMERIC(    0,    UA_NS0ID_SERVER    ),
		UA_NODEID_NUMERIC(    0,    UA_NS0ID_HASCOMPONENT    ),
		UA_QUALIFIEDNAME(    1,    const_cast<char*>(    "scan_this_device"    )    ),
		UA_NODEID_NUMERIC(    0,    UA_NS0ID_BASEDATAVARIABLETYPE    ),
		attrScan,
		dsScan,
		nullptr,
		nullptr
	);
	if(    res != UA_STATUSCODE_GOOD    )
	{
		fprintf(    stderr,    "ОШИБКА добавления scan_this_device: %s\n",    UA_StatusCode_name(    res    )    );
	}

	// 3. Setup_Parameters (внутри Root.Objects.Server)
	SetupParametersData     initSetup{};
	UA_VariableAttributes     attrSetup    =    UA_VariableAttributes_default;
	attrSetup  .  displayName    =    UA_LOCALIZEDTEXT(    const_cast<char*>(    "en-US"    ),    const_cast<char*>(    "Setup_Parameters"    )    );
	attrSetup  .  dataType    =    g_customDataTypes[1]  .  typeId;
	attrSetup  .  valueRank    =    UA_VALUERANK_SCALAR;
	attrSetup  .  accessLevel    =    UA_ACCESSLEVELMASK_READ | UA_ACCESSLEVELMASK_WRITE;
	attrSetup  .  userAccessLevel    =    UA_ACCESSLEVELMASK_READ | UA_ACCESSLEVELMASK_WRITE;
	UA_Variant_setScalar(    &attrSetup  .  value,    &initSetup,    &g_customDataTypes[1]    );

	UA_DataSource     dsSetup    =    {    On_Read_Setup_Params,    On_Write_Setup_Params    };
	res    =    UA_Server_addDataSourceVariableNode(
		server,
		UA_NODEID_STRING(    1,    const_cast<char*>(    "Setup_Parameters"    )    ),
		UA_NODEID_NUMERIC(    0,    UA_NS0ID_SERVER    ),
		UA_NODEID_NUMERIC(    0,    UA_NS0ID_HASCOMPONENT    ),
		UA_QUALIFIEDNAME(    1,    const_cast<char*>(    "Setup_Parameters"    )    ),
		UA_NODEID_NUMERIC(    0,    UA_NS0ID_BASEDATAVARIABLETYPE    ),
		attrSetup,
		dsSetup,
		nullptr,
		nullptr
	);
	if(    res != UA_STATUSCODE_GOOD    )
	{
		fprintf(    stderr,    "ОШИБКА добавления Setup_Parameters: %s\n",    UA_StatusCode_name(    res    )    );
	}

	// 4. tune_this_device (внутри Root.Objects.Server)
	UA_VariableAttributes     attrTune    =    UA_VariableAttributes_default;
	attrTune  .  displayName    =    UA_LOCALIZEDTEXT(    const_cast<char*>(    "en-US"    ),    const_cast<char*>(    "tune_this_device"    )    );
	attrTune  .  dataType    =    UA_TYPES[UA_TYPES_STRING]  .  typeId;
	attrTune  .  valueRank    =    UA_VALUERANK_SCALAR;
	attrTune  .  accessLevel    =    UA_ACCESSLEVELMASK_READ | UA_ACCESSLEVELMASK_WRITE;
	attrTune  .  userAccessLevel    =    UA_ACCESSLEVELMASK_READ | UA_ACCESSLEVELMASK_WRITE;
	UA_Variant_setScalar(    &attrTune  .  value,    &emptyStr,    &UA_TYPES[UA_TYPES_STRING]    );

	UA_DataSource     dsTune    =    {    On_Read_Tune_Status,    On_Write_Tune_Trigger    };
	res    =    UA_Server_addDataSourceVariableNode(
		server,
		UA_NODEID_STRING(    1,    const_cast<char*>(    "tune_this_device"    )    ),
		UA_NODEID_NUMERIC(    0,    UA_NS0ID_SERVER    ),
		UA_NODEID_NUMERIC(    0,    UA_NS0ID_HASCOMPONENT    ),
		UA_QUALIFIEDNAME(    1,    const_cast<char*>(    "tune_this_device"    )    ),
		UA_NODEID_NUMERIC(    0,    UA_NS0ID_BASEDATAVARIABLETYPE    ),
		attrTune,
		dsTune,
		nullptr,
		nullptr
	);
	if(    res != UA_STATUSCODE_GOOD    )
	{
		fprintf(    stderr,    "ОШИБКА добавления tune_this_device: %s\n",    UA_StatusCode_name(    res    )    );
	}
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    string    Extract_Phone_From_Endpoint_Url(    const    UA_String&     endpointUrl    )
{
	if(    endpointUrl  .  length == 0 || endpointUrl  .  data == nullptr    )
	{
		return(    ""    );
	}

	string     fullUrl(    reinterpret_cast<const    char*>(    endpointUrl  .  data    ),    endpointUrl  .  length    );

	size_t     schemePos    =    fullUrl  .  find(    "://"    );
	size_t     searchStart    =    (    schemePos != string  ::  npos    ) ? (    schemePos + 3    ) : 0;
	size_t     slashPos    =    fullUrl  .  find(    '/',    searchStart    );

	if(    slashPos == string  ::  npos || (    slashPos + 1    ) >= fullUrl  .  size()    )
	{
		return(    ""    );
	}

	return(    fullUrl  .  substr(    slashPos + 1    )    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    UA_StatusCode    ( *g_defaultActivateSession )(
	UA_Server*     server,
	UA_AccessControl*     ac,
	const    UA_EndpointDescription*     endpointDescription,
	const    UA_ByteString*     secureChannelRemoteCertificate,
	const    UA_NodeId*     sessionId,
	const    UA_ExtensionObject*     userIdentityToken,
	void**     sessionContext
)    =    nullptr;


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    void    ( *g_defaultCloseSession )(
	UA_Server*     server,
	UA_AccessControl*     ac,
	const    UA_NodeId*     sessionId,
	void*     sessionContext
)    =    nullptr;


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    UA_StatusCode    On_Session_Activated(
	UA_Server*     server,
	UA_AccessControl*     ac,
	const    UA_EndpointDescription*     endpointDescription,
	const    UA_ByteString*     secureChannelRemoteCertificate,
	const    UA_NodeId*     sessionId,
	const    UA_ExtensionObject*     userIdentityToken,
	void**     sessionContext
)
{
	if(    g_defaultActivateSession != nullptr    )
	{
		UA_StatusCode     res    =    g_defaultActivateSession(
			server,
			ac,
			endpointDescription,
			secureChannelRemoteCertificate,
			sessionId,
			userIdentityToken,
			sessionContext
		);

		if(    res != UA_STATUSCODE_GOOD    )
		{
			return(    res    );
		}
	}

	if(    *sessionContext != nullptr    )
	{
		return(    UA_STATUSCODE_GOOD    );
	}

	string     phone    =    "";
	if(    endpointDescription != nullptr    )
	{
		phone    =    Extract_Phone_From_Endpoint_Url(    endpointDescription->endpointUrl    );
	}

	if(    phone  .  empty()    )
	{
		phone    =    "NO_PHONE_IN_URL";
	}

	uint64_t     internalId    =    g_nextSessionInternalId  .  fetch_add(    1    );
	shared_ptr<SessionContext>     ctx    =    make_shared<SessionContext>(    server,    sessionId,    internalId,    phone    );

	printf(    "[Session %llu] Подключен клиент, первоисточник: %s\n",    static_cast<unsigned    long    long>(    internalId    ),    phone  .  c_str()    );

	{
		lock_guard<mutex>     lock(    g_registryMutex    );
		g_sessionRegistry[internalId]    =    ctx;
	}

	*sessionContext    =    ctx  .  get();
	return(    UA_STATUSCODE_GOOD    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    void    On_Session_Closed(
	UA_Server*     server,
	UA_AccessControl*     ac,
	const    UA_NodeId*     sessionId,
	void*     sessionContext
)
{
	SessionContext*     rawCtx    =    static_cast<SessionContext*>(    sessionContext    );
	if(    rawCtx != nullptr    )
	{
		rawCtx->isAlive  .  store(    false    );
		printf(    "[Session %llu] Отключен клиент (первоисточник: %s)\n",    static_cast<unsigned    long    long>(    rawCtx->internalId    ),    rawCtx->phoneNumber  .  c_str()    );

		// TODO: Остановка конечных автоматов сессии и отмена их таймеров

		{
			lock_guard<mutex>     lock(    g_registryMutex    );
			g_sessionRegistry  .  erase(    rawCtx->internalId    );
		}
	}

	if(    g_defaultCloseSession != nullptr    )
	{
		g_defaultCloseSession(    server,    ac,    sessionId,    sessionContext    );
	}
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////


static    int    runOpcUaServer()
{
	signal(    SIGINT,    signalHandler    );
	signal(    SIGTERM,    signalHandler    );
	signal(    SIGHUP,    signalHandler    );

	UA_ServerConfig     config;
	memset(    &config,    0,    sizeof(    UA_ServerConfig    )    );

	UA_ServerConfig_setMinimal(    &config,    4840,    nullptr    );

	if(    config  .  serverUrls != nullptr    )
	{
		UA_Array_delete(    config  .  serverUrls,    config  .  serverUrlsSize,    &UA_TYPES[UA_TYPES_STRING]    );
		config  .  serverUrls    =    nullptr;
		config  .  serverUrlsSize    =    0;
	}

	config  .  serverUrls    =    static_cast<UA_String*>(    UA_Array_new(    2,    &UA_TYPES[UA_TYPES_STRING]    )    );
	config  .  serverUrls[0]    =    UA_STRING_ALLOC(    "opc.tcp://127.0.0.1:4840"    );
	config  .  serverUrls[1]    =    UA_STRING_ALLOC(    "opc.tcp://192.168.56.2:4840"    );
	config  .  serverUrlsSize    =    2;

	config  .  maxSessions    =    3500;
	config  .  maxSecureChannels    =    3500;
	config  .  maxSubscriptions    =    4000;
	config  .  maxSubscriptionsPerSession    =    5;
	config  .  maxMonitoredItems    =    16000;
	config  .  maxMonitoredItemsPerSubscription    =    10;

	config  .  customDataTypes    =    &g_customDataTypeArray;

	g_defaultActivateSession    =    config  .  accessControl  .  activateSession;
	g_defaultCloseSession    =    config  .  accessControl  .  closeSession;
	config  .  accessControl  .  activateSession    =    On_Session_Activated;
	config  .  accessControl  .  closeSession    =    On_Session_Closed;

	UA_Server*     server    =    UA_Server_newWithConfig(    &config    );
	if(    !server    )
	{
		fprintf(    stderr,    "ОШИБКА: Не удалось создать экземпляр UA_Server.\n"    );
		return(    1    );
	}

	// 1. Запускаем сетевой слой и активируем встроенную сессию Administrator
	UA_StatusCode     retval    =    UA_Server_run_startup(    server    );
	if(    retval != UA_STATUSCODE_GOOD    )
	{
		fprintf(    stderr,    "ОШИБКА запуска UA_Server_run_startup: %s\n",    UA_StatusCode_name(    retval    )    );
		UA_Server_delete(    server    );
		return(    1    );
	}

	// 2. Регистрируем узлы ПОСЛЕ startup (когда сессия Administrator уже активна)
	Register_Static_Address_Space(    server    );

	// TODO: Инициализация и запуск пула потоков Modem Pool и входного сокета GPRS в EventLoop

	// 3. Основной цикл обработки событий (epoll_wait внутри open62541)
	while(    g_running    )
	{
		UA_Server_run_iterate(    server,    true    );
	}

	// TODO: Остановка потоков Modem Pool перед завершением работы сервера

	UA_Server_run_shutdown(    server    );

	{
		lock_guard<mutex>     lock(    g_registryMutex    );
		g_sessionRegistry  .  clear();
	}

	UA_Server_delete(    server    );

	printf(    "\n\nСервер штатно остановлен.\n\n"    );
	return(    0    );
}


///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////
