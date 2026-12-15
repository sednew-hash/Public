deId *outNewNodeId, UA_ClientAsyncAddNodesCallback callback,
    void *userdata, UA_UInt32 *reqId);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_addMethodNode_async(
    UA_Client *client, const UA_NodeId requestedNewNodeId,
    const UA_NodeId parentNodeId, const UA_NodeId referenceTypeId,
    const UA_QualifiedName browseName, const UA_MethodAttributes attr,
    UA_NodeId *outNewNodeId, UA_ClientAsyncAddNodesCallback callback,
    void *userdata, UA_UInt32 *reqId);

_UA_END_DECLS


/**** amalgamated original file "/include/open62541/client_subscriptions.h" ****/

/* This Source Code Form i subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 *    Copyright 2025 (c) Fraunhofer IOSB (Author: Julius Pfrommer)
 */



_UA_BEGIN_DECLS

/**
 * .. _client-subscriptions:
 *
 * Subscriptions
 * -------------
 *
 * Subscriptions in OPC UA are asynchronous. That is, the client sends several
 * PublishRequests to the server. The server returns PublishResponses with
 * notifications. But only when a notification has been generated. The client
 * does not wait for the responses and continues normal operations.
 *
 * Note the difference between Subscriptions and MonitoredItems. Subscriptions
 * are used to report back notifications. MonitoredItems are used to generate
 * notifications. Every MonitoredItem is attached to exactly one Subscription.
 * And a Subscription can contain many MonitoredItems.
 *
 * The client automatically processes PublishResponses (with a callback) in the
 * background and keeps enough PublishRequests in transit. The PublishResponses
 * may be received during a synchronous service call or in
 * ``UA_Client_run_iterate``. See more about
 * :ref:`asynchronicity<client-async-services>`.
 */

/* Callbacks defined for Subscriptions */
typedef void (*UA_Client_DeleteSubscriptionCallback)
    (UA_Client *client, UA_UInt32 subId, void *subContext);

typedef void (*UA_Client_StatusChangeNotificationCallback)
    (UA_Client *client, UA_UInt32 subId, void *subContext,
     UA_StatusChangeNotification *notification);

/* Provides default values for a new subscription.
 *
 * RequestedPublishingInterval:  500.0 [ms]
 * RequestedLifetimeCount: 10000
 * RequestedMaxKeepAliveCount: 10
 * MaxNotificationsPerPublish: 0 (unlimited)
 * PublishingEnabled: true
 * Priority: 0 */
static UA_INLINE UA_CreateSubscriptionRequest
UA_CreateSubscriptionRequest_default(void) {
    UA_CreateSubscriptionRequest request;
    UA_CreateSubscriptionRequest_init(&request);

    request.requestedPublishingInterval = 500.0;
    request.requestedLifetimeCount = 10000;
    request.requestedMaxKeepAliveCount = 10;
    request.maxNotificationsPerPublish = 0;
    request.publishingEnabled = true;
    request.priority = 0;
    return request;
}

UA_CreateSubscriptionResponse UA_EXPORT UA_THREADSAFE
UA_Client_Subscriptions_create(UA_Client *client,
    const UA_CreateSubscriptionRequest request,
    void *subscriptionContext,
    UA_Client_StatusChangeNotificationCallback statusChangeCallback,
    UA_Client_DeleteSubscriptionCallback deleteCallback);

typedef void
(*UA_ClientAsyncCreateSubscriptionCallback)(
    UA_Client *client, void *userdata, UA_UInt32 requestId,
    UA_CreateSubscriptionResponse *response);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_Subscriptions_create_async(UA_Client *client,
    const UA_CreateSubscriptionRequest request,
    void *subscriptionContext,
    UA_Client_StatusChangeNotificationCallback statusChangeCallback,
    UA_Client_DeleteSubscriptionCallback deleteCallback,
    UA_ClientAsyncCreateSubscriptionCallback callback,
    void *userdata, UA_UInt32 *requestId);

UA_ModifySubscriptionResponse UA_EXPORT UA_THREADSAFE
UA_Client_Subscriptions_modify(UA_Client *client,
    const UA_ModifySubscriptionRequest request);

typedef void
(*UA_ClientAsyncModifySubscriptionCallback)(
    UA_Client *client, void *userdata, UA_UInt32 requestId,
    UA_ModifySubscriptionResponse *response);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_Subscriptions_modify_async(UA_Client *client,
    const UA_ModifySubscriptionRequest request,
    UA_ClientAsyncModifySubscriptionCallback callback,
    void *userdata, UA_UInt32 *requestId);

UA_DeleteSubscriptionsResponse UA_EXPORT UA_THREADSAFE
UA_Client_Subscriptions_delete(UA_Client *client,
    const UA_DeleteSubscriptionsRequest request);

typedef void
(*UA_ClientAsyncDeleteSubscriptionsCallback)(
    UA_Client *client, void *userdata, UA_UInt32 requestId,
    UA_DeleteSubscriptionsResponse *response);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_Subscriptions_delete_async(UA_Client *client,
    const UA_DeleteSubscriptionsRequest request,
    UA_ClientAsyncDeleteSubscriptionsCallback callback,
    void *userdata, UA_UInt32 *requestId);

/* Delete a single subscription */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_Subscriptions_deleteSingle(UA_Client *client,
                                     UA_UInt32 subscriptionId);

/* Retrieve or change the user supplied subscription contexts */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_Subscriptions_getContext(UA_Client *client,
                                   UA_UInt32 subscriptionId,
                                   void **subContext);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_Subscriptions_setContext(UA_Client *client,
                                   UA_UInt32 subscriptionId,
                                   void *subContext);

UA_SetPublishingModeResponse UA_EXPORT UA_THREADSAFE
UA_Client_Subscriptions_setPublishingMode(UA_Client *client,
    const UA_SetPublishingModeRequest request);

/**
 * MonitoredItems
 * ~~~~~~~~~~~~~~
 *
 * MonitoredItems for Events indicate the ``EventNotifier`` attribute. This
 * indicates to the server not to monitor changes of the attribute, but to
 * forward Event notifications from that node.
 *
 * During the creation of a MonitoredItem, the server may return changed
 * adjusted parameters. Check the returned ``UA_CreateMonitoredItemsResponse``
 * to get the current parameters.
 *
 * Be aware that the client may process incoming notifications before receiving
 * the CreateMonitoredItemsResponse. This is due to the behavior of some server
 * SDKs. Without this "early processing" we would miss the initial value, which
 * can be an issue if the value changes at a slow rate. */

/* Provides default values for a new monitored item. */
static UA_INLINE UA_MonitoredItemCreateRequest
UA_MonitoredItemCreateRequest_default(UA_NodeId nodeId) {
    UA_MonitoredItemCreateRequest request;
    UA_MonitoredItemCreateRequest_init(&request);
    request.itemToMonitor.nodeId = nodeId;
    request.itemToMonitor.attributeId = UA_ATTRIBUTEID_VALUE;
    request.monitoringMode = UA_MONITORINGMODE_REPORTING;
    request.requestedParameters.samplingInterval = 250;
    request.requestedParameters.discardOldest = true;
    request.requestedParameters.queueSize = 1;
    return request;
}

/**
 * The clientHandle parameter cannot be set by the user, any value will be
 * replaced by the client with a unique internal ClientHandle value before
 * sending the request to the server. */

/* Callback for the deletion of a MonitoredItem */
typedef void (*UA_Client_DeleteMonitoredItemCallback)
    (UA_Client *client, UA_UInt32 subId, void *subContext,
     UA_UInt32 monId, void *monContext);

/* Callback for DataChange notifications */
typedef void (*UA_Client_DataChangeNotificationCallback)
    (UA_Client *client, UA_UInt32 subId, void *subContext,
     UA_UInt32 monId, void *monContext,
     UA_DataValue *value);

/* Callback for Event notifications */
typedef void (*UA_Client_EventNotificationCallback)
    (UA_Client *client, UA_UInt32 subId, void *subContext,
     UA_UInt32 monId, void *monContext,
     const UA_KeyValueMap eventFields);

/* Don't use to monitor the EventNotifier attribute */
UA_CreateMonitoredItemsResponse UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_createDataChanges(UA_Client *client,
    const UA_CreateMonitoredItemsRequest request, void **contexts,
    UA_Client_DataChangeNotificationCallback *callbacks,
    UA_Client_DeleteMonitoredItemCallback *deleteCallbacks);

typedef void
(*UA_ClientAsyncCreateMonitoredItemsCallback)(
    UA_Client *client, void *userdata, UA_UInt32 requestId,
    UA_CreateMonitoredItemsResponse *response);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_createDataChanges_async(UA_Client *client,
    const UA_CreateMonitoredItemsRequest request, void **contexts,
    UA_Client_DataChangeNotificationCallback *callbacks,
    UA_Client_DeleteMonitoredItemCallback *deleteCallbacks,
    UA_ClientAsyncCreateMonitoredItemsCallback createCallback,
    void *userdata, UA_UInt32 *requestId);

UA_MonitoredItemCreateResult UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_createDataChange(UA_Client *client,
    UA_UInt32 subscriptionId,
    UA_TimestampsToReturn timestampsToReturn,
    const UA_MonitoredItemCreateRequest item,
    void *context, UA_Client_DataChangeNotificationCallback callback,
    UA_Client_DeleteMonitoredItemCallback deleteCallback);

/* Monitor the EventNotifier attribute only */
UA_CreateMonitoredItemsResponse UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_createEvents(UA_Client *client,
    const UA_CreateMonitoredItemsRequest request, void **contexts,
    UA_Client_EventNotificationCallback *callback,
    UA_Client_DeleteMonitoredItemCallback *deleteCallback);

/* Monitor the EventNotifier attribute only */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_createEvents_async(UA_Client *client,
    const UA_CreateMonitoredItemsRequest request, void **contexts,
    UA_Client_EventNotificationCallback *callbacks,
    UA_Client_DeleteMonitoredItemCallback *deleteCallbacks,
    UA_ClientAsyncCreateMonitoredItemsCallback createCallback,
    void *userdata, UA_UInt32 *requestId);

UA_MonitoredItemCreateResult UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_createEvent(UA_Client *client,
    UA_UInt32 subscriptionId,
    UA_TimestampsToReturn timestampsToReturn,
    const UA_MonitoredItemCreateRequest item,
    void *context, UA_Client_EventNotificationCallback callback,
    UA_Client_DeleteMonitoredItemCallback deleteCallback);

UA_DeleteMonitoredItemsResponse UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_delete(UA_Client *client,
    const UA_DeleteMonitoredItemsRequest);

typedef void
(*UA_ClientAsyncDeleteMonitoredItemsCallback)(
    UA_Client *client, void *userdata, UA_UInt32 requestId,
    UA_DeleteMonitoredItemsResponse *response);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_delete_async(UA_Client *client,
    const UA_DeleteMonitoredItemsRequest request,
    UA_ClientAsyncDeleteMonitoredItemsCallback callback,
    void *userdata, UA_UInt32 *requestId);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_deleteSingle(UA_Client *client,
    UA_UInt32 subscriptionId, UA_UInt32 monitoredItemId);

/**
 * The "ClientHandle" is part of the MonitoredItem configuration. The handle is
 * set internally and not exposed to the user. A modification uses a new
 * ClientHandle. Until the first notification with that handle arrives, queued
 * notifications with the old handle are processed with the old settings.
 *
 * If the same MonitoredItem is modified again before a notification with the
 * pending handle arrives, the newer modification supersedes the pending one.
 * Notifications with the superseded handle are ignored. */

UA_ModifyMonitoredItemsResponse UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_modify(UA_Client *client,
    const UA_ModifyMonitoredItemsRequest request);

typedef void
(*UA_ClientAsyncModifyMonitoredItemsCallback)(
    UA_Client *client, void *userdata, UA_UInt32 requestId,
    UA_ModifyMonitoredItemsResponse *response);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_modify_async(UA_Client *client,
    const UA_ModifyMonitoredItemsRequest request,
    UA_ClientAsyncModifyMonitoredItemsCallback callback,
    void *userdata, UA_UInt32 *requestId);

UA_SetMonitoringModeResponse UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_setMonitoringMode(
    UA_Client *client, const UA_SetMonitoringModeRequest request);

typedef void
(*UA_ClientAsyncSetMonitoringModeCallback)(
    UA_Client *client, void *userdata, UA_UInt32 requestId,
    UA_SetMonitoringModeResponse *response);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_setMonitoringMode_async(
    UA_Client *client, const UA_SetMonitoringModeRequest request,
    UA_ClientAsyncSetMonitoringModeCallback callback,
    void *userdata, UA_UInt32 *requestId);

UA_SetTriggeringResponse UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_setTriggering(
    UA_Client *client, const UA_SetTriggeringRequest request);

typedef void
(*UA_ClientAsyncSetTriggeringCallback)(
    UA_Client *client, void *userdata, UA_UInt32 requestId,
    UA_SetTriggeringResponse *response);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItems_setTriggering_async(
    UA_Client *client, const UA_SetTriggeringRequest request,
    UA_ClientAsyncSetTriggeringCallback callback,
    void *userdata, UA_UInt32 *requestId);

/* Retrieve or change the user supplied MonitoredItem context */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItem_getContext(UA_Client *client,
    UA_UInt32 subscriptionId, UA_UInt32 monitoredItemId,
    void **monContext);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_MonitoredItem_setContext(UA_Client *client,
    UA_UInt32 subscriptionId, UA_UInt32 monitoredItemId,
    void *monContext);

_UA_END_DECLS


/**** amalgamated original file "/include/open62541/client_highlevel.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 *    Copyright 2015-2018 (c) Fraunhofer IOSB (Author: Julius Pfrommer)
 *    Copyright 2015 (c) Oleksiy Vasylyev
 *    Copyright 2017 (c) Florian Palm
 *    Copyright 2016 (c) Chris Iatrou
 *    Copyright 2017 (c) Stefan Profanter, fortiss GmbH
 *    Copyright 2017 (c) Frank Meerkötter
 *    Copyright 2018 (c) Fabian Arndt
 *    Copyright 2018 (c) Peter Rustler, basyskom GmbH
 */



_UA_BEGIN_DECLS

/**
 * .. _client-highlevel:
 *
 * Highlevel Client Functionality
 * ------------------------------
 *
 * The following definitions are convenience functions making use of the
 * standard OPC UA services in the background. This is a less flexible way of
 * handling the stack, because at many places sensible defaults are presumed; at
 * the same time using these functions is the easiest way of implementing an OPC
 * UA application, as you will not have to consider all the details that go into
 * the OPC UA services. If more flexibility is needed, you can always achieve
 * the same functionality using the raw :ref:`OPC UA services
 * <client-services>`.
 *
 * Read Attributes
 * ~~~~~~~~~~~~~~~
 *
 * The following functions can be used to retrieve a single node attribute. Use
 * the regular service to read several attributes at once. */

UA_DataValue UA_EXPORT UA_THREADSAFE
UA_Client_read(UA_Client *client, const UA_ReadValueId *rvi);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readNodeIdAttribute(UA_Client *client, const UA_NodeId nodeId,
                              UA_NodeId *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readNodeClassAttribute(UA_Client *client, const UA_NodeId nodeId,
                                 UA_NodeClass *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readBrowseNameAttribute(UA_Client *client, const UA_NodeId nodeId,
                                  UA_QualifiedName *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readDisplayNameAttribute(UA_Client *client, const UA_NodeId nodeId,
                                   UA_LocalizedText *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readDescriptionAttribute(UA_Client *client, const UA_NodeId nodeId,
                                   UA_LocalizedText *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readWriteMaskAttribute(UA_Client *client, const UA_NodeId nodeId,
                                 UA_UInt32 *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readUserWriteMaskAttribute(UA_Client *client, const UA_NodeId nodeId,
                                     UA_UInt32 *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readIsAbstractAttribute(UA_Client *client, const UA_NodeId nodeId,
                                  UA_Boolean *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readSymmetricAttribute(UA_Client *client, const UA_NodeId nodeId,
                                 UA_Boolean *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readInverseNameAttribute(UA_Client *client, const UA_NodeId nodeId,
                                   UA_LocalizedText *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readContainsNoLoopsAttribute(UA_Client *client, const UA_NodeId nodeId,
                                       UA_Boolean *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readEventNotifierAttribute(UA_Client *client, const UA_NodeId nodeId,
                                     UA_Byte *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readValueAttribute(UA_Client *client, const UA_NodeId nodeId,
                             UA_Variant *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readDataTypeAttribute(UA_Client *client, const UA_NodeId nodeId,
                                UA_NodeId *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readValueRankAttribute(UA_Client *client, const UA_NodeId nodeId,
                                 UA_Int32 *out);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_readArrayDimensionsAttribute(UA_Client *client, const UA_NodeId nodeId,
                                       size_t *outArrayDimensionsSize,
                                       UA_UInt32 **outArrayDimensions);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readAccessLevelAttribute(UA_Client *client, const UA_NodeId nodeId,
                                   UA_Byte *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readAccessLevelExAttribute(UA_Client *client, const UA_NodeId nodeId,
                                     UA_UInt32 *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readUserAccessLevelAttribute(UA_Client *client, const UA_NodeId nodeId,
                                       UA_Byte *out);

/* Returns a variant with a UA_RolePermissionType array */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readRolePermissionsAttribute(UA_Client *client, const UA_NodeId nodeId,
                                       UA_Variant *out);

/* Returns a variant with a UA_RolePermissionType array */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readUserRolePermissionsAttribute(UA_Client *client, const UA_NodeId nodeId,
                                           UA_Variant *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readAccessRestrictionsAttribute(UA_Client *client, const UA_NodeId nodeId,
                                          UA_AccessRestrictionType *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readMinimumSamplingIntervalAttribute(UA_Client *client,
                                               const UA_NodeId nodeId,
                                               UA_Double *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readHistorizingAttribute(UA_Client *client, const UA_NodeId nodeId,
                                   UA_Boolean *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readExecutableAttribute(UA_Client *client, const UA_NodeId nodeId,
                                  UA_Boolean *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readUserExecutableAttribute(UA_Client *client,
                                      const UA_NodeId nodeId,
                                      UA_Boolean *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_readDatatypeDefinitionAttribute(UA_Client* client, const UA_NodeId nodeId,
                                          UA_StructureDefinition *out);

/**
 * Historical Access
 * ~~~~~~~~~~~~~~~~~
 *
 * The following functions can be used to read a single node historically.
 * Use the regular service to read several nodes at once. */

typedef UA_Boolean
(*UA_HistoricalIteratorCallback)(
    UA_Client *client, const UA_NodeId *nodeId, UA_Boolean moreDataAvailable,
    const UA_ExtensionObject *data, void *callbackContext);

UA_StatusCode UA_EXPORT
UA_Client_HistoryRead_events(
    UA_Client *client, const UA_NodeId *nodeId,
    const UA_HistoricalIteratorCallback callback, UA_DateTime startTime,
    UA_DateTime endTime, UA_String indexRange, const UA_EventFilter filter,
    UA_UInt32 numValuesPerNode, UA_TimestampsToReturn timestampsToReturn,
    void *callbackContext);

UA_StatusCode UA_EXPORT
UA_Client_HistoryRead_raw(
    UA_Client *client, const UA_NodeId *nodeId,
    const UA_HistoricalIteratorCallback callback, UA_DateTime startTime,
    UA_DateTime endTime, UA_String indexRange, UA_Boolean returnBounds,
    UA_UInt32 numValuesPerNode, UA_TimestampsToReturn timestampsToReturn,
    void *callbackContext);

UA_StatusCode UA_EXPORT
UA_Client_HistoryRead_modified(
    UA_Client *client, const UA_NodeId *nodeId,
    const UA_HistoricalIteratorCallback callback, UA_DateTime startTime,
    UA_DateTime endTime, UA_String indexRange, UA_Boolean returnBounds,
    UA_UInt32 numValuesPerNode, UA_TimestampsToReturn timestampsToReturn,
    void *callbackContext);

UA_StatusCode UA_EXPORT
UA_Client_HistoryUpdate_insert(
    UA_Client *client, const UA_NodeId *nodeId, UA_DataValue *value);

UA_StatusCode UA_EXPORT
UA_Client_HistoryUpdate_replace(
    UA_Client *client, const UA_NodeId *nodeId, UA_DataValue *value);

UA_StatusCode UA_EXPORT
UA_Client_HistoryUpdate_update(
    UA_Client *client, const UA_NodeId *nodeId, UA_DataValue *value);

UA_StatusCode UA_EXPORT
UA_Client_HistoryUpdate_deleteRaw(
    UA_Client *client, const UA_NodeId *nodeId,
    UA_DateTime startTimestamp, UA_DateTime endTimestamp);

/**
 * Write Attributes
 * ~~~~~~~~~~~~~~~~
 *
 * The following functions can be use to write a single node attribute at a
 * time. Use the regular write service to write several attributes at once. */

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_write(UA_Client *client, const UA_WriteValue *wv);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeNodeIdAttribute(UA_Client *client, const UA_NodeId nodeId,
                               const UA_NodeId *newNodeId);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeNodeClassAttribute(UA_Client *client, const UA_NodeId nodeId,
                                  const UA_NodeClass *newNodeClass);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeBrowseNameAttribute(UA_Client *client, const UA_NodeId nodeId,
                                   const UA_QualifiedName *newBrowseName);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeDisplayNameAttribute(UA_Client *client, const UA_NodeId nodeId,
                                    const UA_LocalizedText *newDisplayName);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeDescriptionAttribute(UA_Client *client, const UA_NodeId nodeId,
                                    const UA_LocalizedText *newDescription);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeWriteMaskAttribute(UA_Client *client, const UA_NodeId nodeId,
                                  const UA_UInt32 *newWriteMask);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeUserWriteMaskAttribute(UA_Client *client, const UA_NodeId nodeId,
                                      const UA_UInt32 *newUserWriteMask);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeIsAbstractAttribute(UA_Client *client, const UA_NodeId nodeId,
                                   const UA_Boolean *newIsAbstract);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeSymmetricAttribute(UA_Client *client, const UA_NodeId nodeId,
                                  const UA_Boolean *newSymmetric);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeInverseNameAttribute(UA_Client *client, const UA_NodeId nodeId,
                                    const UA_LocalizedText *newInverseName);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeContainsNoLoopsAttribute(UA_Client *client, const UA_NodeId nodeId,
                                        const UA_Boolean *newContainsNoLoops);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeEventNotifierAttribute(UA_Client *client, const UA_NodeId nodeId,
                                      const UA_Byte *newEventNotifier);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeValueAttribute(UA_Client *client, const UA_NodeId nodeId,
                              const UA_Variant *newValue);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeValueAttribute_scalar(UA_Client *client, const UA_NodeId nodeId,
                                     const void *newValue,
                                     const UA_DataType *valueType);

/* Write a DataValue that can include timestamps and status codes */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeValueAttributeEx(UA_Client *client, const UA_NodeId nodeId,
                                const UA_DataValue *newValue);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeDataTypeAttribute(UA_Client *client, const UA_NodeId nodeId,
                                 const UA_NodeId *newDataType);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeValueRankAttribute(UA_Client *client, const UA_NodeId nodeId,
                                  const UA_Int32 *newValueRank);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_writeArrayDimensionsAttribute(UA_Client *client, const UA_NodeId nodeId,
                                        size_t newArrayDimensionsSize,
                                        const UA_UInt32 *newArrayDimensions);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeAccessLevelAttribute(UA_Client *client, const UA_NodeId nodeId,
                                    const UA_Byte *newAccessLevel);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeAccessLevelExAttribute(UA_Client *client, const UA_NodeId nodeId,
                                      UA_UInt32 *newAccessLevelEx);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeUserAccessLevelAttribute(UA_Client *client, const UA_NodeId nodeId,
                                        const UA_Byte *newUserAccessLevel);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeRolePermissionsAttribute(UA_Client *client, const UA_NodeId nodeId,
                                        const UA_Variant *newRolePermissions);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeAccessRestrictionsAttribute(
    UA_Client *client, const UA_NodeId nodeId,
    const UA_AccessRestrictionType *newAccessRestrictions);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeMinimumSamplingIntervalAttribute(UA_Client *client,
                                                const UA_NodeId nodeId,
                                                const UA_Double *newMinInterval);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeHistorizingAttribute(UA_Client *client, const UA_NodeId nodeId,
                                    const UA_Boolean *newHistorizing);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeExecutableAttribute(UA_Client *client, const UA_NodeId nodeId,
                                   const UA_Boolean *newExecutable);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_writeUserExecutableAttribute(UA_Client *client, const UA_NodeId nodeId,
                                       const UA_Boolean *newUserExecutable);

/**
 * Method Calling
 * ~~~~~~~~~~~~~~ */

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_call(UA_Client *client,
               const UA_NodeId objectId, const UA_NodeId methodId,
               size_t inputSize, const UA_Variant *input,
               size_t *outputSize, UA_Variant **output);

/**
 * Browsing
 * ~~~~~~~~ */

UA_EXPORT UA_THREADSAFE UA_BrowseResult
UA_Client_browse(UA_Client *client,
                 const UA_ViewDescription *view,
                 UA_UInt32 requestedMaxReferencesPerNode,
                 const UA_BrowseDescription *nodesToBrowse);

UA_EXPORT UA_THREADSAFE UA_BrowseResult
UA_Client_browseNext(UA_Client *client,
                     UA_Boolean releaseContinuationPoint,
                     UA_ByteString continuationPoint);

UA_EXPORT UA_THREADSAFE UA_BrowsePathResult
UA_Client_translateBrowsePathToNodeIds(UA_Client *client,
                                       const UA_BrowsePath *browsePath);

/**
 * Node Management
 * ~~~~~~~~~~~~~~~
 * See the section on :ref:`server-side node management <server-node-management>`. */

UA_StatusCode UA_EXPORT
UA_Client_addReference(UA_Client *client, const UA_NodeId sourceNodeId,
                       const UA_NodeId referenceTypeId, UA_Boolean isForward,
                       const UA_String targetServerUri,
                       const UA_ExpandedNodeId targetNodeId,
                       UA_NodeClass targetNodeClass);

UA_StatusCode UA_EXPORT
UA_Client_deleteReference(UA_Client *client, const UA_NodeId sourceNodeId,
                          const UA_NodeId referenceTypeId, UA_Boolean isForward,
                          const UA_ExpandedNodeId targetNodeId,
                          UA_Boolean deleteBidirectional);

UA_StatusCode UA_EXPORT
UA_Client_deleteNode(UA_Client *client, const UA_NodeId nodeId,
                     UA_Boolean deleteTargetReferences);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_addVariableNode(UA_Client *client, const UA_NodeId requestedNewNodeId,
                          const UA_NodeId parentNodeId,
                          const UA_NodeId referenceTypeId,
                          const UA_QualifiedName browseName,
                          const UA_NodeId typeDefinition,
                          const UA_VariableAttributes attr,
                          UA_NodeId *outNewNodeId);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_addVariableTypeNode(UA_Client *client,
                              const UA_NodeId requestedNewNodeId,
                              const UA_NodeId parentNodeId,
                              const UA_NodeId referenceTypeId,
                              const UA_QualifiedName browseName,
                              const UA_VariableTypeAttributes attr,
                              UA_NodeId *outNewNodeId);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_addObjectNode(UA_Client *client, const UA_NodeId requestedNewNodeId,
                        const UA_NodeId parentNodeId,
                        const UA_NodeId referenceTypeId,
                        const UA_QualifiedName browseName,
                        const UA_NodeId typeDefinition,
                        const UA_ObjectAttributes attr, UA_NodeId *outNewNodeId);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_addObjectTypeNode(UA_Client *client, const UA_NodeId requestedNewNodeId,
                            const UA_NodeId parentNodeId,
                            const UA_NodeId referenceTypeId,
                            const UA_QualifiedName browseName,
                            const UA_ObjectTypeAttributes attr,
                            UA_NodeId *outNewNodeId);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_addViewNode(UA_Client *client, const UA_NodeId requestedNewNodeId,
                      const UA_NodeId parentNodeId,
                      const UA_NodeId referenceTypeId,
                      const UA_QualifiedName browseName,
                      const UA_ViewAttributes attr,
                      UA_NodeId *outNewNodeId);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_addReferenceTypeNode(UA_Client *client,
                               const UA_NodeId requestedNewNodeId,
                               const UA_NodeId parentNodeId,
                               const UA_NodeId referenceTypeId,
                               const UA_QualifiedName browseName,
                               const UA_ReferenceTypeAttributes attr,
                               UA_NodeId *outNewNodeId);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_addDataTypeNode(UA_Client *client, const UA_NodeId requestedNewNodeId,
                          const UA_NodeId parentNodeId,
                          const UA_NodeId referenceTypeId,
                          const UA_QualifiedName browseName,
                          const UA_DataTypeAttributes attr,
                          UA_NodeId *outNewNodeId);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Client_addMethodNode(UA_Client *client, const UA_NodeId requestedNewNodeId,
                        const UA_NodeId parentNodeId,
                        const UA_NodeId referenceTypeId,
                        const UA_QualifiedName browseName,
                        const UA_MethodAttributes attr,
                        UA_NodeId *outNewNodeId);

/**
 * Misc Highlevel Functionality
 * ~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

/* Get the namespace-index of a namespace-URI
 *
 * @param client The UA_Client struct for this connection
 * @param namespaceUri The interested namespace URI
 * @param namespaceIndex The namespace index of the URI. The value is unchanged
 *        in case of an error
 * @return Indicates whether the operation succeeded or returns an error code */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Client_NamespaceGetIndex(UA_Client *client, UA_String *namespaceUri,
                            UA_UInt16 *namespaceIndex);

/* Iterate over all nodes referenced by parentNodeId by calling the callback
 * function for each child node */
typedef UA_StatusCode
(*UA_ClientNodeIteratorCallback)(UA_NodeId childId, UA_Boolean isInverse,
                                 UA_NodeId referenceTypeId, void *handle);

UA_StatusCode UA_EXPORT
UA_Client_forEachChildNodeCall(
    UA_Client *client, UA_NodeId parentNodeId,
    UA_ClientNodeIteratorCallback callback, void *handle);

_UA_END_DECLS


/**** amalgamated original file "/include/open62541/server_pubsub.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 * Copyright (c) 2017-2025 Fraunhofer IOSB (Author: Andreas Ebner)
 * Copyright (c) 2019 Kalycito Infotech Private Limited
 * Copyright (c) 2021 Fraunhofer IOSB (Author: Jan Hermes)
 * Copyright (c) 2022 Siemens AG (Author: Thomas Fischer)
 * Copyright (c) 2022 Linutronix GmbH (Author: Muddasir Shakil)
 * Copyright 2025 (c) o6 Automation GmbH (Author: Julius Pfrommer)
 * Copyright 2026 (c) o6 Automation GmbH (Author: Andreas Ebner)
 */

#ifndef UA_SERVER_PUBSUB_H
#define UA_SERVER_PUBSUB_H


_UA_BEGIN_DECLS

#ifdef UA_ENABLE_PUBSUB

/**
 * .. _pubsub:
 *
 * PubSub
 * ======
 *
 * In PubSub the participating OPC UA Applications take their roles as
 * Publishers and Subscribers. Publishers are the sources of data, while
 * Subscribers consume that data. Communication in PubSub is message-based.
 * Publishers send messages to a Message Oriented Middleware, without knowledge
 * of what, if any, Subscribers there may be. Similarly, Subscribers express
 * interest in specific types of data, and process messages that contain this
 * data, without knowledge of what Publishers there are.
 *
 * Message Oriented Middleware is software or hardware infrastructure that
 * supports sending and receiving messages between distributed systems. OPC UA
 * PubSub supports two different Message Oriented Middleware variants, namely
 * the broker-less form and broker-based form. A broker-less form is where the
 * Message Oriented Middleware is the network infrastructure that is able to
 * route datagram-based messages. Subscribers and Publishers use datagram
 * protocols like UDP. In a broker-based form, the core component of the Message
 * Oriented Middleware is a message Broker. Subscribers and Publishers use
 * standard messaging protocols like AMQP or MQTT to communicate with the
 * Broker.
 *
 * This makes PubSub suitable for applications where location independence
 * and/or scalability are required.
 *
 * The Publish/Subscribe (PubSub) extension for OPC UA enables fast and
 * efficient 1:m communication. The PubSub extension is protocol agnostic and
 * can be used with broker based protocols like MQTT and AMQP or brokerless
 * implementations like UDP-Multicasting.
 *
 * The figure below shows how the PubSub components are related.
 * The PubSub Tutorials have more examples about the API usage::
 *
 *  ┌────────┐
 *  │ Server │
 *  └────────┘
 *    │  │
 *    │  │  ┌────────────────────────┐
 *    │  └─>│ PubSubPublishedDataSet │<─────────┐
 *    │     └────────────────────────┘          │
 *    │       │                                 │
 *    │       │    ┌──────────────┐             │
 *    │       └───>│ DataSetField │             │
 *    │            └──────────────┘             │
 *    │                                         │
 *    │     ┌──────────────────┐                │
 *    └────>│ PubSubConnection │                │
 *          └──────────────────┘                │
 *            │  │                              │
 *            │  │    ┌─────────────┐           │
 *            │  └───>│ WriterGroup │           │
 *            │       └─────────────┘           │
 *            │         │                       │
 *            │         │    ┌───────────────┐  │
 *            │         └───>│ DataSetWriter │<─┘
 *            │              └───────────────┘
 *            │
 *            │    ┌─────────────┐
 *            └───>│ ReaderGroup │
 *                 └─────────────┘
 *                   │
 *                   │    ┌───────────────┐
 *                   └───>│ DataSetReader │
 *                        └───────────────┘
 *                          │
 *                          │    ┌───────────────────┐
 *                          └───>│ SubscribedDataSet │
 *                               └───────────────────┘
 *                                 │
 *                                 │    ┌─────────────────────────┐
 *                                 ├───>│ TargetVariablesDataType │
 *                                 │    └─────────────────────────┘
 *                                 │
 *                                 │    ┌─────────────────────────────────┐
 *                                 └───>│ SubscribedDataSetMirrorDataType │
 *                                      └─────────────────────────────────┘
 *
 * PubSub Information Model Representation
 * ---------------------------------------
 * .. _pubsub_informationmodel:
 *
 * The complete PubSub configuration is available inside the information model.
 * The entry point is the node 'PublishSubscribe', located under the Server
 * node.
 * The standard defines for PubSub no new Service set. The configuration can
 * optionally be done over methods inside the information model.
 * The information model representation of the current PubSub configuration is
 * generated automatically. This feature can be enabled/disabled by changing the
 * UA_ENABLE_PUBSUB_INFORMATIONMODEL option.
 *
 * PublisherId
 * -----------
 * Valid PublisherId types are defined in Part 14, 7.2.2.2.2 NetworkMessage. The
 * PublisherId is sometimes encoded as a variant in the standard (e.g. in some
 * configuration structures). We do however use our own tagged-union structure
 * where we can. */

typedef enum {
    UA_PUBLISHERIDTYPE_BYTE   = 0, /* 000 Byte (default) */
    UA_PUBLISHERIDTYPE_UINT16 = 1, /* 001 UInt16 */
    UA_PUBLISHERIDTYPE_UINT32 = 2, /* 010 UInt32 */
    UA_PUBLISHERIDTYPE_UINT64 = 3, /* 011 UInt64 */
    UA_PUBLISHERIDTYPE_STRING = 4  /* 100 String */
} UA_PublisherIdType;

typedef struct {
    UA_PublisherIdType idType;
    union {
        UA_Byte byte;
        UA_UInt16 uint16;
        UA_UInt32 uint32;
        UA_UInt64 uint64;
        UA_String string;
    } id;
} UA_PublisherId;

UA_EXPORT UA_StatusCode
UA_PublisherId_copy(const UA_PublisherId *src, UA_PublisherId *dst);

UA_EXPORT void
UA_PublisherId_clear(UA_PublisherId *p);

/* The variant must contain a scalar of the five possible identifier types */
UA_EXPORT UA_StatusCode
UA_PublisherId_fromVariant(UA_PublisherId *p, const UA_Variant *src);

/* Makes a shallow copy (no malloc) in the variant */
UA_EXPORT void
UA_PublisherId_toVariant(const UA_PublisherId *p, UA_Variant *dst);

/**
 * PubSub Components
 * -----------------
 * A PubSubComponent is either a PubSubConnection, DataSetReader, ReaderGroup,
 * DataSetWriter, WriterGroup, PublishedDataSet or SubscribedDataSet. The
 * PubSubComponents are represented in the information model (if that is enabled
 * for the server). In the C-API they are identified by a unique NodeId that is
 * assigned during creation. */

typedef enum  {
    UA_PUBSUBCOMPONENT_CONNECTION  = 0,
    UA_PUBSUBCOMPONENT_WRITERGROUP  = 1,
    UA_PUBSUBCOMPONENT_DATASETWRITER  = 2,
    UA_PUBSUBCOMPONENT_READERGROUP  = 3,
    UA_PUBSUBCOMPONENT_DATASETREADER  = 4,
    UA_PUBSUBCOMPONENT_PUBLISHEDDATASET  = 5,
    UA_PUBSUBCOMPONENT_SUBSCRIBEDDDATASET = 6
} UA_PubSubComponentType;

/**
 * The datasets are static "configuration containers". The other
 * PubSubComponents are active and have a state machine governing their runtime
 * behavior and state transitions. The state machine API (in C and in the
 * information model) exposes only ``_enable`` and ``_disable`` methods for the
 * different PubSubComponents. Their actual state is more detailed and emerges
 * from the internal behavior. This ``UA_PubSubState`` defines five possible
 * states, part 14 contains a diagram for the possible state transitions:
 *
 * - DISABLED
 * - PAUSED
 * - OPERATIONAL
 * - ERROR
 * - PREOPERATIONAL
 *
 * In open62541 we classify all PubSubStates as either *enabled* or *disabled*.
 * The disabled states are DISABLED and ERROR. These need to be manually enabled
 * to trigger a state change. All other states are enabled and "want to become
 * OPERATIONAL". The state machine triggers internally to automatically reach
 * the OPERATIONAL state when the external conditions allow it. The
 * PREOPERATIONAL state indicates that necessary measures to become OPERATIONAL
 * have been taken, but the OPERATIONAL state has not yet been achieved. For
 * example, a ReaderGroup only becomes OPERATIONAL, once the first message for
 * it has been received.
 *
 * Notably, the state machines of the PubSubComponents are cascading. That is,
 * the state depends on the state of the parent component. For example, an
 * OPERATIONAL WriterGroup becomes PAUSED when its parent PubSubConnection goes
 * to DISABLED. The PAUSED WriterGroup automatically returns to OPERATIONAL once
 * the parent PubSubConnection becomes OPERATIONAL again. */

/* Enable all PubSub components. They are triggered in the following order:
 * DataSetWriter, WriterGroups, DataSetReader, ReaderGroups, PubSubConnections.
 * Returns the ORed statuscodes from enabling the individual components. */
UA_EXPORT UA_StatusCode
UA_Server_enableAllPubSubComponents(UA_Server *server);

/* Disable all PubSubComponents.
 * They are triggered in the following order:
 * DataSetReader, ReaderGroups, DataSetWriter, WriterGroups, PubSubConnections.
 *
 * A timeout might occur if the writers are disabled before the readers
 * in case of a loopback configuration on the same server.
 * So disable the reader side before the writer side.
 */
UA_EXPORT void
UA_Server_disableAllPubSubComponents(UA_Server *server);

/**
 * The default implementation of the state machines manages resources via the
 * configured EventLoop. Most notably these are connections (sockets) and timed
 * callbacks. A *custom state machine* can be configured when these resources
 * needto be managed outside of the EventLoop. An example are realtime-capable
 * connections that should not end up in the same ``select`` syscall as the
 * server TCP connections. Custom state machines are set in the configuration
 * structure of the individual PubSubComponents. The custom state machine only
 * needs to handle the state of its "local" PubSubComponent. The open62541
 * implementation automatically triggers the child PubSubComponents after a
 * state change.
 *
 * The following definitions are part of the configuration for all active
 * PubSubComponents (not the dataset PubSubComponents). */

#define UA_PUBSUBCOMPONENT_COMMON                                     \
    UA_String name; /* For logging and in the information model */    \
    void *context;  /* Custom pointer forwarded to callbacks */       \
    UA_Boolean enabled; /* Component is auto-enabled at creation */   \
                                                                      \
    /* The custom state machine callback is optional (can be */       \
    /* NULL). It gets called with a request to change the state to */ \
    /* targetState. The state pointer has the old (and afterwards */  \
    /* the new) state. When the state machine returns a bad */        \
    /* statuscode, the state must be set to ERROR before. */          \
    UA_StatusCode (*customStateMachine)(UA_Server *server,            \
                                        const UA_NodeId componentId,  \
                                        void *componentContext,       \
                                        UA_PubSubState *state,        \
                                        UA_PubSubState targetState);  \

/**
 * Global PubSub Configuration
 * ---------------------------
 * The following PubSub configuration structure is part of the server-config.
 * It configures behavior that is valid for all PubSubComponents. */

typedef struct {
    /* Notify the application when a new PubSubComponent is added or removed.
     * That way it is possible to keep track of the changes from the methods in
     * the information model.
     *
     * When the return StatusCode is not good, then adding/removing the
     * component is aborted. When a component is added, it is possible to call
     * the public API _getConfig and _updateConfig methods on it from within the
     * lifecycle callback. */
    UA_StatusCode
    (*componentLifecycleCallback)(UA_Server *server, const UA_NodeId id,
                                  const UA_PubSubComponentType componentType,
                                  UA_Boolean remove);

    /* The callback is executed first thing in the state machine. The component
     * config can be modified from within the beforeStateChangeCallback if the
     * component is not enabled. Also the TargetState can be changed. For
     * example to prevent a component that is not ready from getting enabled. */
    void (*beforeStateChangeCallback)(UA_Server *server, const UA_NodeId id,
                                      UA_PubSubState *targetState);

    /* Callback to notify the application about PubSub component state changes.
     * The status code provides additional information. */
    void (*stateChangeCallback)(UA_Server *server, const UA_NodeId id,
                                UA_PubSubState state, UA_StatusCode status);

    UA_Boolean enableDeltaFrames;

#ifdef UA_ENABLE_PUBSUB_INFORMATIONMODEL
    UA_Boolean enableInformationModelMethods;
#endif

    /* PubSub security policies */
    size_t securityPoliciesSize;
    UA_PubSubSecurityPolicy *securityPolicies;
} UA_PubSubConfiguration;

/**
 * PubSub Custom State Machine
 * ---------------------------
 * All PubSubComponents (Connection, Reader, ReaderGroup, ...) have a two
 * configuration items in common: A void context-pointer and a callback to
 * override the default state machine with a custom implementation.
 *
 * When a custom state machine is set, then internally no sockets are opened and
 * no periodic callbacks are registered. All "active behavior" has to be
 * managed/configured entirely in the custom state machine. */

/* The custom state machine callback is optional (can be NULL). It gets called
 * with a request to change the state targetState. The state pointer contains
 * the old (and afterwards the new) state. The notification stateChangeCallback
 * is called afterwards. When a bad statuscode is returned, the component must
 * be set to an ERROR state. */
#define UA_PUBSUB_COMPONENT_CONTEXT                                   \
    void *context;                                                    \
    UA_StatusCode (*customStateMachine)(UA_Server *server,            \
                                        const UA_NodeId componentId,  \
                                        void *componentContext,       \
                                        UA_PubSubState *state,        \
                                        UA_PubSubState targetState);  \

/**
 * The following methods are used to retrieve the metadata of PubSubComponents.
 * So gar they are implemented to operate only on the components with a state
 * machine (connection, ReaderGroup, Reder, WriterGroup, Writer). */

/* Get the component-type enum from the identifier */
UA_EXPORT UA_StatusCode
UA_Server_getPubSubComponentType(UA_Server *server, UA_NodeId componentId,
                                 UA_PubSubComponentType *outType);

/* Get the parent of a PubSubComponent (PubSubConnections have no parent).
 * Returns a deep copy of the parent's NodeId. */
UA_EXPORT UA_StatusCode
UA_Server_getPubSubComponentParent(UA_Server *server, UA_NodeId componentId,
                                   UA_NodeId *outParent);

/* Get the list of child-components. Allocates the output array. For
 * PubSubConnections, both the ReaderGroups and WriterGroups attached to it are
 * returned. */
UA_EXPORT UA_StatusCode
UA_Server_getPubSubComponentChildren(UA_Server *server, UA_NodeId componentId,
                                     size_t *outChildrenSize,
                                     UA_NodeId **outChildren);

/**
 * PubSubConnection
 * ----------------
 * PubSubConnections are the abstraction between the concrete transport protocol
 * and the PubSub functionality. It is possible to create multiple
 * PubSubConnections with (possibly) different transport protocols at
 * runtime. */

typedef struct {
    UA_PUBSUBCOMPONENT_COMMON
    /* Configuration parameters from PubSubConnectionDataType */
    UA_PublisherId publisherId;
    UA_String transportProfileUri;
    UA_Variant address;
    UA_KeyValueMap connectionProperties;
    UA_Variant connectionTransportSettings;
} UA_PubSubConnectionConfig;

UA_EXPORT UA_StatusCode
UA_PubSubConnectionConfig_copy(const UA_PubSubConnectionConfig *src,
                               UA_PubSubConnectionConfig *dst);

UA_EXPORT void
UA_PubSubConnectionConfig_clear(UA_PubSubConnectionConfig *cfg);

/* Add a PubSub connection to the server. The connectionId can be NULL. If
 * defined, it is set to the NodeId of the created PubSubConnection. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_addPubSubConnection(UA_Server *server,
                              const UA_PubSubConnectionConfig *connectionConfig,
                              UA_NodeId *connectionId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_enablePubSubConnection(UA_Server *server,
                                 const UA_NodeId connectionId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_disablePubSubConnection(UA_Server *server,
                                  const UA_NodeId connectionId);

/* Manually "inject" a packet as if it had been received by the
 * PubSubConnection. This is intended to be used in combination with a custom
 * state machine where sockets (connections) are handled by user code. */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_processPubSubConnectionReceive(UA_Server *server,
                                         const UA_NodeId connectionId,
                                         const UA_ByteString packet);

/* Returns a deep copy of the config */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_getPubSubConnectionConfig(UA_Server *server,
                                    const UA_NodeId connectionId,
                                    UA_PubSubConnectionConfig *config);

/* The PubSubConnection must be disabled to update the config */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_updatePubSubConnectionConfig(UA_Server *server,
                                       const UA_NodeId connectionId,
                                       const UA_PubSubConnectionConfig *config);

/* Deletion of a PubSubConnection removes all "below" WriterGroups and
 * ReaderGroups. This can fail if the PubSubConnection is enabled. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_removePubSubConnection(UA_Server *server,
                                 const UA_NodeId connectionId);

/**
 * PublishedDataSet
 * ----------------
 * The PublishedDataSets (PDS) are containers for the published information. The
 * PDS contain the published variables and meta information. The metadata is
 * commonly autogenerated or given as constant argument as part of the template
 * functions. The template functions are standard defined and intended for
 * configuration tools. You should normally create an empty PDS and call the
 * functions to add new fields. */

typedef enum {
    UA_PUBSUB_DATASET_PUBLISHEDITEMS,
    UA_PUBSUB_DATASET_PUBLISHEDEVENTS,
    UA_PUBSUB_DATASET_PUBLISHEDITEMS_TEMPLATE,
    UA_PUBSUB_DATASET_PUBLISHEDEVENTS_TEMPLATE,
} UA_PublishedDataSetType;

typedef struct {
    UA_DataSetMetaDataType metaData;
    size_t variablesToAddSize;
    UA_PublishedVariableDataType *variablesToAdd;
} UA_PublishedDataItemsTemplateConfig;

typedef struct {
    UA_NodeId eventNotfier;
    UA_ContentFilter filter;
} UA_PublishedEventConfig;

typedef struct {
    UA_DataSetMetaDataType metaData;
    UA_NodeId eventNotfier;
    size_t selectedFieldsSize;
    UA_SimpleAttributeOperand *selectedFields;
    UA_ContentFilter filter;
} UA_PublishedEventTemplateConfig;

/* Configuration structure for PublishedDataSet */
typedef struct {
    UA_String name;
    UA_PublishedDataSetType publishedDataSetType;
    union {
        /* The UA_PUBSUB_DATASET_PUBLISHEDITEMS has currently no additional
         * members and thus no dedicated config structure.*/
        UA_PublishedDataItemsTemplateConfig itemsTemplate;
        UA_PublishedEventConfig event;
        UA_PublishedEventTemplateConfig eventTemplate;
    } config;

    void *context; /* Context Configuration (PublishedDataSet has no state
                    * machine) */
} UA_PublishedDataSetConfig;

void UA_EXPORT
UA_PublishedDataSetConfig_clear(UA_PublishedDataSetConfig *pdsConfig);

typedef struct {
    UA_StatusCode addResult;
    size_t fieldAddResultsSize;
    UA_StatusCode *fieldAddResults;
    UA_ConfigurationVersionDataType configurationVersion;
} UA_AddPublishedDataSetResult;

UA_EXPORT UA_AddPublishedDataSetResult UA_THREADSAFE
UA_Server_addPublishedDataSet(UA_Server *server,
                              const UA_PublishedDataSetConfig *pdsConfig,
                              UA_NodeId *pdsId);

/* Return an owned copy; release it with UA_PublishedDataSetConfig_clear. */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getPublishedDataSetConfig(UA_Server *server, const UA_NodeId pdsId,
                                    UA_PublishedDataSetConfig *config);

/* Returns a deep copy of the DataSetMetaData for an specific PDS */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getPublishedDataSetMetaData(UA_Server *server, const UA_NodeId pdsId,
                                      UA_DataSetMetaDataType *metaData);

/* Remove PublishedDataSet, identified by the NodeId. Deletion of PDS removes
 * all contained and linked PDS Fields and the connected DataSetWriters. Returns
 * Bad_ConfigurationError while a connected DataSetWriter is enabled and
 * Bad_InvalidState (without changes) while the WriterGroup of a connected
 * DataSetWriter is enabled. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_removePublishedDataSet(UA_Server *server, const UA_NodeId pdsId);

/**
 * DataSetField
 * ------------
 * The description of published variables is named DataSetField. Each
 * DataSetField contains the selection of one information model node. The
 * DataSetField has additional parameters for the publishing, sampling and error
 * handling process. */

typedef struct {
    UA_ConfigurationVersionDataType configurationVersion;
    UA_String fieldNameAlias;
    UA_Boolean promotedField;
    UA_PublishedVariableDataType publishParameters;

    UA_UInt32 maxStringLength;
    UA_LocalizedText description;
    /* If dataSetFieldId is not set, the GUID will be generated on adding the
     * field */
    UA_Guid dataSetFieldId;
} UA_DataSetVariableConfig;

typedef enum {
    UA_PUBSUB_DATASETFIELD_VARIABLE,
    UA_PUBSUB_DATASETFIELD_EVENT
} UA_DataSetFieldType;

typedef struct {
    UA_DataSetFieldType dataSetFieldType;
    union {
        /* events need other config later */
        UA_DataSetVariableConfig variable;
    } field;
} UA_DataSetFieldConfig;

void UA_EXPORT
UA_DataSetFieldConfig_clear(UA_DataSetFieldConfig *dataSetFieldConfig);

typedef struct {
    UA_StatusCode result;
    UA_ConfigurationVersionDataType configurationVersion;
} UA_DataSetFieldResult;

UA_EXPORT UA_DataSetFieldResult UA_THREADSAFE
UA_Server_addDataSetField(UA_Server *server,
                          const UA_NodeId publishedDataSet,
                          const UA_DataSetFieldConfig *fieldConfig,
                          UA_NodeId *fieldId);

/* Returns a deep copy of the config */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getDataSetFieldConfig(UA_Server *server, const UA_NodeId dsfId,
                                UA_DataSetFieldConfig *config);

UA_EXPORT UA_DataSetFieldResult UA_THREADSAFE
UA_Server_removeDataSetField(UA_Server *server, const UA_NodeId dsfId);

/**
 * WriterGroup
 * -----------
 * All WriterGroups are created within a PubSubConnection and automatically
 * deleted if the connection is removed. The WriterGroup is primary used as
 * container for :ref:`dsw` and network message settings. The WriterGroup can be
 * imagined as producer of the network messages. The creation of network
 * messages is controlled by parameters like the publish interval, which is e.g.
 * contained in the WriterGroup. */

typedef enum {
    UA_PUBSUB_ENCODING_UADP = 0,
    UA_PUBSUB_ENCODING_JSON
} UA_PubSubEncodingType;

typedef struct {
    UA_PUBSUBCOMPONENT_COMMON
    UA_UInt16 writerGroupId;
    UA_Duration publishingInterval;
    UA_Double keepAliveTime;
    UA_Byte priority;
    UA_ExtensionObject transportSettings;
    UA_ExtensionObject messageSettings;

    /* The group properties are a key-value map whose members are defined in
     * future versions of the OPC UA standard. We prefix the non-standard fields
     * defined for open62541 with __.
     *
     * 0:__publish-basetime [datetime]: Defines the basetime for the cyclic
     *     publishing interval. This also sets the timer policy
     *     UA_TIMERPOLICY_BASETIME for the publishing interval. The basetime uses
     *     the EventLoop's monotonic clock, in the same units as dateTime_nowMonotonic.
     */
    UA_KeyValueMap groupProperties;

    UA_PubSubEncodingType encodingMimeType;

    /* non std. config parameter. maximum count of embedded DataSetMessage in
     * one NetworkMessage */
    UA_UInt16 maxEncapsulatedDataSetMessageCount;

    /* Security Configuration
     * Message are encrypted if a SecurityPolicy is configured and the
     * securityMode set accordingly. The symmetric key is a runtime information
     * and has to be set via UA_Server_setWriterGroupEncryptionKey. */
    UA_MessageSecurityMode securityMode; /* via the UA_WriterGroupDataType */
    UA_PubSubSecurityPolicy *securityPolicy;
    UA_String securityGroupId;

    /* Fields defined by PubSubGroupDataType and preserved by file-config
     * save/load. securityPolicy remains the runtime policy implementation. */
    size_t securityKeyServicesSize;
    UA_EndpointDescription *securityKeyServices;
    UA_UInt32 maxNetworkMessageSize;
    size_t localeIdsSize;
    UA_String *localeIds;
    UA_String headerLayoutUri;
} UA_WriterGroupConfig;

void UA_EXPORT
UA_WriterGroupConfig_clear(UA_WriterGroupConfig *writerGroupConfig);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_addWriterGroup(UA_Server *server, const UA_NodeId connection,
                         const UA_WriterGroupConfig *writerGroupConfig,
                         UA_NodeId *wgId);

/* Returns a deep copy of the config */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getWriterGroupConfig(UA_Server *server, const UA_NodeId wgId,
                               UA_WriterGroupConfig *config);

/* The WriterGroup must be disabled to update the config */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_updateWriterGroupConfig(UA_Server *server, const UA_NodeId wgId,
                                  const UA_WriterGroupConfig *config);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getWriterGroupState(UA_Server *server, const UA_NodeId wgId,
                              UA_PubSubState *state);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_triggerWriterGroupPublish(UA_Server *server,
                                    const UA_NodeId wgId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getWriterGroupLastPublishTimestamp(UA_Server *server,
                                             const UA_NodeId wgId,
                                             UA_DateTime *timestamp);

/* Remove the group and its DataSetWriters. A failed child removal is returned
 * and leaves the group pending deletion; retry after resolving the failure.
 * New writers cannot be added once group deletion has started. */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_removeWriterGroup(UA_Server *server, const UA_NodeId wgId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_enableWriterGroup(UA_Server *server, const UA_NodeId wgId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_disableWriterGroup(UA_Server *server, const UA_NodeId wgId);

/* Set the group key for the message encryption */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_setWriterGroupEncryptionKeys(UA_Server *server, const UA_NodeId wgId,
                                       UA_UInt32 securityTokenId,
                                       const UA_ByteString signingKey,
                                       const UA_ByteString encryptingKey,
                                       const UA_ByteString keyNonce);

/* Legacy API */
#define UA_Server_setWriterGroupOperational(server, wgId) \
    UA_Server_enableWriterGroup(server, wgId)
#define UA_Server_setWriterGroupDisabled(server, wgId) \
    UA_Server_disableWriterGroup(server, wgId)
#define UA_Server_WriterGroup_getState(server, wgId, state) \
    UA_Server_getWriterGroupState(server, wgId, state)
#define UA_WriterGroup_lastPublishTimestamp(server, wgId, timestamp) \
    UA_Server_getWriterGroupLastPublishTimestamp(server, wgId, timestamp)
#define UA_Server_WriterGroup_publish(server, wgId) \
    UA_Server_triggerWriterGroupPublish(server, wgId)

/**
 * .. _dsw:
 *
 * DataSetWriter
 * -------------
 * The DataSetWriters are the glue between the WriterGroups and the
 * PublishedDataSets. The DataSetWriter contain configuration parameters and
 * flags which influence the creation of DataSet messages. These messages are
 * encapsulated inside the network message. The DataSetWriter must be linked
 * with an existing PublishedDataSet and be contained within a WriterGroup. */

typedef struct {
    UA_PUBSUBCOMPONENT_COMMON
    UA_UInt16 dataSetWriterId;
    UA_DataSetFieldContentMask dataSetFieldContentMask;
    UA_UInt32 keyFrameCount;
    UA_ExtensionObject messageSettings;
    UA_ExtensionObject transportSettings;
    UA_String dataSetName;
    UA_KeyValueMap dataSetWriterProperties;
} UA_DataSetWriterConfig;

void UA_EXPORT
UA_DataSetWriterConfig_clear(UA_DataSetWriterConfig *pdsConfig);

/* Add a new DataSetWriter to an existing WriterGroup. The DataSetWriter must be
 * coupled with a PublishedDataSet on creation.
 *
 * Part 14, 7.1.5.2.1 defines: The link between the PublishedDataSet and
 * DataSetWriter shall be created when an instance of the DataSetWriterType is
 * created. */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_addDataSetWriter(UA_Server *server,
                           const UA_NodeId writerGroup, const UA_NodeId dataSet,
                           const UA_DataSetWriterConfig *dataSetWriterConfig,
                           UA_NodeId *dswId);

/* Returns a deep copy of the config */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getDataSetWriterConfig(UA_Server *server, const UA_NodeId dswId,
                                 UA_DataSetWriterConfig *config);

/* The DataSetWriter must be disabled to update the config */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_updateDataSetWriterConfig(UA_Server *server, const UA_NodeId dswId,
                                    const UA_DataSetWriterConfig *config);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_enableDataSetWriter(UA_Server *server, const UA_NodeId dswId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_disableDataSetWriter(UA_Server *server, const UA_NodeId dswId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getDataSetWriterState(UA_Server *server, const UA_NodeId dswId,
                                UA_PubSubState *state);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_removeDataSetWriter(UA_Server *server, const UA_NodeId dswId);

/* Legacy API */
#define UA_Server_DataSetWriter_getState(server, dswId, state) \
    UA_Server_getDataSetWriterState(server, dswId, state)

/**
 * SubscribedDataSet
 * -----------------
 * With the OPC UA Part 14 1.0.5, the concept of StandaloneSubscribedDataSet
 * (SSDS) was introduced. The SSDS is the counterpart to the PublishedDataSet
 * and has its own lifecycle. The SSDS can be connected to exactly one
 * DataSetReader. In general, the SSDS is optional and a DataSetReader can still
 * be defined without referencing a SSDS.
 *
 * The SubscribedDataSet has two sub-types called the TargetVariablesType and
 * SubscribedDataSetMirrorType. SubscribedDataSetMirrorType is currently not
 * supported. SubscribedDataSet is set to TargetVariablesType and then the list
 * of target Variables are created in the Subscriber AddressSpace.
 * TargetVariables are a list of variables that are to be added in the
 * Subscriber AddressSpace. It defines a list of Variable mappings between
 * received DataSet fields and added Variables in the Subscriber
 * AddressSpace. */

typedef enum {
    UA_PUBSUB_SDS_TARGET,
    UA_PUBSUB_SDS_MIRROR
} UA_SubscribedDataSetType;

typedef struct {
    UA_String name;
    UA_SubscribedDataSetType subscribedDataSetType;
    union {
        /* DataSetMirror is currently not implemented */
        UA_TargetVariablesDataType target;
    } subscribedDataSet;
    UA_DataSetMetaDataType dataSetMetaData;

    void *context; /* Context Configuration (SubscribedDataSet has no state
                    * machine) */
} UA_SubscribedDataSetConfig;

UA_EXPORT void
UA_SubscribedDataSetConfig_clear(UA_SubscribedDataSetConfig *sdsConfig);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_addSubscribedDataSet(UA_Server *server,
                               const UA_SubscribedDataSetConfig *sdsConfig,
                               UA_NodeId *sdsId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_removeSubscribedDataSet(UA_Server *server, const UA_NodeId sdsId);

/* TODO: Implementation of SubscribedDataSetMirrorType */

/**
 * DataSetReader
 * -------------
 * DataSetReader can receive NetworkMessages with the DataSetMessage
 * of interest sent by the Publisher. DataSetReaders represent
 * the configuration necessary to receive and process DataSetMessages
 * on the Subscriber side. DataSetReader must be linked with a
 * SubscribedDataSet and be contained within a ReaderGroup. */

typedef struct {
    UA_PUBSUBCOMPONENT_COMMON
    UA_PublisherId publisherId;
    /* A zero-initialized config keeps the legacy wildcard behavior. Set this
     * to true to filter explicitly for the legitimate Byte PublisherId 0. */
    UA_Boolean publisherIdFilterEnabled;
    UA_UInt16 writerGroupId;
    UA_UInt16 dataSetWriterId;
    UA_DataSetMetaDataType dataSetMetaData;
    UA_DataSetFieldContentMask dataSetFieldContentMask;
    UA_Double messageReceiveTimeout; /* The maximum interval (in milliseconds)
                                      * after which we want to receive a
                                      * message. Gets reset after every received
                                      * message. If <= 0.0, then no timeout is
                                      * configured. */
    UA_UInt32 keyFrameCount; /* Maximum key-frame period. A value <= 1
                              * accepts key frames only. */
    UA_String headerLayoutUri;
    UA_KeyValueMap dataSetReaderProperties;
    UA_ExtensionObject messageSettings;
    UA_ExtensionObject transportSettings;
    UA_SubscribedDataSetType subscribedDataSetType;
    union {
        /* TODO: UA_SubscribedDataSetMirrorDataType subscribedDataSetMirror */
        UA_TargetVariablesDataType target;
    } subscribedDataSet;
    /* non std. fields */
    UA_String linkedStandaloneSubscribedDataSetName;
} UA_DataSetReaderConfig;

UA_EXPORT UA_StatusCode
UA_DataSetReaderConfig_copy(const UA_DataSetReaderConfig *src,
                            UA_DataSetReaderConfig *dst);

UA_EXPORT void
UA_DataSetReaderConfig_clear(UA_DataSetReaderConfig *cfg);

/* Get the configuration (deep copy) of the DataSetReader */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getDataSetReaderConfig(UA_Server *server, const UA_NodeId dsrId,
                                 UA_DataSetReaderConfig *config);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getDataSetReaderState(UA_Server *server, const UA_NodeId dsrId,
                                UA_PubSubState *state);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_addDataSetReader(UA_Server *server, UA_NodeId readerGroupId,
                           const UA_DataSetReaderConfig *config,
                           UA_NodeId *dsrId);

/* The DataSetReader must be disabled to update the config */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_updateDataSetReaderConfig(UA_Server *server,
                                    const UA_NodeId dsrId,
                                    const UA_DataSetReaderConfig *config);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_removeDataSetReader(UA_Server *server, const UA_NodeId dsrId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_enableDataSetReader(UA_Server *server, const UA_NodeId dsrId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_disableDataSetReader(UA_Server *server, const UA_NodeId dsrId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_setDataSetReaderTargetVariables(
    UA_Server *server, const UA_NodeId dsrId,
    size_t targetVariablesSize,
    const UA_FieldTargetDataType *targetVariables);

/* Legacy API */
#define UA_Server_DataSetReader_getConfig(server, dsrId, config) \
    UA_Server_getDataSetReaderConfig(server, dsrId, config)
#define UA_Server_DataSetReader_getState(server, dsrId, state) \
    UA_Server_getDataSetReaderState(server, dsrId, state)
#define UA_Server_DataSetReader_createTargetVariables(server, dsrId, \
                                                      tvsSize, tvs)  \
    UA_Server_setDataSetReaderTargetVariables(server, dsrId, tvsSize, tvs)

/**
 * ReaderGroup
 * -----------
 * ReaderGroups contain a list of DataSetReaders. All ReaderGroups are
 * created within a PubSubConnection and automatically deleted if the connection
 * is removed. All network message related filters are only available in the
 * DataSetReader.
 *
 * The RT-levels go along with different requirements. The below listed levels
 * can be configured for a ReaderGroup. */

typedef struct {
    UA_PUBSUBCOMPONENT_COMMON

    /* non std. fields */
    UA_KeyValueMap groupProperties;
    UA_PubSubEncodingType encodingMimeType;
    UA_ExtensionObject transportSettings;
    UA_ExtensionObject messageSettings;

    /* Messages are decrypted if a SecurityPolicy is configured and the
     * securityMode set accordingly. The symmetric key is a runtime information
     * and has to be set via UA_Server_setReaderGroupEncryptionKey. */
    UA_MessageSecurityMode securityMode;
    UA_PubSubSecurityPolicy *securityPolicy;
    UA_String securityGroupId;
    size_t securityKeyServicesSize;
    UA_EndpointDescription *securityKeyServices;
    UA_UInt32 maxNetworkMessageSize;
} UA_ReaderGroupConfig;

void UA_EXPORT
UA_ReaderGroupConfig_clear(UA_ReaderGroupConfig *readerGroupConfig);

/* Get configuration of ReaderGroup (deep copy) */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getReaderGroupConfig(UA_Server *server, const UA_NodeId rgId,
                               UA_ReaderGroupConfig *config);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getReaderGroupState(UA_Server *server, const UA_NodeId rgId,
                              UA_PubSubState *state);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_addReaderGroup(UA_Server *server, const UA_NodeId connectionId,
                         const UA_ReaderGroupConfig *config,
                         UA_NodeId *rgId);

/* The ReaderGroup must be disabled to update the config */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_updateReaderGroupConfig(UA_Server *server,
                                  const UA_NodeId rgId,
                                  const UA_ReaderGroupConfig *config);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_removeReaderGroup(UA_Server *server, const UA_NodeId rgId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_enableReaderGroup(UA_Server *server, const UA_NodeId rgId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_disableReaderGroup(UA_Server *server, const UA_NodeId rgId);

/* Set the group key for the message encryption */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_setReaderGroupEncryptionKeys(UA_Server *server,
                                       const UA_NodeId rgId,
                                       UA_UInt32 securityTokenId,
                                       const UA_ByteString signingKey,
                                       const UA_ByteString encryptingKey,
                                       const UA_ByteString keyNonce);

/* Return an owned copy; release it with UA_SubscribedDataSetConfig_clear. */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getSubscribedDataSetConfig(UA_Server *server, const UA_NodeId id,
                                    UA_SubscribedDataSetConfig *config);

/* Update the settings of a disabled dataset in place. Name and NodeId are
 * immutable. Disable attached writers/readers before updating and restore
 * their states afterwards. Plain PublishedItems fields are retained. */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_updatePublishedDataSetConfig(UA_Server *server, const UA_NodeId id,
                                      const UA_PublishedDataSetConfig *config);
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_updateSubscribedDataSetConfig(UA_Server *server, const UA_NodeId id,
                                       const UA_SubscribedDataSetConfig *config);

#ifdef UA_ENABLE_PUBSUB_FILE_CONFIG

/* Decodes the information from the ByteString. If the decoded content is a
 * PubSubConfiguration in a UABinaryFileDataType-object. It will overwrite the
 * current PubSub configuration from the server. The added components are
 * enabled automatically if their enabled-flag is set in the config.
 * Child-components are enabled first.
 *
 * Note that you need to disable all components with
 * UA_Server_disableAllPubSubComponents before loading the config. */
UA_EXPORT UA_StatusCode
UA_Server_loadPubSubConfigFromByteString(UA_Server *server,
                                         const UA_ByteString buffer);

/* Saves the current PubSub configuration of a server in a byteString. */
UA_EXPORT UA_StatusCode
UA_Server_writePubSubConfigurationToByteString(UA_Server *server,
                                               UA_ByteString *buffer);
#endif

/* Legacy API */
#define UA_Server_ReaderGroup_getConfig(server, rgId, config) \
    UA_Server_getReaderGroupConfig(server, rgId, config)
#define UA_Server_ReaderGroup_getState(server, rgId, state) \
    UA_Server_getReaderGroupState(server, rgId, state)
#define UA_Server_setReaderGroupOperational(server, rgId) \
    UA_Server_enableReaderGroup(server, rgId)
#define UA_Server_setReaderGroupDisabled(server, rgId) \
    UA_Server_disableReaderGroup(server, rgId)

#ifdef UA_ENABLE_PUBSUB_SKS

/**
 * SecurityGroup
 * -------------
 * A SecurityGroup is an abstraction that represents the message security
 * settings and security keys for a subset of NetworkMessages exchanged between
 * Publishers and Subscribers. The SecurityGroup objects are created on a
 * Security Key Service (SKS). The SKS manages the access to the keys based on
 * the role permission for a user assigned to a SecurityGroup Object. A
 * SecurityGroup is identified with a unique identifier called the
 * SecurityGroupId. It is unique within the SKS.
 *
 * .. note:: The access to the SecurityGroup and therefore the securitykeys
 *           managed by SKS requires management of Roles and Permissions in the
 *           SKS. The Role Permission model is not supported at the time of
 *           writing. However, the access control plugin can be used to create
 *           and manage role permission on SecurityGroup object. */
typedef struct {
    UA_String securityGroupName;
    UA_Duration keyLifeTime;
    UA_String securityPolicyUri;
    UA_UInt32 maxFutureKeyCount;
    UA_UInt32 maxPastKeyCount;
} UA_SecurityGroupConfig;

/* Creates a SecurityGroup object and add it to the list in PubSub Manager. If
 * the information model is enabled then the SecurityGroup object Node is also
 * created in the server. A keyStorage with initial list of keys is created with
 * a SecurityGroup. A callback is added to new SecurityGroup which updates the
 * keys periodically at each KeyLifeTime expire.
 *
 * @param server The server instance
 * @param securityGroupFolderNodeId The parent node of the SecurityGroup. It
 *        must be of SecurityGroupFolderType
 * @param securityGroupConfig The security settings of a SecurityGroup
 * @param securityGroupNodeId The output nodeId of the new SecurityGroup
 * @return UA_StatusCode The return status code */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_addSecurityGroup(UA_Server *server,
                           UA_NodeId securityGroupFolderNodeId,
                           const UA_SecurityGroupConfig *securityGroupConfig,
                           UA_NodeId *securityGroupNodeId);

/* Removes the SecurityGroup from PubSub Manager. It removes the KeyStorage
 * associated with the SecurityGroup from the server.
 *
 * @param server The server instance
 * @param securityGroup The nodeId of the securityGroup to be removed
 * @return UA_StatusCode The returned status code. */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_removeSecurityGroup(UA_Server *server,
                              const UA_NodeId securityGroup);

/* This is a repeated callback which is triggered on each iteration of SKS Pull
 * request. The server uses this callback to notify user about the status of
 * current Pull request iteration. The period is calculated based on the
 * KeylifeTime of specified in the SecurityGroup object node on the SKS server.
 *
 * @param server The server instance managing the publisher/subscriber.
 * @param sksPullRequestStatus The current status of sks pull request.
 * @param context The pointer to user defined data passed to this callback. */
typedef void
(*UA_Server_sksPullRequestCallback)(UA_Server *server,
                                    UA_StatusCode sksPullRequestStatus,
                                    void* context);

/* Sets the SKS client config used to call the GetSecurityKeys Method on SKS and
 * get the initial set of keys for a SecurityGroupId and adds timedCallback for
 * the next GetSecurityKeys method Call. This uses async Client API for SKS Pull
 * request. The SKS Client instance is created and destroyed at runtime on each
 * iteration of SKS Pull request by the server. The key Rollover mechanism will
 * check if the new keys are needed then it will call the getSecurityKeys Method
 * on SKS Server. At the end of SKS Pull request iteration, the sks client will
 * be deleted by a delayed callback (in next server iteration).
 *
 * Note: It is be called before setting Reader/Writer Group into Operational
 * because this also allocates a channel context for the pubsub security policy.
 *
 * Note: The stateCallback of sksClientConfig will be overwritten by an internal
 * callback.
 *
 * @param server the server instance
 * @param clientConfig holds the required configuration to make encrypted
 *        connection with SKS Server. The input client config takes the
 *        lifecycle as long as SKS request are made. It is deleted with its
 *        plugins when the server is deleted or the last Reader/Writer Group of
 *        the securityGroupId is deleted. The input config is copied to an
 *        internal config object and the content of input config object will be
 *        reset to zero.
 * @param endpointUrl holds the endpointUrl of the SKS server. It is copied and
 *        does not need to outlive this call.
 * @param securityGroupId the SecurityGroupId of the securityGroup on SKS and
 *        reader/writergroups
 * @param callback the user defined callback to notify the user about the status
 *        of SKS Pull request.
 * @param context passed to the callback function
 * @return UA_StatusCode the returned status */
UA_StatusCode UA_EXPORT
UA_Server_setSksClient(UA_Server *server, UA_String securityGroupId,
                       UA_ClientConfig *clientConfig, const char *endpointUrl,
                       UA_Server_sksPullRequestCallback callback, void *context);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_setReaderGroupActivateKey(UA_Server *server,
                                    const UA_NodeId readerGroupId);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_setWriterGroupActivateKey(UA_Server *server,
                                    const UA_NodeId writerGroup);

#endif /* UA_ENABLE_PUBSUB_SKS */

/**
 * Offset Table
 * ------------
 * When the content of a PubSub Networkmessage has a fixed length, then only a
 * few "content bytes" at known locations within the NetworkMessage change
 * between publish cycles. The so-called offset table exposes this to enable
 * fast-path implementations for realtime applications.
 *
 * String and ByteString fields with RawData encoding have a fixed length when
 * MaxStringLength is configured in the FieldMetaData. This is supported for
 * direct fields, but not for String and ByteString members nested inside
 * structures. */

typedef enum {
    UA_PUBSUBOFFSETTYPE_NETWORKMESSAGE_GROUPVERSION,   /* UInt32 */
    UA_PUBSUBOFFSETTYPE_NETWORKMESSAGE_SEQUENCENUMBER, /* UInt16 */
    UA_PUBSUBOFFSETTYPE_NETWORKMESSAGE_TIMESTAMP,      /* DateTime */
    UA_PUBSUBOFFSETTYPE_NETWORKMESSAGE_PICOSECONDS,    /* UInt16 */
    UA_PUBSUBOFFSETTYPE_DATASETMESSAGE, /* no content, marks the DSM beginning */
    UA_PUBSUBOFFSETTYPE_DATASETMESSAGE_SEQUENCENUMBER, /* UInt16 */
    UA_PUBSUBOFFSETTYPE_DATASETMESSAGE_STATUS,         /* UInt16 */
    UA_PUBSUBOFFSETTYPE_DATASETMESSAGE_TIMESTAMP,      /* DateTime */
    UA_PUBSUBOFFSETTYPE_DATASETMESSAGE_PICOSECONDS,    /* UInt16 */
    UA_PUBSUBOFFSETTYPE_DATASETFIELD_DATAVALUE,
    UA_PUBSUBOFFSETTYPE_DATASETFIELD_VARIANT,
    UA_PUBSUBOFFSETTYPE_DATASETFIELD_RAW
} UA_PubSubOffsetType;

typedef struct {
    UA_PubSubOffsetType offsetType; /* Content type at the offset */
    size_t offset;                  /* Offset in the NetworkMessage */

    /* The PubSub component that originates / receives the offset content.
     * - For NetworkMessage-offsets this is the ReaderGroup / WriterGroup.
     * - For DataSetMessage-offsets this is DataSetReader / DataSetWriter.
     * - For DataSetFields this is the NodeId associated with the field:
     *   - For Writers the NodeId of the DataSetField (in a PublishedDataSet).
     *   - For Readers the TargetNodeId of the FieldTargetDataType (this can
     *     come from a SubscribedDataSet or a StandaloneSubscribedDataSets).
     *     Access more metadata from the FieldTargetVariable by counting the
     *     index of the current DataSetField-offset within the DataSetMessage
     *     and use that index for the lookup in the DataSetReader configuration. */
    UA_NodeId component;
} UA_PubSubOffset;

typedef struct {
    UA_PubSubOffset *offsets;      /* Array of offset entries */
    size_t offsetsSize;            /* Number of entries */
    UA_ByteString networkMessage;  /* Current NetworkMessage in binary encoding */
} UA_PubSubOffsetTable;

UA_EXPORT void
UA_PubSubOffsetTable_clear(UA_PubSubOffsetTable *ot);

/* Compute the offset table for a WriterGroup */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_computeWriterGroupOffsetTable(UA_Server *server,
                                        const UA_NodeId writerGroupId,
                                        UA_PubSubOffsetTable *ot);

/**
 * For ReaderGroups we cannot compute the offset table up front, because it is
 * not ensured that all Readers end up with their DataSetMessage in the same
 * NetworkMessage. Furthermore the ReaderGroup might receive messages from
 * multiple different publishers.
 *
 * Instead the offset tables are computed beforehand for each DataSetReader. At
 * runtime, use UA_NetworkMessage_decodeBinaryHeaders to decode the
 * NetworkMessage headers. The information therein (e.g. the MessageCount and
 * and the DataSetWriterIds) can then be used to iterate over the
 * DataSetMessages in the payload with their respective offset tables. */

/* The offsets begin at zero for the DataSetMessage */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_computeDataSetReaderOffsetTable(UA_Server *server,
                                          const UA_NodeId dataSetReaderId,
                                          UA_PubSubOffsetTable *ot);

#endif /* UA_ENABLE_PUBSUB */

_UA_END_DECLS

#endif /* UA_SERVER_PUBSUB_H */

/**** amalgamated original file "/include/open62541/server.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 *    Copyright 2014-2025 (c) Fraunhofer IOSB (Author: Julius Pfrommer)
 *    Copyright 2015-2016 (c) Sten Grüner
 *    Copyright 2014-2015, 2017 (c) Florian Palm
 *    Copyright 2015-2016 (c) Chris Iatrou
 *    Copyright 2015-2016 (c) Oleksiy Vasylyev
 *    Copyright 2016-2017 (c) Stefan Profanter, fortiss GmbH
 *    Copyright 2017 (c) Henrik Norrman
 *    Copyright 2018 (c) Fabian Arndt, Root-Core
 *    Copyright 2017-2020 (c) HMS Industrial Networks AB (Author: Jonas Green)
 *    Copyright 2020-2022 (c) Christian von Arnim, ISW University of Stuttgart  (for VDW and umati)
 *    Copyright 2025 (c) o6 Automation GmbH (Author: Julius Pfrommer)
 *    Copyright 2025-2026 (c) o6 Automation GmbH (Author: Andreas Ebner)
 *    Copyright 2026 (c) o6 Automation GmbH (Author: Julius Pfrommer)
 */




#ifdef UA_ENABLE_HISTORIZING
#endif

#ifdef UA_ENABLE_PUBSUB
#endif

/* Forward Declarations */
struct UA_Nodestore;
typedef struct UA_Nodestore UA_Nodestore;

struct UA_ServerConfig;
typedef struct UA_ServerConfig UA_ServerConfig;

_UA_BEGIN_DECLS

/**
 * .. _server:
 *
 * Server
 * ======
 * An OPC UA server contains an object-oriented information model and makes it
 * accessible to clients over the network via the OPC UA :ref:`services`. The
 * information model can be used either used to store "passive data" or as an
 * "active database" that integrates with data-sources and devices. For the
 * latter, user-defined callbacks can be attached to VariableNodes and
 * MethodNodes.
 *
 * .. _server-lifecycle:
 *
 * Server Lifecycle
 * ----------------
 * This section describes the API for creating, running and deleting a server.
 * At runtime, the server continuously listens on the network, accepts incoming
 * connections and processes received messages. Furthermore, timed (cyclic)
 * callbacks are executed. */

/* Create a new server with a default configuration that adds plugins for
 * networking, security, logging and so on. See the "server_config_default.h"
 * for more detailed options.
 *
 * The default configuration can be used as the starting point to adjust the
 * server configuration to individual needs.
 *
 * Returns the configured server or NULL if an error occurs. */
UA_EXPORT UA_Server *
UA_Server_new(void);

/* Create a server, taking ownership of the configuration contents and clearing
 * config. The configuration contents are freed when the server is deleted. */
UA_EXPORT UA_Server *
UA_Server_newWithConfig(UA_ServerConfig *config);

/* Delete the server and its configuration. Requires a fully stopped server;
 * otherwise, return an error without deleting it. See the shutdown APIs below. */
UA_EXPORT UA_StatusCode
UA_Server_delete(UA_Server *server);

/* Get the configuration. Always succeeds as this simply resolves a pointer.
 * Attention! Do not adjust the configuration while the server is running! */
UA_EXPORT UA_ServerConfig *
UA_Server_getConfig(UA_Server *server);

/* Get the current server lifecycle state */
UA_EXPORT UA_LifecycleState
UA_Server_getLifecycleState(UA_Server *server);

/* Runs the server until "running" is set to false. The logical sequence
 * is as follows:
 *
 * - UA_Server_run_startup
 * - Loop UA_Server_run_iterate while "running" is true
 * - UA_Server_run_shutdown */
UA_EXPORT UA_StatusCode
UA_Server_run(UA_Server *server, const volatile UA_Boolean *running);

/* Runs the server until interrupted. On Unix/Windows this registers an
 * interrupt for SIGINT (ctrl-c). The method only returns after having received
 * the interrupt or upon an error condition. The logical sequence is as follows:
 *
 * - Register the interrupt
 * - UA_Server_run_startup
 * - Loop until interrupt: UA_Server_run_iterate
 * - UA_Server_run_shutdown
 * - Deregister the interrupt */
UA_EXPORT UA_StatusCode
UA_Server_runUntilInterrupt(UA_Server *server);

/* Start the server. Called automatically by UA_Server_run and
 * UA_Server_runUntilInterrupt. Fails if a transport (TCP,
 * WebSocket, HTTP) cannot open its server socket and the server cannot be
 * reached otherwise (no other transport listens, no reverse connect is
 * registered). Then the startup is undone as in UA_Server_run_shutdown. The
 * lifecycle notifications report STOPPING and STOPPED without STARTED. */
UA_EXPORT UA_StatusCode
UA_Server_run_startup(UA_Server *server);

/* Executes a single iteration of the server's main loop.
 *
 * @param server The server object.
 * @param waitInternal Should we wait for messages in the networklayer?
 *        Otherwise, the timeouts for the networklayers are set to zero.
 *        The default max wait time is 500ms.
 * @return Returns how long we can wait until the next scheduled
 *         callback (in ms) */
UA_EXPORT UA_UInt16
UA_Server_run_iterate(UA_Server *server, UA_Boolean waitInternal);

/**
 * .. _server-shutdown:
 *
 * Stopping the server
 * ~~~~~~~~~~~~~~~~~~~
 * Choose how to drive shutdown:
 *
 * - ``UA_Server_run_shutdown`` runs the EventLoop until fully stopped. It is
 *   called automatically by ``UA_Server_run`` and ``UA_Server_runUntilInterrupt``.
 * - ``UA_Server_run_shutdown_async`` does not run the EventLoop. While it returns
 *   STOPPING, drive the EventLoop directly or with ``UA_Server_run_iterate``,
 *   then call it again to check for completion.
 *
 * Shutdown cancels pending async operations with BADSHUTDOWN and waits for their
 * result setters. Keep completing deferred operations; see :ref:`async-operations`.
 *
 * The server stops an owned EventLoop and leaves an external one running.
 * Lifecycle notifications report STOPPING and STOPPED. Repeated shutdown calls
 * are safe and do not repeat notifications. A fully stopped server needs no
 * further work.
 *
 * Use nonblocking shutdown from EventLoop callbacks or when application work
 * is needed between iterations. The blocking API's callback restrictions are
 * listed below.
 *
 * Shutdown also waits for deferred operations started by local synchronous calls
 * before startup or after a previous shutdown, even if the lifecycle state is
 * STOPPED. Blocking shutdown starts their EventLoop if needed; for nonblocking
 * shutdown, the caller must start it before driving it. */

/* Shut down the server and run the EventLoop until shutdown completes.
 *
 * @param server The server object.
 * @return GOOD once fully stopped, or an EventLoop error if shutdown could not
 *         complete. Returns BADINVALIDARGUMENT for NULL and BADINVALIDSTATE
 *         from an initiating callback, cancellation notification or result callback. */
UA_EXPORT UA_StatusCode
UA_Server_run_shutdown(UA_Server *server);

/* Initiate or advance shutdown without running the EventLoop.
 *
 * @param server The server object. NULL is treated as already stopped.
 * @return STOPPING while shutdown is in progress, or STOPPED once fully stopped. */
UA_EXPORT UA_LifecycleState
UA_Server_run_shutdown_async(UA_Server *server);

/**
 * Timed Callbacks
 * ---------------
 * Timed callback are executed at their defined timestamp. The callback can also
 * be registered with a cyclic repetition interval. */

typedef void (*UA_ServerCallback)(UA_Server *server, void *data);

/* Add a callback for execution at a specified time. If the indicated time lies
 * in the past, then the callback is executed at the next iteration of the
 * server's main loop.
 *
 * @param server The server object.
 * @param callback The callback that shall be added.
 * @param data Data that is forwarded to the callback.
 * @param date The timestamp for the execution time.
 * @param callbackId Set to the identifier of the repeated callback . This can
 *        be used to cancel the callback later on. If the pointer is null, the
 *        identifier is not set.
 * @return Upon success, ``UA_STATUSCODE_GOOD`` is returned. An error code
 *         otherwise. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_addTimedCallback(UA_Server *server, UA_ServerCallback callback,
                           void *data, UA_DateTime date, UA_UInt64 *callbackId);

/* Add a callback for cyclic repetition to the server.
 *
 * @param server The server object.
 * @param callback The callback that shall be added.
 * @param data Data that is forwarded to the callback.
 * @param interval_ms The callback shall be repeatedly executed with the given
 *        interval (in ms). The interval must be positive. The first execution
 *        occurs at now() + interval at the latest.
 * @param callbackId Set to the identifier of the repeated callback . This can
 *        be used to cancel the callback later on. If the pointer is null, the
 *        identifier is not set.
 * @return Upon success, ``UA_STATUSCODE_GOOD`` is returned. An error code
 *         otherwise. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_addRepeatedCallback(UA_Server *server, UA_ServerCallback callback,
                              void *data, UA_Double interval_ms,
                              UA_UInt64 *callbackId);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_changeRepeatedCallbackInterval(UA_Server *server, UA_UInt64 callbackId,
                                         UA_Double interval_ms);

/* Remove a repeated callback. Does nothing if the callback is not found. */
void UA_EXPORT UA_THREADSAFE
UA_Server_removeCallback(UA_Server *server, UA_UInt64 callbackId);

#define UA_Server_removeRepeatedCallback(server, callbackId) \
    UA_Server_removeCallback(server, callbackId)

/**
 * Application Notification
 * ------------------------
 * The server defines callbacks to notify the application on defined triggering
 * points. These callbacks are executed with the (re-entrant) server-mutex held.
 *
 * The different types of callback are disambiguated by their type enum. Besides
 * the global notification callback (which is always triggered), the server
 * configuration contains specialized callbacks that trigger only for specific
 * notifications. This can reduce the burden of high-frequency notifications.
 *
 * If a specialized notification callback is set, it always gets called before
 * the global notification callback for the same triggering point.
 *
 * See the section on the :ref:`Application Notification` enum for more
 * documentation on the notifications and their defined payload. */

typedef void (*UA_ServerNotificationCallback)(UA_Server *server,
                                              UA_ApplicationNotificationType type,
                                              const UA_KeyValueMap payload);

/**
 * SecureChannel Handling
 * ----------------------
 * SecureChannel state changes are reported with
 * UA_APPLICATIONNOTIFICATIONTYPE_SECURECHANNEL. SecureChannels can be manually
 * closed. This leaves any attached session alive so that it can potentially
 * reconnect. */

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_closeSecureChannel(UA_Server *server, UA_UInt32 channelId,
                             UA_ShutdownReason reason);

/**
 * A SecureChannel carries application-defined attributes in a key-value map,
 * mirroring the :ref:`session attributes <server-session-handling>` below.
 * This lets the application attach its own per-channel state, for example
 * from the secureChannelNotificationCallback once it has looked at the
 * channel's SecurityMode.
 *
 * Namespace 0 is reserved for the server itself and restricted to a
 * predefined set of keys, for both read and write -- any other ``0:...``
 * key is rejected with UA_STATUSCODE_BADNOTFOUND (get) or
 * UA_STATUSCODE_BADNOTWRITABLE (set/delete). An application is free to use
 * any key in a non-zero namespace as generic, arbitrary storage.
 *
 * The following predefined ns0 keys are read-only and report the current
 * SecureChannel state: ``0:securechannel-id``, ``0:connection-manager-name``,
 * ``0:connection-id``, ``0:remote-address``, ``0:protocol-version``,
 * ``0:recv-buffer-size``, ``0:recv-max-message-size``,
 * ``0:recv-max-chunk-count``, ``0:send-buffer-size``,
 * ``0:send-max-message-size``, ``0:send-max-chunk-count``,
 * ``0:endpoint-url``, ``0:security-mode``, ``0:security-policy-url``,
 * ``0:certificate-type-id`` and ``0:remote-certificate``.
 * UA_Server_setSecureChannelAttribute and
 * UA_Server_deleteSecureChannelAttribute reject writes to these with
 * UA_STATUSCODE_BADNOTWRITABLE.
 *
 * The application may write one ns0 attribute:
 *
 * - ``0:maxMessageSize`` (``UA_UInt32``): If set, tightens (but never
 *   loosens) UA_ServerConfig.tcpMaxMsgSize for this specific channel. Useful
 *   to cap messages on a channel the application does not yet consider
 *   trusted, e.g. because it is unsigned/unencrypted or has no Session with
 *   a completed ActivateSession. Delete the attribute (or never set it) to
 *   fall back to the server-wide tcpMaxMsgSize. */

/* Returns a shallow copy of the attribute (don't _clear or _delete manually).
 * While the method is thread-safe, the returned value is not protected. Only
 * use it in a (callback) context where the server is locked for the current
 * thread. */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getSecureChannelAttribute(UA_Server *server, UA_UInt32 channelId,
                                    const UA_QualifiedName key,
                                    UA_Variant *outValue);

/* Return a deep copy of the attribute */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getSecureChannelAttributeCopy(UA_Server *server, UA_UInt32 channelId,
                                        const UA_QualifiedName key,
                                        UA_Variant *outValue);

/* Returns UA_STATUSCODE_BADNOTFOUND if the attribute is not defined, not a
 * scalar or not of the right datatype. Otherwise a shallow copy of the
 * scalar value is written to the target location of the void pointer (don't
 * _clear or _delete manually). While the method is thread-safe, the
 * returned value is not protected. Only use it in a (callback) context
 * where the server is locked for the current thread. */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getSecureChannelAttribute_scalar(UA_Server *server,
                                           UA_UInt32 channelId,
                                           const UA_QualifiedName key,
                                           const UA_DataType *type,
                                           void *outValue);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_setSecureChannelAttribute(UA_Server *server, UA_UInt32 channelId,
                                    const UA_QualifiedName key,
                                    const UA_Variant *value);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_deleteSecureChannelAttribute(UA_Server *server, UA_UInt32 channelId,
                                       const UA_QualifiedName key);

/**
 * .. _server-session-handling:
 *
 * Session Handling
 * ----------------
 * Sessions are managed via the OPC UA Session Service Set (CreateSession,
 * ActivateSession, CloseSession). Session identifiers are Guid-NodeIds.
 *
 * The creation of sessions is passed to the :ref:`access-control`. There, the
 * authentication information is evaluated and a context-pointer is attached to
 * the new session. The context pointer (and the session identifier) are then
 * forwarded to all user-defined callbacks that can be triggere by a session.
 *
 * When the operations from the OPC UA Services are invoked locally via the
 * C-API, this implies that the operations are executed with the access rights
 * of the "admin-session" that is always present in a server. Any AccessControl
 * checks are omitted for the admin-session.
 *
 * The admin-session has the identifier
 * ``g=00000001-0000-0000-0000-000000000000``. Its session context pointer needs
 * to be manually set (NULL by default). */

void UA_EXPORT
UA_Server_setAdminSessionContext(UA_Server *server, void *context);

/* Close a session and reject new requests immediately. While the server is
 * running, final notifications and session-context cleanup occur asynchronously,
 * after outstanding service responses. */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_closeSession(UA_Server *server, const UA_NodeId *sessionId);

/**
 * Besides the session context pointer from the AccessControl plugin, a session
 * carries attributes in a key-value map. Always defined (and read-only) session
 * attributes are:
 *
 * - ``0:localeIds`` (``UA_String``): List of preferred languages
 * - ``0:clientDescription`` (``UA_ApplicationDescription``): Client description
 * - ``0:sessionName`` (``String``): Client-defined name of the session
 * - ``0:clientUserId`` (``String``): User identifier used to activate the session
 *
 * Additional attributes can be set manually with the API below. */

/* Returns a shallow copy of the attribute (don't _clear or _delete manually).
 * While the method is thread-safe, the returned value is not protected. Only
 * use it in a (callback) context where the server is locked for the current
 * thread. */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getSessionAttribute(UA_Server *server, const UA_NodeId *sessionId,
                              const UA_QualifiedName key, UA_Variant *outValue);

/* Return a deep copy of the attribute */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getSessionAttributeCopy(UA_Server *server, const UA_NodeId *sessionId,
                                  const UA_QualifiedName key, UA_Variant *outValue);

/* Returns NULL if the attribute is not defined or not a scalar or not of the
 * right datatype. Otherwise a shallow copy of the scalar value is created at
 * the target location of the void pointer (don't _clear or _delete manually).
 * While the method is thread-safe, the returned value is not protected. Only
 * use it in a (callback) context where the server is locked for the current
 * thread. */
UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getSessionAttribute_scalar(UA_Server *server,
                                     const UA_NodeId *sessionId,
                                     const UA_QualifiedName key,
                                     const UA_DataType *type,
                                     void *outValue);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_setSessionAttribute(UA_Server *server, const UA_NodeId *sessionId,
                              const UA_QualifiedName key,
                              const UA_Variant *value);

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_deleteSessionAttribute(UA_Server *server, const UA_NodeId *sessionId,
                                 const UA_QualifiedName key);

/**
 * Attribute Service Set
 * ---------------------
 * Read and write node attributes locally.
 *
 * The following attributes cannot be read, since the local "admin" user always
 * has full rights.
 *
 * - UserWriteMask
 * - UserAccessLevel
 * - UserExecutable */

/* Read an attribute of a node. Returns a deep copy. */
UA_DataValue UA_EXPORT UA_THREADSAFE
UA_Server_read(UA_Server *server, const UA_ReadValueId *item,
               UA_TimestampsToReturn timestamps);

/**
 * The following specialized read methods are a shorthand for the regular read
 * and set a deep copy of the attribute to the ``out`` pointer (when
 * successful). */

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readNodeId(UA_Server *server, const UA_NodeId nodeId,
                     UA_NodeId *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readNodeClass(UA_Server *server, const UA_NodeId nodeId,
                        UA_NodeClass *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readBrowseName(UA_Server *server, const UA_NodeId nodeId,
                         UA_QualifiedName *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readDisplayName(UA_Server *server, const UA_NodeId nodeId,
                          UA_LocalizedText *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readDescription(UA_Server *server, const UA_NodeId nodeId,
                          UA_LocalizedText *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readWriteMask(UA_Server *server, const UA_NodeId nodeId,
                        UA_UInt32 *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readIsAbstract(UA_Server *server, const UA_NodeId nodeId,
                         UA_Boolean *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readSymmetric(UA_Server *server, const UA_NodeId nodeId,
                        UA_Boolean *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readInverseName(UA_Server *server, const UA_NodeId nodeId,
                          UA_LocalizedText *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readContainsNoLoops(UA_Server *server, const UA_NodeId nodeId,
                              UA_Boolean *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readEventNotifier(UA_Server *server, const UA_NodeId nodeId,
                            UA_Byte *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readValue(UA_Server *server, const UA_NodeId nodeId,
                    UA_Variant *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readDataType(UA_Server *server, const UA_NodeId nodeId,
                       UA_NodeId *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readValueRank(UA_Server *server, const UA_NodeId nodeId,
                        UA_Int32 *out);

/* Returns a variant with an uint32 array */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readArrayDimensions(UA_Server *server, const UA_NodeId nodeId,
                              UA_Variant *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readAccessLevel(UA_Server *server, const UA_NodeId nodeId,
                          UA_Byte *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readAccessLevelEx(UA_Server *server, const UA_NodeId nodeId,
                            UA_UInt32 *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readMinimumSamplingInterval(UA_Server *server, const UA_NodeId nodeId,
                                      UA_Double *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readHistorizing(UA_Server *server, const UA_NodeId nodeId,
                          UA_Boolean *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readExecutable(UA_Server *server, const UA_NodeId nodeId,
                         UA_Boolean *out);

/* Returns a variant with a UA_RolePermissionType array */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readRolePermissions(UA_Server *server, const UA_NodeId nodeId,
                              UA_Variant *out);

/* Returns a variant with a UA_RolePermissionType array */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readUserRolePermissions(UA_Server *server, const UA_NodeId nodeId,
                                  UA_Variant *out);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_readAccessRestrictions(UA_Server *server, const UA_NodeId nodeId,
                                 UA_AccessRestrictionType *out);

/**
 * The following node attributes cannot be written once a node has been created:
 *
 * - NodeClass
 * - NodeId
 * - Symmetric
 * - ContainsNoLoops
 *
 * The following attributes cannot be written from C-API, as they are specific
 * to the session (context set by the access control callback):
 *
 * - UserWriteMask
 * - UserAccessLevel
 * - UserExecutable
 */

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_write(UA_Server *server, const UA_WriteValue *value);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeBrowseName(UA_Server *server, const UA_NodeId nodeId,
                          const UA_QualifiedName browseName);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeDisplayName(UA_Server *server, const UA_NodeId nodeId,
                           const UA_LocalizedText displayName);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeDescription(UA_Server *server, const UA_NodeId nodeId,
                           const UA_LocalizedText description);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeWriteMask(UA_Server *server, const UA_NodeId nodeId,
                         const UA_UInt32 writeMask);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeIsAbstract(UA_Server *server, const UA_NodeId nodeId,
                          const UA_Boolean isAbstract);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeInverseName(UA_Server *server, const UA_NodeId nodeId,
                           const UA_LocalizedText inverseName);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeEventNotifier(UA_Server *server, const UA_NodeId nodeId,
                             const UA_Byte eventNotifier);

/* The value attribute is a DataValue. Here only a variant is provided. The
 * StatusCode is set to UA_STATUSCODE_GOOD, sourceTimestamp and serverTimestamp
 * are set to UA_DateTime_now(). See below for setting the full DataValue. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeValue(UA_Server *server, const UA_NodeId nodeId,
                     const UA_Variant value);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeDataValue(UA_Server *server, const UA_NodeId nodeId,
                         const UA_DataValue value);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeDataType(UA_Server *server, const UA_NodeId nodeId,
                        const UA_NodeId dataType);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeValueRank(UA_Server *server, const UA_NodeId nodeId,
                         const UA_Int32 valueRank);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeArrayDimensions(UA_Server *server, const UA_NodeId nodeId,
                               const UA_Variant arrayDimensions);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeAccessLevel(UA_Server *server, const UA_NodeId nodeId,
                           const UA_Byte accessLevel);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeAccessLevelEx(UA_Server *server, const UA_NodeId nodeId,
                             const UA_UInt32 accessLevelEx);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeMinimumSamplingInterval(UA_Server *server, const UA_NodeId nodeId,
                                       const UA_Double miniumSamplingInterval);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeHistorizing(UA_Server *server, const UA_NodeId nodeId,
                           const UA_Boolean historizing);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeExecutable(UA_Server *server, const UA_NodeId nodeId,
                          const UA_Boolean executable);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeRolePermissions(UA_Server *server, const UA_NodeId nodeId,
                               const UA_Variant rolePermissions);

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_writeAccessRestrictions(UA_Server *server, const UA_NodeId nodeId,
                                  const UA_AccessRestrictionType accessRestrictions);

/**
 * .. _server-method-call:
 *
 * Method Service Set
 * ------------------
 *
 * The Method Service Set defines the means to invoke methods. A MethodNode is a
 * component of an ObjectNode or of an ObjectTypeNode. The input and output
 * arguments of a method are a list of ``UA_Variant``. The type- and
 * size-requirements of the arguments can be retrieved from the
 * **InputArguments** and **OutputArguments** variable below the MethodNode.
 *
 * For calling a method, both ``methodId`` and ``objectId`` need to be defined
 * by their NodeId. This is required because the same MethodNode can be
 * referenced from multiple objects.
 *
 * By default, Object instances reference the mandatory MethodNodes of their
 * ObjectType. Custom MethodNodes can also be added directly to an instance, and
 * optional methods inherited from the ObjectType can be removed from an instance.
 *
 * The ``methodId`` can point to a MethodNode that exists in the ObjectType but
 * not in the object instance. It is resolved to the actual MethodNode of the
 * object instance by taking the *BrowseName* attribute of the
 * ``methodId``-MethodNode and looking up the member of the ``objectId`` object
 * with the same BrowseName.
 *
 * The resolved MethodNode then is used to
 *
 * - Check permissions for the current Session to call the method
 * - Obtain the ``UA_MethodCallback`` to execute
 * - Forwarded as ``methodId`` to said callback
 *
 * To showcase the resolution of the MethodNode with an example, consider this
 * information model::
 *
 *      ObjectType                      ObjectType                     Object
 *    Creature (i=10)  <-isSubTypeOf-  Insect (i=20)  <-hasTypeDef-   Ant (i=30)
 *          |                               |                            |
 *     hasComponent                    hasComponent                 hasComponent
 *          |                               |                            |
 *          v                               v                            v
 *       Methods                         Methods                      Methods
 *    - Walk (i=11)                   - Walk (i=21)                - Walk (i=31)
 *    - Fly (i=12)                    - Fly (i=22)                 - Amount (i=33)
 *    - Amount (i=13)                 - Amount (i=23)
 *
 * The following table shows what ``methodId`` - ``objectId`` combinations are
 * allowed to be used as parameters for the Call service and the resolved
 * ``methodId``.
 *
 * ========  ========  ====================================  =================
 * objectId  methodId  Corresponds to in OO-languages        Resolved methodId
 * ========  ========  ====================================  =================
 * i=30      i=31      ``Ant a; a.Walk();``                  i=31
 * i=30      i=21      ``Ant a; Insect i = a; i.Walk();``    i=31
 * i=30      i=11      ``Ant a; Creature c = a; c.Walk();``  i=31
 * i=20      i=23      ``Insect::Amount();``                 i=23
 * i=10      i=13      ``Creature::Amount();``               i=13
 * ========  ========  ====================================  =================
 *
 * The next table shows ``methodId`` - ``objectId`` combinations that are not
 * allowed. Note that an ObjecType cannot execute a methodId from a subtype or
 * instance.
 *
 * ========  ========  =====================================================
 * objectId  methodId  Reason
 * ========  ========  =====================================================
 * i=30      i=22      Object "Ant" does not own a method "Fly"
 * i=30      i=12      Object "Ant" does not own a method "Fly"
 * i=10      i=23      The method is not owned by the object type "Creature"
 * i=20      i=13      The method is not owned by the object type "Insect"
 * ========  ========  ===================================================== */

UA_CallMethodResult UA_EXPORT UA_THREADSAFE
UA_Server_call(UA_Server *server, const UA_CallMethodRequest *request);

/**
 * View Service Set
 * ----------------
 * The View Service Set allows Clients to discover Nodes by browsing the
 * information model. */

/* Browse the references of a particular node. See the definition of
 * BrowseDescription structure for details. */
UA_BrowseResult UA_EXPORT UA_THREADSAFE
UA_Server_browse(UA_Server *server, UA_UInt32 maxReferences,
                 const UA_BrowseDescription *bd);

UA_BrowseResult UA_EXPORT UA_THREADSAFE
UA_Server_browseNext(UA_Server *server, UA_Boolean releaseContinuationPoint,
                     const UA_ByteString *continuationPoint);

/* Non-standard version of the Browse service that recurses into child nodes.
 *
 * Each node appears at most once in the results, even if references form cycles.
 *
 * Nodes are only added if they match the NodeClassMask in the
 * BrowseDescription. However, child nodes are still recursed into if the
 * NodeClass does not match. So it is possible, for example, to get all
 * VariableNodes below a certain ObjectNode, with additional objects in the
 * hierarchy below. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_browseRecursive(UA_Server *server, const UA_BrowseDescription *bd,
                          size_t *resultsSize, UA_ExpandedNodeId **results);

/* Translate abrowse path to (potentially several) NodeIds. Each browse path is
 * constructed of a starting Node and a RelativePath. The specified starting
 * Node identifies the Node from which the RelativePath is based. The
 * RelativePath contains a sequence of ReferenceTypes and BrowseNames. */
UA_BrowsePathResult UA_EXPORT UA_THREADSAFE
UA_Server_translateBrowsePathToNodeIds(UA_Server *server,
                                       const UA_BrowsePath *browsePath);

/* A simplified TranslateBrowsePathsToNodeIds based on the
 * SimpleAttributeOperand type (Part 4, 7.4.4.5).
 *
 * This specifies a relative path using a list of BrowseNames instead of the
 * RelativePath structure. The list of BrowseNames is equivalent to a
 * RelativePath that specifies forward references which are subtypes of the
 * HierarchicalReferences ReferenceType. All Nodes followed by the browsePath
 * shall be of the NodeClass Object or Variable. */
UA_BrowsePathResult UA_EXPORT UA_THREADSAFE
UA_Server_browseSimplifiedBrowsePath(UA_Server *server, const UA_NodeId origin,
                                     size_t browsePathSize,
                                     const UA_QualifiedName *browsePath);

/* Returns the target of a "HasTypeDefinition" reference (or inverse
 * "HasSubtype" reference for type nodes) */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_getNodeType(UA_Server *server, const UA_NodeId nodeId,
                      UA_NodeId *outTypeId);

/* Iterate over all nodes referenced by parentNodeId by calling the callback
 * function for each child node. */
typedef UA_StatusCode
(*UA_ServerNodeIteratorCallback)(UA_NodeId childId, UA_Boolean isInverse,
                           UA_NodeId referenceTypeId, void *handle);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_forEachChildNodeCall(UA_Server *server, UA_NodeId parentNodeId,
                               UA_ServerNodeIteratorCallback callback,
                               void *handle);

/**
 * .. _local-monitoreditems:
 *
 * MonitoredItem Service Set
 * -------------------------
 * MonitoredItems are used with the Subscription mechanism of OPC UA to
 * transported notifications for data changes and events. MonitoredItems can
 * also be registered locally. Notifications are then forwarded to a
 * user-defined callback instead of a remote client.
 *
 * Local notifications are delivered asynchronously when control next returns
 * to the EventLoop. */

#ifdef UA_ENABLE_SUBSCRIPTIONS

/* Delete a local DataChange- or Event-MonitoredItem. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_deleteMonitoredItem(UA_Server *server, UA_UInt32 monitoredItemId);

typedef void (*UA_Server_DataChangeNotificationCallback)
    (UA_Server *server, UA_UInt32 monitoredItemId, void *monitoredItemContext,
     const UA_NodeId *nodeId, void *nodeContext, UA_UInt32 attributeId,
     const UA_DataValue *value);

/**
 * DataChange MonitoredItem use a sampling interval and filter criteria to
 * notify the userland about value changes. Note that the sampling interval can
 * also be zero to be notified about changes "right away". For this we hook the
 * MonitoredItem into the observed Node and check the filter after every call of
 * the Write-Service.
 *
 * Sampling occurs only while the server is STARTED. Items created before
 * startup wait for their next sampling trigger, not startup itself. This is
 * the next write for zero-interval items sampled on writes. */

/* Create a local MonitoredItem to detect data changes.
 *
 * @param server The server executing the MonitoredItem
 * @param timestampsToReturn Shall timestamps be added to the value for the
 *        callback?
 * @param item The parameters of the new MonitoredItem. Note that the attribute
 *        of the ReadValueId (the node that is monitored) can not be
 *        ``UA_ATTRIBUTEID_EVENTNOTIFIER``. See below for event notifications.
 * @param monitoredItemContext A pointer that is forwarded with the callback
 * @param callback The callback that is executed on detected data changes
 * @return Returns a description of the created MonitoredItem. The structure
 *         also contains a StatusCode (in case of an error) and the identifier
 *         of the new MonitoredItem. */
UA_MonitoredItemCreateResult UA_EXPORT UA_THREADSAFE
UA_Server_createDataChangeMonitoredItem(UA_Server *server,
          UA_TimestampsToReturn timestampsToReturn,
          const UA_MonitoredItemCreateRequest item,
          void *monitoredItemContext,
          UA_Server_DataChangeNotificationCallback callback);

/**
 * See the section on :ref`events` for how to emit events in the server.
 *
 * Event-MonitoredItems emit notifications with a list of "fields" (variants).
 * The fields are specified as *SimpleAttributeOperands* in the select-clause of
 * the MonitoredItem's event filter. For the local event callback, instead of
 * using a list of variants, we use a key-value map for the event fields. They
 * key names are generated with ``UA_SimpleAttributeOperand_print`` to get a
 * human-readable representation.
 *
 * The received event-fields map could look like this::
 *
 *   /Severity   => UInt16(1000)
 *   /Message    => LocalizedText("en-US", "My Event Message")
 *   /EventType  => NodeId(i=50831)
 *   /SourceNode => NodeId(i=2253)
 *
 * The order of the keys is identical to the order of SimpleAttributeOperands in
 * the select-clause. */

#ifdef UA_ENABLE_SUBSCRIPTIONS_EVENTS

typedef void (*UA_Server_EventNotificationCallback)
    (UA_Server *server, UA_UInt32 monitoredItemId, void *monitoredItemContext,
     const UA_KeyValueMap eventFields);

/* Create a local MonitoredItem for Events. The API is simplified compared to a
 * UA_MonitoredItemCreateRequest. The unavailable options are not relevant for
 * local MonitoredItems (e.g. the queue size) or not relevant for Event
 * MonitoredItems (e.g. the sampling interval).
 *
 * @param server The server executing the MonitoredItem
 * @param nodeId The node where events are collected. Note that events "bubble
 *        up" to their parents (via hierarchical references).
 * @param filter The filter defined which event fields are selected (select
 *        clauses) and which events are considered for this particular
 *        MonitoredItem (where clause).
 * @param monitoredItemContext A pointer that is forwarded with the callback
 * @param callback The callback that is executed for each event
 * @return Returns a description of the created MonitoredItem. The structure
 *         also contains a StatusCode (in case of an error) and the identifier
 *         of the new MonitoredItem. */
UA_MonitoredItemCreateResult UA_EXPORT UA_THREADSAFE
UA_Server_createEventMonitoredItem(UA_Server *server, const UA_NodeId nodeId,
                                   const UA_EventFilter filter,
                                   void *monitoredItemContext,
                                   UA_Server_EventNotificationCallback callback);

/* Extended version UA_Server_createEventMonitoredItem that allows setting of
 * uncommon parameters (for local MonitoredItems) like the MonitoringMode and
 * queue sizes.
 *
 * @param server The server executing the MonitoredItem
 * @param item The description of the MonitoredItem. Must use
 *        UA_ATTRIBUTEID_EVENTNOTIFIER and an EventFilter.
 * @param monitoredItemContext A pointer that is forwarded with the callback
 * @param callback The callback that is executed for each event
 * @return Returns a description of the created MonitoredItem. The structure
 *         also contains a StatusCode (in case of an error) and the identifier
 *         of the new MonitoredItem. */
UA_MonitoredItemCreateResult UA_EXPORT UA_THREADSAFE
UA_Server_createEventMonitoredItemEx(UA_Server *server,
                                     const UA_MonitoredItemCreateRequest item,
                                     void *monitoredItemContext,
                                     UA_Server_EventNotificationCallback callback);

#endif /* UA_ENABLE_SUBSCRIPTIONS_EVENTS */

#endif /* UA_ENABLE_SUBSCRIPTIONS */

/**
 * .. _server-node-management:
 *
 * Node Management Service Set
 * ---------------------------
 * When creating dynamic node instances at runtime, chances are that you will
 * not care about the specific NodeId of the new node, as long as you can
 * reference it later. When passing numeric NodeIds with a numeric identifier 0,
 * the stack evaluates this as "select a random unassigned numeric NodeId in
 * that namespace". To find out which NodeId was actually assigned to the new
 * node, you may pass a pointer `outNewNodeId`, which will (after a successful
 * node insertion) contain the nodeId of the new node. You may also pass a
 * ``NULL`` pointer if this result is not needed.
 *
 * See the Section :ref:`node-lifecycle` on constructors and on attaching
 * user-defined data to nodes.
 *
 * The Section :ref:`default-node-attributes` contains useful starting points
 * for defining node attributes. Forgetting to set the ValueRank or the
 * AccessLevel leads to errors that can be hard to track down for new users. The
 * default attributes have a high likelihood to "do the right thing".
 *
 * The methods for node addition and deletion take mostly const arguments that
 * are not modified. When creating a node, a deep copy of the node identifier,
 * node attributes, etc. is created. Therefore, it is possible to call for
 * example ``UA_Server_addVariablenode`` with a value attribute (a
 * :ref:`variant`) pointing to a memory location on the stack.
 *
 * .. _variable-node:
 *
 * VariableNode
 * ~~~~~~~~~~~~
 * Variables store values as well as constraints for possible values. There are
 * three options for storing the value: Internal in the VariableNode data
 * structure itself, external with a double-pointer (to switch to an updated
 * value with an atomic pointer-replacing operation) or with a callback
 * registered by the application. */

typedef enum {
    UA_VALUESOURCETYPE_INTERNAL = 0,
    UA_VALUESOURCETYPE_EXTERNAL = 1,
    UA_VALUESOURCETYPE_CALLBACK = 2
} UA_ValueSourceType;

typedef struct {
    /* Notify the application before the value attribute is read. Ignored if
     * NULL. It is possible to write into the value attribute during onRead
     * (using the write service). Such changes are reflected in the read result.
     *
     * @param handle Points to user-provided data for the callback.
     * @param nodeid The identifier of the node.
     * @param data Points to the current node value.
     * @param range Points to the numeric range the client wants to read from
     *        (or NULL). */
    void (*onRead)(UA_Server *server, const UA_NodeId *sessionId,
                   void *sessionContext, const UA_NodeId *nodeid,
                   void *nodeContext, const UA_NumericRange *range,
                   const UA_DataValue *value);

    /* Notify the application after writing the value attribute. Ignored if
     * NULL. The callback receives the updated value.
     *
     * @param server The server executing the callback
     * @sessionId The identifier of the session
     * @sessionContext Additional data attached to the session
     *                 in the access control layer
     * @param nodeid The identifier of the node.
     * @param nodeUserContext Additional data attached to the node by
     *        the user.
     * @param nodeConstructorContext Additional data attached to the node
     *        by the type constructor(s).
     * @param range Points to the numeric range the client wants to write to (or
     *        NULL). */
    void (*onWrite)(UA_Server *server, const UA_NodeId *sessionId,
                    void *sessionContext, const UA_NodeId *nodeId,
                    void *nodeContext, const UA_NumericRange *range,
                    const UA_DataValue *data);
} UA_ValueSourceNotifications;

typedef struct {
    /* Read from a data source into value. Set hasValue when supplying a value.
     *
     * On synchronous completion with GOOD and hasValue, Variant data marked
     * UA_VARIANT_DATA_NODELETE is copied after the callback returns. It must
     * remain valid and unchanged until that copy completes; it must not point
     * into the callback's stack.
     *
     * For deferred completion, see Async Operations and
     * UA_Server_setAsyncReadResult.
     *
     * @param server The server executing the callback
     * @param sessionId The identifier of the session
     * @param sessionContext Additional data attached to the session in the
     *        access control layer
     * @param nodeId The identifier of the node being read from
     * @param nodeContext Additional data attached to the node by the user
     * @param includeSourceTimeStamp If true, then the datasource is expected to
     *        set the source timestamp in the returned value
     * @param range If not null, then the datasource shall return only a
     *        selection of the (nonscalar) data. Set
     *        UA_STATUSCODE_BADINDEXRANGEINVALID in the value if this does not
     *        apply
     * @param value The (non-null) DataValue that is returned to the client. The
     *        data source sets the read data, the result status and optionally a
     *        sourcetimestamp.
     * @return GOOD on synchronous completion, GOODCOMPLETESASYNCHRONOUSLY to
     *         defer completion, or an error reported to the caller. A status
     *         set in value is also returned to the caller (set hasStatus). */
    UA_StatusCode (*read)(UA_Server *server, const UA_NodeId *sessionId,
                          void *sessionContext, const UA_NodeId *nodeId,
                          void *nodeContext, UA_Boolean includeSourceTimeStamp,
                          const UA_NumericRange *range, UA_DataValue *value);

    /* Write into a data source. This method pointer can be NULL if the
     * operation is unsupported.
     *
     * For deferred completion, see Async Operations and
     * UA_Server_setAsyncWriteResult.
     *
     * @param server The server executing the callback
     * @param sessionId The identifier of the session
     * @param sessionContext Additional data attached to the session in the
     *        access control layer
     * @param nodeId The identifier of the node being written to
     * @param nodeContext Additional data attached to the node by the user
     * @param range If not NULL, write only the selected range of the array.
     *        Return BADINDEXRANGEINVALID if the range is invalid.
     * @param value The (non-NULL) DataValue that has been written by the client.
     *        Its contents are borrowed for the duration of this callback.
     * @return The write status, or GOODCOMPLETESASYNCHRONOUSLY to defer
     *         completion and supply the write status via the result setter. */
    UA_StatusCode (*write)(UA_Server *server, const UA_NodeId *sessionId,
                           void *sessionContext, const UA_NodeId *nodeId,
                           void *nodeContext, const UA_NumericRange *range,
                           const UA_DataValue *value);
} UA_CallbackValueSource;

/**
 * By default, when adding a VariableNode, the value from the
 * ``UA_VariableAttributes`` is used. The methods following afterwards can be
 * used to override the value source. */

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_addVariableNode(UA_Server *server, const UA_NodeId requestedNewNodeId,
                          const UA_NodeId parentNodeId,
                          const UA_NodeId referenceTypeId,
                          const UA_QualifiedName browseName,
                          const UA_NodeId typeDefinition,
                          const UA_VariableAttributes attr,
                          void *nodeContext, UA_NodeId *outNewNodeId);

/* Add a VariableNode with a callback value-source */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_addCallbackValueSourceVariableNode(UA_Server *server,
                                             const UA_NodeId requestedNewNodeId,
                                             const UA_NodeId parentNodeId,
                                             const UA_NodeId referenceTypeId,
                                             const UA_QualifiedName browseName,
                                             const UA_NodeId typeDefinition,
                                             const UA_VariableAttributes attr,
                                             const UA_CallbackValueSource evs,
                                             void *nodeContext, UA_NodeId *outNewNodeId);

/* Legacy API */
#define UA_Server_addDataSourceVariableNode(server, requestedNewNodeId, parentNodeId,    \
                                            referenceTypeId, browseName, typeDefinition, \
                                            attr, dataSource, nodeContext, outNewNodeId) \
    UA_Server_addCallbackValueSourceVariableNode(server, requestedNewNodeId,             \
                                                 parentNodeId, referenceTypeId,          \
                                                 browseName, typeDefinition,             \
                                                 attr, dataSource, nodeContext,          \
                                                 outNewNodeId)

/* Set an internal value source. Both the value argument and the notifications
 * argument can be NULL. If value is NULL, an existing internal value is kept;
 * switching from another value source creates an empty internal value. If
 * notifications is NULL, then all onRead/onWrite notifications are disabled. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_setVariableNode_internalValueSource(UA_Server *server,
    const UA_NodeId nodeId, const UA_DataValue *value,
    const UA_ValueSourceNotifications *notifications);

/* Set an external value source. The value is referenced through the provided
 * double-pointer without copying it. Notifications work as for an internal
 * value source. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_setVariableNode_externalValueSource(UA_Server *server,
    const UA_NodeId nodeId, UA_DataValue** value,
    const UA_ValueSourceNotifications *notifications);

/* It is expected that the read callback is implemented. Whenever the value
 * attribute is read, the function will be called and asked to fill a
 * UA_DataValue structure that contains the value content and additional
 * metadata like timestamps.
 *
 * The write callback can be set to a null-pointer. Then writing into the value
 * is disabled. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_setVariableNode_callbackValueSource(UA_Server *server,
    const UA_NodeId nodeId, const UA_CallbackValueSource evs);

/* Deprecated API */
typedef UA_CallbackValueSource UA_DataSource;
#define UA_Server_setVariableNode_dataSource(server, nodeId, dataSource) \
    UA_Server_setVariableNode_callbackValueSource(server, nodeId, dataSource)

/* Deprecated API */
typedef UA_ValueSourceNotifications UA_ValueCallback;
#define UA_Server_setVariableNode_valueCallback(server, nodeId, callback) \
    UA_Server_setVariableNode_internalValueSource(server, nodeId, NULL, &callback)

/* VariableNodes that are "dynamic" (default for user-created variables) receive
 * and store a SourceTimestamp. For non-dynamic VariableNodes the current time
 * is used for the SourceTimestamp. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_setVariableNodeDynamic(UA_Server *server, const UA_NodeId nodeId,
                                 UA_Boolean isDynamic);

/**
 * VariableTypeNode
 * ~~~~~~~~~~~~~~~~ */

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_addVariableTypeNode(UA_Server *server,
                              const UA_NodeId requestedNewNodeId,
                              const UA_NodeId parentNodeId,
                              const UA_NodeId referenceTypeId,
                              const UA_QualifiedName browseName,
                              const UA_NodeId typeDefinition,
                              const UA_VariableTypeAttributes attr,
                              void *nodeContext, UA_NodeId *outNewNodeId);

/**
 * MethodNode
 * ~~~~~~~~~~
 * Please refer to the :ref:`Method Service Set <server-method-call>` to get
 * information about which MethodNodes may get executed and would thus require
 * callbacks to be registered.
 *
 * The method callback fills the server-provided output array and returns the
 * operation status. To defer completion, return
 * ``UA_STATUSCODE_GOODCOMPLETESASYNCHRONOUSLY``; see :ref:`async-operations`
 * and ``UA_Server_setAsyncCallMethodResult``. */

typedef UA_StatusCode
(*UA_MethodCallback)(UA_Server *server,
                     const UA_NodeId *sessionId, void *sessionContext,
                     const UA_NodeId *methodId, void *methodContext,
                     const UA_NodeId *objectId, void *objectContext,
                     size_t inputSize, const UA_Variant *input,
                     size_t outputSize, UA_Variant *output);


UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_addMethodNode(UA_Server *server, const UA_NodeId requestedNewNodeId,
                        const UA_NodeId parentNodeId, const UA_NodeId referenceTypeId,
                        const UA_QualifiedName browseName, const UA_MethodAttributes attr,
                        UA_MethodCallback method,
                        size_t inputArgumentsSize, const UA_Argument *inputArguments,
                        size_t outputArgumentsSize, const UA_Argument *outputArguments,
                        void *nodeContext, UA_NodeId *outNewNodeId);

/* Extended version, allows the additional definition of fixed NodeIds for the
 * InputArgument/OutputArgument child variables */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_addMethodNodeEx(UA_Server *server, const UA_NodeId requestedNewNodeId,
                          const UA_NodeId parentNodeId,
                          const UA_NodeId referenceTypeId,
                          const UA_QualifiedName browseName,
                          const UA_MethodAttributes attr, UA_MethodCallback method,
                          size_t inputArgumentsSize, const UA_Argument *inputArguments,
                          const UA_NodeId inputArgumentsRequestedNewNodeId,
                          UA_NodeId *inputArgumentsOutNewNodeId,
                          size_t outputArgumentsSize, const UA_Argument *outputArguments,
                          const UA_NodeId outputArgumentsRequestedNewNodeId,
                          UA_NodeId *outputArgumentsOutNewNodeId,
                          void *nodeContext, UA_NodeId *outNewNodeId);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_setMethodNodeCallback(UA_Server *server,
                                const UA_NodeId methodNodeId,
                                UA_MethodCallback methodCallback);

/* Backwards compatibility definition */
#define UA_Server_setMethodNode_callback(server, methodNodeId, methodCallback) \
    UA_Server_setMethodNodeCallback(server, methodNodeId, methodCallback)

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_getMethodNodeCallback(UA_Server *server,
                                const UA_NodeId methodNodeId,
                                UA_MethodCallback *outMethodCallback);


/**
 * ObjectNode
 * ~~~~~~~~~~ */

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_addObjectNode(UA_Server *server, const UA_NodeId requestedNewNodeId,
                        const UA_NodeId parentNodeId,
                        const UA_NodeId referenceTypeId,
                        const UA_QualifiedName browseName,
                        const UA_NodeId typeDefinition,
                        const UA_ObjectAttributes attr,
                        void *nodeContext, UA_NodeId *outNewNodeId);

/**
 * ObjectTypeNode
 * ~~~~~~~~~~~~~~ */

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_addObjectTypeNode(UA_Server *server, const UA_NodeId requestedNewNodeId,
                            const UA_NodeId parentNodeId,
                            const UA_NodeId referenceTypeId,
                            const UA_QualifiedName browseName,
                            const UA_ObjectTypeAttributes attr,
                            void *nodeContext, UA_NodeId *outNewNodeId);

/**
 * ReferenceTypeNode
 * ~~~~~~~~~~~~~~~~~ */

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_addReferenceTypeNode(UA_Server *server,
                               const UA_NodeId requestedNewNodeId,
                               const UA_NodeId parentNodeId,
                               const UA_NodeId referenceTypeId,
                               const UA_QualifiedName browseName,
                               const UA_ReferenceTypeAttributes attr,
                               void *nodeContext, UA_NodeId *outNewNodeId);

/**
 * DataTypeNode
 * ~~~~~~~~~~~~ */

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_addDataTypeNode(UA_Server *server,
                          const UA_NodeId requestedNewNodeId,
                          const UA_NodeId parentNodeId,
                          const UA_NodeId referenceTypeId,
                          const UA_QualifiedName browseName,
                          const UA_DataTypeAttributes attr,
                          void *nodeContext, UA_NodeId *outNewNodeId);

/**
 * DataTypeAttributes does not describe a DataType's layout. To register that
 * layout, use one of these descriptions:
 *
 * - SimpleTypeDescription
 * - EnumDescription
 * - StructureDescription
 *
 * ``UA_Server_addDataTypeFromDescription`` registers the type for decoding
 * incoming messages and makes the corresponding DataTypeNode's
 * ``DataTypeDefinition`` attribute available through the Read service.
 * Simple aliases used as structure members are resolved to their storage
 * representation without modifying the supplied description.
 *
 * The generated ``UA_DataType`` uses the layout of the matching C-structure,
 * including padding.
 *
 * A DataTypeDescription can be added only once during the server's lifetime;
 * the layout of a registered type cannot be changed. */

/* Register a DataType from its description. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_addDataTypeFromDescription(UA_Server *server,
                                     const UA_ExtensionObject *description);

/* Zero-initialize the options. Additional fields may be added in the future.
 * All pointers are borrowed for the duration of the call. */
typedef struct {
    /* Map source namespace indexes to server indexes using local2Remote.
     * Applies to the description AND both encoding-ID overrides below.
     * NULL: all supplied indexes already refer to server namespaces. */
    const UA_NamespaceMapping *namespaceMapping;

    /* Optional overrides, expressed in the SAME source namespace context as
     * the description. Both binaryEncodingId and xmlEncodingId are mapped
     * through namespaceMapping when it is present.
     * NULL: retain the description's encoding ID, if available.
     * A pointer to a null NodeId explicitly clears the encoding ID. */
    const UA_NodeId *binaryEncodingId;
    const UA_NodeId *xmlEncodingId;
} UA_AddDataTypeFromDescriptionOptions;

/* Extended description loading. The description must contain a decoded
 * SimpleTypeDescription, EnumDescription or StructureDescription. All its
 * namespace indexes, including member references and the QualifiedName, use
 * the source namespace context specified by the options.
 *
 * The options can be NULL. Inputs remain unchanged. The server owns the
 * resulting datatype, including copies of both encoding IDs. An already
 * registered datatype returns BADNODEIDEXISTS. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_addDataTypeFromDescriptionEx(
    UA_Server *server, const UA_ExtensionObject *description,
    const UA_AddDataTypeFromDescriptionOptions *options);

/* The same as UA_Server_addDataTypeFromDescription, but with the description
 * already converted into a UA_DataType. The server makes its own copy. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_addDataType(UA_Server *server, const UA_NodeId parentNodeId,
                      const UA_DataType *type);

/* Get the entry to the linked list of custom datatypes. This includes both the
 * datatypes from serverConfig->customDataTypes and those registered through
 * UA_Server_addDataType.
 *
 * Attention! The output pointer is only valid until the next call to
 * UA_Server_addDataType. */
UA_EXPORT UA_THREADSAFE const UA_DataTypeArray *
UA_Server_getDataTypes(UA_Server *server);

/**
 * ViewNode
 * ~~~~~~~~ */

UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_addViewNode(UA_Server *server, const UA_NodeId requestedNewNodeId,
                      const UA_NodeId parentNodeId,
                      const UA_NodeId referenceTypeId,
                      const UA_QualifiedName browseName,
                      const UA_ViewAttributes attr,
                      void *nodeContext, UA_NodeId *outNewNodeId);

/**
 * NodeSet Import
 * ~~~~~~~~~~~~~~
 * Load a UANodeSet XML document into the server.
 *
 * Load dependencies first by calling this function once for each document.
 * The XML input is borrowed for the duration of the call. Individual nodes
 * that cannot be added are logged and skipped. The return status reports
 * failures that prevent loading the document as a whole. The operation is not
 * transactional; nodes and namespaces added before a failure remain in the
 * server. */
UA_EXPORT UA_StatusCode
UA_Server_loadNodeset(UA_Server *server, const UA_XmlElement nodesetXml);

/**
 * .. _node-lifecycle:
 *
 * Node Lifecycle: Constructors, Destructors and Node Contexts
 * ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * To finalize the instantiation of a node, a (user-defined) constructor
 * callback is executed. There can be both a global constructor for all nodes
 * and node-type constructor specific to the TypeDefinition of the new node
 * (attached to an ObjectTypeNode or VariableTypeNode).
 *
 * In the hierarchy of ObjectTypes and VariableTypes, only the constructor of
 * the (lowest) type defined for the new node is executed. Note that every
 * Object and Variable can have only one ``isTypeOf`` reference. But type-nodes
 * can technically have several ``hasSubType`` references to implement multiple
 * inheritance. Issues of (multiple) inheritance in the constructor need to be
 * solved by the user.
 *
 * When a node is destroyed, the node-type destructor is called before the
 * global destructor. So the overall node lifecycle is as follows:
 *
 * 1. Global Early Constructor (set in the server config)
 * 2. Node-Type Early Constructor (for Variables or Objects)
 * 3. Recursive instantiation of the node's children
 * 4. Global Constructor (set in the server config)
 * 5. Node-Type Constructor (for Variables or Objects)
 * 6. (Usage-period of the Node)
 * 7. Node-Type Destructor
 * 8. Global Destructor
 *
 * The constructor and destructor callbacks can be set to ``NULL`` and are not
 * used in that case. If a constructor fails, the global destructor will be
 * called before removing the node. The destructors are assumed to never fail.
 *
 * Every node carries a user-context and a constructor-context pointer. The
 * user-context is used to attach custom data to a node. But the (user-defined)
 * constructors and destructors may replace the user-context pointer if they
 * wish to do so. The initial value for the constructor-context is ``NULL``.
 * When the ``AddNodes`` service is used over the network, the user-context
 * pointer of the new node is also initially set to ``NULL``. */

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_getNodeContext(UA_Server *server, UA_NodeId nodeId, void **nodeContext);

/* Careful! The user has to ensure that the destructor callbacks still work. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_setNodeContext(UA_Server *server, UA_NodeId nodeId, void *nodeContext);

/**
 * Global constructor and destructor callbacks used for every node.
 * It gets set in the server config. */

typedef struct {
    /* Can be NULL. May replace the nodeContext */
    UA_StatusCode (*constructor)(UA_Server *server,
                                 const UA_NodeId *sessionId, void *sessionContext,
                                 const UA_NodeId *nodeId, void **nodeContext);

    /* Can be NULL. The context cannot be replaced since the node is destroyed
     * immediately afterwards anyway. */
    void (*destructor)(UA_Server *server,
                       const UA_NodeId *sessionId, void *sessionContext,
                       const UA_NodeId *nodeId, void *nodeContext);

    /* Can be NULL. Called during recursive node instantiation. While mandatory
     * child nodes are automatically created if not already present, optional child
     * nodes are not. This callback can be used to define whether an optional child
     * node should be created.
     *
     * @param server The server executing the callback
     * @param sessionId The identifier of the session
     * @param sessionContext Additional data attached to the session in the
     *        access control layer
     * @param sourceNodeId Source node from the type definition. If the new node
     *        shall be created, it will be a copy of this node.
     * @param targetParentNodeId Parent of the potential new child node
     * @param referenceTypeId Identifies the reference type which that the parent
     *        node has to the new node.
     * @return Return UA_TRUE if the child node shall be instantiated,
     *         UA_FALSE otherwise. */
    UA_Boolean (*createOptionalChild)(UA_Server *server,
                                      const UA_NodeId *sessionId,
                                      void *sessionContext,
                                      const UA_NodeId *sourceNodeId,
                                      const UA_NodeId *targetParentNodeId,
                                      const UA_NodeId *referenceTypeId);

    /* Can be NULL. Called when a node is to be copied during recursive
     * node instantiation. Allows definition of the NodeId for the new node.
     * If the callback is set to NULL or the resulting NodeId is UA_NODEID_NUMERIC(X,0)
     * an unused nodeid in namespace X will be used. E.g. passing UA_NODEID_NULL will
     * result in a NodeId in namespace 0.
     *
     * @param server The server executing the callback
     * @param sessionId The identifier of the session
     * @param sessionContext Additional data attached to the session in the
     *        access control layer
     * @param sourceNodeId Source node of the copy operation
     * @param targetParentNodeId Parent node of the new node
     * @param referenceTypeId Identifies the reference type which that the parent
     *        node has to the new node. */
    UA_StatusCode (*generateChildNodeId)(UA_Server *server,
                                         const UA_NodeId *sessionId, void *sessionContext,
                                         const UA_NodeId *sourceNodeId,
                                         const UA_NodeId *targetParentNodeId,
                                         const UA_NodeId *referenceTypeId,
                                         UA_NodeId *targetNodeId);

    /* Can be NULL. Called after the node has been inserted into the Nodestore
     * and its parent and TypeDefinition references have been added, but before
     * automatic child instantiation. This allows the callback to add children
     * that shall take the place of children declared by the TypeDefinition.
     * May replace the nodeContext. */
    UA_StatusCode (*earlyConstructor)(UA_Server *server,
                                      const UA_NodeId *sessionId,
                                      void *sessionContext,
                                      const UA_NodeId *nodeId,
                                      void **nodeContext);
} UA_GlobalNodeLifecycle;

/**
 * The following node-type lifecycle can be set for VariableTypeNodes and
 * ObjectTypeNodes. It gets called for instances of this node-type. */

typedef struct {
    /* Can be NULL. May replace the nodeContext */
    UA_StatusCode (*constructor)(UA_Server *server,
                                 const UA_NodeId *sessionId, void *sessionContext,
                                 const UA_NodeId *typeNodeId, void *typeNodeContext,
                                 const UA_NodeId *nodeId, void **nodeContext);

    /* Can be NULL. May replace the nodeContext. */
    void (*destructor)(UA_Server *server,
                       const UA_NodeId *sessionId, void *sessionContext,
                       const UA_NodeId *typeNodeId, void *typeNodeContext,
                       const UA_NodeId *nodeId, void **nodeContext);

    /* Can be NULL. Called after the global earlyConstructor and before
     * automatic child instantiation. May replace the nodeContext. */
    UA_StatusCode (*earlyConstructor)(UA_Server *server,
                                      const UA_NodeId *sessionId,
                                      void *sessionContext,
                                      const UA_NodeId *typeNodeId,
                                      void *typeNodeContext,
                                      const UA_NodeId *nodeId,
                                      void **nodeContext);
} UA_NodeTypeLifecycle;

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_setNodeTypeLifecycle(UA_Server *server, UA_NodeId nodeId,
                               UA_NodeTypeLifecycle lifecycle);

/**
 * Detailed Node Construction
 * ~~~~~~~~~~~~~~~~~~~~~~~~~~
 * The method pair UA_Server_addNode_begin and _finish splits the AddNodes
 * service in two parts. This is useful if the node shall be modified before
 * finish the instantiation. For example to add children with specific NodeIds.
 * Otherwise, mandatory children (e.g. of an ObjectType) are added with
 * pseudo-random unique NodeIds. Existing children are detected during the
 * _finish part via their matching BrowseName.
 *
 * The _begin method:
 *  - creates the node
 *  - inherits missing attributes from the TypeDefinition node
 *  - adds the references to the parent (and the TypeDefinition if applicable)
 *  - performs type-checking of variables
 *  - calls the global and node-type earlyConstructors, if configured.
 *
 * You can add an object node without a parent if you set the parentNodeId and
 * referenceTypeId to UA_NODE_ID_NULL. Then you need to add the parent reference
 * and hasTypeDef reference yourself before calling the _finish method.
 * Not that this is only allowed for object nodes.
 *
 * The _finish method:
 *  - copies mandatory children
 *  - calls the node constructor(s) at the end
 *  - may remove the node if it encounters an error.
 *
 * The special UA_Server_addMethodNode_finish method needs to be used for method
 * nodes, since there you need to explicitly specify the input and output
 * arguments which are added in the finish step (if not yet already there) */

/* The ``attr`` argument must have a type according to the NodeClass.
 * ``VariableAttributes`` for variables, ``ObjectAttributes`` for objects, and
 * so on. Missing attributes are taken from the TypeDefinition node if
 * applicable. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_addNode_begin(UA_Server *server, const UA_NodeClass nodeClass,
                        const UA_NodeId requestedNewNodeId,
                        const UA_NodeId parentNodeId,
                        const UA_NodeId referenceTypeId,
                        const UA_QualifiedName browseName,
                        const UA_NodeId typeDefinition,
                        const void *attr, const UA_DataType *attributeType,
                        void *nodeContext, UA_NodeId *outNewNodeId);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_addNode_finish(UA_Server *server, const UA_NodeId nodeId);


UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_addMethodNode_finish(UA_Server *server, const UA_NodeId nodeId,
                         UA_MethodCallback method,
                         size_t inputArgumentsSize, const UA_Argument *inputArguments,
                         size_t outputArgumentsSize, const UA_Argument *outputArguments);


/* Deletes a node and optionally all references leading to the node. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_deleteNode(UA_Server *server, const UA_NodeId nodeId,
                     UA_Boolean deleteReferences);

/**
 * Reference Management
 * ~~~~~~~~~~~~~~~~~~~~ */

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_addReference(UA_Server *server, const UA_NodeId sourceId,
                       const UA_NodeId refTypeId,
                       const UA_ExpandedNodeId targetId, UA_Boolean isForward);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_deleteReference(UA_Server *server, const UA_NodeId sourceNodeId,
                          const UA_NodeId referenceTypeId, UA_Boolean isForward,
                          const UA_ExpandedNodeId targetNodeId,
                          UA_Boolean deleteBidirectional);

/**
 * .. _async-operations:
 *
 * Async Operations
 * ----------------
 * An *initiating callback* implements a Read, Write or Call. It uses a *result
 * setter* to complete deferred work. A local requester receives the outcome in
 * a *result callback*; a remote client receives a service response.
 * See :doc:`tutorial_server_method_async` for an event-loop example.
 *
 * Implementing deferred callbacks
 * ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Read/Write use a ``UA_CallbackValueSource``; Call uses a ``UA_MethodCallback``.
 * Values stored directly in a VariableNode are handled synchronously.
 *
 * To finish later, schedule the work and return
 * ``UA_STATUSCODE_GOODCOMPLETESASYNCHRONOUSLY`` from the initiating callback.
 * For synchronous completion, return the operation status normally without
 * calling a result setter.
 *
 * Completion
 * ^^^^^^^^^^
 * After the initiating callback returns, finish the work and call the matching
 * result setter exactly once with the original pointer:
 *
 * - Read: fill the ``UA_DataValue`` with the value, status and optional timestamps.
 * - Write: use the ``const UA_DataValue *`` only as an identifier; do not dereference
 *   it after the initiating callback returns.
 * - Call: fill the ``UA_Variant`` output array.
 *
 * Read/Call output remains valid until the result setter takes ownership,
 * including after cancellation. Do not access it after handoff. Populate it with
 * owned data, for example using ``UA_Variant_setScalarCopy``; the server clears
 * that data after use. Do not use temporary memory.
 *
 * Input data is borrowed for the initiating callback's duration. Copy anything
 * needed later, including Write values, Call arguments, NodeIds and ranges.
 *
 * Cancellation
 * ^^^^^^^^^^^^
 * Cancellation ends the requester's wait without stopping deferred work. Call
 * the result setter even if processing is abandoned. Canceled results are
 * discarded; side effects are not undone.
 *
 * The optional ``asyncOperationCancelCallback`` receives the original pointer
 * for each canceled operation still awaiting its result setter. Notification
 * runs after response handling or local result delivery; it does not complete
 * the operation. Cancellation can occur before the initiating API returns.
 *
 * Synchronous local Read/Write/Call APIs cancel deferred completion and return
 * BadWaitingForResponse. The cancellation rules above still apply. For
 * cancellation during shutdown, see :ref:`server-shutdown`.
 *
 * Threading
 * ^^^^^^^^^
 * Deferred work can run on the EventLoop without multithreading support.
 * Worker threads require ``UA_MULTITHREADING >= 100``. Result setters acquire
 * the server mutex. Output accessed by only one thread needs no external mutex;
 * synchronize shared output, work queues and cancellation flags.
 *
 * Initiating callbacks, cancellation notifications and result callbacks run
 * under the server mutex. Do not wait in them for a thread that needs to call
 * a server API.
 *
 * Result setters
 * ^^^^^^^^^^^^^^
 * For all three result setters, GOOD confirms the ownership handoff, not delivery
 * to the requester. BADNOTFOUND means no pending operation matches the pointer
 * and operation type. */

/* Complete a Call using the original output array and the operation status. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_setAsyncCallMethodResult(UA_Server *server, UA_Variant *output,
                                   UA_StatusCode result);

/* Complete a Read using the original DataValue, including its result status. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_setAsyncReadResult(UA_Server *server, UA_DataValue *result);

/* Complete a Write using the original value pointer as the identifier and
 * result as the write status. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_Server_setAsyncWriteResult(UA_Server *server, const UA_DataValue *value,
                              UA_StatusCode result);

/**
 * Cancelling an individual operation
 * ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Use the original pointer from the Read, Write or Call handler while its result
 * setter is outstanding. Synchronize use of the pointer with the result handoff.
 * Returns true if the operation was pending and reason is a Bad StatusCode. The
 * requester receives reason as the operation status. After result delivery,
 * asyncOperationCancelCallback receives the pointer if configured and the result
 * setter is still outstanding. Call the matching result setter exactly once. */
UA_Boolean UA_EXPORT UA_THREADSAFE
UA_Server_cancelAsyncRead(UA_Server *server, UA_DataValue *result,
                          UA_StatusCode reason);

UA_Boolean UA_EXPORT UA_THREADSAFE
UA_Server_cancelAsyncWrite(UA_Server *server, const UA_DataValue *value,
                           UA_StatusCode reason);

UA_Boolean UA_EXPORT UA_THREADSAFE
UA_Server_cancelAsyncCall(UA_Server *server, UA_Variant *output,
                          UA_StatusCode reason);

/**
 * Submitting local async requests
 * ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Call ``UA_Server_read_async``, ``UA_Server_write_async`` or
 * ``UA_Server_call_async`` with a non-NULL result callback. The server must be
 * STARTED; otherwise the API returns BADSHUTDOWN.
 *
 * GOOD means the request was accepted and the result callback will run exactly
 * once, including on cancellation. An error return means it will not be called.
 * The return code reports acceptance, not the operation's result.
 *
 * Drive the EventLoop while requests are pending. For synchronous completion,
 * the result callback may run before the API returns; otherwise it runs on the
 * EventLoop.
 *
 * Result data is borrowed for the result callback's duration; copy it to keep it.
 * Keep ``asyncOpContext`` valid until the result callback finishes, or longer if
 * still used by the application.
 *
 * The timeout is in milliseconds; zero disables it. It is independent of
 * ``asyncOperationTimeout``, which applies to service requests. Timeouts are
 * checked periodically, not at an exact deadline. */

typedef void(*UA_ServerAsyncReadResultCallback)
    (UA_Server *server, void *asyncOpContext, const UA_DataValue *result);
typedef void(*UA_ServerAsyncWriteResultCallback)
    (UA_Server *server, void *asyncOpContext, UA_StatusCode result);
typedef void(*UA_ServerAsyncMethodResultCallback)
    (UA_Server *server, void *asyncOpContext, const UA_CallMethodResult *result);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_read_async(UA_Server *server, const UA_ReadValueId *operation,
                     UA_TimestampsToReturn timestamps,
                     UA_ServerAsyncReadResultCallback callback,
                     void *asyncOpContext, UA_UInt32 timeout);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_write_async(UA_Server *server, const UA_WriteValue *operation,
                      UA_ServerAsyncWriteResultCallback callback,
                      void *asyncOpContext, UA_UInt32 timeout);

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_call_async(UA_Server *server, const UA_CallMethodRequest *operation,
                     UA_ServerAsyncMethodResultCallback callback,
                     void *asyncOpContext, UA_UInt32 timeout);

/**
 * .. _events:
 *
 * Events
 * ------
 * Events are emitted by objects in the OPC UA information model. Starting at
 * the source-node, the events "bubble up" in the hierarchy of objects and are
 * caught by MonitoredItems listening for them.
 *
 * EventTypes are special ObjectTypeNodes that describe the (data) fields of an
 * event instance. An EventType can simply contain a flat list of VariableNodes.
 * But (deep) nesting of objects and variables is also allowed. The individual
 * MonitoredItems then contain an EventFilter (with a select-clause) that
 * defines the event fields to be transmitted to a particular client.
 *
 * In open62541, there are three possible sources for the event fields. When the
 * select-clause of an EventFilter is resolved, the sources are evaluated in the
 * following order:
 *
 * 1. An key-value map that defines event fields. The key of its entries is a
 *    "path-string", a :ref:``human-readable encoding of a
 *    SimpleAttributeOperand<parse-sao>`. For example ``/SourceNode`` or
 *    ``/EventType``.
 * 2. A NodeId pointing to an ObjectNode that instantiates an EventType. The
 *    ``SimpleAttributeOperands`` from the EventFilter are resolved in its
 *    context.
 * 3. The event fields defined as mandatory for the *BaseEventType* have a
 *    default that gets used if they are not defined otherwise:
 *
 *    /EventId
 *       ByteString to uniquely identify the event instance
 *       (default: random 16-byte ByteString)
 *
 *    /EventType
 *       NodeId of the EventType (default: argument of ``_createEvent``)
 *
 *    /SourceNode
 *       NodeId of the emitting node (default: argument of ``_createEvent``)
 *
 *    /SourceName
 *       LocalizedText with the DisplayName of the source node
 *       (default: read from the information model)
 *
 *    /Time
 *       DateTime with the timestamp when the event occurred
 *       (default: current time)
 *
 *    /ReceiveTime
 *       DateTime when the server received the information about the event from an
 *       underlying device (default: current time)
 *
 *    /Message
 *       LocalizedText with a human-readable description of the event (default:
 *       argument of ``_createEvent``)
 *
 *    /Severity
 *       UInt16 for the urgency of the event defined to be between 1 (lowest) and
 *       1000 (catastrophic) (default: argument of ``_createEvent``)
 *
 * The "path-string" (SimpleAttributeOperand expression) can use
 * namespace-indices and point into nested objects and variables. For example
 * ``/1:Truck/2:Wheel``.
 *
 * The key-value map source for the event-fields uses a QualifiedName for the
 * key. The NamespaceIndex from the key is used as the default NamespaceIndex
 * for the path elements that do not define it explicitly. So the key
 * ``2:"/1:Truck/Wheel"`` becomes ``/1:Truck/2:Wheel``.
 *
 * An event field that is missing from all sources resolves to an empty variant.
 *
 * It is typically faster to define event-fields in the key-value map than to
 * look them up from an event instance in the information model. This is
 * particularly important for events emitted at a high frequency. */

#ifdef UA_ENABLE_SUBSCRIPTIONS_EVENTS

/* Create an event in the server. The eventFields and eventInstance pointer can
 * be NULL and are then not considered as a source of event fields. The
 * outEventId pointer can be NULL. If set, the EventId of a successfully created
 * Event gets copied into the argument. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_createEvent(UA_Server *server, const UA_NodeId sourceNode,
                      const UA_NodeId eventType, UA_UInt16 severity,
                      const UA_LocalizedText message,
                      const UA_KeyValueMap *eventFields,
                      const UA_NodeId *eventInstance,
                      UA_ByteString *outEventId);

/* Extended version of the _createEvent API. The members of the
 * UA_EventDescription structure have the same meaning as above.
 *
 * In addition, the extended version allows the filtering of Events to be only
 * transmitted to a particular Session/Subscription/MonitoredItem. The filtering
 * criteria can be NULL. But the subscriptionId requires a sessionId and the
 * monitoredItemId requires a subscriptionId as context. */

typedef struct {
    /* Event fields */
    UA_NodeId sourceNode;
    UA_NodeId eventType;
    UA_UInt16 severity;
    UA_LocalizedText message;
    const UA_KeyValueMap *eventFields;
    const UA_NodeId *eventInstance;

    /* Restrict who can receive the event */
    const UA_NodeId *sessionId;
    const UA_UInt32 *subscriptionId;
    const UA_UInt32 *monitoredItemId;
} UA_EventDescription;

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_createEventEx(UA_Server *server,
                        const UA_EventDescription *ed,
                        UA_ByteString *outEventId);

#endif /* UA_ENABLE_SUBSCRIPTIONS_EVENTS */

/**
 * .. _model-semantic-changes:
 *
 * Model and Semantic Changes
 * ~~~~~~~~~~~~~~~~~~~~~~~~~~
 * With ``UA_ENABLE_SUBSCRIPTIONS_EVENTS``, the server automatically emits the
 * standard ``GeneralModelChangeEventType`` and ``SemanticChangeEventType`` for
 * changes made through OPC UA Services and the corresponding local
 * ``UA_Server_*`` APIs. Changes made while the server's namespace is initially
 * populated are suppressed. Both EventTypes are emitted by the Server object.
 *
 * A structural change is reported only if the affected Node has a
 * scalar ``NodeVersion`` Property with the String DataType. The server updates
 * that Property when reporting structural changes. Nodes without a suitable
 * ``NodeVersion`` Property are not included in a ModelChangeEvent. The following
 * successful operations are reported:
 *
 * .. list-table::
 *    :header-rows: 1
 *
 *    * - Operation
 *      - ModelChange verb
 *    * - Add a Node
 *      - ``NodeAdded``
 *    * - Delete a Node
 *      - ``NodeDeleted``
 *    * - Add a Reference
 *      - ``ReferenceAdded``
 *    * - Delete a Reference
 *      - ``ReferenceDeleted``
 *    * - Change the DataType Attribute
 *      - ``DataTypeChanged``
 *
 * Changes to ValueRank and ArrayDimensions are not structural ModelChanges.
 *
 * A SemanticChange is reported when a successful Value write changes a
 * Variable whose AccessLevel contains ``UA_ACCESSLEVELMASK_SEMANTICCHANGE``.
 * The Variable must be a Property connected to its owner by ``HasProperty`` or
 * a subtype. The owner is reported as the affected Node. Same-value writes are
 * suppressed when the previous value is available. For callback-based value
 * sources, every successful write is treated as a SemanticChange.
 *
 * A SemanticChange also marks Value MonitoredItems on the affected Variable.
 * Their next DataChange notification contains the ``SemanticsChanged``
 * StatusCode bit. MonitoredItems with a zero SamplingInterval are sampled
 * immediately. For cyclic sampling the bit remains pending until the next
 * notification.
 *
 * Changes are reported when the outermost local API call or Service request
 * completes. For each affected Node, its ModelChange verbs are combined into
 * one entry. Model and Semantic changes are emitted as separate standard
 * Events. Failed operations are not reported.
 *
 * See ``examples/events/server_modelchange.c`` for a complete local example. */


/**
 * Remote Discovery Server Registration
 * ------------------------------------
 * Register this server with a remote discovery server. */

/* Register the given server instance at a discovery server. This should be
 * called periodically, for example every 10 minutes, depending on the
 * configuration of the discovery server.
 *
 * Takes ownership of the supplied client configuration and clears *cc. The
 * server's EventLoop and logging plugins are used instead of those in cc. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_registerDiscovery(UA_Server *server, UA_ClientConfig *cc,
                            const UA_String discoveryServerUrl,
                            const UA_String semaphoreFilePath);

/* Deregister the given server instance from the discovery server.
 * This should be called when the server is shutting down. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_deregisterDiscovery(UA_Server *server, UA_ClientConfig *cc,
                              const UA_String discoveryServerUrl);

/**
 * Local Discovery Server Records
 * ------------------------------
 * The Discovery Service-Set allows the registering of local (for FindServers)
 * and also remote servers (for FindServersOnNetwork).
 *
 * We uniquely identify records by their combination of ServerUri + one matching
 * DiscoveryUrl. */

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_findServers(UA_Server *server, UA_String endpointUrl,
                      size_t localeIdsSize, UA_LocaleId *localeIds,
                      size_t serverUrisSize, UA_String *serverUris,
                      size_t *outServersSize,
                      UA_ApplicationDescription **outServers);

/* Local API for the RegisterServer2 service. If configurationResults is
 * non-Null, then it must point to an array of discoveryConfigurationSize
 * length. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_registerServer(UA_Server *server,
                         const UA_RegisteredServer *registeredServer,
                         const size_t discoveryConfigurationSize,
                         const UA_ExtensionObject *discoveryConfiguration,
                         UA_StatusCode *configurationResults);

/* Remove the servers matching the ServerUri and at least one of the
 * provided DiscoveryUrls */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_deregisterServer(UA_Server *server, const UA_String serverUri,
                           size_t discoveryUrlsSize,
                           const UA_String *discoveryUrls);

/**
 * Query and maintain ServerOnNetwork records. Multicast discovery requires an
 * mDNS driver. */

UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_findServersOnNetwork(UA_Server *server, UA_String endpointUrl,
                               UA_UInt32 startingRecordId,
                               UA_UInt32 maxRecordsToReturn,
                               size_t serverCapabilityFilterSize,
                               const UA_String *serverCapabilityFilter,
                               UA_DateTime *outLastCounterResetTime,
                               size_t *outServersSize,
                               UA_ServerOnNetwork **outServers);

/* Register a received or local server. If the server name was previously
 * known, the existing entry gets updated. The parameter kv-map can be extended
 * with additional parameters in the future. Currently supported are:
 *
 * 0:remote-address [String]
 *    IP-address or other host identifier from which the information
 *    was received.
 * 0:ttl [UInt32]
 *    Time-to-live of DNS information. Zero means infinite.
 * 0:announce [Boolean]
 *    Announce the entry on the network, for example by an attached mDNS
 *    driver. Default is false.
 *
 * The entry of a registered server (see RegisterServer) is changed only by the
 * registration. For such an entry, UA_STATUSCODE_BADNOTWRITABLE is returned. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_registerServerOnNetwork(UA_Server *server,
                                  const UA_ServerOnNetwork *son,
                                  const UA_KeyValueMap params);

/* Remove the entry of the remote server with the matching ServerName. The entry
 * of a registered server (see RegisterServer) is removed only with the
 * registration. For such an entry, UA_STATUSCODE_BADNODELETERIGHTS is
 * returned. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_deregisterServerOnNetwork(UA_Server *server,
                                    UA_String serverName);


/**
 * .. _drivers:
 *
 * Drivers
 * -------
 * Drivers are different from other "plugins" in that they have an explicit
 * stateful lifecycle and can be started/stopped at runtime. Their lifecycle is
 * however dependent on the server into which the drivers are embedded. When the
 * server shuts down, the drivers are also stopped.
 *
 * Drivers can use the server's public API to the full extent. For example
 * add/remove nodes, or register connections and timers in the server's
 * EventLoop. */

/* GENERIC permits multiple instances. Other driver types
 * can be added only once to a server. */
typedef enum {
    UA_DRIVERTYPE_GENERIC = 0,
    UA_DRIVERTYPE_GDS_RECEIVER
} UA_DriverType;

struct UA_Driver;
typedef struct UA_Driver UA_Driver;

/* Receive application notifications selected by notificationFilter. */
typedef void
(*UA_DriverNotificationCallback)(UA_Driver *drv,
                                 UA_ApplicationNotificationType type,
                                 const UA_KeyValueMap payload);

struct UA_Driver {
    UA_Driver *next; /* linked-list */

    /*
     * Configuration
     */

    UA_DriverType driverType;
    UA_String name;

    /* See the driver-specific documentation for possible parameters.
     * The params need to be cleaned up within the _free method. */
    UA_KeyValueMap params;

    /* Backpointer to the server. Must be set before _start is called. If NULL
     * this is set by the server during registering. Generally the server must
     * not be switched out once the driver has been started. */
    UA_Server *server;

    /* Select notifications by setting notificationFilter. A notification is
     * delivered when its type shares a bit with the filter in the upper 32 bits.
     * See common.h for notification types and their payloads. */
    UA_DriverNotificationCallback notificationCallback;
    UA_ApplicationNotificationType notificationFilter;

    /*
     * Lifecycle management
     */

    UA_LifecycleState state;

    /* Start the Driver. Can fail if the server has not started.
     * The server calls start on all registered drivers during startup. */
    UA_StatusCode (*start)(UA_Driver *sc);

    /* Stopping is asynchronous and might need a few iterations of the eventloop
     * to succeed. All Drivers are stopped during the shutdown of the server.
     * Once fully stopped, the Driver must no longer rely on the server
     * backpointer. So it can be detached and _free'd at runtime of the
     * server. */
    void (*stop)(UA_Driver *sc);

    /* Clean up and delete the Driver. Can fail if it is not fully stopped. When
     * successfully removed, the Driver must no longer be accessed from the
     * server.
     *
     * The server frees its drivers when deleted. To free a driver manually,
     * first detach it with UA_Server_removeDriver. */
    UA_StatusCode (*free)(UA_Driver *sc);
};

/* Adds the Driver to the server. Starts the driver if the server is already
 * started and returns the start result. A failed start rolls back registration
 * and leaves ownership with the caller. The server backpointer is retained
 * for cleanup; stop the driver if needed before freeing it. */
UA_StatusCode UA_EXPORT
UA_Server_addDriver(UA_Server *server, UA_Driver *drv);

/* Remove the Driver from the server. This will fail if the driver is not fully
 * stopped. */
UA_StatusCode UA_EXPORT
UA_Server_removeDriver(UA_Server *server, UA_Driver *drv);

/* Get the first entry of the server's driver linked list. */
UA_EXPORT UA_Driver *
UA_Server_getDrivers(UA_Server *server);

/**
 * Statistics
 * ----------
 * Statistic counters keeping track of the current state of the stack. Counters
 * are structured per OPC UA communication layer. */

typedef struct {
   UA_SecureChannelStatistics scs;
   UA_SessionStatistics ss;
} UA_ServerStatistics;

UA_ServerStatistics UA_EXPORT UA_THREADSAFE
UA_Server_getStatistics(UA_Server *server);

/**
 * Reverse Connect
 * ---------------
 * The reverse connect feature of OPC UA permits the server instead of the
 * client to establish the connection. The client must expose the listening port
 * so the server is able to reach it. */

/* The reverse connect state change callback is called whenever the state of a
 * reverse connect is changed by a connection attempt, a successful connection
 * or a connection loss.
 *
 * The reverse connect states reflect the state of the secure channel currently
 * associated with a reverse connect. The state will remain
 * UA_SECURECHANNELSTATE_CONNECTING while the server attempts repeatedly to
 * establish a connection. */
typedef void (*UA_Server_ReverseConnectStateCallback)(UA_Server *server,
                                                      UA_UInt64 handle,
                                                      UA_SecureChannelState state,
                                                      void *context);

/* Registers a reverse connect in the server. The server periodically attempts
 * to establish a connection if the initial connect fails or if the connection
 * breaks.
 *
 * @param server The server object
 * @param url The URL of the remote client
 * @param stateCallback The callback which will be called on state changes
 * @param callbackContext The context for the state callback
 * @param handle Is set to the handle of the reverse connect if not NULL
 * @return Returns UA_STATUSCODE_GOOD if the reverse connect has been registered */
UA_StatusCode UA_EXPORT
UA_Server_addReverseConnect(UA_Server *server, UA_String url,
                            UA_Server_ReverseConnectStateCallback stateCallback,
                            void *callbackContext, UA_UInt64 *handle);

/* Removes a reverse connect from the server and closes the connection if it is
 * currently open.
 *
 * @param server The server object
 * @param handle The handle of the reverse connect to remove
 * @return Returns UA_STATUSCODE_GOOD if the reverse connect has been
 *         successfully removed */
UA_StatusCode UA_EXPORT
UA_Server_removeReverseConnect(UA_Server *server, UA_UInt64 handle);

/**
 * Utility Functions
 * ----------------- */

/* Lookup a datatype by its NodeId. Takes the custom types in the server
 * configuration into account. Return NULL if none found. */
UA_EXPORT const UA_DataType *
UA_Server_findDataType(UA_Server *server, const UA_NodeId *typeId);

/* Add a new namespace to the server. Returns the index of the new namespace */
UA_UInt16 UA_EXPORT UA_THREADSAFE
UA_Server_addNamespace(UA_Server *server, const char* name);

/* Get namespace by name from the server. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_getNamespaceByName(UA_Server *server, const UA_String namespaceUri,
                             size_t* foundIndex);

/* Get namespace by id from the server. */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_getNamespaceByIndex(UA_Server *server, const size_t namespaceIndex,
                              UA_String *foundUri);

/**
 * Some convenience functions are provided to simplify the interaction with
 * objects. */

/* Write an object property. The property is represented as a VariableNode with
 * a ``HasProperty`` reference from the ObjectNode. The VariableNode is
 * identified by its BrowseName. Writing the property sets the value attribute
 * of the VariableNode.
 *
 * @param server The server object
 * @param objectId The identifier of the object (node)
 * @param propertyName The name of the property
 * @param value The value to be set for the event attribute
 * @return The StatusCode for setting the event attribute */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_writeObjectProperty(UA_Server *server, const UA_NodeId objectId,
                              const UA_QualifiedName propertyName,
                              const UA_Variant value);

/* Directly point to the scalar value instead of a variant */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_writeObjectProperty_scalar(UA_Server *server, const UA_NodeId objectId,
                                     const UA_QualifiedName propertyName,
                                     const void *value, const UA_DataType *type);

/* Read an object property.
 *
 * @param server The server object
 * @param objectId The identifier of the object (node)
 * @param propertyName The name of the property
 * @param value Contains the property value after reading. Must not be NULL.
 * @return The StatusCode for setting the event attribute */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_readObjectProperty(UA_Server *server, const UA_NodeId objectId,
                             const UA_QualifiedName propertyName,
                             UA_Variant *value);

/**
 * Role-Based Access Control (RBAC)
 * --------------------------------
 *
 * Role-Based Access Control implementation per OPC UA Part 18 v1.05.
 *
 * **WARNING**: This feature is EXPERIMENTAL and NOT FOR PRODUCTION USE.
 * The RBAC implementation is under active development and the API may change.
 * Use only for testing and development purposes.
 *
 * RBAC allows fine-grained access control by assigning roles to sessions and
 * defining permissions per role on individual nodes or entire namespaces.
 *
 * Type Definitions
 * ~~~~~~~~~~~~~~~~
 */

#ifdef UA_ENABLE_RBAC

/* UA_RolePermission
 * Maps a single role to its permissions bitmask. Used in the server
 * configuration to define presets and in the public API to set or query
 * role permissions on nodes. */
typedef struct {
    UA_NodeId roleId;
    UA_PermissionType permissions;
} UA_RolePermission;

/* UA_RolePermissionSet
 * A set of role-permission mappings. Used in the server configuration
 * to define initial role-permission presets. */
typedef struct {
    size_t rolePermissionsSize;
    UA_RolePermission *rolePermissions;
} UA_RolePermissionSet;

/* UA_RolePermissionSet Type Management */
void UA_EXPORT
UA_RolePermissionSet_init(UA_RolePermissionSet *rps);

void UA_EXPORT
UA_RolePermissionSet_clear(UA_RolePermissionSet *rps);

UA_StatusCode UA_EXPORT
UA_RolePermissionSet_copy(const UA_RolePermissionSet *src,
                          UA_RolePermissionSet *dst);

/* UA_Role
 * Represents an OPC UA role with identity mapping rules and optional
 * application/endpoint restrictions per OPC UA Part 18 v1.05 §4.4. */
typedef struct {
    UA_NodeId roleId;
    UA_QualifiedName roleName;              /* BrowseName of the role */

    /* Identity Mapping Rules - determine which sessions get this role */
    size_t identityMappingRulesSize;
    UA_IdentityMappingRuleType *identityMappingRules;

    /* Application restrictions  (empty list = ignore) */
    UA_Boolean applicationsExclude;
    size_t applicationsSize;
    UA_String *applications;

    /* Endpoint restrictions (empty list = ignore) */
    UA_Boolean endpointsExclude;
    size_t endpointsSize;
    UA_EndpointType *endpoints;
} UA_Role;

/* UA_Role Type Management */
void UA_EXPORT
UA_Role_init(UA_Role *role);

void UA_EXPORT
UA_Role_clear(UA_Role *role);

UA_StatusCode UA_EXPORT
UA_Role_copy(const UA_Role *src, UA_Role *dst);

UA_Boolean UA_EXPORT
UA_Role_equal(const UA_Role *r1, const UA_Role *r2);

#endif /* UA_ENABLE_RBAC */

/**
 * .. _server-configuration:
 *
 * Server Configuration
 * --------------------
 * Do not modify the configuration while the server is running. A configuration
 * belongs to one server at a time. The usual usage is:
 *
 * 1. Create a configuration with default settings.
 * 2. Adjust it, for example by adding a server certificate.
 * 3. Pass it to ``UA_Server_newWithConfig``, which takes ownership of its contents.
 * 4. Shut down and delete the server; deletion also frees its configuration.
 *
 * The :ref:`tutorials` provide a good starting point for this. */

/* Encryption mode requirement for OPC UA Binary over WebSockets */
typedef enum {
    UA_WEBSOCKET_ENCRYPTION_OPTIONAL = 0, /* Allow both opc.ws:// (unencrypted) and opc.wss:// (TLS) */
    UA_WEBSOCKET_ENCRYPTION_REQUIRED = 1, /* Allow only opc.wss:// (TLS); reject opc.ws:// */
    UA_WEBSOCKET_ENCRYPTION_DISABLED = 2  /* Allow only opc.ws:// (unencrypted); reject opc.wss:// */
} UA_WebSocketEncryptionMode;

struct UA_ServerConfig {
    void *context; /* Used to attach custom data to a server config. This can
                    * then be retrieved e.g. in a callback that forwards a
                    * pointer to the server. */
    UA_Logger *logging; /* Plugin for log output */

    /* Server Description
     * ~~~~~~~~~~~~~~~~~~
     * The ApplicationUri in the ApplicationDescription must match the URI in the
     * certificate.
     * The applicationType is not just descriptive, it changes the actual
     * functionality of the server. The RegisterServer service is available only
     * if the server is a DiscoveryServer and the applicationType is set to the
     * appropriate value.*/
    UA_BuildInfo buildInfo;
    UA_ApplicationDescription applicationDescription;

    /* Profile URIs advertised in ServerCapabilities.ServerProfileArray. Declare
     * only the Server Profiles and Facets that the server fully supports in its
     * current configuration. The list is empty by default, and the server logs
     * a warning at startup when it advertises an empty list. Empty entries are
     * rejected.
     *
     * The config owns the array and its strings: allocate them with
     * UA_Array_copy, UA_ServerConfig_clear frees them. Change the list only
     * while the server is stopped. A nonempty list is written to the node on
     * creation and before every startup, which fails if the node cannot take
     * it. An empty list does not touch a read-only value source, nor (with
     * MINIMAL or NONE namespace zero) a node supplied by the application or an
     * external nodestore. */
    size_t serverProfileArraySize;
    UA_String *serverProfileArray;

    /* Server Lifecycle
     * ~~~~~~~~~~~~~~~~
     * Delay in ms from the shutdown signal (ctrl-c) until the actual shutdown.
     * Clients need to be able to get a notification ahead of time. */
    UA_Double shutdownDelay;

    /* If an asynchronous server shutdown is used, this callback notifies about
     * the current lifecycle state (notably the STOPPING -> STOPPED
     * transition). */
    void (*notifyLifecycleState)(UA_Server *server, UA_LifecycleState state);

    /* Rule Handling
     * ~~~~~~~~~~~~~
     * Override the handling of standard-defined behavior. These settings are
     * used to balance the following contradicting requirements:
     *
     * - Strict conformance with the standard (for certification).
     * - Ensure interoperability with old/non-conforming implementations
     *   encountered in the wild.
     *
     * The defaults are set for compatibility with the largest number of OPC UA
     * vendors (with log warnings activated). Cf. Postel's Law "be conservative
     * in what you send, be liberal in what you accept".
     *
     * See the section :ref:`rule-handling` for the possible settings. */

    /* Verify that the server sends a timestamp in the request header */
    UA_RuleHandling verifyRequestTimestamp;

    /* Variables (that don't have a DataType of BaseDataType) must not have an
     * empty variant value. The default behaviour is to auto-create a matching
     * zeroed-out value for empty VariableNodes when they are added. */
    UA_RuleHandling allowEmptyVariables;

    /* Methods shall be the target of at least one HasComponent reference from
     * an Object or ObjectType. Some legacy NodeSets contain detached Methods.
     * DEFAULT and WARN log and accept them, ABORT rejects them and ACCEPT
     * accepts them silently. */
    UA_RuleHandling allowUnattachedMethods;

    UA_RuleHandling allowAllCertificateUris;

    /* Verify that client ApplicationInstanceCertificates and X509IdentityTokens
     * permit clientAuth. For RSA application certificates the EKU extension is
     * mandatory. For ECC application certificates and user certificates it is
     * optional, but must permit clientAuth when present. ABORT rejects invalid
     * usage, DEFAULT and WARN log and continue, and ACCEPT continues silently. */
    UA_RuleHandling certificateEkuRule;

    /* Custom Data Types
     * ~~~~~~~~~~~~~~~~~
     * The following is a linked list of arrays with custom data types. All data
     * types that are accessible from here are automatically considered for the
     * decoding of received messages. Custom data types are not cleaned up
     * together with the configuration. So it is possible to allocate them on
     * ROM.
     *
     * See the section on :ref:`generic-types`. Examples for working with custom
     * data types are provided in ``/examples/custom_datatype/``. */
    UA_DataTypeArray *customDataTypes;

    /* EventLoop
     * ~~~~~~~~~
     * A shared EventLoop must be external to every client and server using it.
     * Otherwise, one of them can stop or delete it while others still use it.
     * The application owns the shared EventLoop's lifetime. */
    UA_EventLoop *eventLoop;
    UA_Boolean externalEventLoop; /* Do not stop or delete the EventLoop */

    /* Application Notification
     * ~~~~~~~~~~~~~~~~~~~~~~~~
     * The notification callbacks can be NULL. The global callback receives all
     * notifications. The specialized callbacks receive only the subset
     * indicated by their name. */
    UA_ServerNotificationCallback globalNotificationCallback;
    UA_ServerNotificationCallback lifecycleNotificationCallback;
    UA_ServerNotificationCallback secureChannelNotificationCallback;
    UA_ServerNotificationCallback sessionNotificationCallback;
    UA_ServerNotificationCallback serviceNotificationCallback;
    UA_ServerNotificationCallback subscriptionNotificationCallback;
    UA_ServerNotificationCallback discoveryNotificationCallback;
#ifdef UA_ENABLE_AUDITING
    UA_ServerNotificationCallback auditNotificationCallback;
#endif

    /* Networking
     * ~~~~~~~~~~
     * The `serverUrls` array contains the server URLs like
     * `opc.tcp://my-server:4840`, `opc.wss://localhost:443` or
     * `opc.https://localhost:443/ua`. The non-standard `opc.ws` and
     * `opc.http` schemes can be enabled explicitly for testing. The URLs are
     * used both for discovery and to set up the server sockets based on the
     * defined hostnames, ports and WebSocket paths.
     *
     * - If the list is empty: Listen on all network interfaces with TCP port 4840.
     * - If the hostname of a URL is empty: Use the define protocol and port and
     *   listen on all interfaces. */
    UA_String *serverUrls;
    size_t serverUrlsSize;

    /* The following settings are specific to OPC UA with TCP transport. */
    UA_Boolean tcpEnabled;    /* Enable the TCP listener (default: true) */
    UA_UInt32 tcpBufSize;    /* Max length of sent and received chunks (packets)
                              * (default: 64kB) */
    UA_UInt32 tcpMaxMsgSize; /* Max length of messages
                              * (default: 0 -> unbounded) */
    UA_UInt32 tcpMaxChunks;  /* Max number of chunks per message
                              * (default: 0 -> unbounded) */
    UA_Boolean tcpReuseAddr;

    /* The following settings are specific to OPC UA Binary over WebSockets.
     * The transport is opt-in and controlled via webSocketEnabled (default: false).
     * TLS credentials protect opc.wss:// endpoints independently of OPC UA SecurityPolicies. */
    UA_Boolean webSocketEnabled; /* Enable the WebSocket listener (default: false) */
    UA_Boolean webSocketAllowUnencrypted; /* Allow non-standard unencrypted opc.ws:// endpoints (default: false) */
    UA_WebSocketEncryptionMode webSocketEncryptionMode; /* Encryption requirement (default: UA_WEBSOCKET_ENCRYPTION_OPTIONAL) */
    UA_UInt32 webSocketBufSize;    /* Max length of sent and received chunks
                                    * (default: 64kB) */
    UA_UInt32 webSocketMaxMsgSize; /* Max length of messages
                                    * (default: 0 -> unbounded) */
    UA_UInt32 webSocketMaxChunks;  /* Max number of chunks per message
                                    * (default: 0 -> unbounded) */
    UA_UInt32 webSocketMaxQueueSize; /* Max bytes queued for a slow WebSocket
                                      * peer (default: 16 * webSocketBufSize) */

    UA_Boolean httpEnabled; /* Default: false */
    /* Allow the non-standard, unencrypted opc.http scheme. This removes
     * transport confidentiality and is intended for testing only. Passwords
     * still require an encrypted UserTokenPolicy unless
     * allowNonePolicyPassword is enabled separately. */
    UA_Boolean httpAllowUnencrypted; /* Default: false */

    /* OPC UA services over HTTP(S) (Part 6, 7.4 defines HTTPS). Unlike
     * opc.wss, service structures are encoded directly in the request and
     * response body. The opc.http scheme is an open62541 extension. */
    UA_UInt32 httpMaxMsgSize;       /* Default: 0 -> unbounded */
    UA_UInt32 httpMaxDecompressedMsgSize; /* Expanded request-body limit.
                                           * Default: 0 -> 64 MiB */
    UA_UInt16 httpTimeout;          /* Request timeout in seconds (default: 60) */
    /* Bind address for HTTP(S) listeners. A null String uses the hostname from
     * the corresponding ServerUrl. An explicitly set empty String
     * listens on all interfaces without changing the advertised hostname. */
    UA_String httpListenAddress;

    /* Security and Encryption
     * ~~~~~~~~~~~~~~~~~~~~~~~ */
    size_t securityPoliciesSize;
    UA_SecurityPolicy* securityPolicies;

    /* Endpoints with combinations of SecurityPolicy and SecurityMode. If the
     * UserIdentityToken array of the Endpoint is not set, then it will be
     * filled by the server for all UserTokenPolicies that are configured in the
     * AccessControl plugin. */
    size_t endpointsSize;
    UA_EndpointDescription *endpoints;

    /* Only allow the following discovery services to be executed on a
     * SecureChannel with SecurityPolicyNone: GetEndpointsRequest,
     * FindServersRequest and FindServersOnNetworkRequest.
     *
     * Only enable this option if there is no endpoint with SecurityPolicy#None
     * in the endpoints list. The SecurityPolicy#None must be present in the
     * securityPolicies list. */
    UA_Boolean securityPolicyNoneDiscoveryOnly;

    /* Allow clients without encryption support to connect with username and password.
     * This requires to transmit the password in plain text over the network which is
     * why this option is disabled by default.
     * Make sure you really need this before enabling plain text passwords. */
    UA_Boolean allowNonePolicyPassword;

    /* Different sets of certificates are trusted for SecureChannel / Session.
     * They correspond to the CertificateGroups "DefaultApplicationGroup" and
     * "DefaultUserTokenGroup" from Part 12.
     *
     * If the client authenticates with an X509IdentityToken (ActivateSession
     * Service), then this certificate is validated with the sessionPKI before
     * forwarding the token to the AccessControl plugin. */
    UA_CertificateGroup secureChannelPKI;
    UA_CertificateGroup sessionPKI;

    /* See the AccessControl Plugin API */
    UA_AccessControl accessControl;

    /* Nodes and Node Lifecycle
     * ~~~~~~~~~~~~~~~~~~~~~~~~
     * See the section for :ref:`node lifecycle handling<node-lifecycle>`. */
    UA_Nodestore *nodestore;
    UA_GlobalNodeLifecycle *nodeLifecycle;

    /* Copy the HasModellingRule reference in instances from the type
     * definition in UA_Server_addObjectNode and UA_Server_addVariableNode.
     *
     * Part 3 - 6.4.4: [...] it is not required that newly created or referenced
     * instances based on InstanceDeclarations have a ModellingRule, however, it
     * is allowed that they have any ModellingRule independent of the
     * ModellingRule of their InstanceDeclaration */
    UA_Boolean modellingRulesOnInstances;

    /* Copy Method instance declarations into each Object instance instead of
     * adding a reference to the Method on the ObjectType. Default is false. */
    UA_Boolean copyMethodsOnInstances;

    /* Limits
     * ~~~~~~ */
    /* Limits for SecureChannels */
    UA_UInt16 maxSecureChannels; /* 0 => unlimited */
    UA_UInt32 maxSecurityTokenLifetime; /* in ms */

    /* Limits for Sessions */
    UA_UInt16 maxSessions; /* 0 => unlimited */
    UA_Double maxSessionTimeout; /* in ms */

    /* Operation limits */
    UA_UInt32 maxNodesPerRead;
    UA_UInt32 maxNodesPerWrite;
    UA_UInt32 maxNodesPerMethodCall;
    UA_UInt32 maxNodesPerBrowse;
    UA_UInt32 maxNodesPerRegisterNodes;
    UA_UInt32 maxNodesPerTranslateBrowsePathsToNodeIds;
    UA_UInt32 maxNodesPerNodeManagement;
    UA_UInt32 maxMonitoredItemsPerCall;

    /* Limits for Requests */
    UA_UInt32 maxReferencesPerNode;

    /* Reverse Connect
     * ~~~~~~~~~~~~~~~ */
    UA_UInt32 reverseReconnectInterval; /* Default is 15000 ms */

    /* Async Operations
     * ~~~~~~~~~~~~~~~~
     * See the section for :ref:`async operations<async-operations>`. */
    UA_Double asyncOperationTimeout; /* Service requests only, in ms; 0 disables.
                                     * Local requests use their timeout argument. */
    size_t maxAsyncOperationQueueSize; /* Admission limit; 0 => unlimited.
                                       * Canceled operations count until their setter call.
                                       * Not a hard limit on retained memory. */

    /* Optional cancellation notification. See Async Operations for the out
     * pointer, notification timing and completion rules. */
    void (*asyncOperationCancelCallback)(UA_Server *server, const void *out);

#ifdef UA_ENABLE_ENCRYPTION
    /* Limits for TrustList */
    UA_UInt32 maxTrustListSize; /* in bytes, 0 => unlimited */
    UA_UInt32 maxRejectedListSize; /* 0 => unlimited */
#endif

    /* Discovery
     * ~~~~~~~~~ */
    /* Bitmask of the UA_SERVERCAPABILITY_* constants. At startup, the
     * capabilities that are announced are derived from this bitmask and the
     * ApplicationType (Part 12, 7.10.14). */
    UA_UInt64 serverCapabilities;

    /* Enable registration and discovery of other servers through the
     * RegisterServer and FindServers services. */
    UA_Boolean registeredServersEnabled;

    /* Timeout in seconds when to automatically remove a registered server from
     * the list, if it doesn't re-register within the given time frame. A value
     * of 0 disables automatic removal. Default is 60 Minutes (60*60). Must be
     * greater than 10 seconds; expiration is not an exact deadline. Removal
     * based on the semaphore file is independent of this timeout. */
    UA_UInt32 registeredServerCleanupTimeout;

    /* Enable ServerOnNetwork records and the FindServersOnNetwork service.
     * Use an mDNS driver to discover other servers on the network.
     * If registeredServersEnabled is also set, every registered
     * server gets a ServerOnNetwork entry under its mDNS name (the
     * mdnsServerName from RegisterServer2 or else the first ServerName). See
     * announceRegisteredServers for the announcement of these entries. */
    UA_Boolean serversOnNetworkEnabled;

    /* Announce the ServerOnNetwork entries of locally registered servers on the
     * network. The entries are created and returned by FindServersOnNetwork
     * also without this. An attached mDNS driver with the 0:announce parameter
     * announces them. Default is true, as an LDS-ME announces all applications
     * that it knows about (OPC 10000-12, 5.1). */
    UA_Boolean announceRegisteredServers;

    /* Subscriptions
     * ~~~~~~~~~~~~~ */
    UA_Boolean subscriptionsEnabled;
#ifdef UA_ENABLE_SUBSCRIPTIONS
    /* Limits for Subscriptions */
    UA_UInt32 maxSubscriptions; /* 0 => unlimited */
    UA_UInt32 maxSubscriptionsPerSession; /* 0 => unlimited */
    UA_DurationRange publishingIntervalLimits; /* in ms (must not be less than 5) */
    UA_UInt32Range lifeTimeCountLimits;
    UA_UInt32Range keepAliveCountLimits;
    UA_UInt32 maxNotificationsPerPublish;
    UA_Boolean enableRetransmissionQueue;
    UA_UInt32 maxRetransmissionQueueSize; /* 0 -> unlimited size */
# ifdef UA_ENABLE_SUBSCRIPTIONS_EVENTS
    UA_UInt32 maxEventsPerNode; /* 0 -> unlimited size */
# endif

    /* Limits for MonitoredItems */
    UA_UInt32 maxMonitoredItems; /* 0 => unlimited */
    UA_UInt32 maxMonitoredItemsPerSubscription; /* 0 => unlimited */
    UA_DurationRange samplingIntervalLimits; /* in ms (must not be less than 5) */
    UA_UInt32Range queueSizeLimits; /* Negotiated with the client */

    /* Limits for PublishRequests */
    UA_UInt32 maxPublishReqPerSession;

    /* Register MonitoredItem in Userland.
     * Deprecated now. Use the ServerNotificationCallback mechanism with
     * UA_APPLICATIONNOTIFICATIONTYPE_MONITOREDITEM for the same feature.
    void (*monitoredItemRegisterCallback)(UA_Server *server,
                                          const UA_NodeId *sessionId,
                                          void *sessionContext,
                                          const UA_NodeId *nodeId,
                                          void *nodeContext,
                                          UA_UInt32 attibuteId,
                                          UA_Boolean removed);
    */
#endif

    /* PubSub
     * ~~~~~~ */
#ifdef UA_ENABLE_PUBSUB
    UA_Boolean pubsubEnabled;
    UA_PubSubConfiguration pubSubConfig;
#endif

    /* Auditing
     * ~~~~~~~~
     * Drops audit events into the auditNotificationCallback and generates
     * the corresponding Audit Events (if Events are enabled). */
    UA_Boolean auditingEnabled;
#ifdef UA_ENABLE_AUDITING
    UA_Boolean auditWriteUpdateEnabled;  /* Mind the runtime overhead */
    UA_Boolean auditMethodUpdateEnabled; /* Synchronous calls only; mind the overhead */
#endif

    /* Historical Access
     * ~~~~~~~~~~~~~~~~~ */
    UA_Boolean historizingEnabled;
#ifdef UA_ENABLE_HISTORIZING
    UA_HistoryDatabase historyDatabase;

    UA_Boolean accessHistoryDataCapability;
    UA_UInt32  maxReturnDataValues; /* 0 -> unlimited size */

    UA_Boolean accessHistoryEventsCapability;
    UA_UInt32  maxReturnEventValues; /* 0 -> unlimited size */

    UA_Boolean insertDataCapability;
    UA_Boolean insertEventCapability;
    UA_Boolean insertAnnotationsCapability;

    UA_Boolean replaceDataCapability;
    UA_Boolean replaceEventCapability;

    UA_Boolean updateDataCapability;
    UA_Boolean updateEventCapability;

    UA_Boolean deleteRawCapability;
    UA_Boolean deleteEventCapability;
    UA_Boolean deleteAtTimeDataCapability;
#endif

    /* Certificate Password Callback
     * ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
#ifdef UA_ENABLE_ENCRYPTION
    /* If the private key is in PEM format and password protected, this callback
     * is called during initialization to get the password to decrypt the
     * private key. The memory containing the password is freed by the client
     * after use. The callback should be set early, other parts of the client
     * config setup may depend on it. */
    UA_StatusCode (*privateKeyPasswordCallback)(UA_ServerConfig *sc,
                                                UA_ByteString *password);
#endif

#ifdef UA_ENABLE_RBAC
    /* Initial Role-Permission Presets
     * ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
     * Array of initial role-permission presets. Each entry is a set of
     * UA_RolePermission mappings that define which roles get which
     * permissions on nodes that reference this preset.
     *
     * Presets cannot be deleted during runtime and their indices remain stable
     * throughout the server's lifetime. Custom nodestores can rely on these
     * indices when assigning permissions to nodes.
     *
     * Additional role-permission sets can be assigned at runtime through
     * UA_Server_setNodeRolePermissions. */
    size_t rolePermissionPresetsSize;
    UA_RolePermissionSet *rolePermissionPresets;

    /* Initial Role Definitions
     * ~~~~~~~~~~~~~~~~~~~~~~~~
     * Configured roles are **protected**: they cannot be removed at runtime
     * via UA_Server_removeRole.
     *
     * Additional roles can be added at runtime through UA_Server_addRole.
     * Runtime-added roles can be removed via UA_Server_removeRole. */
    size_t rolesSize;
    UA_Role *roles;

    /* If true, all permissions are granted regardless of roles.
     * WARNING: Effectively disables authorization. Use for testing only. */
    UA_Boolean allPermissionsForAnonymous;
#endif
};

void UA_EXPORT
UA_ServerConfig_clear(UA_ServerConfig *config);

UA_DEPRECATED static UA_INLINE void
UA_ServerConfig_clean(UA_ServerConfig *config) {
    UA_ServerConfig_clear(config);
}

/* Adds certificates and Certificate Revocation Lists (CRLs) to a specific
 * certificate group on the server.
 *
 * @param server The server object
 * @param certificateGroupId The NodeId of the certificate group where
 *        certificates will be added
 * @param certificates The certificates to be added
 * @param certificatesSize The number of certificates
 * @param crls The associated CRLs for the certificates, required when adding
 *        issuer certificates
 * @param crlsSize The number of CRLs
 * @param isTrusted Indicates whether the certificates should be added to the
 *        trusted list or the issuer list
 * @param appendCertificates Indicates whether the certificates should be added
 *        to the list or replace the existing list
 * @return ``UA_STATUSCODE_GOOD`` on success, ``UA_STATUSCODE_BADNOTSUPPORTED``
 *         if the certificate group has no TrustList (e.g.
 *         UA_CertificateGroup_AcceptAll) */
UA_StatusCode UA_EXPORT
UA_Server_addCertificates(UA_Server *server,
                          const UA_NodeId certificateGroupId,
                          UA_ByteString *certificates,
                          size_t certificatesSize,
                          UA_ByteString *crls,
                          size_t crlsSize,
                          const UA_Boolean isTrusted,
                          const UA_Boolean appendCertificates);

/* Removes certificates from a specific certificate group on the server. The
 * corresponding CRLs are removed automatically.
 *
 * @param server The server object
 * @param certificateGroupId The NodeId of the certificate group from which
 *        certificates will be removed
 * @param certificates The certificates to be removed
 * @param certificatesSize The number of certificates
 * @param isTrusted Indicates whether the certificates are being removed from
 *        the trusted list or the issuer list
 * @return ``UA_STATUSCODE_GOOD`` on success, ``UA_STATUSCODE_BADNOTSUPPORTED``
 *         if the certificate group has no TrustList (e.g.
 *         UA_CertificateGroup_AcceptAll) */
UA_StatusCode UA_EXPORT
UA_Server_removeCertificates(UA_Server *server,
                             const UA_NodeId certificateGroupId,
                             UA_ByteString *certificates,
                             size_t certificatesSize,
                             const UA_Boolean isTrusted);

/**
 * RBAC API
 * ~~~~~~~~
 */

#ifdef UA_ENABLE_RBAC

/**
 * Node Role-Permission Management
 * ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
 * Functions for managing role permissions on individual nodes. */

/* Set role permissions for a node.
 *
 * Assigns the given set of role-permission mappings to the specified node.
 *
 * @param server The server instance
 * @param nodeId The NodeId of the node
 * @param rolePermissionsSize Number of role-permission entries
 * @param rolePermissions Array of role-permission mappings
 * @param recursive If true, also set for all hierarchically referenced
 *        child nodes
 * @param options Reserved for future use (e.g. to restrict the reference
 *        type for recursive traversal). Pass NULL for now.
 * @return UA_STATUSCODE_GOOD on success */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_setNodeRolePermissions(UA_Server *server,
                                 const UA_NodeId nodeId,
                                 size_t rolePermissionsSize,
                                 const UA_RolePermission *rolePermissions,
                                 UA_Boolean recursive,
                                 const UA_KeyValueMap *options);

/* Get the role permissions of a node.
 *
 * Returns a copy of the role-permission mappings currently assigned to
 * the node. The output array and its entries are allocated and must be
 * freed by the caller.
 *
 * If the node has no specific role permissions assigned, the output size
 * is set to 0 and the output pointer to NULL.
 *
 * @param server The server instance
 * @param nodeId The NodeId of the node
 * @param rolePermissionsSize Output: number of entries
 * @param rolePermissions Output: deep-copy array of role-permission mappings
 * @return UA_STATUSCODE_GOOD on success */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_getNodeRolePermissions(UA_Server *server,
                                 const UA_NodeId nodeId,
                                 size_t *rolePermissionsSize,
                                 UA_RolePermission **rolePermissions);

/* Remove role permissions from a node.
 *
 * Resets the node to have no specific role permissions. Default access
 * control behavior then applies.
 *
 * @param server The server instance
 * @param nodeId The NodeId of the node
 * @param recursive If true, also remove from all hierarchically referenced
 *        child nodes
 * @return UA_STATUSCODE_GOOD on success */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_removeNodeRolePermissions(UA_Server *server,
                                    const UA_NodeId nodeId,
                                    UA_Boolean recursive);

/**
 * Role Management
 * ^^^^^^^^^^^^^^^
 * Functions for managing the server's role registry. Roles define which
 * sessions get which access rights. Config-provided roles are protected
 * and cannot be removed at runtime. */

/* Add a role to the server's role registry.
 *
 * The role's BrowseName (roleName) is the primary unique identifier,
 * per OPC UA Part 18 v1.05 §4.2.2 (AddRole: "The BrowseName shall be
 * unique within the RoleSet Object"). A role with the same roleName or
 * roleId must not already exist.
 *
 * If role->roleId is null, the server auto-assigns a random numeric
 * NodeId in namespace 0. To control the namespace or identifier, set
 * role->roleId before calling.
 *
 * @param server The server instance
 * @param role The role definition to add (deep-copied)
 * @param outRoleNodeId Output: the assigned NodeId (deep copy). May be NULL.
 * @return UA_STATUSCODE_GOOD on success,
 *         UA_STATUSCODE_BADALREADYEXISTS if a role with the same
 *         roleName or roleId already exists */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_addRole(UA_Server *server, const UA_Role *role,
                  UA_NodeId *outRoleNodeId);

/* Remove a role from the server's role registry.
 *
 * Config-provided (protected) roles cannot be removed.
 *
 * @param server The server instance
 * @param roleName The BrowseName (QualifiedName) of the role to remove
 * @return UA_STATUSCODE_GOOD on success,
 *         UA_STATUSCODE_BADUSERACCESSDENIED if the role is protected,
 *         UA_STATUSCODE_BADNOTFOUND if the role does not exist */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_removeRole(UA_Server *server,
                     const UA_QualifiedName roleName);

/* Get a copy of a role by its BrowseName.
 *
 * @param server The server instance
 * @param roleName The BrowseName (QualifiedName) of the role
 * @param outRole Output: deep copy of the role (caller must clear)
 * @return UA_STATUSCODE_GOOD on success,
 *         UA_STATUSCODE_BADNOTFOUND if the role does not exist */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_getRole(UA_Server *server,
                  const UA_QualifiedName roleName,
                  UA_Role *outRole);

/* Get a copy of a role by its NodeId.
 *
 * @param server The server instance
 * @param roleId The NodeId of the role
 * @param outRole Output: deep copy of the role (caller must clear)
 * @return UA_STATUSCODE_GOOD on success,
 *         UA_STATUSCODE_BADNOTFOUND if the role does not exist */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_getRoleById(UA_Server *server, UA_NodeId roleId,
                      UA_Role *outRole);

/* Get the BrowseNames of all registered roles.
 *
 * @param server The server instance
 * @param rolesSize Output: number of roles
 * @param roleNames Output: array of role BrowseNames (caller must
 *        clear each entry and free the array)
 * @return UA_STATUSCODE_GOOD on success */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_getRoles(UA_Server *server, size_t *rolesSize,
                   UA_QualifiedName **roleNames);

/* Update a role in the server's role registry.
 *
 * The existing role is matched by roleId, roleName (QualifiedName) or
 * both. At least one must be set. If both are provided they must
 * identify the same role. Replaces all mutable fields (identityMappingRules,
 * applications, endpoints and their exclude flags) with deep copies
 * from the provided role. The roleId and roleName of the stored role
 * are not changed.
 *
 * Anonymous and AuthenticatedUser are well-known roles defined by the
 * OPC UA specification and cannot be modified.
 *
 * @param server The server instance
 * @param role The role with updated fields
 * @return UA_STATUSCODE_GOOD on success,
 *         UA_STATUSCODE_BADINVALIDARGUMENT if neither roleId nor
 *         roleName is set,
 *         UA_STATUSCODE_BADNOTFOUND if no matching role exists,
 *         UA_STATUSCODE_BADUSERACCESSDENIED if the matched role is
 *         Anonymous or AuthenticatedUser */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_updateRole(UA_Server *server, const UA_Role *role);

/**
 * Session Role Management
 * ^^^^^^^^^^^^^^^^^^^^^^^
 * Session roles are managed via the generic session attribute API using the
 * key ``UA_QUALIFIEDNAME(0, "roles")``. The value is a ``UA_NodeId[]``
 * array of the roles assigned to the session.
 *
 * All role NodeIds are validated against the server's role registry on write.
 *
 * **Set roles:**
 *
 * .. code-block:: c
 *
 *    UA_NodeId roles[2] = { role1Id, role2Id };
 *    UA_Variant v;
 *    UA_Variant_setArray(&v, roles, 2, &UA_TYPES[UA_TYPES_NODEID]);
 *    UA_Server_setSessionAttribute(server, &sessionId,
 *                                  UA_QUALIFIEDNAME(0, "roles"), &v);
 *
 * **Get roles (deep copy):**
 *
 * .. code-block:: c
 *
 *    UA_Variant out;
 *    UA_Server_getSessionAttributeCopy(server, &sessionId,
 *                                      UA_QUALIFIEDNAME(0, "roles"), &out);
 *    UA_NodeId *roles = (UA_NodeId *)out.data;
 *    size_t count = out.arrayLength;
 *    // ... use roles ...
 *    UA_Variant_clear(&out);
 *
 * **Clear roles:**
 *
 * .. code-block:: c
 *
 *    UA_Server_deleteSessionAttribute(server, &sessionId,
 *                                     UA_QUALIFIEDNAME(0, "roles")); */

/* Convenience: Get role QualifiedNames assigned to a session.
 * Returns a deep copy of the role names. Free the result with
 * UA_Array_delete(roleNames, count, &UA_TYPES[UA_TYPES_QUALIFIEDNAME]).
 *
 * @param server The server instance
 * @param sessionId The session to query
 * @param outSize Output: number of roles
 * @param outRoleNames Output: deep-copy array of QualifiedNames
 * @return UA_STATUSCODE_GOOD on success */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_getSessionRoleNames(UA_Server *server, const UA_NodeId sessionId,
                              size_t *outSize, UA_QualifiedName **outRoleNames);

/* Convenience bitmask: all permission bits set */
#define UA_PERMISSIONTYPE_ALL ((UA_PermissionType)0xFFFFFFFF)

/**
 * Per-Role Node Permission Management
 * ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
 * Functions that add or remove permissions for a specific role on a node.
 * Unlike setNodeRolePermissions (which replaces the entire set), these
 * functions modify individual role entries within the node's permission
 * configuration. */

/* Add role permissions to a node for a specific role.
 *
 * @param server The server instance
 * @param nodeId The node to modify
 * @param roleId The role to add permissions for
 * @param permissions Permission bitmask to set
 * @param overwriteExisting If true, replace the role's existing permission
 *        bitmask entirely; if false, OR (merge) the new bits into the
 *        existing bitmask
 * @param recursive If true, apply recursively to child nodes
 * @return UA_STATUSCODE_GOOD on success */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_addRolePermissions(UA_Server *server, const UA_NodeId nodeId,
                             const UA_NodeId roleId,
                             UA_PermissionType permissions,
                             UA_Boolean overwriteExisting,
                             UA_Boolean recursive);

/* Remove role permissions from a node for a specific role.
 *
 * @param server The server instance
 * @param nodeId The node to modify
 * @param roleId The role to remove permissions for
 * @param permissions Permission bitmask to clear
 * @param recursive If true, apply recursively to child nodes
 * @return UA_STATUSCODE_GOOD on success */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_removeRolePermissions(UA_Server *server, const UA_NodeId nodeId,
                                const UA_NodeId roleId,
                                UA_PermissionType permissions,
                                UA_Boolean recursive);

/**
 * Namespace Default Role Permissions
 * ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Per OPC UA Part 5: if a node has no explicit RolePermissions,
 * the DefaultRolePermissions from the NamespaceMetadata apply.
 *
 * Permission resolution order:
 *  1. Explicit node RolePermissions (set via addRolePermissions)
 *  2. Namespace default RolePermissions (set via this API) */

/* Set default role permissions for a namespace.
 * Overwrites any previously set defaults for the given namespace.
 *
 * @param server The server instance
 * @param namespaceIndex The namespace index
 * @param entriesSize Number of role-permission entries
 * @param entries Array of role-permission entries (deep-copied)
 * @return UA_STATUSCODE_GOOD on success */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_setNamespaceDefaultRolePermissions(UA_Server *server,
                                             UA_UInt16 namespaceIndex,
                                             size_t entriesSize,
                                             const UA_RolePermission *entries);

/* Get default role permissions for a namespace.
 * Returns a deep copy. The caller must free each entry's roleId
 * with UA_NodeId_clear and the array with UA_free.
 *
 * @param server The server instance
 * @param namespaceIndex The namespace index
 * @param entriesSize Output: number of entries
 * @param entries Output: deep-copied array (caller must free)
 * @return UA_STATUSCODE_GOOD on success */
UA_StatusCode UA_EXPORT UA_THREADSAFE
UA_Server_getNamespaceDefaultRolePermissions(UA_Server *server,
                                             UA_UInt16 namespaceIndex,
                                             size_t *entriesSize,
                                             UA_RolePermission **entries);

#endif /* UA_ENABLE_RBAC */

/**
 * .. _server-json-config:
 *
 * Configuration from File
 * -----------------------
 *
 * The server can be configured from JSON5-formatted content stored in a
 * ``UA_ByteString``.
 *
 * The example files ``examples/json_config/server_json_config.json5`` and
 * ``examples/server_json_config.c`` document the intended workflow and the
 * currently supported keys. They cover the common runtime limits as well as
 * optional blocks for discovery, subscriptions, historizing, PubSub and
 * security policy configuration. TCP is enabled by default. WebSockets and
 * OPC UA services over HTTPS are disabled by default. When ``UA_ENABLE_LWS``
 * is compiled in, configure them with ``webSocketEnabled`` / ``webSocket`` and
 * ``httpEnabled`` / ``http`` respectively.
 *
 * The optional ``serverProfileArray`` property is an array of profile URI
 * strings. It defaults to an empty list; ``[]`` clears any preceding declaration.
 *
 * The following functions require JSON encoding support
 * (``UA_ENABLE_JSON_ENCODING``). */

#ifdef UA_ENABLE_JSON_ENCODING

/* Loads the server configuration from a Json5 file into the server.
 *
 * @param jsonConfig The configuration in json5 format.
 */
UA_EXPORT UA_Server *
UA_Server_newFromFile(const UA_ByteString jsonConfig);

/* Loads a server configuration from a file.  The passed server configuration
 * is cleared.  Memory will be allocated for fields in config.
 *
 * @param config The server configuration.
 * @param jsonConfig The configuration in json5 format.
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_loadFromFile(UA_ServerConfig *config, const UA_ByteString jsonConfig);

#endif /* UA_ENABLE_JSON_ENCODING */

_UA_END_DECLS

#ifdef UA_ENABLE_PUBSUB
#endif


/**** amalgamated original file "/include/open62541/driver/alarms_conditions.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 */



/**
 * Alarms & Conditions Driver (Experimental)
 * -----------------------------------------
 *
 * OPC UA Alarms & Conditions model process states that need operator
 * attention: limit violations, abnormal device states, certificate expiry, and
 * similar situations. Unlike plain events, conditions are stateful. They can
 * remain active, be acknowledged or confirmed, carry comments, and be
 * refreshed for clients that reconnect or subscribe later.
 *
 * The central concept is the Condition instance. A Condition is an Object of a
 * ConditionType, such as OffNormalAlarmType or ExclusiveLimitAlarmType. It is
 * associated with a Condition Source, the node whose state is represented by
 * the Condition. The source is connected to the event hierarchy with
 * HasEventSource so clients can discover and subscribe to relevant alarms.
 *
 * Conditions expose standardized fields such as EnabledState, ActiveState,
 * AckedState, ConfirmedState, Severity, Message, Retain, and SourceNode. These
 * fields describe the current alarm state and are also copied into emitted
 * condition events. Retain marks conditions that are still relevant to a
 * client. Acknowledgement and confirmation model operator interaction.
 *
 * This driver provides the server-side bookkeeping for Conditions, retained
 * EventIds, refresh handling, state callbacks, and helper functions to create,
 * update, trigger, and delete Conditions. Create the driver with
 * UA_AlarmsConditionsDriver() and attach it to a server with
 * UA_Server_addDriver(). Only one Alarms & Conditions driver instance can be
 * attached to a server.
 *
 * Locking: The driver has no lock of its own. Its method and write callbacks,
 * and the application callbacks they call, run with the server lock held. The
 * lock is recursive, so the callbacks can use the server API. The driver
 * functions below are not thread-safe. With multithreading, call them from the
 * server's thread (for example from a timer or a callback), not concurrently
 * from another thread.
 *
 * Enable and Retain: Disabling a condition sets Retain to false (Part 9,
 * 5.5.2). Enabling it does not set Retain again, because only the application
 * can evaluate whether the condition still needs attention. Until Retain is
 * true again, Acknowledge, Confirm and AddComment return Bad_ConditionDisabled
 * and ConditionRefresh skips the condition. Set Retain in the
 * UA_ENTERING_ENABLEDSTATE callback, which runs before the event of the
 * transition is triggered. */

#if defined(UA_ENABLE_SUBSCRIPTIONS_EVENTS) && defined(UA_GENERATED_NAMESPACE_ZERO_FULL)

_UA_BEGIN_DECLS

typedef struct UA_AlarmConditionsDriver UA_AlarmConditionsDriver;

typedef enum UA_TwoStateVariableCallbackType {
    UA_ENTERING_ENABLEDSTATE,
    UA_ENTERING_ACKEDSTATE,
    UA_ENTERING_CONFIRMEDSTATE,
    UA_ENTERING_ACTIVESTATE
} UA_TwoStateVariableCallbackType;

/* User-defined callback for changes of TwoStateVariable fields. */
typedef UA_StatusCode
(*UA_TwoStateVariableChangeCallback)(UA_Server *server,
                                     const UA_NodeId *condition);

struct UA_AlarmConditionsDriver {
    UA_Driver drv; /* Must be the first member */

    /* Create a condition instance.
     *
     * The conditionType must be a subtype of ConditionType. If the condition
     * source has no inverse HasEventSource reference, a HasEventSource
     * reference from the Server object to the source is created. Pass a
     * hierarchical reference type to expose the condition below its source in
     * the address space. Pass UA_NODEID_NULL to keep the condition unexposed.
     *
     * @param driver The Alarms & Conditions driver
     * @param conditionId The requested Condition Object NodeId. Passing
     *        UA_NODEID_NUMERIC(X,0) selects an unused NodeId in namespace X.
     *        Passing UA_NODEID_NULL selects an unused NodeId in namespace 0.
     * @param conditionType The ConditionType node
     * @param conditionName The condition name
     * @param conditionSource The Condition Source node
     * @param hierarchialReferenceType The hierarchical ReferenceType between
     *        the condition source and the condition
     * @param outConditionId The created Condition node
     * @return The StatusCode of the operation */
    UA_StatusCode (*createCondition)(UA_AlarmConditionsDriver *driver,
                                     const UA_NodeId conditionId,
                                     const UA_NodeId conditionType,
                                     const UA_QualifiedName conditionName,
                                     const UA_NodeId conditionSource,
                                     const UA_NodeId hierarchialReferenceType,
                                     UA_NodeId *outConditionId);

    /* Begin creating a condition instance.
     *
     * This is the first half of createCondition(), mirroring the
     * UA_Server_addNode_begin() / UA_Server_addNode_finish() pattern. Use it
     * when the condition node shall be modified before instantiation is
     * finished, for example to add children with specific NodeIds.
     *
     * @param driver The Alarms & Conditions driver
     * @param conditionId The requested Condition Object NodeId. Passing
     *        UA_NODEID_NUMERIC(X,0) selects an unused NodeId in namespace X.
     *        Passing UA_NODEID_NULL selects an unused NodeId in namespace 0.
     * @param conditionType The ConditionType node. It must be a subtype of the
     *        OPC UA ConditionType.
     * @param conditionName The condition name
     * @param outConditionId The added Condition node
     * @return The StatusCode of the operation */
    UA_StatusCode (*addConditionBegin)(UA_AlarmConditionsDriver *driver,
                                       const UA_NodeId conditionId,
                                       const UA_NodeId conditionType,
                                       const UA_QualifiedName conditionName,
                                       UA_NodeId *outConditionId);

    /* Finish creating a condition instance.
     *
     * This is the second half of the addConditionBegin() /
     * addConditionFinish() pair. It finishes the node, creates missing
     * HasEventSource references, optionally exposes the condition below its
     * source, and initializes the standard condition fields and callbacks.
     *
     * @param driver The Alarms & Conditions driver
     * @param conditionId The unfinished Condition Object node
     * @param conditionSource The Condition Source node
     * @param hierarchialReferenceType The hierarchical ReferenceType between
     *        the condition source and the condition
     * @return The StatusCode of the operation */
    UA_StatusCode (*addConditionFinish)(UA_AlarmConditionsDriver *driver,
                                        const UA_NodeId conditionId,
                                        const UA_NodeId conditionSource,
                                        const UA_NodeId hierarchialReferenceType);

    /* Set the value of a condition field.
     *
     * @param driver The Alarms & Conditions driver
     * @param condition The Condition instance node
     * @param value The value to write
     * @param fieldName The target field name
     * @return The StatusCode of the operation */
    UA_StatusCode (*setConditionField)(UA_AlarmConditionsDriver *driver,
                                       const UA_NodeId condition,
                                       const UA_Variant *value,
                                       const UA_QualifiedName fieldName);

    /* Set a property value of a condition field.
     *
     * @param driver The Alarms & Conditions driver
     * @param condition The Condition instance node
     * @param value The value to write
     * @param variableFieldName The field containing the property
     * @param variablePropertyName The target field property name
     * @return The StatusCode of the operation */
    UA_StatusCode (*setConditionVariableFieldProperty)(
        UA_AlarmConditionsDriver *driver, const UA_NodeId condition,
        const UA_Variant *value,
        const UA_QualifiedName variableFieldName,
        const UA_QualifiedName variablePropertyName);

    /* Trigger an event for an enabled condition.
     *
     * The internal condition state is updated with the generated EventId.
     *
     * @param driver The Alarms & Conditions driver
     * @param condition The Condition instance node
     * @param conditionSource The Condition Source node
     * @param outEventId The generated EventId
     * @return The StatusCode of the operation */
    UA_StatusCode (*triggerConditionEvent)(UA_AlarmConditionsDriver *driver,
                                           const UA_NodeId condition,
                                           const UA_NodeId conditionSource,
                                           UA_ByteString *outEventId);

    /* Add an optional condition field by name.
     *
     * Optional methods are not implemented yet.
     *
     * @param driver The Alarms & Conditions driver
     * @param condition The Condition instance node
     * @param conditionType The ConditionType containing the optional field
     * @param fieldName The optional field name
     * @param outOptionalVariable The created field Variable node
     * @return The StatusCode of the operation */
    UA_StatusCode (*addConditionOptionalField)(UA_AlarmConditionsDriver *driver,
                                               const UA_NodeId condition,
                                               const UA_NodeId conditionType,
                                               const UA_QualifiedName fieldName,
                                               UA_NodeId *outOptionalVariable);

    /* Set a callback for a condition TwoStateVariable field.
     *
     * The callback is called before triggering events when EnabledState/Id,
     * AckedState/Id, ConfirmedState/Id, or ActiveState/Id transitions to true.
     *
     * The Acknowledge and Confirm methods call the callback before they
     * change the condition. A Bad status refuses the method call: it is
     * returned to the client, and AckedState or ConfirmedState stays
     * unchanged. When the application writes AckedState/Id or
     * ConfirmedState/Id itself, a Bad status cannot undo that write and
     * only skips the rest of the transition, including the event.
     *
     * @param driver The Alarms & Conditions driver
     * @param condition The Condition instance node
     * @param conditionSource The Condition Source node
     * @param removeBranch Not implemented yet
     * @param callback The user callback
     * @param callbackType The state transition for which the callback is used
     * @return The StatusCode of the operation */
    UA_StatusCode (*setConditionTwoStateVariableCallback)(
        UA_AlarmConditionsDriver *driver, const UA_NodeId condition,
        const UA_NodeId conditionSource, UA_Boolean removeBranch,
        UA_TwoStateVariableChangeCallback callback,
        UA_TwoStateVariableCallbackType callbackType);

    /* Delete a condition from the address space and internal state.
     *
     * @param driver The Alarms & Conditions driver
     * @param condition The Condition instance node
     * @param conditionSource The Condition Source node
     * @return The StatusCode of the operation */
    UA_StatusCode (*deleteCondition)(UA_AlarmConditionsDriver *driver,
                                     const UA_NodeId condition,
                                     const UA_NodeId conditionSource);

    /* Set the LimitState of a LimitAlarmType condition.
     *
     * @param driver The Alarms & Conditions driver
     * @param conditionId The Condition instance node
     * @param limitValue The value from the trigger node
     * @return The StatusCode of the operation */
    UA_StatusCode (*setLimitState)(UA_AlarmConditionsDriver *driver,
                                   const UA_NodeId conditionId,
                                   UA_Double limitValue);

    /* Parse a certificate and set the ExpirationDate.
     *
     * @param driver The Alarms & Conditions driver
     * @param conditionId The Condition instance node
     * @param cert The certificate to parse
     * @return The StatusCode of the operation */
    UA_StatusCode (*setExpirationDate)(UA_AlarmConditionsDriver *driver,
                                       const UA_NodeId conditionId,
                                       UA_ByteString cert);
};

UA_EXPORT UA_AlarmConditionsDriver *
UA_AlarmsConditionsDriver(const UA_KeyValueMap params);

_UA_END_DECLS

#endif /* UA_ENABLE_SUBSCRIPTIONS_EVENTS && UA_GENERATED_NAMESPACE_ZERO_FULL */


/**** amalgamated original file "/include/open62541/driver/mdns.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 *    Copyright 2026 (c) o6 Automation GmbH (Author: Julius Pfrommer)
 */



_UA_BEGIN_DECLS

/**
 * Multicast DNS Discovery Driver
 * ------------------------------
 * An OPC UA application can announce / retract a server via multicast DNS. Also
 * it receives multicast-based information about other servers. This
 * functionality is implemented as a driver that integrates with open62541
 * servers.
 * Internally, the drivers use the EventLoop of the server to create and manage
 * UDP sockets. They further use the UA_APPLICATIONNOTIFICATIONTYPE_DISCOVERY
 * category for server notifications to receive relevant updates from the server
 * at runtime.
 *
 * The following configuration parameters are forwarded in a key-value map
 * during driver instantiation and/or set in the key-value map inside the
 * generic driver structure before starting the driver.
 *
 * 0:listen [bool]
 *    Receive information about OPC UA servers on the network via mDNS. Calls
 *    UA_Server_registerServerOnNetwork and UA_Server_deregisterServerOnNetwork
 *    to store the server information locally.
 *
 * 0:announce [bool]
 *    Announce ServerOnNetwork entries over mDNS. This receives the
 *    add/update/remove notifications of the entries and announces those with
 *    the 0:announce flag (see UA_Server_registerServerOnNetwork and the
 *    announceRegisteredServers config). Received entries do not have the flag
 *    and are not announced again.
 *
 * 0:announce-ttl [uint32]
 *    Default TTL in seconds for announced mDNS records.
 *
 * 0:query-presence [bool]
 *    Send an mDNS PTR query for _opcua-tcp._tcp.local. on startup. Defaults to
 *    false.
 *
 * 0:query-details [bool]
 *    Send targeted SRV/TXT follow-up queries for partially received OPC UA
 *    service instances. Defaults to false.
 *
 * 0:query-interval [uint32]
 *    Interval in seconds for repeated presence queries. A value of zero
 *    disables repeated queries. Defaults to zero.
 *
 * 0:interface [string]
 *    Network interface for listening or sending. Can be either the IP address
 *    of the network interface or the interface name (e.g. 'eth0'). Cf. the UDP
 *    ConnectionManager parameters. */

typedef struct UA_MdnsDriver UA_MdnsDriver;

struct UA_MdnsDriver {
    UA_Driver drv; /* Must be the first member */

    /* Manually publish/remove address records. This is separate from the
     * ServerOnNetwork announcement path as PTR/SRV/TXT records are always
     * derived from the ServerOnNetwork data. The address strings are numeric
     * IPv4/IPv6 literals. */
    UA_StatusCode (*addARecord)(UA_MdnsDriver *mdns, UA_String hostname,
                                UA_String address, UA_UInt32 ttl);
    UA_StatusCode (*removeARecord)(UA_MdnsDriver *mdns, UA_String hostname,
                                   UA_String address);
    UA_StatusCode (*addAAAARecord)(UA_MdnsDriver *mdns, UA_String hostname,
                                   UA_String address, UA_UInt32 ttl);
    UA_StatusCode (*removeAAAARecord)(UA_MdnsDriver *mdns, UA_String hostname,
                                      UA_String address);
};

/* Based on the libmdnsd dependency */
UA_EXPORT UA_MdnsDriver *
UA_MdnsDriver_Mdnsd(const UA_KeyValueMap params);

/* Based on the libavahi dependency */
UA_EXPORT UA_MdnsDriver *
UA_MdnsDriver_Avahi(const UA_KeyValueMap params);

_UA_END_DECLS


/**** amalgamated original file "/include/open62541/driver/file_transfer.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 *    Copyright 2026 (c) o6 Automation GmbH (Author: Andreas Ebner)
 */



_UA_BEGIN_DECLS

/**
 * File Transfer Driver
 * --------------------
 *
 * Serves a file or a directory tree with the FileType and FileDirectoryType
 * Methods of OPC UA Part 20. Each driver owns one storage backend; the built-in
 * backends serve local files and directories.
 *
 * The driver needs ``UA_ENABLE_DRIVER_FILE_TRANSFER``. The reduced and the full
 * Namespace Zero contain the required types; with MINIMAL or NONE, load them
 * before constructing a driver. :doc:`tutorial_server_filetransfer` shows the
 * setup.
 *
 * Storage Backend
 * ~~~~~~~~~~~~~~~
 *
 * ``UA_FileTransferFileBackend`` serves one file, ``UA_FileTransferBackend`` a
 * directory tree. Each driver needs a backend context of its own. The
 * callbacks return OPC UA StatusCodes. Paths are UTF-8 and relative to the
 * backend root, with '/' as separator; the empty path is the root.
 *
 * Every backend needs open, close, read, getPosition, setPosition and getInfo,
 * a directory backend also listDirectory. Unless ``read-only`` is set, write
 * is needed as well, and for directories create, remove and rename. A missing
 * callback fails the construction or the start with Bad_InvalidArgument.
 *
 * Backend handles must be unique within the backend, each with a position of
 * its own. Client handles belong to their Session and close with it.
 *
 * The callbacks run synchronously with the server lock held and must not block
 * for long. Scans and recursive copies or deletes run in one call, so they take
 * longer for larger trees. */

/* Access rights of one Object as a bit mask. For files, read and write give
 * access to the content. For directories, read lists the entries, write
 * changes them and traverse gives access to the children. Every managed
 * ancestor needs traverse. Changing a directory needs write and traverse; a
 * recursive copy needs read and traverse on the directories and read on the
 * files. Traverse has no meaning for files.
 *
 * An operation needs the rights of the storage, of the read-only configuration
 * and of the optional access callbacks together. They apply to the file
 * operations and to Writable/UserWritable; browsing stays with
 * accessControl.allowBrowseNode. Owner, group and ACL checks are up to the
 * backend. */
typedef UA_Byte UA_FileAccessRights;

#define UA_FILEACCESS_TRAVERSE ((UA_FileAccessRights)0x01)
#define UA_FILEACCESS_WRITE    ((UA_FileAccessRights)0x02)
#define UA_FILEACCESS_READ     ((UA_FileAccessRights)0x04)

/* Maximum length of one file name in UTF-8 bytes, without the terminator. It
 * is a limit of the API, not of the filesystem. Never truncate a name. */
#define UA_FILETRANSFER_FILENAME_MAX 1023

typedef struct {
    /* NUL-terminated UTF-8 base name; empty for a directory root */
    char name[UA_FILETRANSFER_FILENAME_MAX + 1];
    UA_UInt64 size;             /* Size in bytes (files only) */
    UA_Boolean sizeUnknown;     /* The Size Property then reports
                                 * Bad_NotSupported (Part 20, 4.2.1) */
    UA_DateTime lastModified;   /* Time of the last change */
    UA_Boolean isDirectory;
    UA_FileAccessRights accessRights; /* Rights of the storage. The access
                                      * callbacks can restrict them further. */
    char mimeType[255];         /* Media type, padded with zeros; it can use all
                                * bytes. Empty adds no MimeType Property and
                                * keeps an existing one. */
} UA_FileTransferFileInfo;

/* Who opens a file. For Open, CreateFile, GenerateFileForRead/-Write, the
 * copies of MoveOrCopy and UA_FileTransferDriver_openHandle(), the driver
 * passes the Session of the Method call. Calls of the application pass
 * NULL. */
typedef struct {
    UA_Server *server;
    const UA_NodeId *sessionId;
    void *sessionContext;
    void *openContext; /* Of UA_FileTransferDriver_openHandle(), else NULL */
} UA_FileTransferOpenContext;

typedef struct UA_FileTransferFileBackend UA_FileTransferFileBackend;
struct UA_FileTransferFileBackend {
    /* State of the backend, e.g. its storage and handles */
    void *context;

    /* Open a file and return a new handle with its own position. mode is a bit
     * mask of UA_OPENFILEMODE_* flags that the driver has validated. Append
     * starts at the end of the file, otherwise the position is zero;
     * EraseExisting empties the file. context is the caller or NULL. For a
     * Method call, the driver has already checked the mode, the locks (Part
     * 20, 4.2.2), the access rights and the handle limits. The result goes
     * back to the client, e.g. Bad_NotSupported for a mode that the file does
     * not offer. */
    UA_StatusCode (*open)(UA_FileTransferFileBackend *b, const UA_String path,
                          UA_Byte mode, const UA_FileTransferOpenContext *context,
                          UA_UInt32 *handle);

    /* Close the handle and flush buffered writes. Report flush errors here; at
     * the target of a copy, such an error fails the copy. */
    UA_StatusCode (*close)(UA_FileTransferFileBackend *b, UA_UInt32 handle);

    /* Read up to length bytes and advance the position. Allocate out; the
     * caller frees it with UA_ByteString_clear(). An empty out marks the end of
     * the file. */
    UA_StatusCode (*read)(UA_FileTransferFileBackend *b, UA_UInt32 handle,
                          UA_Int32 length, UA_ByteString *out);

    /* Write all data and advance the position. The buffer stays with the
     * caller. */
    UA_StatusCode (*write)(UA_FileTransferFileBackend *b, UA_UInt32 handle,
                           const UA_ByteString data);

    /* Get the position of the handle */
    UA_StatusCode (*getPosition)(UA_FileTransferFileBackend *b, UA_UInt32 handle,
                                 UA_UInt64 *outPosition);

    /* Set the position of the handle. A position beyond the end of the file
     * becomes the file size (Part 20, 4.2.7). */
    UA_StatusCode (*setPosition)(UA_FileTransferFileBackend *b, UA_UInt32 handle,
                                 UA_UInt64 position);

    /* Get the metadata, including the base name (empty for a directory root).
     * outInfo is zeroed. Set accessRights explicitly, zero denies access. A
     * name that is too long returns Bad_EncodingLimitsExceeded. */
    UA_StatusCode (*getInfo)(UA_FileTransferFileBackend *b, const UA_String path,
                             UA_FileTransferFileInfo *outInfo);

    /* Optional restriction that does not depend on the client. outRights
     * starts at zero. An error denies access and goes back to the caller. NULL
     * adds no restriction. b->context can hold the policy. */
    UA_StatusCode (*getAccessRights)(UA_FileTransferFileBackend *b,
                                     UA_Server *server, const UA_NodeId *nodeId,
                                     UA_FileAccessRights *outRights);

    /* Optional restriction per Session, with the Session and its context from
     * the Method or Property call. The rules of getAccessRights apply. Open
     * and every Read and Write check the rights again; Close still works after
     * they were revoked. With either access callback, recursive operations
     * reject entries without an Object, because they cannot be checked. */
    UA_StatusCode (*getUserAccessRights)(UA_FileTransferFileBackend *b,
                                         UA_Server *server,
                                         const UA_NodeId *sessionId,
                                         void *sessionContext,
                                         const UA_NodeId *nodeId,
                                         UA_FileAccessRights *outRights);

    /* Release the context when the driver is freed. Optional, called once. */
    void (*clear)(UA_FileTransferFileBackend *b);
};

/* Report one directory entry with complete metadata and a non-empty,
 * NUL-terminated base name.
 *
 * @param listContext Context passed to listDirectory by the caller.
 * @param info Entry metadata, borrowed for this call. Copy it to retain it. */
typedef void
(*UA_FileTransferListCallback)(void *listContext,
                               const UA_FileTransferFileInfo *info);

typedef struct UA_FileTransferBackend UA_FileTransferBackend;
struct UA_FileTransferBackend {
    /* The file operations, first so that b can be cast back to this struct */
    UA_FileTransferFileBackend file;

    /* List the entries at path. Return an error if listing or reading an entry
     * fails, also when an entry disappears meanwhile. An error discards the
     * whole listing, because an incomplete one could lose data during a move.
     * Never truncate names that are too long; return
     * Bad_EncodingLimitsExceeded. */
    UA_StatusCode (*listDirectory)(UA_FileTransferBackend *b, const UA_String path,
                                   UA_FileTransferListCallback cb, void *listContext);

    /* Create an empty entry at path and fail if it exists. info is only valid
     * during the call: name is the base name of path and isDirectory selects
     * the kind. The other fields are zero and ignored; the backend picks the
     * metadata. */
    UA_StatusCode (*create)(UA_FileTransferBackend *b, const UA_String path,
                            const UA_FileTransferFileInfo *info);

    /* Remove a file or an empty directory. The driver removes trees from the
     * bottom up. */
    UA_StatusCode (*remove)(UA_FileTransferBackend *b, const UA_String path);

    /* Move within this backend. Never overwrite or merge an existing target,
     * even one without an Object; return Bad_BrowseNameDuplicated. The driver
     * does not move entries with open handles. */
    UA_StatusCode (*rename)(UA_FileTransferBackend *b, const UA_String fromPath,
                            const UA_String toPath);

    /* Optional copy of a file within this backend; without it, the driver
     * copies with open, read, write and close. Trees are copied entry by
     * entry. As for rename, never overwrite a target or copy an entry with
     * open handles, and remove a partial target on failure. */
    UA_StatusCode (*copy)(UA_FileTransferBackend *b, const UA_String fromPath,
                          const UA_String toPath);
};

/**
 * Construction and Parameters
 * ~~~~~~~~~~~~~~~~~~~~~~~~~~~
 *
 * Set ``driver->params`` before UA_Server_addDriver(). The driver reads them at
 * every start; all keys are in namespace 0. A known key with another type than
 * listed fails the start with Bad_InvalidArgument. Intervals are milliseconds.
 *
 * 0:read-only [Boolean]
 *    Refuse writes and changes to directories (default: false).
 * 0:max-scan-depth [UInt32]
 *    How deep the tree is mirrored; the entries of the root have depth 1, and
 *    directories at the limit look empty. 0 means no limit (default).
 *    CreateFile, CreateDirectory and MoveOrCopy return Bad_ResourceUnavailable
 *    for targets beyond the limit. A lower limit keeps deeper Objects, but no
 *    longer refreshes them.
 * 0:max-nodes [UInt32]
 *    Maximum number of mirrored Objects, the root included; 0 means no limit
 *    (default). A lower limit does not remove existing Objects.
 * 0:namespace-index [UInt16]
 *    Namespace of the BrowseNames and NodeIds of new entries (default: the
 *    namespace of the root Object, 1 for a root in Namespace Zero). Standard
 *    Properties and Methods stay in namespace 0.
 * 0:refresh-interval [Double]
 *    How often directories are compared with the backend (default: 1000). 0
 *    turns the periodic refresh off; then call UA_FileTransferDriver_refresh().
 *    A file that disappears while it is open stays until it is closed.
 * 0:max-open-handles-per-session [UInt16]
 *    Open handles per Session in this driver (default: 64).
 * 0:max-open-handles-per-file [UInt16]
 *    Open handles per file (default: 16). When either limit is reached, Open
 *    returns Bad_ResourceUnavailable. For temporary drivers, each transfer
 *    counts as one handle, and a write transfer always runs alone.
 * 0:activity-timeout [Double]
 *    Close a handle like Close when it sees no Method call for this long, e.g.
 *    for the ActivityTimeout of a TrustList (Part 12, 7.8.2.1). The FileType
 *    Methods, openHandle and getHandleInfo count as calls. A handle closes at
 *    the latest after twice the timeout. 0 turns it off (default). Temporary
 *    drivers publish it as ClientProcessingTimeout (default: 60000) and cancel
 *    idle transfers.
 * 0:max-transfer-size [UInt64]
 *    Temporary drivers: largest temporary file in bytes (default: 16777216, 0
 *    means no limit). Larger files fail with Bad_ResourceUnavailable.
 * 0:max-read-length [UInt32]
 *    Maximum bytes per Read or Write (default, also for 0: 1048576), published
 *    as MaxByteStringLength. Longer reads return this many bytes; longer
 *    writes fail with Bad_InvalidArgument.
 *
 * Each refresh lists every mirrored directory with the server lock held and
 * applies max-nodes in two passes, removals first. For large or deep trees,
 * set max-scan-depth and max-nodes and use a longer refresh-interval, or 0 and
 * UA_FileTransferDriver_refresh(). Skipped entries and trees cut off by the
 * limits are logged at the start and when their numbers change; unchanged
 * results only at debug level. */

/* Description of the root Object. Fields left zero select the defaults. The
 * description is only used during the construction. */
typedef struct {
    UA_NodeId nodeId;          /* Existing Object to reuse, or NodeId to create.
                               * Null creates a NodeId in namespace 1. */
    UA_NodeId parentNodeId;    /* Default: Objects folder */
    UA_NodeId referenceTypeId; /* Default: HasComponent */
    UA_QualifiedName browseName; /* Default: base name (file) or 0:FileSystem */
    UA_NodeId typeDefinition;  /* Default: FileType or FileDirectoryType */
    UA_ObjectAttributes attributes; /* Default Object attributes; an empty
                                    * DisplayName uses the BrowseName */
} UA_FileTransferNodeDescription;

/* Construct a stopped driver for an existing file in a backend. The default
 * BrowseName is the base name of path in namespace 1; for the empty path,
 * it is the name from getInfo or "File".
 *
 * An existing description->nodeId reuses that FileType or FileDirectoryType
 * Object (or a subtype); the other fields of the description are ignored.
 * Children are matched by the text of their BrowseName in any namespace.
 * Ambiguous or incompatible entries are rejected; unrelated nodes stay
 * untouched.
 *
 * The bound Objects get the driver as context, also while it is stopped. A
 * reused root is bound at the first start. Freeing the driver removes the
 * nodes it created and restores the contexts of reused Objects and the values,
 * sources and contexts of their Properties. Reused Objects stay when their
 * storage entry disappears, but Delete and successful moves delete them like
 * created ones. Before an Object is deleted, the context from its construction
 * or reuse is restored for the lifecycle destructors of the application.
 *
 * While started, the drivers serve the standard Methods: the shared Method
 * nodes of Namespace Zero and the copies that subtypes inherit. Other Methods
 * of subtypes stay with the application, see
 * UA_FileTransferDriver_getHandleInfo(). The drivers own these Method nodes:
 * the first start replaces callbacks of the application, the last stop
 * removes them. FileType and TemporaryFileTransferType Objects that the
 * application serves without a driver need Method nodes of their own.
 *
 * On success, the backend struct is copied and the driver owns its context. On
 * failure, the created nodes are removed, *outDriver is NULL and the backend
 * stays with the caller. outDriver is required; outNodeId is optional and
 * receives an owned NodeId only on success.
 *
 * Registering is a separate step. Before UA_Server_addDriver() succeeded, the
 * caller frees the driver before deleting the server; afterwards, the server
 * owns it. To free it earlier, stop and remove it first. The start mirrors the
 * directory entries, and the periodic refresh (unless refresh-interval is 0)
 * keeps them up to date. Stop closes the handles but keeps the nodes and the
 * backend for a restart.
 *
 * @param server Server that will own the driver after registration.
 * @param backend File operations and context. Copied on success, when the
 *        driver takes ownership of the context; unchanged on failure.
 * @param path Path of an existing file, relative to the backend root. Copied
 *        by the driver. Use UA_STRING_NULL for a single-file backend.
 * @param description Root Object configuration, or NULL for the defaults.
 *        The description is only used during this call.
 * @param outNodeId Optional output for the root NodeId. Written only on
 *        success; release the returned copy with UA_NodeId_clear().
 * @param outDriver Required output for the stopped driver. Set to NULL on
 *        failure. Register it with UA_Server_addDriver() or free it before
 *        deleting the server.
 * @return UA_STATUSCODE_GOOD on success, or the construction error. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_FileTransferDriver_newFile(UA_Server *server,
                              const UA_FileTransferFileBackend *backend,
                              const UA_String path,
                              const UA_FileTransferNodeDescription *description,
                              UA_NodeId *outNodeId, UA_Driver **outDriver);

/* Create a stopped driver for the backend's root directory (the empty path).
 * The default BrowseName is 0:FileSystem. Node creation, backend ownership,
 * output parameters and registration follow UA_FileTransferDriver_newFile().
 *
 * @param server Server that will own the driver after registration.
 * @param backend Directory operations and context. Copied on success, when
 *        the driver takes ownership of the context; unchanged on failure.
 * @param description Root Object configuration, or NULL for the defaults.
 *        The description is only used during this call.
 * @param outNodeId Optional output for the root NodeId. Written only on
 *        success; release the returned copy with UA_NodeId_clear().
 * @param outDriver Required output for the stopped driver. Set to NULL on
 *        failure. Register it with UA_Server_addDriver() or free it before
 *        deleting the server.
 * @return UA_STATUSCODE_GOOD on success, or the construction error. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_FileTransferDriver_newDirectory(UA_Server *server,
                                   const UA_FileTransferBackend *backend,
                                   const UA_FileTransferNodeDescription *description,
                                   UA_NodeId *outNodeId, UA_Driver **outDriver);

/* Synchronize a directory tree with its backend, for example when periodic
 * refresh is disabled.
 *
 * @param driver Started directory driver to refresh.
 * @return UA_STATUSCODE_GOOD on success, Bad_InvalidState for a stopped
 *         driver, Bad_NotSupported for a file or temporary-transfer driver,
 *         or the refresh error. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_FileTransferDriver_refresh(UA_Driver *driver);

/* Get the open mode and backend handle of a file. Both output pointers may
 * be NULL. fileHandle must belong to the given Session and file Object;
 * otherwise the call returns Bad_InvalidArgument. A successful lookup
 * restarts the activity timeout.
 *
 * Use the backend handle while the server lock is held, for example in a
 * Method callback. Another call or a timeout can close it after this
 * function returns.
 *
 * @param driver Driver that owns the file, including a temporary-transfer
 *        driver for a file returned by generateTemporaryFile().
 * @param fileNodeId NodeId of the FileType Object.
 * @param sessionId Session that owns fileHandle. Must not be NULL.
 * @param fileHandle Handle returned when the file was opened or generated.
 * @param mode Optional output for the UA_OPENFILEMODE_* bit mask. Written
 *        only on success.
 * @param backendHandle Optional output for the backend handle. Written
 *        only on success; its lifetime is limited to the open file.
 * @return UA_STATUSCODE_GOOD on success, or Bad_InvalidArgument if the
 *         arguments or handle do not identify an open file of this Session. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_FileTransferDriver_getHandleInfo(UA_Driver *driver,
                                    const UA_NodeId fileNodeId,
                                    const UA_NodeId *sessionId,
                                    UA_UInt32 fileHandle, UA_Byte *mode,
                                    UA_UInt32 *backendHandle);

/* Close a file handle like the FileType Close Method and return the backend's
 * close result. The handle is released even if the backend reports an error.
 * fileHandle must belong to the given Session and file Object; otherwise the
 * call returns Bad_InvalidArgument. Closing a temporary file ends its
 * transfer without committing a write. Can be called from Method callbacks.
 *
 * @param driver Driver that owns the file, including temporary files.
 * @param fileNodeId NodeId of the FileType Object.
 * @param sessionId Session that owns fileHandle. Must not be NULL.
 * @param fileHandle Handle to close. Invalidated by this call.
 * @return The backend's close StatusCode, or Bad_InvalidArgument if the
 *         arguments or handle do not identify an open file of this Session. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_FileTransferDriver_closeHandle(UA_Driver *driver,
                                  const UA_NodeId fileNodeId,
                                  const UA_NodeId *sessionId,
                                  UA_UInt32 fileHandle);

/* Subtype Methods that open the file with their own arguments, e.g.
 * OpenWithMasks of a TrustList (Part 12), create the FileHandle with
 * openHandle; openContext reaches the backend open, e.g. with the masks.
 * Methods that take file NodeIds as arguments, e.g. ValidateFiles of DI (OPC
 * 10000-100), open the files the same way and read them through the backend.
 * The checks and results of the Open Method apply; a stopped driver returns
 * Bad_InvalidState and a node that is not a file of the driver
 * Bad_InvalidArgument. The handle belongs to the Session like one from Open:
 * it counts in OpenCount and the handle limits and closes with the Session.
 * Return fileHandle to the client, or close it with closeHandle if the Method
 * fails afterwards. backendHandle is optional; use it with the server lock
 * held, as described for UA_FileTransferDriver_getHandleInfo().
 *
 * @param driver Started file or directory driver that owns the file.
 * @param fileNodeId NodeId of an existing, non-temporary FileType Object.
 * @param sessionId Session that will own the handle. Must not be NULL.
 * @param sessionContext Session context forwarded to the backend, or NULL.
 * @param mode Bit mask of UA_OPENFILEMODE_* flags, as for the Open Method.
 * @param openContext Application data passed to backend open, or NULL. It is
 *        borrowed for that call; the application retains ownership.
 * @param fileHandle Required output for the Session's handle. Written only
 *        on success. Close it with UA_FileTransferDriver_closeHandle().
 * @param backendHandle Optional output for the backend handle. Written only
 *        on success; its lifetime is limited to the open file.
 * @return UA_STATUSCODE_GOOD on success, Bad_InvalidState for a stopped
 *         driver, Bad_InvalidArgument for a node outside the driver's storage
 *         or a temporary file, or the Open error. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_FileTransferDriver_openHandle(UA_Driver *driver,
                                 const UA_NodeId fileNodeId,
                                 const UA_NodeId *sessionId,
                                 void *sessionContext, UA_Byte mode,
                                 void *openContext, UA_UInt32 *fileHandle,
                                 UA_UInt32 *backendHandle);

/**
 * Local Backends
 * ~~~~~~~~~~~~~~
 * These constructors create independent backend contexts and can be called
 * from separate threads with separate outputs. Once a backend belongs to a
 * driver, direct calls to its operations require the server lock. */

/* Serve an existing local directory; rootPath is UTF-8 and copied. out is only
 * written on success. The rights follow the filesystem permissions of the
 * server process, limited further by the optional access callbacks. On
 * Windows, the filesystem operations check the traversal.
 *
 * Paths with ".." segments are rejected, but links to regular files are
 * followed, also outside rootPath: this is no sandbox, not even with
 * read-only. Links to directories and special files are skipped; directories
 * that contain them cannot be deleted through the driver (Bad_InvalidState).
 * Windows rejects names it cannot represent. On 32-bit POSIX, positions are
 * limited to 2 GiB.
 *
 * @param rootPath UTF-8 path of an existing local directory. Copied on success.
 * @param out Required output for the backend. Written only on success. The
 *        caller owns its context until a driver takes ownership; otherwise
 *        release it with out->file.clear(&out->file).
 * @return UA_STATUSCODE_GOOD on success, Bad_NotSupported on platforms
 *         without a local backend, or the initialization error. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_FileTransferBackend_localDirectory(const UA_String rootPath,
                                      UA_FileTransferBackend *out);

/* Serve one existing regular file with the same local I/O and permissions.
 * filePath is UTF-8 and copied; out is only written on success. Links to
 * regular files are followed. Only the empty backend path is accepted; getInfo
 * reports the base name and the media type. Pass UA_STRING_NULL as path to
 * newFile().
 *
 * @param filePath UTF-8 path of an existing regular file. Copied on success.
 * @param out Required output for the backend. Written only on success. The
 *        caller owns its context until a driver takes ownership; otherwise
 *        release it with out->clear(out).
 * @return UA_STATUSCODE_GOOD on success, Bad_NotSupported on platforms
 *         without a local backend, or the initialization error. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_FileTransferFileBackend_localFile(const UA_String filePath,
                                     UA_FileTransferFileBackend *out);

/**
 * Temporary File Transfer
 * ~~~~~~~~~~~~~~~~~~~~~~~
 * A TemporaryFileTransferType Object (Part 20, 4.4) creates a file for one
 * transfer. For GenerateFileForRead, the application fills the file and the
 * client reads it. For GenerateFileForWrite, the client writes the file and
 * CloseAndCommit hands it to the application; Close cancels. Only the Session
 * that generated a file can use it.
 *
 * The driver cannot know the content, so the application provides and takes
 * it in callbacks. They run with the server lock held and must not stop or
 * remove the driver. The content helpers below rely on this lock and must
 * run synchronously in these callbacks, on the calling thread.
 *
 * Use the access control plugin to authorize GenerateFileForRead and
 * GenerateFileForWrite. Backend access callbacks receive the random NodeId
 * of each temporary file.
 *
 * - generateFileForRead fills the new file.
 * - generateFileForWrite can refuse a write, e.g. for unknown generateOptions.
 * - closeAndCommit takes the written file and returns the result of
 *   CloseAndCommit. The driver removes the file afterwards, so copy or move
 *   what you keep.
 * - endTransfer runs once when a transfer ends, also when its creation fails
 *   after a successful generate callback; free transferContext there. The
 *   status says how the transfer ended, e.g. Good, the result of
 *   closeAndCommit, Bad_RequestCancelledByClient, Bad_Timeout or
 *   Bad_SessionClosed.
 *
 * See ``examples/filetransfer/server_filetransfer_temporary.c``. */

/* The temporary file of one transfer, only valid during the callback */
typedef struct {
    const UA_NodeId *sessionId;
    void *sessionContext;              /* NULL in endTransfer */
    const UA_Variant *generateOptions; /* Can be an empty Variant */
    UA_FileTransferBackend *store;     /* Of the driver, do not clear */
    UA_String path;                    /* Of the file in the store */
    UA_Boolean forWrite;
    void *transferContext;             /* Of the application, initially NULL */
} UA_FileTransferTemporaryFile;

/* Prepare or commit a temporary file while the server lock is held.
 *
 * @param server Server executing the transfer callback.
 * @param context Application context from UA_FileTransferTemporaryOptions.
 * @param file Temporary file and transfer state, borrowed for this callback.
 *        The callback may update file->transferContext.
 * @return UA_STATUSCODE_GOOD to accept the operation, or an error to reject
 *         it. A failed generate callback must release any context it created. */
typedef UA_StatusCode
(*UA_FileTransferTemporaryCallback)(UA_Server *server, void *context,
                                    UA_FileTransferTemporaryFile *file);

/* Handle transfer completion while the server lock is held.
 *
 * @param server Server executing the completion callback.
 * @param context Application context from UA_FileTransferTemporaryOptions.
 * @param file Temporary file and transfer state, borrowed for this callback.
 *        file->sessionContext is NULL. Release application-owned transfer
 *        state here; the driver removes the temporary file afterwards.
 * @param status Final status of the transfer, including cancellation or
 *        failure after a successful generate callback. */
typedef void
(*UA_FileTransferTemporaryEndCallback)(UA_Server *server, void *context,
                                       UA_FileTransferTemporaryFile *file,
                                       UA_StatusCode status);

/* Replace the contents of a temporary file. The caller keeps ownership of
 * content. Call only from a temporary-transfer callback with the server
 * lock held; this helper does not acquire the lock itself.
 *
 * @param file Temporary file supplied to the current callback.
 * @param content Bytes to write. Borrowed for this call; an empty ByteString
 *        clears the file.
 * @return UA_STATUSCODE_GOOD on success, Bad_InvalidArgument for a NULL file,
 *         or the backend I/O error. */
UA_EXPORT UA_StatusCode
UA_FileTransferTemporaryFile_setContent(UA_FileTransferTemporaryFile *file,
                                        const UA_ByteString content);

/* Read a copy of the temporary file into content. The caller must release
 * the result with UA_ByteString_clear(). Call only from a temporary-transfer
 * callback with the server lock held; this helper does not acquire the lock.
 *
 * @param file Temporary file supplied to the current callback.
 * @param content Required output for the allocated content. Must not already
 *        own a buffer. Initialized by this call and cleared on I/O failure.
 * @return UA_STATUSCODE_GOOD on success, Bad_InvalidArgument for a NULL file
 *         or output pointer, or the backend I/O or allocation error. */
UA_EXPORT UA_StatusCode
UA_FileTransferTemporaryFile_getContent(UA_FileTransferTemporaryFile *file,
                                        UA_ByteString *content);

/* Replace the temporary file with a copy of another file in the same backend.
 * path is relative to the backend root and must differ from file->path.
 * Call only from a temporary-transfer callback with the server lock held;
 * this helper does not acquire the lock itself.
 *
 * @param file Temporary file supplied to the current callback.
 * @param path Source file path in the same backend, relative to its root.
 *        Borrowed for this call; the source file is retained.
 * @return UA_STATUSCODE_GOOD on success, Bad_InvalidArgument for a NULL file,
 *         the temporary file's own path or a directory source, or the copy
 *         error. A failed copy may leave the temporary file absent. */
UA_EXPORT UA_StatusCode
UA_FileTransferTemporaryFile_copyFrom(UA_FileTransferTemporaryFile *file,
                                      const UA_String path);

typedef struct {
    UA_FileTransferTemporaryCallback generateFileForRead;  /* NULL: Bad_NotReadable */
    UA_FileTransferTemporaryCallback generateFileForWrite; /* Optional */
    UA_FileTransferTemporaryCallback closeAndCommit;       /* NULL: Bad_NotWritable */
    UA_FileTransferTemporaryEndCallback endTransfer;       /* Optional */
    void *context;                                         /* Passed to the callbacks */
    /* Storage for temporary files. Leave zero-initialized to use memory.
     * A custom backend must provide the file operations, create and remove. */
    UA_FileTransferBackend store;
} UA_FileTransferTemporaryOptions;

/* Create a stopped driver for a TemporaryFileTransferType Object. Provide
 * generateFileForRead, closeAndCommit, or both.
 *
 * The driver takes ownership of options->store and resets it to zero. If
 * creation fails, the backend is cleared before returning. Node creation,
 * output parameters and registration follow UA_FileTransferDriver_newFile(),
 * with the default BrowseName 1:TemporaryFileTransfer.
 *
 * read-only disables GenerateFileForWrite. max-scan-depth, max-nodes and
 * refresh-interval are ignored.
 *
 * @param server Server that will own the driver after registration.
 * @param options Required callbacks, context and storage configuration. The
 *        store is consumed and zeroed even on failure; other fields are
 *        copied. The application retains ownership of options->context.
 * @param description TemporaryFileTransferType Object configuration, or NULL
 *        for the defaults. An existing Object of this type or a subtype can
 *        be reused. The description is only used during this call.
 * @param outNodeId Optional output for the root NodeId. Written only on
 *        success; release the returned copy with UA_NodeId_clear().
 * @param outDriver Required output for the stopped driver. Set to NULL on
 *        failure. Register it with UA_Server_addDriver() or free it before
 *        deleting the server.
 * @return UA_STATUSCODE_GOOD on success, or the construction error. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_FileTransferDriver_newTemporary(UA_Server *server,
                                   UA_FileTransferTemporaryOptions *options,
                                   const UA_FileTransferNodeDescription *description,
                                   UA_NodeId *outNodeId, UA_Driver **outDriver);

/* Get an active temporary transfer's direction and application context.
 * forWrite reports true for writes. Both output pointers may be NULL.
 *
 * The handle must belong to this driver and Session; otherwise the call
 * returns Bad_InvalidArgument. A successful call restarts the activity
 * timeout. Can be called from Method callbacks.
 *
 * The returned context pointer is borrowed. The application must manage
 * its lifetime and synchronize access to the pointed-to data.
 *
 * @param driver Temporary-transfer driver that owns the transfer.
 * @param sessionId Session that owns fileHandle. Must not be NULL.
 * @param fileHandle Handle returned when the temporary file was generated.
 * @param forWrite Optional output, true for a write transfer and false for a
 *        read transfer. Written only on success.
 * @param transferContext Optional output for the application's current
 *        transfer context, which may be NULL. Written only on success.
 * @return UA_STATUSCODE_GOOD on success, Bad_NotSupported for a file or
 *         directory driver, or Bad_InvalidArgument for invalid arguments or
 *         a handle that does not belong to this Session. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_FileTransferDriver_getTemporaryTransferInfo(UA_Driver *driver,
                                               const UA_NodeId *sessionId,
                                               UA_UInt32 fileHandle,
                                               UA_Boolean *forWrite,
                                               void **transferContext);

/* Replace the application context of an active temporary transfer, or pass
 * NULL to clear it. The application is responsible for releasing the old
 * context. The handle checks and activity timeout behavior are the same as
 * getTemporaryTransferInfo(). Can be called from Method callbacks.
 *
 * @param driver Temporary-transfer driver that owns the transfer.
 * @param sessionId Session that owns fileHandle. Must not be NULL.
 * @param fileHandle Handle returned when the temporary file was generated.
 * @param transferContext Application context to associate with the transfer,
 *        or NULL. The pointer is stored without copying or freeing its data.
 * @return UA_STATUSCODE_GOOD on success, Bad_NotSupported for a file or
 *         directory driver, or Bad_InvalidArgument for invalid arguments or
 *         a handle that does not belong to this Session. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_FileTransferDriver_setTemporaryTransferContext(UA_Driver *driver,
                                                  const UA_NodeId *sessionId,
                                                  UA_UInt32 fileHandle,
                                                  void *transferContext);

/* Start a transfer like GenerateFileForRead or GenerateFileForWrite, e.g. in a
 * Method that returns a temporary file. The callbacks and limits apply;
 * generateOptions can be NULL. The client ends the transfer with Close, or
 * commits a write with CloseAndCommit of the Object. fileNodeId receives an
 * owned copy. Can be called from Method callbacks.
 *
 * @param driver Started temporary-transfer driver that will own the transfer.
 * @param sessionId Session that will own the file handle. Must not be NULL.
 * @param sessionContext Session context forwarded to the generate callback
 *        and backend open, or NULL.
 * @param forWrite True to prepare a client write; false to prepare a read.
 * @param generateOptions Application-defined options passed to the generate
 *        callback, or NULL for an empty Variant. Copied for the transfer.
 * @param fileNodeId Required output for the temporary FileType Object's
 *        NodeId. Must not already own memory. On success, release the copy
 *        with UA_NodeId_clear().
 * @param fileHandle Required output for the Session's handle. Written only
 *        on success. End the transfer with Close or CloseAndCommit.
 * @return UA_STATUSCODE_GOOD on success, Bad_NotSupported for a file or
 *         directory driver, Bad_InvalidState for a stopped temporary-transfer
 *         driver, or the generation error. */
UA_EXPORT UA_THREADSAFE UA_StatusCode
UA_FileTransferDriver_generateTemporaryFile(UA_Driver *driver,
                                            const UA_NodeId *sessionId,
                                            void *sessionContext, UA_Boolean forWrite,
                                            const UA_Variant *generateOptions,
                                            UA_NodeId *fileNodeId,
                                            UA_UInt32 *fileHandle);

_UA_END_DECLS


/**** amalgamated original file "/include/open62541/pubsub.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 * Copyright (c) 2017 - 2018 Fraunhofer IOSB (Author: Tino Bischoff)
 * Copyright (c) 2017-2019 Fraunhofer IOSB (Author: Andreas Ebner)
 * Copyright (c) 2024 Fraunhofer IOSB (Author: Julius Pfrommer)
 */

#ifndef UA_PUBSUB_H
#define UA_PUBSUB_H


_UA_BEGIN_DECLS

#ifdef UA_ENABLE_PUBSUB

/**
 * .. _raw-pubsub:
 *
 * PubSub NetworkMessage
 * ---------------------
 *
 * The following definitions enable to work directly with PubSub messages. This
 * is not required when :ref:`PubSub is integrated with a server<pubsub>`.
 *
 * DataSet Message
 * ~~~~~~~~~~~~~~~ */

typedef enum {
    UA_FIELDENCODING_VARIANT   = 0,
    UA_FIELDENCODING_RAWDATA   = 1,
    UA_FIELDENCODING_DATAVALUE = 2,
    UA_FIELDENCODING_UNKNOWN   = 3
} UA_FieldEncoding;

typedef enum {
    UA_DATASETMESSAGETYPE_DATAKEYFRAME   = 0,
    UA_DATASETMESSAGE_DATAKEYFRAME       = 0,
    UA_DATASETMESSAGETYPE_DATADELTAFRAME = 1,
    UA_DATASETMESSAGE_DATADELTAFRAME     = 1,
    UA_DATASETMESSAGETYPE_EVENT          = 2,
    UA_DATASETMESSAGE_EVENT              = 2,
    UA_DATASETMESSAGETYPE_KEEPALIVE      = 3,
    UA_DATASETMESSAGE_KEEPALIVE          = 3
} UA_DataSetMessageType;

typedef struct {
    /* Settings and message fields enabled with the DataSetFlags1 */
    UA_Boolean dataSetMessageValid;

    UA_FieldEncoding fieldEncoding;

    UA_Boolean dataSetMessageSequenceNrEnabled;
    /* UADP encodes this as UInt16; JSON uses UInt32. */
    UA_UInt32 dataSetMessageSequenceNr;

    UA_Boolean statusEnabled;
    /* UADP encodes the high 16 bits; JSON uses the full StatusCode. */
    UA_StatusCode status;

    UA_Boolean configVersionMajorVersionEnabled;
    UA_UInt32 configVersionMajorVersion;

    UA_Boolean configVersionMinorVersionEnabled;
    UA_UInt32 configVersionMinorVersion;

    /* Settings and message fields enabled with the DataSetFlags2 */
    UA_DataSetMessageType dataSetMessageType;

    UA_Boolean timestampEnabled;
    UA_UtcTime timestamp;

    UA_Boolean picoSecondsIncluded;
    UA_UInt16 picoSeconds;
} UA_DataSetMessageHeader;

typedef struct {
    UA_UInt16 index;
    UA_DataValue value;
} UA_DataSetMessage_DeltaFrameField;

typedef struct {
    UA_DataSetMessageHeader header;
    UA_UInt16 fieldCount;
    union { /* Array of fields (cf. header->dataSetMessageType) */
        UA_DataValue *keyFrameFields;
        UA_DataSetMessage_DeltaFrameField *deltaFrameFields;
    } data;
} UA_DataSetMessage;

void UA_DataSetMessage_clear(UA_DataSetMessage *p);

/**
 * Network Message
 * ~~~~~~~~~~~~~~~ */

typedef enum {
    UA_NETWORKMESSAGE_DATASET = 0,
    UA_NETWORKMESSAGE_DISCOVERY_REQUEST = 1,
    UA_NETWORKMESSAGE_DISCOVERY_RESPONSE = 2
} UA_NetworkMessageType;

typedef struct {
    UA_Boolean writerGroupIdEnabled;
    UA_UInt16 writerGroupId;

    UA_Boolean groupVersionEnabled;
    UA_UInt32 groupVersion;

    UA_Boolean networkMessageNumberEnabled;
    UA_UInt16 networkMessageNumber;

    UA_Boolean sequenceNumberEnabled;
    UA_UInt16 sequenceNumber;
} UA_NetworkMessageGroupHeader;

#define UA_NETWORKMESSAGE_MAX_NONCE_LENGTH 16

typedef struct {
    UA_Boolean networkMessageSigned;

    UA_Boolean networkMessageEncrypted;

    UA_Boolean securityFooterEnabled;
    UA_UInt16 securityFooterSize;

    UA_Boolean forceKeyReset;

    UA_UInt32 securityTokenId;

    UA_UInt16 messageNonceSize;
    UA_Byte messageNonce[UA_NETWORKMESSAGE_MAX_NONCE_LENGTH];
} UA_NetworkMessageSecurityHeader;

#define UA_NETWORKMESSAGE_MAXMESSAGECOUNT 32

typedef struct {
    UA_Byte version;

    /* Fields defined via the UADPFlags */

    UA_Boolean publisherIdEnabled;
    UA_PublisherId publisherId;

    UA_Boolean groupHeaderEnabled;
    UA_NetworkMessageGroupHeader groupHeader;

    /* Fields defined via the Extended1Flags */

    UA_Boolean dataSetClassIdEnabled;
    UA_Guid dataSetClassId;

    UA_Boolean securityEnabled;
    UA_NetworkMessageSecurityHeader securityHeader;

    UA_Boolean timestampEnabled;
    UA_DateTime timestamp;

    UA_Boolean picosecondsEnabled;
    UA_UInt16 picoseconds;

    /* Fields defined via the Extended2Flags */

    UA_Boolean chunkMessage;

    UA_Boolean promotedFieldsEnabled;
    UA_UInt16 promotedFieldsSize;
    UA_Variant *promotedFields; /* BaseDataType */

    /* For Json NetworkMessage */
    UA_Boolean messageIdEnabled;
    UA_String messageId;
    UA_Boolean jsonSingleDataSetMessage; /* Messages contains an object instead of an array */

    /* The PayloadHeader contains the number of DataSetMessages and the
     * DataSetWriterId for each of them. If the PayloadHeader is disabled, then
     * the number of DataSetMessages is determined as follows:
     *
     * - If the UA_NetworkMessage_EncodingOptions contain metadata, they define
     *   the number and the order of the DataSetMessages.
     * - Otherwise we assume exactly one DataSetMessage which takes up all of the
     *   remaining NetworkMessage length.
     *
     * There is an upper bound for the number of DataSetMessages, so that the
     * DataSetWriterIds can be parsed as part of the headers without allocating
     * memory. */
    UA_Boolean payloadHeaderEnabled;
    UA_Byte messageCount;
    UA_UInt16 dataSetWriterIds[UA_NETWORKMESSAGE_MAXMESSAGECOUNT];

    /* TODO: Add support for Discovery Messages */
    UA_NetworkMessageType networkMessageType;
    union {
        /* The DataSetMessages are an array of messageCount length.
         * Can be NULL if only the headers have been decoded. */
        UA_DataSetMessage *dataSetMessages;
    } payload;

    UA_ByteString securityFooter;
} UA_NetworkMessage;

UA_EXPORT void
UA_NetworkMessage_clear(UA_NetworkMessage* p);

/**
 * NetworkMessage Encoding
 * ~~~~~~~~~~~~~~~~~~~~~~~
 * The en/decoding translates the NetworkMessage structure to/from a binary or
 * JSON encoding. The en/decoding of PubSub NetworkMessages can require
 * additional metadata. For example, during decoding, the DataType of raw
 * encoded fields must be already known. As an example for encoding, the
 * ``configuredSize`` may define zero-padding after a DataSetMessage.
 *
 * In the below methods, the different encoding options can be a NULL pointer
 * and will then be ignored. */

typedef struct {
    /* The WriterId is used to find the matching encoding metadata. If the
     * NetworkMessage/DataSetMessage does not transmit the identifier, then the
     * encoding metadata is used in-order for the received fields. */
    UA_UInt16 dataSetWriterId;

    /* FieldMetaData for JSON and RAW encoding */
    size_t fieldsSize;
    UA_FieldMetaData *fields;

    /* Zero-padding if the DataSetMessage is shorter (UADP) */
    UA_UInt16 configuredSize;
} UA_DataSetMessage_EncodingMetaData;

typedef struct {
    size_t metaDataSize;
    UA_DataSetMessage_EncodingMetaData *metaData;
} UA_NetworkMessage_EncodingOptions;

/* The output buffer is allocated to the required size if initially empty.
 * Otherwise, upon success, the length is adjusted. */
UA_EXPORT UA_StatusCode
UA_NetworkMessage_encodeBinary(const UA_NetworkMessage* src,
                               UA_ByteString *outBuf,
                               const UA_NetworkMessage_EncodingOptions *eo);

UA_EXPORT size_t
UA_NetworkMessage_calcSizeBinary(const UA_NetworkMessage *p,
                                 const UA_NetworkMessage_EncodingOptions *eo);

UA_EXPORT UA_StatusCode
UA_NetworkMessage_decodeBinary(const UA_ByteString *src,
                               UA_NetworkMessage *dst,
                               const UA_NetworkMessage_EncodingOptions *eo,
                               const UA_DecodeBinaryOptions *bo);

/* Decode only the headers before the payload */
UA_EXPORT UA_StatusCode
UA_NetworkMessage_decodeBinaryHeaders(const UA_ByteString *src,
                                      UA_NetworkMessage *dst,
                                      const UA_NetworkMessage_EncodingOptions *eo,
                                      const UA_DecodeBinaryOptions *bo,
                                      size_t *payloadOffset);

#ifdef UA_ENABLE_JSON_ENCODING

/* The output buffer is allocated to the required size if initially empty.
 * Otherwise, upon success, the length is adjusted. */
UA_EXPORT UA_StatusCode
UA_NetworkMessage_encodeJson(const UA_NetworkMessage *src,
                             UA_ByteString *outBuf,
                             const UA_NetworkMessage_EncodingOptions *eo,
                             const UA_EncodeJsonOptions *jo);

UA_EXPORT size_t
UA_NetworkMessage_calcSizeJson(const UA_NetworkMessage *src,
                               const UA_NetworkMessage_EncodingOptions *eo,
                               const UA_EncodeJsonOptions *jo);

UA_EXPORT UA_StatusCode
UA_NetworkMessage_decodeJson(const UA_ByteString *src,
                             UA_NetworkMessage *dst,
                             const UA_NetworkMessage_EncodingOptions *eo,
                             const UA_DecodeJsonOptions *jo);

#endif /* UA_ENABLE_JSON_ENCODING */
#endif /* UA_ENABLE_PUBSUB */

_UA_END_DECLS

#endif /* UA_PUBSUB_H */

/**** amalgamated original file "/include/open62541/plugin/nodestore.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 *    Copyright 2017, 2021 (c) Fraunhofer IOSB (Author: Julius Pfrommer)
 *    Copyright 2017 (c) Julian Grothoff
 *    Copyright 2017 (c) Stefan Profanter, fortiss GmbH
 */



_UA_BEGIN_DECLS

/* Forward declaration */
#ifdef UA_ENABLE_SUBSCRIPTIONS
struct UA_MonitoredItem;
typedef struct UA_MonitoredItem UA_MonitoredItem;
#endif

/**
 * Nodestore Plugin API
 * ====================
 * **Warning!!** The structures defined in this section are only relevant for
 * the developers of custom Nodestores. The interaction with the information
 * model is possible only via the OPC UA :ref:`services`. So the following
 * sections are mainly for users that seek to understand the underlying
 * representation -- which is not directly accessible.
 *
 * ReferenceType Bitfield Representation
 * -------------------------------------
 * ReferenceTypes have an alternative representation as an index into a bitfield
 * for fast comparison. The index is generated when the corresponding
 * ReferenceTypeNode is added. By bounding the number of ReferenceTypes that can
 * exist in the server, the bitfield can represent a set of an combination of
 * ReferenceTypes.
 *
 * Every ReferenceTypeNode contains a bitfield with the set of all its subtypes.
 * This speeds up the Browse services substantially.
 *
 * The following ReferenceTypes have a fixed index. The NS0 bootstrapping
 * creates these ReferenceTypes in-order. */

#define UA_REFERENCETYPEINDEX_REFERENCES 0
#define UA_REFERENCETYPEINDEX_HASSUBTYPE 1
#define UA_REFERENCETYPEINDEX_AGGREGATES 2
#define UA_REFERENCETYPEINDEX_HIERARCHICALREFERENCES 3
#define UA_REFERENCETYPEINDEX_NONHIERARCHICALREFERENCES 4
#define UA_REFERENCETYPEINDEX_HASCHILD 5
#define UA_REFERENCETYPEINDEX_ORGANIZES 6
#define UA_REFERENCETYPEINDEX_HASEVENTSOURCE 7
#define UA_REFERENCETYPEINDEX_HASMODELLINGRULE 8
#define UA_REFERENCETYPEINDEX_HASENCODING 9
#define UA_REFERENCETYPEINDEX_HASDESCRIPTION 10
#define UA_REFERENCETYPEINDEX_HASTYPEDEFINITION 11
#define UA_REFERENCETYPEINDEX_GENERATESEVENT 12
#define UA_REFERENCETYPEINDEX_HASPROPERTY 13
#define UA_REFERENCETYPEINDEX_HASCOMPONENT 14
#define UA_REFERENCETYPEINDEX_HASNOTIFIER 15
#define UA_REFERENCETYPEINDEX_HASORDEREDCOMPONENT 16
#define UA_REFERENCETYPEINDEX_HASINTERFACE 17

/* The maximum number of ReferenceTypes. Must be a multiple of 32. */
#define UA_REFERENCETYPESET_MAX 256
typedef struct {
    UA_UInt32 bits[UA_REFERENCETYPESET_MAX / 32];
} UA_ReferenceTypeSet;

UA_EXPORT extern const UA_ReferenceTypeSet UA_REFERENCETYPESET_NONE;
UA_EXPORT extern const UA_ReferenceTypeSet UA_REFERENCETYPESET_ALL;

static UA_INLINE void
UA_ReferenceTypeSet_init(UA_ReferenceTypeSet *set) {
    memset(set, 0, sizeof(UA_ReferenceTypeSet));
}

static UA_INLINE UA_ReferenceTypeSet
UA_REFTYPESET(UA_Byte index) {
    UA_Byte i = index / 32, j = index % 32;
    UA_ReferenceTypeSet set;
    UA_ReferenceTypeSet_init(&set);
    set.bits[i] |= ((UA_UInt32)1) << j;
    return set;
}

static UA_INLINE void
UA_ReferenceTypeSet_add(UA_ReferenceTypeSet *set,
                        UA_Byte newIndex) {
    UA_Byte i = newIndex / 32, j = newIndex % 32;
    set->bits[i] |= ((UA_UInt32)1) << j;
}

static UA_INLINE UA_ReferenceTypeSet
UA_ReferenceTypeSet_union(const UA_ReferenceTypeSet setA,
                          const UA_ReferenceTypeSet setB) {
    UA_ReferenceTypeSet set;
    for(size_t i = 0; i < UA_REFERENCETYPESET_MAX / 32; i++)
        set.bits[i] = setA.bits[i] | setB.bits[i];
    return set;
}

static UA_INLINE UA_Boolean
UA_ReferenceTypeSet_contains(const UA_ReferenceTypeSet *set, UA_Byte index) {
    UA_Byte i = index / 32, j = index % 32;
    return !!(set->bits[i] & (((UA_UInt32)1) << j));
}

/**
 * Node Pointer
 * ------------
 * The "native" format for reference between nodes is the ExpandedNodeId. That
 * is, references can also point to external servers. In practice, most
 * references point to local nodes using numerical NodeIds from the
 * standard-defined namespace zero. In order to save space (and time),
 * pointer-tagging is used for compressed "NodePointer" representations.
 * Numerical NodeIds are immediately contained in the pointer. Full NodeIds and
 * ExpandedNodeIds are behind a pointer indirection. If the Nodestore supports
 * it, a NodePointer can also be an actual pointer to the target node.
 *
 * Depending on the processor architecture, some numerical NodeIds don't fit
 * into an immediate encoding and are kept as pointers. ExpandedNodeIds may be
 * internally translated to "normal" NodeIds. Use the provided functions to
 * generate NodePointers that fit the assumptions for the local architecture. */

/* Forward declaration. All node structures begin with the NodeHead. */
struct UA_NodeHead;
typedef struct UA_NodeHead UA_NodeHead;

/* Tagged Pointer structure. */
typedef union {
    uintptr_t immediate;                 /* 00: Small numerical NodeId */
    const UA_NodeId *id;                 /* 01: Pointer to NodeId */
    const UA_ExpandedNodeId *expandedId; /* 10: Pointer to ExternalNodeId */
    const UA_NodeHead *node;             /* 11: Pointer to a node */
} UA_NodePointer;

/* Sets the pointer to an immediate NodeId "ns=0;i=0" similar to a freshly
 * initialized UA_NodeId */
static UA_INLINE void
UA_NodePointer_init(UA_NodePointer *np) { np->immediate = 0; }

/* NodeId and ExpandedNodeId targets are freed */
void UA_EXPORT
UA_NodePointer_clear(UA_NodePointer *np);

/* Makes a deep copy */
UA_StatusCode UA_EXPORT
UA_NodePointer_copy(UA_NodePointer in, UA_NodePointer *out);

/* Test if an ExpandedNodeId or a local NodeId */
UA_Boolean UA_EXPORT
UA_NodePointer_isLocal(UA_NodePointer np);

UA_Order UA_EXPORT
UA_NodePointer_order(UA_NodePointer p1, UA_NodePointer p2);

static UA_INLINE UA_Boolean
UA_NodePointer_equal(UA_NodePointer p1, UA_NodePointer p2) {
    return (UA_NodePointer_order(p1, p2) == UA_ORDER_EQ);
}

/* Cannot fail. The resulting NodePointer can point to the memory from the
 * NodeId. Make a deep copy if required. */
UA_NodePointer UA_EXPORT
UA_NodePointer_fromNodeId(const UA_NodeId *id);

/* Cannot fail. The resulting NodePointer can point to the memory from the
 * ExpandedNodeId. Make a deep copy if required. */
UA_NodePointer UA_EXPORT
UA_NodePointer_fromExpandedNodeId(const UA_ExpandedNodeId *id);

/* Can point to the memory from the NodePointer */
UA_ExpandedNodeId UA_EXPORT
UA_NodePointer_toExpandedNodeId(UA_NodePointer np);

/* Can point to the memory from the NodePointer. Discards the ServerIndex and
 * NamespaceUri of a potential ExpandedNodeId inside the NodePointer. Test
 * before if the NodePointer is local. */
UA_NodeId UA_EXPORT
UA_NodePointer_toNodeId(UA_NodePointer np);

/**
 * Base Node Attributes
 * --------------------
 * Nodes contain attributes according to their node type. The base node
 * attributes are common to all node types. In the OPC UA :ref:`services`,
 * attributes are referred to via the :ref:`nodeid` of the containing node and
 * an integer :ref:`attribute-id`.
 *
 * Internally, open62541 uses ``UA_Node`` in places where the exact node type is
 * not known or not important. The ``nodeClass`` attribute is used to ensure the
 * correctness of casting from ``UA_Node`` to a specific node type. */

typedef struct {
    UA_NodePointer targetId;  /* Has to be the first entry */
    UA_UInt32 targetNameHash; /* Hash of the target's BrowseName. Set to zero
                               * if the target is remote. */
} UA_ReferenceTarget;

typedef struct UA_ReferenceTargetTreeElem {
    UA_ReferenceTarget target;   /* Has to be the first entry */
    UA_UInt32 targetIdHash;      /* Hash of the targetId */
    struct {
        struct UA_ReferenceTargetTreeElem *left;
        struct UA_ReferenceTargetTreeElem *right;
    } idTreeEntry;
    struct {
        struct UA_ReferenceTargetTreeElem *left;
        struct UA_ReferenceTargetTreeElem *right;
    } nameTreeEntry;
} UA_ReferenceTargetTreeElem;

/* List of reference targets with the same reference type and direction. Uses
 * either an array or a tree structure. The SDK will not change the type of
 * reference target structure internally. The nodestore implementations may
 * switch internally when a node is updated.
 *
 * The recommendation is to switch to a tree once the number of refs > 8. */
typedef struct {
    union {
        /* Organize the references in an array. Uses less memory, but incurs
         * lookups in linear time. Recommended if the number of references is
         * known to be small. */
        UA_ReferenceTarget *array;

        /* Organize the references in a tree for fast lookup. Use
         * UA_Node_addReference and UA_Node_deleteReference to modify the
         * tree-structure. The binary tree implementation (and absolute ordering
         * / duplicate browseNames are allowed) are not exposed otherwise in the
         * public API. */
        struct {
            UA_ReferenceTargetTreeElem *idRoot;   /* Lookup based on target id */
            UA_ReferenceTargetTreeElem *nameRoot; /* Lookup based on browseName*/
        } tree;
    } targets;
    size_t targetsSize;
    UA_Boolean hasRefTree; /* RefTree or RefArray? */
    UA_Byte referenceTypeIndex;
    UA_Boolean isInverse;
} UA_NodeReferenceKind;

/* Iterate over the references. Aborts when the first callback return a non-NULL
 * pointer and returns that pointer. Do not modify the reference targets during
 * the iteration. */
typedef void *
(*UA_NodeReferenceKind_iterateCallback)(void *context, UA_ReferenceTarget *target);

UA_EXPORT void *
UA_NodeReferenceKind_iterate(UA_NodeReferenceKind *rk,
                             UA_NodeReferenceKind_iterateCallback callback,
                             void *context);

/* Returns the entry for the targetId or NULL if not found */
UA_EXPORT const UA_ReferenceTarget *
UA_NodeReferenceKind_findTarget(const UA_NodeReferenceKind *rk,
                                const UA_ExpandedNodeId *targetId);

/* Switch between array and tree representation. Does nothing upon error (e.g.
 * out-of-memory). */
UA_EXPORT UA_StatusCode
UA_NodeReferenceKind_switch(UA_NodeReferenceKind *rk);

#ifdef UA_ENABLE_RBAC

/* Compact index stored in each node to reference a position in the server's
 * role-permissions array. Size configured via UA_ROLEPERMISSIONS_NODE_SIZE_BYTE. */
#if UA_ROLEPERMISSIONS_NODE_SIZE_BYTE == 2
typedef UA_UInt16 UA_PermissionIndex;
#define UA_PERMISSION_INDEX_INVALID 0xFFFF
#elif UA_ROLEPERMISSIONS_NODE_SIZE_BYTE == 4
typedef UA_UInt32 UA_PermissionIndex;
#define UA_PERMISSION_INDEX_INVALID 0xFFFFFFFF
#elif UA_ROLEPERMISSIONS_NODE_SIZE_BYTE == 8
typedef UA_UInt64 UA_PermissionIndex;
#define UA_PERMISSION_INDEX_INVALID 0xFFFFFFFFFFFFFFFF
#else
#error "UA_ROLEPERMISSIONS_NODE_SIZE_BYTE must be 2, 4, or 8"
#endif

/* Sentinel value for the refCount of a role-permission entry:
 * The entry originates from initial server configuration presets and
 * must not be deleted during server runtime. A nodestore implementation
 * may need this when managing role-permission storage. */
#define UA_ROLEPERMISSIONS_REFCOUNT_PROTECTED SIZE_MAX

#endif /* UA_ENABLE_RBAC */

/* Singly-linked LocalizedText list */
typedef struct UA_LocalizedTextListEntry {
    struct UA_LocalizedTextListEntry *next;
    UA_LocalizedText localizedText;
} UA_LocalizedTextListEntry;

/* Every Node starts with these attributes */
struct UA_NodeHead {
    UA_NodeId nodeId;
    UA_NodeClass nodeClass;
    UA_QualifiedName browseName;

    /* A node can have different localizations for displayName and description.
     * The server selects a suitable localization depending on the locale ids
     * that are set for the current session.
     *
     * Locales are added simply by writing a LocalizedText value with a new
     * locale. A locale can be removed by writing a LocalizedText value of the
     * corresponding locale with an empty text field. */
    UA_LocalizedTextListEntry *displayName;
    UA_LocalizedTextListEntry *description;

    UA_UInt32 writeMask;
    size_t referencesSize;
    UA_NodeReferenceKind *references;

    /* Members specific to open62541 */
    void *context;
    UA_Boolean constructed; /* Constructors were called */
#ifdef UA_ENABLE_RBAC
    UA_PermissionIndex permissionIndex; /* Index into server's rolePermissions array.
                                         * UA_PERMISSION_INDEX_INVALID means no specific
                                         * permissions configured (use defaults). */
#endif
#ifdef UA_ENABLE_SUBSCRIPTIONS
    UA_MonitoredItem *monitoredItems; /* MonitoredItems for Events and immediate
                                       * DataChanges (no sampling interval). */
#endif
};

/**
 * VariableNode
 * ------------ */

#define UA_NODE_VARIABLEATTRIBUTES                                      \
    /* Constraints on possible values */                                \
    UA_NodeId dataType;                                                 \
    UA_Int32 valueRank;                                                 \
    size_t arrayDimensionsSize;                                         \
    UA_UInt32 *arrayDimensions;                                         \
                                                                        \
    /* The current value */                                             \
    UA_ValueSourceType valueSourceType;                                 \
    union {                                                             \
        struct {                                                        \
            UA_DataValue value;                                         \
            UA_ValueSourceNotifications notifications;                  \
        } internal;                                                     \
        struct {                                                        \
            UA_atomic(UA_DataValue *)* value; /* double-pointer */      \
            UA_ValueSourceNotifications notifications;                  \
        } external;                                                     \
        UA_CallbackValueSource callback;                                \
    } valueSource;

typedef struct {
    UA_NodeHead head;
    UA_NODE_VARIABLEATTRIBUTES
    UA_Byte accessLevel;
    UA_Double minimumSamplingInterval;
    UA_Boolean historizing;

    /* Members specific to open62541 */
    UA_Boolean isDynamic; /* Some variables are "static" in the sense that they
                           * are not attached to a dynamic process in the
                           * background. Only dynamic variables conserve source
                           * and server timestamp for the value attribute.
                           * Static variables have timestamps of "now". */
} UA_VariableNode;

/**
 * VariableTypeNode
 * ---------------- */

typedef struct {
    UA_NodeHead head;
    UA_NODE_VARIABLEATTRIBUTES
    UA_Boolean isAbstract;

    /* Members specific to open62541 */
    UA_NodeTypeLifecycle lifecycle;
} UA_VariableTypeNode;

/**
 * MethodNode
 * ----------
 * The callback receives the inputs supplied in the Call request. When a Method
 * declares optional inputs, check inputSize before accessing them and apply
 * the Method's defaults for omitted trailing inputs. */

typedef struct {
    UA_NodeHead head;
    UA_Boolean executable;

    /* Members specific to open62541 */
    UA_MethodCallback method;
} UA_MethodNode;

/**
 * ObjectNode
 * ---------- */

typedef struct {
    UA_NodeHead head;
    UA_Byte eventNotifier;
} UA_ObjectNode;

/**
 * ObjectTypeNode
 * -------------- */

typedef struct {
    UA_NodeHead head;
    UA_Boolean isAbstract;

    /* Members specific to open62541 */
    UA_NodeTypeLifecycle lifecycle;
} UA_ObjectTypeNode;

/**
 * ReferenceTypeNode
 * ----------------- */

typedef struct {
    UA_NodeHead head;
    UA_Boolean isAbstract;
    UA_Boolean symmetric;
    UA_LocalizedText inverseName;

    /* Members specific to open62541 */
    UA_Byte referenceTypeIndex;
    UA_ReferenceTypeSet subTypes; /* contains the type itself as well */
} UA_ReferenceTypeNode;

/**
 * DataTypeNode
 * ------------ */

typedef struct {
    UA_NodeHead head;
    UA_Boolean isAbstract;
} UA_DataTypeNode;

/**
 * ViewNode
 * -------- */

typedef struct {
    UA_NodeHead head;
    UA_Byte eventNotifier;
    UA_Boolean containsNoLoops;
} UA_ViewNode;

/**
 * Node Union
 * ----------
 * A union that represents any kind of node. The node head can always be used.
 * Check the NodeClass before accessing specific content.
 */

typedef union {
    UA_NodeHead head;
    UA_VariableNode variableNode;
    UA_VariableTypeNode variableTypeNode;
    UA_MethodNode methodNode;
    UA_ObjectNode objectNode;
    UA_ObjectTypeNode objectTypeNode;
    UA_ReferenceTypeNode referenceTypeNode;
    UA_DataTypeNode dataTypeNode;
    UA_ViewNode viewNode;
} UA_Node;

/**
 * Nodestore
 * ---------
 * The following structurere defines the interaction between the server and
 * Nodestore backends. */

typedef void (*UA_NodestoreVisitor)(void *visitorCtx, const UA_Node *node);

struct UA_Nodestore {
    /* Nodestore context and lifecycle */
    void (*free)(UA_Nodestore *ns);

    /* The following definitions are used to create empty nodes of the different
     * node types. The memory is managed by the nodestore. Therefore, the node
     * has to be removed via a special deleteNode function. (If the new node is
     * not added to the nodestore.) */
    UA_Node * (*newNode)(UA_Nodestore *ns, UA_NodeClass nodeClass);

    void (*deleteNode)(UA_Nodestore *ns, UA_Node *node);

    /* _getNode returns a pointer to an immutable node. Call _releaseNode to
     * indicate when the pointer is no longer accessed.
     *
     * It can be indicated if only a subset of the attributes and references need
     * to be accessed. That is relevant when the nodestore accesses a slow
     * storage backend for the attributes. The attribute mask is a bitfield with
     * ORed entries from UA_NodeAttributesMask. If the attributes mask is empty,
     * then only the non-standard entries (context-pointer, callbacks, etc.) are
     * returned.
     *
     * The returned node always contains the context-pointer and other fields
     * specific to open626541 (not official attributes).
     *
     * The NodeStore does not complain if attributes and references that don't
     * exist (for that node) are requested. Attributes and references in
     * addition to those specified can be returned. For example, if the full
     * node already is kept in memory by the Nodestore. */
    const UA_Node * (*getNode)(UA_Nodestore *ns, const UA_NodeId *nodeId,
                               UA_UInt32 attributeMask,
                               UA_ReferenceTypeSet references,
                               UA_BrowseDirection referenceDirections);

    /* Similar to the normal _getNode. But it can take advantage of the
     * NodePointer structure, e.g. if it contains a direct pointer. */
    const UA_Node * (*getNodeFromPtr)(UA_Nodestore *ns, UA_NodePointer ptr,
                                      UA_UInt32 attributeMask,
                                      UA_ReferenceTypeSet references,
                                      UA_BrowseDirection referenceDirections);

    /* _getEditNode returns a pointer to a mutable version of the node. A
     * plugin implementation that keeps all nodes in RAM can return the same
     * pointer from _getNode and _getEditNode. The differences are more
     * important if, for example, nodes are stored in a backend database. Then
     * the _getEditNode version is used to indicate that modifications are
     * being made.
     *
     * Call _releaseNode to indicate when editing is done and the pointer is
     * no longer used. Note that changes are not (necessarily) visible in other
     * (const) node-pointers that were previously retrieved. Changes are however
     * visible in all newly retrieved node-pointers for the given NodeId after
     * calling _releaseNode.
     *
     * The attribute-mask and reference-description indicate if only a subset of
     * the attributes and references are to be modified. Other attributes and
     * references shall not be changed. This is a contract: through the
     * returned pointer the server accesses only the selected attributes and
     * references (and the non-standard entries such as the context pointer),
     * so a nodestore that composes nodes on demand may return a node that
     * carries only the selection rather than the complete node. */
    UA_Node * (*getEditNode)(UA_Nodestore *ns, const UA_NodeId *nodeId,
                             UA_UInt32 attributeMask,
                             UA_ReferenceTypeSet references,
                             UA_BrowseDirection referenceDirections);

    /* Similar to _getEditNode. But it can take advantage of the NodePointer
     * structure, e.g. if it contains a direct pointer. */
    UA_Node * (*getEditNodeFromPtr)(UA_Nodestore *ns, UA_NodePointer ptr,
                                    UA_UInt32 attributeMask,
                                    UA_ReferenceTypeSet references,
                                    UA_BrowseDirection referenceDirections);

    /* Release a node that has been retrieved with ``getNode`` or
     * ``getNodeFromPtr``. */
    void (*releaseNode)(UA_Nodestore *ns, const UA_Node *node);

    /* Returns an editable copy of the same logical node (needs to be deleted
     * with the deleteNode function or inserted / replaced into the nodestore).
     * Runtime state such as MonitoredItem associations is not copied. A
     * successful replacement must transfer that state from the old node to
     * the replacement. */
    UA_StatusCode (*getNodeCopy)(UA_Nodestore *ns, const UA_NodeId *nodeId,
                                 UA_Node **outNode);

    /* Inserts a new node into the nodestore. If the NodeId is zero, then a
     * fresh numeric NodeId is assigned. If insertion fails, the node is
     * deleted. */
    UA_StatusCode (*insertNode)(UA_Nodestore *ns, UA_Node *node,
                                UA_NodeId *addedNodeId);

    /* To replace a node, get an editable copy of the node, edit and replace
     * with this function. If the node was already replaced since the copy was
     * made, UA_STATUSCODE_BADINTERNALERROR is returned. If the NodeId is not
     * found, UA_STATUSCODE_BADNODEIDUNKNOWN is returned. In both error cases,
     * the editable node is deleted. */
    UA_StatusCode (*replaceNode)(UA_Nodestore *ns, UA_Node *node);

    /* Removes a node from the nodestore. */
    UA_StatusCode (*removeNode)(UA_Nodestore *ns, const UA_NodeId *nodeId);

    /* Optional single-reference mutation. If editReference is NULL, the server
     * uses getEditNode to add or delete the reference. A nodestore may omit
     * editReference from a designated initializer or leave it unset after
     * zero-initializing UA_Nodestore. When filling uninitialized storage field
     * by field, set editReference to NULL explicitly if unused.
     *
     * A callback can return BADNOTSUPPORTED to use the same fallback for an
     * individual edit. Otherwise return the status codes of the fallback. The
     * caller relies on them for the second direction of the reference:
     *
     * - BADNODEIDUNKNOWN if the node does not exist
     * - BADDUPLICATEREFERENCENOTALLOWED if the added reference exists already
     *   (see UA_Node_addReference)
     * - UNCERTAINREFERENCENOTDELETED if the deleted reference does not exist
     *   (see UA_Node_deleteReference)
     *
     * A failed operation must leave the node unchanged. The caller serializes
     * access and performs validation/model-change events. If the second
     * direction cannot be added, the caller removes the first one again with
     * this callback. */
    UA_StatusCode (*editReference)(UA_Nodestore *ns, const UA_NodeId *nodeId,
                                  UA_Byte referenceTypeIndex, UA_Boolean isForward,
                                  const UA_ExpandedNodeId *target,
                                  UA_UInt32 targetNameHash, UA_Boolean add);

    /* Maps the ReferenceTypeIndex used for the references to the NodeId of the
     * ReferenceType. The returned pointer is stable until the Nodestore is
     * deleted. */
    const UA_NodeId * (*getReferenceTypeId)(UA_Nodestore *ns,
                                            UA_Byte refTypeIndex);

    /* Execute a callback for every node in the nodestore. */
    void (*iterate)(UA_Nodestore *ns, UA_NodestoreVisitor visitor,
                    void *visitorCtx);

    /* Optional additional references for Browse and BrowseNext. Leave NULL
     * to browse only the references stored on the node. The server returns
     * those references first across all pages. Supply only additional ones.
     *
     * referenceTypes is the resolved set of requested types and subtypes.
     * Apply the BrowseDescription's direction, nodeClassMask and resultMask,
     * using the preferred locales in localeIds for display names.
     *
     * An empty continuationPoint starts enumeration. Return at most
     * availableSlots references. If more remain, result->continuationPoint
     * identifies the first unreturned match. Otherwise leave it empty.
     * The server calls only with positive availableSlots. When node references
     * exactly fill a page, the first call is deferred until BrowseNext.
     *
     * Each browse has its own token, including interleaved browses of the
     * same node. Tokens must be self-contained so they can be discarded on
     * release or session close. A stable table index can serve as a token.
     * Return BADCONTINUATIONPOINTINVALID if a token can no longer be resumed.
     *
     * The server initializes result and takes ownership of its references
     * and token. Report errors in result->statusCode. All inputs are borrowed
     * for the duration of the call. */
    void (*browseReferences)(UA_Nodestore *ns,
                             const UA_BrowseDescription *description,
                             const UA_ReferenceTypeSet *referenceTypes,
                             size_t localeIdsSize, const UA_LocaleId *localeIds,
                             const UA_ByteString *continuationPoint,
                             UA_UInt32 availableSlots, UA_BrowseResult *result);
};

/* Attributes must be of a matching type (VariableAttributes, ObjectAttributes,
 * and so on). The attributes are copied. Note that the attributes structs do
 * not contain NodeId, NodeClass and BrowseName. The NodeClass of the node needs
 * to be correctly set before calling this method. This method does not call
 * UA_Node_clear internally when an error is encountered. */
UA_StatusCode UA_EXPORT
UA_Node_setAttributes(UA_Node *node, const void *attributes,
                      const UA_DataType *attributeType);

/* Nodes can carry multiples locales for DisplayName and Description. The
 * following inserts a new locales or updates an existing one with new text. */
UA_EXPORT UA_StatusCode
UA_Node_insertOrUpdateDisplayName(UA_Node *node,
                                  const UA_LocalizedText *displayName);

UA_EXPORT UA_StatusCode
UA_Node_insertOrUpdateDescription(UA_Node *node,
                                  const UA_LocalizedText *description);

/* Reset the destination node and copy the content of the source. Runtime
 * MonitoredItem associations are not copied. */
UA_StatusCode UA_EXPORT
UA_Node_copy(const UA_Node *src, UA_Node *dst);

/* Allocate new node and copy the values from src */
UA_EXPORT UA_Node *
UA_Node_copy_alloc(const UA_Node *src);

/* Add a single reference to the node */
UA_StatusCode UA_EXPORT
UA_Node_addReference(UA_Node *node, UA_Byte refTypeIndex, UA_Boolean isForward,
                     const UA_ExpandedNodeId *targetNodeId,
                     UA_UInt32 targetBrowseNameHash);

/* Delete a single reference from the node */
UA_StatusCode UA_EXPORT
UA_Node_deleteReference(UA_Node *node, UA_Byte refTypeIndex, UA_Boolean isForward,
                        const UA_ExpandedNodeId *targetNodeId);

/* Deletes references from the node which are not matching any type in the given
 * array. Could be used to e.g. delete all the references, except
 * 'HASMODELINGRULE' */
void UA_EXPORT
UA_Node_deleteReferencesSubset(UA_Node *node, const UA_ReferenceTypeSet *keepSet);

/* Delete all references of the node */
void UA_EXPORT
UA_Node_deleteReferences(UA_Node *node);

/* Remove all malloc'ed members of the node and reset */
void UA_EXPORT
UA_Node_clear(UA_Node *node);

_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/plugin/accesscontrol_default.h" ****/

/* This work is licensed under a Creative Commons CCZero 1.0 Universal License.
 * See http://creativecommons.org/publicdomain/zero/1.0/ for more information.
 *
 *    Copyright 2016-2017 (c) Fraunhofer IOSB (Author: Julius Pfrommer)
 *    Copyright 2017 (c) Stefan Profanter, fortiss GmbH
 */



_UA_BEGIN_DECLS

typedef struct {
    UA_String username;
    UA_ByteString password;
} UA_UsernamePasswordLogin;

typedef UA_StatusCode (*UA_UsernamePasswordLoginCallback)
    (const UA_String *userName, const UA_ByteString *password,
    size_t usernamePasswordLoginSize, const UA_UsernamePasswordLogin
    *usernamePasswordLogin, void **sessionContext, void *loginContext);

/* Default access control. The login can be anonymous, username-password or
 * certificate-based. A logged-in user has all access rights.
 *
 * The plugin stores the UserIdentityToken in the session context. So that
 * cannot be used for other purposes.
 *
 * The certificate verification plugin lifecycle is moved to the access control
 * system. So it is cleared up eventually together with the AccessControl. */
UA_EXPORT UA_StatusCode
UA_AccessControl_default(UA_ServerConfig *config,
                         UA_Boolean allowAnonymous,
                         const UA_String *userTokenPolicyUri,
                         size_t usernamePasswordLoginSize,
                         const UA_UsernamePasswordLogin *usernamePasswordLogin);

UA_EXPORT UA_StatusCode
UA_AccessControl_defaultWithLoginCallback(UA_ServerConfig *config,
                                          UA_Boolean allowAnonymous,
                                          const UA_String *userTokenPolicyUri,
                                          size_t usernamePasswordLoginSize,
                                          const UA_UsernamePasswordLogin *usernamePasswordLogin,
                                          UA_UsernamePasswordLoginCallback loginCallback,
                                          void *loginContext);

_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/plugin/certificategroup_default.h" ****/

/* This work is licensed under a Creative Commons CCZero 1.0 Universal License.
 * See http://creativecommons.org/publicdomain/zero/1.0/ for more information.
 *
 *    Copyright 2018 (c) Mark Giraud, Fraunhofer IOSB
 *    Copyright 2019 (c) Kalycito Infotech Private Limited
 *    Copyright 2024 (c) Fraunhofer IOSB (Author: Noel Graf)
 */



_UA_BEGIN_DECLS

/* Accepts all certificates. Leaves verifyCertificate NULL. */
UA_EXPORT void
UA_CertificateGroup_AcceptAll(UA_CertificateGroup *certGroup);

#ifdef UA_ENABLE_ENCRYPTION
/*
 * Initialises and configures a certificate group with an in-memory backend.
 * The trustList parameter allows for the pre-configuration of the group with certificate files.
 *
 * **Configuration parameters for the Certificate Memorystore backend**
 *
 * 0:max-trust-listsize [uint32]
 *    The maximum trust list size in bytes. (default 64KiB).
 *
 * 0:max-rejected-listsize [uint32]
 *    The maximum number of certificate files that can be stored in the rejected list.
 *    (default: 100).
 *
 * Keys in namespace zero are reserved for the plugin. Unknown namespace zero
 * keys and values of the wrong data type are rejected with an error. Keys in
 * other namespaces are ignored.
 *
 * With OpenSSL, the deprecated keys 0:maxTrustListSize and
 * 0:maxRejectedListSize are still accepted and log a warning. They are
 * replaced by the keys above.
 */
UA_EXPORT UA_StatusCode
UA_CertificateGroup_Memorystore(UA_CertificateGroup *certGroup,
                                UA_NodeId *certificateGroupId,
                                const UA_TrustListDataType *trustList,
                                const UA_Logger *logger,
                                const UA_KeyValueMap *params);

#if defined(__linux__) || defined(UA_ARCHITECTURE_WIN32) || defined(__APPLE__) || defined(__OpenBSD__)
/*
 * Initialises and configures a certificate group with a filestore backend.
 *
 * The path to the PKI (Public Key Infrastructure) folder can be specified.
 * If the folder (pki) does not exist at the specified location, it will be created automatically.
 * The folder structure follows the guidelines outlined in the OPC UA Part 12 F.1 specification.
 * If no path is provided, the default location used will be the current execution path.
 *
 * **Configuration parameters for the Certificate Filestore backend**
 *
 * 0:max-trust-listsize [uint32]
 *    The maximum trust list size in bytes. (default 64KiB).
 *
 * 0:max-rejected-listsize [uint32]
 *    The maximum number of certificate files that can be stored in the rejected list.
 *    (default: 100).
 *
 * The parameters are handled as for the Memorystore backend.
 *
 * **PKI folder structure**
 *
 * pki
 * ├── ApplCerts
 * │   ├── issuer
 * │   │   ├── certs
 * │   │   └── crl
 * │   ├── own
 * │   │   ├── certs
 * │   │   └── private
 * │   ├── rejected
 * │   │   └── certs
 * │   └── trusted
 * │       ├── certs
 * │       └── crl
 * ├── UserTokenCerts
 * │   ├── issuer
 * │   │   ├── certs
 * │   │   └── crl
 * │   ├── own
 * │   │   ├── certs
 * │   │   └── private
 * │   ├── rejected
 * │   │   └── certs
 * │   └── trusted
 * │       ├── certs
 * │       └── crl
 *
 */
UA_EXPORT UA_StatusCode
UA_CertificateGroup_Filestore(UA_CertificateGroup *certGroup,
                              UA_NodeId *certificateGroupId,
                              const UA_String storePath,
                              const UA_Logger *logger,
                              const UA_KeyValueMap *params);
#endif /* supported filestore platforms */

#endif /* UA_ENABLE_ENCRYPTION */

_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/plugin/log_stdout.h" ****/

/* This work is licensed under a Creative Commons CCZero 1.0 Universal License.
 * See http://creativecommons.org/publicdomain/zero/1.0/ for more information.
 *
 *    Copyright 2016, 2018 (c) Fraunhofer IOSB (Author: Julius Pfrommer)
 */



_UA_BEGIN_DECLS

extern UA_EXPORT const UA_Logger UA_Log_Stdout_; /* Logger structure */
extern UA_EXPORT const UA_Logger *UA_Log_Stdout; /* Shorthand pointer */

/* Returns a logger for messages up to the specified level */
UA_EXPORT UA_Logger
UA_Log_Stdout_withLevel(UA_LogLevel minlevel);

/* Allocates memory for the logger. Automatically cleared up via _clear. */
UA_EXPORT UA_Logger *
UA_Log_Stdout_new(UA_LogLevel minlevel);

_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/plugin/nodestore_default.h" ****/

/* This work is licensed under a Creative Commons CCZero 1.0 Universal License.
 * See http://creativecommons.org/publicdomain/zero/1.0/ for more information.
 *
 *    Copyright 2019 (c) Julius Pfrommer, Fraunhofer IOSB
 */



_UA_BEGIN_DECLS

/* The ZipTree Nodestore holds all nodes in RAM in a tree structure. The lookup
 * time is about O(log n). Adding/removing nodes does not require resizing of
 * the underlying array with the linear overhead.
 *
 *  For most usage scenarios the hash-map Nodestore will be faster.
 */
UA_EXPORT UA_Nodestore * UA_Nodestore_ZipTree(void);

_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/server_config_default.h" ****/

/* This work is licensed under a Creative Commons CCZero 1.0 Universal License.
 * See http://creativecommons.org/publicdomain/zero/1.0/ for more information.
 *
 *    Copyright 2017 (c) Fraunhofer IOSB (Author: Julius Pfrommer)
 *    Copyright 2017 (c) Stefan Profanter, fortiss GmbH
 *    Copyright 2018 (c) Mark Giraud, Fraunhofer IOSB
 *    Copyright 2019 (c) Kalycito Infotech Private Limited
 *    Copyright 2024 (c) Siemens AG (Authors: Tin Raic, Thomas Zeschg)
 *    Copyright 2026 (c) o6 Automation GmbH (Author: Andreas Ebner)
 */



_UA_BEGIN_DECLS

/**********************/
/* Default Connection */
/**********************/

extern const UA_EXPORT
UA_ConnectionConfig UA_ConnectionConfig_default;

/*************************/
/* Default Server Config */
/*************************/

/* Creates a new server config with one endpoint and custom buffer size.
 *
 * The config will set the tcp network layer to the given port and adds a single
 * endpoint with the security policy ``SecurityPolicy#None`` to the server.
 * If the port is set to 0, it will be dynamically assigned.
 * A server certificate may be supplied but is optional.
 *
 * Note: only ``recvBufferSize`` is used; it is stored in ``config->tcpBufSize``
 * and drives both ``connConfig.recvBufferSize`` and ``connConfig.sendBufferSize``.
 * ``sendBufferSize`` is kept in the signature for compatibility but ignored.
 * A value of 0 lets the underlying ConnectionManager choose its default
 * (architecture-dependent, see the recv-bufsize/send-bufsize CM parameters).
 *
 * @param portNumber The port number for the tcp network layer
 * @param certificate Optional certificate for the server endpoint. Can be
 *        ``NULL``.
 * @param sendBufferSize Ignored (kept for compatibility); pass the same value
 *        as ``recvBufferSize``.
 * @param recvBufferSize The size in bytes for the network send AND receive
 *        buffer (0 = architecture-dependent default).
 *
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_setMinimalCustomBuffer(UA_ServerConfig *config,
                                       UA_UInt16 portNumber,
                                       const UA_ByteString *certificate,
                                       UA_UInt32 sendBufferSize,
                                       UA_UInt32 recvBufferSize);

/* Creates a new server config with one endpoint.
 *
 * The config will set the tcp network layer to the given port and adds a single
 * endpoint with the security policy ``SecurityPolicy#None`` to the server. A
 * server certificate may be supplied but is optional. */
UA_INLINABLE( UA_StatusCode
UA_ServerConfig_setMinimal(UA_ServerConfig *config, UA_UInt16 portNumber,
                           const UA_ByteString *certificate) ,{
    return UA_ServerConfig_setMinimalCustomBuffer(config, portNumber,
                                                  certificate, 0, 0);
})

#ifdef UA_ENABLE_ENCRYPTION

UA_EXPORT UA_StatusCode
UA_ServerConfig_setDefaultWithSecurityPolicies(UA_ServerConfig *conf,
                                               UA_UInt16 portNumber,
                                               const UA_ByteString *certificate,
                                               const UA_ByteString *privateKey,
                                               const UA_ByteString *trustList,
                                               size_t trustListSize,
                                               const UA_ByteString *issuerList,
                                               size_t issuerListSize,
                                               const UA_ByteString *revocationList,
                                               size_t revocationListSize);

/* This function adds only secure security policies to the policy list,
 * explicitly excluding the 'None' policy.
 * Because of this, clients cannot retrieve the server certificate
 * or access the server’s exposed endpoints.
 * As a result, connections can only be established in 'direct' way. */
UA_EXPORT UA_StatusCode
UA_ServerConfig_setDefaultWithSecureSecurityPolicies(UA_ServerConfig *conf,
                                                     UA_UInt16 portNumber,
                                                     const UA_ByteString *certificate,
                                                     const UA_ByteString *privateKey,
                                                     const UA_ByteString *trustList,
                                                     size_t trustListSize,
                                                     const UA_ByteString *issuerList,
                                                     size_t issuerListSize,
                                                     const UA_ByteString *revocationList,
                                                     size_t revocationListSize);

#if defined(__linux__) || defined(UA_ARCHITECTURE_WIN32)

UA_EXPORT UA_StatusCode
UA_ServerConfig_setDefaultWithFilestore(UA_ServerConfig *conf,
                                        UA_UInt16 portNumber,
                                        const UA_ByteString *certificate,
                                        const UA_ByteString *privateKey,
                                        const UA_String storePath);

#endif /* defined(__linux__) || defined(UA_ARCHITECTURE_WIN32) */

#endif /* UA_ENABLE_ENCRYPTION */

/* Creates a server config on the default port 4840 with no server
 * certificate. HTTP and WebSocket ConnectionManagers must be registered
 * explicitly after configuring security. A borrowed group must have a stable
 * address: use the final server's config or application-owned storage. */
UA_INLINABLE( UA_StatusCode
UA_ServerConfig_setDefault(UA_ServerConfig *config) ,{
    return UA_ServerConfig_setMinimal(config, 4840, NULL);
})

/* Creates a new server config with no security policies and no endpoints.
 *
 * It initializes reasonable defaults for many things, but does not
 * add any security policies and endpoints.
 * Use the various UA_ServerConfig_addXxx functions to add them.
 * The config will set the tcp network layer to the default port 4840 if the
 * eventloop is not already set.
 *
 * @param conf The configuration to manipulate
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_setBasics(UA_ServerConfig *conf);

/* Creates a new server config with no security policies and no endpoints.
 *
 * It initializes reasonable defaults for many things, but does not
 * add any security policies and endpoints.
 * Use the various UA_ServerConfig_addXxx functions to add them.
 * The config will set the tcp network layer to the given port if the
 * eventloop is not already set.
 * If the port is set to 0, it will be dynamically assigned.
 *
 * @param conf The configuration to manipulate
 * @param portNumber The port number for the tcp network layer
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_setBasics_withPort(UA_ServerConfig *conf,
                                   UA_UInt16 portNumber);

/* Adds the security policy ``SecurityPolicy#None`` to the server. A
 * server certificate may be supplied but is optional.
 *
 * @param config The configuration to manipulate
 * @param certificate The optional server certificate.
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyNone(UA_ServerConfig *config,
                                      const UA_ByteString *certificate);

#ifdef UA_ENABLE_ENCRYPTION

/* Adds the security policy ``SecurityPolicy#Basic128Rsa15`` to the server. A
 * server certificate may be supplied but is optional.
 *
 * Certificate verification should be configured before calling this
 * function. See PKI plugin.
 *
 * @param config The configuration to manipulate
 * @param certificate The server certificate.
 * @param privateKey The private key that corresponds to the certificate.
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyBasic128Rsa15(UA_ServerConfig *config,
                                               const UA_ByteString *certificate,
                                               const UA_ByteString *privateKey);

/* Adds the security policy ``SecurityPolicy#Basic256`` to the server. A
 * server certificate may be supplied but is optional.
 *
 * Certificate verification should be configured before calling this
 * function. See PKI plugin.
 *
 * @param config The configuration to manipulate
 * @param certificate The server certificate.
 * @param privateKey The private key that corresponds to the certificate.
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyBasic256(UA_ServerConfig *config,
                                          const UA_ByteString *certificate,
                                          const UA_ByteString *privateKey);

/* Adds the security policy ``SecurityPolicy#Basic256Sha256`` to the server. A
 * server certificate may be supplied but is optional.
 *
 * Certificate verification should be configured before calling this
 * function. See PKI plugin.
 *
 * @param config The configuration to manipulate
 * @param certificate The server certificate.
 * @param privateKey The private key that corresponds to the certificate.
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyBasic256Sha256(UA_ServerConfig *config,
                                                const UA_ByteString *certificate,
                                                const UA_ByteString *privateKey);

/* Adds the security policy ``SecurityPolicy#Aes128Sha256RsaOaep`` to the server. A
 * server certificate may be supplied but is optional.
 *
 * Certificate verification should be configured before calling this
 * function. See PKI plugin.
 *
 * @param config The configuration to manipulate
 * @param certificate The server certificate.
 * @param privateKey The private key that corresponds to the certificate.
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyAes128Sha256RsaOaep(UA_ServerConfig *config,
                                                     const UA_ByteString *certificate,
                                                     const UA_ByteString *privateKey);

/* Adds the security policy ``SecurityPolicy#Aes256Sha256RsaPss`` to the server. A
 * server certificate may be supplied but is optional.
 *
 * Certificate verification should be configured before calling this
 * function. See PKI plugin.
 *
 * @param config The configuration to manipulate
 * @param certificate The server certificate.
 * @param privateKey The private key that corresponds to the certificate.
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyAes256Sha256RsaPss(UA_ServerConfig *config,
                                                    const UA_ByteString *certificate,
                                                    const UA_ByteString *privateKey);

/* Adds the security policy ``SecurityPolicy#EccNistP256`` to the server. A
 * server certificate may be supplied but is optional.
 *
 * Deprecated (OPC UA Part 7): superseded by the AEAD policies
 * ``EccNistP256_AesGcm`` / ``EccNistP256_ChaChaPoly``. No longer part of the
 * default policy set; call this function to add it explicitly.
 *
 * Certificate verification should be configured before calling this
 * function. See PKI plugin.
 *
 * @param config The configuration to manipulate
 * @param certificate The server certificate.
 * @param privateKey The private key that corresponds to the certificate.
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccNistP256(UA_ServerConfig *config,
                                                     const UA_ByteString *certificate,
                                                     const UA_ByteString *privateKey);

/* Adds the security policy ``SecurityPolicy#EccNistP256_AesGcm`` to the
 * server. A server certificate may be supplied but is optional.
 *
 * Certificate verification should be configured before calling this
 * function. See PKI plugin.
 *
 * @param config The configuration to manipulate
 * @param certificate The server certificate.
 * @param privateKey The private key that corresponds to the certificate.
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccNistP256AesGcm(UA_ServerConfig *config,
                                                    const UA_ByteString *certificate,
                                                    const UA_ByteString *privateKey);

UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccNistP256ChaChaPoly(UA_ServerConfig *config,
                                                       const UA_ByteString *certificate,
                                                       const UA_ByteString *privateKey);

/* Deprecated (OPC UA Part 7): superseded by the AEAD policies
 * ``EccNistP384_AesGcm`` / ``EccNistP384_ChaChaPoly``. No longer part of the
 * default policy set; call this function to add it explicitly. */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccNistP384(UA_ServerConfig *config,
                                             const UA_ByteString *certificate,
                                             const UA_ByteString *privateKey);

/* Deprecated (OPC UA Part 7): superseded by the AEAD policies
 * ``EccBrainpoolP256r1_AesGcm`` / ``EccBrainpoolP256r1_ChaChaPoly``. No longer
 * part of the default policy set; call this function to add it explicitly. */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccBrainpoolP256r1(UA_ServerConfig *config,
                                                    const UA_ByteString *certificate,
                                                    const UA_ByteString *privateKey);

/* Deprecated (OPC UA Part 7): superseded by the AEAD policies
 * ``EccBrainpoolP384r1_AesGcm`` / ``EccBrainpoolP384r1_ChaChaPoly``. No longer
 * part of the default policy set; call this function to add it explicitly. */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccBrainpoolP384r1(UA_ServerConfig *config,
                                                    const UA_ByteString *certificate,
                                                    const UA_ByteString *privateKey);

/* Deprecated (OPC UA Part 7): superseded by the AEAD policies
 * ``EccCurve25519_AesGcm`` / ``EccCurve25519_ChaChaPoly``. No longer part of
 * the default policy set; call this function to add it explicitly. */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccCurve25519(UA_ServerConfig *config,
                                               const UA_ByteString *certificate,
                                               const UA_ByteString *privateKey);

/* Deprecated (OPC UA Part 7): superseded by the AEAD policies
 * ``EccCurve448_AesGcm`` / ``EccCurve448_ChaChaPoly``. No longer part of the
 * default policy set; call this function to add it explicitly. */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccCurve448(UA_ServerConfig *config,
                                             const UA_ByteString *certificate,
                                             const UA_ByteString *privateKey);

/* The ECC AEAD SecurityPolicies of OPC UA Part 7 that are not part of the
 * default policy set: a server certificate is valid for exactly one curve, so
 * an application adds the policies matching the certificate it holds. The
 * certificate must be on the curve of the policy (Ed25519/Ed448 for the
 * curve25519/curve448 policies), otherwise BadCertificateInvalid is returned.
 * OpenSSL only. */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccNistP384AesGcm(UA_ServerConfig *config,
                                                   const UA_ByteString *certificate,
                                                   const UA_ByteString *privateKey);

UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccNistP384ChaChaPoly(UA_ServerConfig *config,
                                                       const UA_ByteString *certificate,
                                                       const UA_ByteString *privateKey);

UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccBrainpoolP256r1AesGcm(UA_ServerConfig *config,
                                                          const UA_ByteString *certificate,
                                                          const UA_ByteString *privateKey);

UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccBrainpoolP256r1ChaChaPoly(UA_ServerConfig *config,
                                                              const UA_ByteString *certificate,
                                                              const UA_ByteString *privateKey);

UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccBrainpoolP384r1AesGcm(UA_ServerConfig *config,
                                                          const UA_ByteString *certificate,
                                                          const UA_ByteString *privateKey);

UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccBrainpoolP384r1ChaChaPoly(UA_ServerConfig *config,
                                                              const UA_ByteString *certificate,
                                                              const UA_ByteString *privateKey);

UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccCurve25519AesGcm(UA_ServerConfig *config,
                                                     const UA_ByteString *certificate,
                                                     const UA_ByteString *privateKey);

UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccCurve25519ChaChaPoly(UA_ServerConfig *config,
                                                         const UA_ByteString *certificate,
                                                         const UA_ByteString *privateKey);

UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccCurve448AesGcm(UA_ServerConfig *config,
                                                   const UA_ByteString *certificate,
                                                   const UA_ByteString *privateKey);

UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicyEccCurve448ChaChaPoly(UA_ServerConfig *config,
                                                       const UA_ByteString *certificate,
                                                       const UA_ByteString *privateKey);

/* Adds all supported security policies and sets up certificate
 * validation procedures.
 *
 * Certificate verification should be configured before calling this
 * function. See PKI plugin.
 *
 * @param config The configuration to manipulate
 * @param certificate The server certificate.
 * @param privateKey The private key that corresponds to the certificate.
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addAllSecurityPolicies(UA_ServerConfig *config,
                                       const UA_ByteString *certificate,
                                       const UA_ByteString *privateKey);

UA_EXPORT UA_StatusCode
UA_ServerConfig_addAllSecureSecurityPolicies(UA_ServerConfig *config,
                                       const UA_ByteString *certificate,
                                       const UA_ByteString *privateKey);

#if defined(__linux__) || defined(UA_ARCHITECTURE_WIN32)

/* Adds a filestore security policy based on a given security policy to the server.
 *
 * Certificate verification should be configured before calling this
 * function. See PKI plugin.
 *
 * @param config The configuration to manipulate.
 * @param innerPolicy The policy that should be used as the base.
 * @param storePath The path to the pki folder.
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicy_Filestore(UA_ServerConfig *config,
                                            UA_SecurityPolicy *innerPolicy,
                                            const UA_String storePath);

/* Adds all supported security policies and sets up certificate
 * validation procedures.
 *
 * Certificate verification should be configured before calling this
 * function. See PKI plugin.
 *
 * @param config The configuration to manipulate
 * @param certificate The server certificate.
 * @param privateKey The private key that corresponds to the certificate.
 * @param storePath The path to the pki folder.
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addSecurityPolicies_Filestore(UA_ServerConfig *config,
                                              const UA_ByteString *certificate,
                                              const UA_ByteString *privateKey,
                                              const UA_String storePath);
#endif /* defined(__linux__) || defined(UA_ARCHITECTURE_WIN32) */

#endif /* UA_ENABLE_ENCRYPTION */

/* Adds an endpoint for the given security policy and mode. The security
 * policy has to be added already. See UA_ServerConfig_addXxx functions.
 *
 * @param config The configuration to manipulate
 * @param securityPolicyUri The security policy for which to add the endpoint.
 * @param securityMode The security mode for which to add the endpoint.
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addEndpoint(UA_ServerConfig *config, const UA_String securityPolicyUri,
                            UA_MessageSecurityMode securityMode);

/* Adds endpoints for all configured security policies in each mode.
 *
 * @param config The configuration to manipulate
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addAllEndpoints(UA_ServerConfig *config);

/* Adds endpoints for all secure configured security policies in each mode.
 *
 * @param config The configuration to manipulate
 */
UA_EXPORT UA_StatusCode
UA_ServerConfig_addAllSecureEndpoints(UA_ServerConfig *config);

_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/client_config_default.h" ****/

/* This work is licensed under a Creative Commons CCZero 1.0 Universal License.
 * See http://creativecommons.org/publicdomain/zero/1.0/ for more information.
 *
 *    Copyright 2017 (c) Fraunhofer IOSB (Author: Julius Pfrommer)
 *    Copyright 2017 (c) Stefan Profanter, fortiss GmbH
 *    Copyright 2018 (c) Mark Giraud, Fraunhofer IOSB
 */



_UA_BEGIN_DECLS

/* Register HTTP and WebSocket ConnectionManagers explicitly after configuring
 * security. A borrowed group must have a stable address: use the final client's
 * config or application-owned storage. */
UA_StatusCode UA_EXPORT
UA_ClientConfig_setDefault(UA_ClientConfig *config);

#ifdef UA_ENABLE_ENCRYPTION
/* Replaces the configured encryption policies. Previous policy arrays are
 * retained until the configuration is cleared, preserving references held by
 * open SecureChannels and Sessions, including across repeated calls. */
UA_StatusCode UA_EXPORT
UA_ClientConfig_setDefaultEncryption(UA_ClientConfig *config,
                                     UA_ByteString localCertificate,
                                     UA_ByteString privateKey,
                                     const UA_ByteString *trustList,
                                     size_t trustListSize,
                                     const UA_ByteString *revocationList,
                                     size_t revocationListSize);
#endif

#if defined(UA_ENABLE_ENCRYPTION_OPENSSL)
/* The ECC AEAD SecurityPolicies of OPC UA Part 7. Each function adds the policy
 * with the given application certificate (which must be on the curve of the
 * policy, Ed25519/Ed448 for curve25519/curve448) to the SecureChannel policies
 * of the client. Most of them are not part of the default policy set of
 * UA_ClientConfig_setDefaultEncryption, which replaces the policies: call them
 * afterwards. UA_ClientConfig_setAuthenticationCert adds an instance with the
 * user certificate for every ECC AEAD policy configured at that point. Open
 * SecureChannels and Sessions keep working with the previous policy array. */
UA_StatusCode UA_EXPORT
UA_ClientConfig_addSecurityPolicyEccNistP256AesGcm(UA_ClientConfig *config,
                                                   const UA_ByteString *certificate,
                                                   const UA_ByteString *privateKey);

UA_StatusCode UA_EXPORT
UA_ClientConfig_addSecurityPolicyEccNistP256ChaChaPoly(UA_ClientConfig *config,
                                                       const UA_ByteString *certificate,
                                                       const UA_ByteString *privateKey);

UA_StatusCode UA_EXPORT
UA_ClientConfig_addSecurityPolicyEccNistP384AesGcm(UA_ClientConfig *config,
                                                   const UA_ByteString *certificate,
                                                   const UA_ByteString *privateKey);

UA_StatusCode UA_EXPORT
UA_ClientConfig_addSecurityPolicyEccNistP384ChaChaPoly(UA_ClientConfig *config,
                                                       const UA_ByteString *certificate,
                                                       const UA_ByteString *privateKey);

UA_StatusCode UA_EXPORT
UA_ClientConfig_addSecurityPolicyEccBrainpoolP256r1AesGcm(UA_ClientConfig *config,
                                                          const UA_ByteString *certificate,
                                                          const UA_ByteString *privateKey);

UA_StatusCode UA_EXPORT
UA_ClientConfig_addSecurityPolicyEccBrainpoolP256r1ChaChaPoly(UA_ClientConfig *config,
                                                              const UA_ByteString *certificate,
                                                              const UA_ByteString *privateKey);

UA_StatusCode UA_EXPORT
UA_ClientConfig_addSecurityPolicyEccBrainpoolP384r1AesGcm(UA_ClientConfig *config,
                                                          const UA_ByteString *certificate,
                                                          const UA_ByteString *privateKey);

UA_StatusCode UA_EXPORT
UA_ClientConfig_addSecurityPolicyEccBrainpoolP384r1ChaChaPoly(UA_ClientConfig *config,
                                                              const UA_ByteString *certificate,
                                                              const UA_ByteString *privateKey);

UA_StatusCode UA_EXPORT
UA_ClientConfig_addSecurityPolicyEccCurve25519AesGcm(UA_ClientConfig *config,
                                                     const UA_ByteString *certificate,
                                                     const UA_ByteString *privateKey);

UA_StatusCode UA_EXPORT
UA_ClientConfig_addSecurityPolicyEccCurve25519ChaChaPoly(UA_ClientConfig *config,
                                                         const UA_ByteString *certificate,
                                                         const UA_ByteString *privateKey);

UA_StatusCode UA_EXPORT
UA_ClientConfig_addSecurityPolicyEccCurve448AesGcm(UA_ClientConfig *config,
                                                   const UA_ByteString *certificate,
                                                   const UA_ByteString *privateKey);

UA_StatusCode UA_EXPORT
UA_ClientConfig_addSecurityPolicyEccCurve448ChaChaPoly(UA_ClientConfig *config,
                                                       const UA_ByteString *certificate,
                                                       const UA_ByteString *privateKey);
#endif

_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/plugin/securitypolicy_default.h" ****/

/* This work is licensed under a Creative Commons CCZero 1.0 Universal License.
 * See http://creativecommons.org/publicdomain/zero/1.0/ for more information.
 *
 *    Copyright 2017-2018 (c) Mark Giraud, Fraunhofer IOSB
 *    Copyright 2017 (c) Stefan Profanter, fortiss GmbH
 *    Copyright 2018 (c) Daniel Feist, Precitec GmbH & Co. KG
 *    Copyright 2024 (c) Siemens AG (Authors: Tin Raic, Thomas Zeschg)
 *    Copyright 2026 (c) o6 Automation GmbH (Author: Andreas Ebner)
 *    Copyright 2025 (c) o6 Automation GmbH (Author: Julius Pfrommer)
 */



_UA_BEGIN_DECLS

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_None(UA_SecurityPolicy *policy,
                       const UA_ByteString localCertificate,
                       const UA_Logger *logger);

#ifdef UA_ENABLE_ENCRYPTION

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_Basic128Rsa15(UA_SecurityPolicy *policy,
                                const UA_ByteString localCertificate,
                                const UA_ByteString localPrivateKey,
                                const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_Basic256(UA_SecurityPolicy *policy,
                           const UA_ByteString localCertificate,
                           const UA_ByteString localPrivateKey,
                           const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_Basic256Sha256(UA_SecurityPolicy *policy,
                                 const UA_ByteString localCertificate,
                                 const UA_ByteString localPrivateKey,
                                 const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_Aes128Sha256RsaOaep(UA_SecurityPolicy *policy,
                                      const UA_ByteString localCertificate,
                                      const UA_ByteString localPrivateKey,
                                      const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_Aes256Sha256RsaPss(UA_SecurityPolicy *policy,
                                     const UA_ByteString localCertificate,
                                     const UA_ByteString localPrivateKey,
                                     const UA_Logger *logger);

/* Deprecated (OPC UA Part 7): superseded by the AEAD policies
 * UA_SecurityPolicy_EccNistP256AesGcm / EccNistP256ChaChaPoly. */
UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccNistP256(UA_SecurityPolicy *policy,
                            const UA_ApplicationType applicationType,
                            const UA_ByteString localCertificate,
                            const UA_ByteString localPrivateKey,
                            const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccNistP256AesGcm(UA_SecurityPolicy *policy,
                                    const UA_ApplicationType applicationType,
                                    const UA_ByteString localCertificate,
                                    const UA_ByteString localPrivateKey,
                                    const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccNistP256ChaChaPoly(UA_SecurityPolicy *policy,
                                        const UA_ApplicationType applicationType,
                                        const UA_ByteString localCertificate,
                                        const UA_ByteString localPrivateKey,
                                        const UA_Logger *logger);

/* Deprecated (OPC UA Part 7): superseded by the AEAD policies
 * UA_SecurityPolicy_EccNistP384AesGcm / EccNistP384ChaChaPoly. */
UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccNistP384(UA_SecurityPolicy *policy,
                              const UA_ApplicationType applicationType,
                              const UA_ByteString localCertificate,
                              const UA_ByteString localPrivateKey,
                              const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccNistP384AesGcm(UA_SecurityPolicy *policy,
                                    const UA_ApplicationType applicationType,
                                    const UA_ByteString localCertificate,
                                    const UA_ByteString localPrivateKey,
                                    const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccNistP384ChaChaPoly(UA_SecurityPolicy *policy,
                                        const UA_ApplicationType applicationType,
                                        const UA_ByteString localCertificate,
                                        const UA_ByteString localPrivateKey,
                                        const UA_Logger *logger);

/* Deprecated (OPC UA Part 7): superseded by the AEAD policies
 * UA_SecurityPolicy_EccBrainpoolP256r1AesGcm / EccBrainpoolP256r1ChaChaPoly. */
UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccBrainpoolP256r1(UA_SecurityPolicy *policy,
                                     const UA_ApplicationType applicationType,
                                     const UA_ByteString localCertificate,
                                     const UA_ByteString localPrivateKey,
                                     const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccBrainpoolP256r1AesGcm(UA_SecurityPolicy *policy,
                                           const UA_ApplicationType applicationType,
                                           const UA_ByteString localCertificate,
                                           const UA_ByteString localPrivateKey,
                                           const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccBrainpoolP256r1ChaChaPoly(UA_SecurityPolicy *policy,
                                               const UA_ApplicationType applicationType,
                                               const UA_ByteString localCertificate,
                                               const UA_ByteString localPrivateKey,
                                               const UA_Logger *logger);

/* Deprecated (OPC UA Part 7): superseded by the AEAD policies
 * UA_SecurityPolicy_EccBrainpoolP384r1AesGcm / EccBrainpoolP384r1ChaChaPoly. */
UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccBrainpoolP384r1(UA_SecurityPolicy *policy,
                                     const UA_ApplicationType applicationType,
                                     const UA_ByteString localCertificate,
                                     const UA_ByteString localPrivateKey,
                                     const UA_Logger *logger);

/* Deprecated (OPC UA Part 7): superseded by the policies
 * ECC_curve25519_AesGcm / ECC_curve25519_ChaChaPoly. */
UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccBrainpoolP384r1AesGcm(UA_SecurityPolicy *policy,
                                           const UA_ApplicationType applicationType,
                                           const UA_ByteString localCertificate,
                                           const UA_ByteString localPrivateKey,
                                           const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccBrainpoolP384r1ChaChaPoly(UA_SecurityPolicy *policy,
                                               const UA_ApplicationType applicationType,
                                               const UA_ByteString localCertificate,
                                               const UA_ByteString localPrivateKey,
                                               const UA_Logger *logger);

/* Deprecated (OPC UA Part 7): a standalone Poly1305 signing key "shall not be
 * supported by any application". Superseded by the AEAD policies
 * UA_SecurityPolicy_EccCurve25519AesGcm / EccCurve25519ChaChaPoly. */
UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccCurve25519(UA_SecurityPolicy *policy,
                                const UA_ApplicationType applicationType,
                                const UA_ByteString localCertificate,
                                const UA_ByteString localPrivateKey,
                                const UA_Logger *logger);

/* Deprecated (OPC UA Part 7): superseded by the policies
 * ECC_curve448_AesGcm / ECC_curve448_ChaChaPoly. */
UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccCurve25519AesGcm(UA_SecurityPolicy *policy,
                                      const UA_ApplicationType applicationType,
                                      const UA_ByteString localCertificate,
                                      const UA_ByteString localPrivateKey,
                                      const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccCurve25519ChaChaPoly(UA_SecurityPolicy *policy,
                                          const UA_ApplicationType applicationType,
                                          const UA_ByteString localCertificate,
                                          const UA_ByteString localPrivateKey,
                                          const UA_Logger *logger);

/* Deprecated (OPC UA Part 7): a standalone Poly1305 signing key "shall not be
 * supported by any application". Superseded by the AEAD policies
 * UA_SecurityPolicy_EccCurve448AesGcm / EccCurve448ChaChaPoly. */
UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccCurve448(UA_SecurityPolicy *policy,
                              const UA_ApplicationType applicationType,
                              const UA_ByteString localCertificate,
                              const UA_ByteString localPrivateKey,
                              const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccCurve448AesGcm(UA_SecurityPolicy *policy,
                                    const UA_ApplicationType applicationType,
                                    const UA_ByteString localCertificate,
                                    const UA_ByteString localPrivateKey,
                                    const UA_Logger *logger);

UA_EXPORT UA_StatusCode
UA_SecurityPolicy_EccCurve448ChaChaPoly(UA_SecurityPolicy *policy,
                                        const UA_ApplicationType applicationType,
                                        const UA_ByteString localCertificate,
                                        const UA_ByteString localPrivateKey,
                                        const UA_Logger *logger);

#if defined(__linux__) || defined(UA_ARCHITECTURE_WIN32)
UA_EXPORT UA_StatusCode
UA_SecurityPolicy_Filestore(UA_SecurityPolicy *policy,
                            UA_SecurityPolicy *innerPolicy,
                            const UA_String storePath);
#endif /* defined(__linux__) || defined(UA_ARCHITECTURE_WIN32) */

#endif /* UA_ENABLE_ENCRYPTION */

UA_EXPORT UA_StatusCode
UA_PubSubSecurityPolicy_Aes128Ctr(UA_PubSubSecurityPolicy *policy,
                                  const UA_Logger *logger);
UA_EXPORT UA_StatusCode
UA_PubSubSecurityPolicy_Aes256Ctr(UA_PubSubSecurityPolicy *policy,
                                  const UA_Logger *logger);

#ifdef UA_ENABLE_TPM2_SECURITY

UA_EXPORT UA_StatusCode
UA_PubSubSecurityPolicy_Aes128CtrTPM(UA_PubSubSecurityPolicy *policy, char *userpin, unsigned long slotId,
                                     char *encryptionKeyLabel, char *signingKeyLabel, const UA_Logger *logger);
UA_EXPORT UA_StatusCode
UA_PubSubSecurityPolicy_Aes256CtrTPM(UA_PubSubSecurityPolicy *policy, char *userpin, unsigned long slotId,
                                     char *encryptionKeyLabel, char *signingKeyLabel, const UA_Logger *logger);

#endif

_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/plugin/create_certificate.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 *    Copyright 2021 (c) Christian von Arnim, ISW University of Stuttgart (for VDW and umati)
 *    Copyright 2026 (c) o6 Automation GmbH (Author: Andreas Ebner)
 */



_UA_BEGIN_DECLS

#ifdef UA_ENABLE_ENCRYPTION
typedef enum {
    UA_CERTIFICATEFORMAT_DER,
    UA_CERTIFICATEFORMAT_PEM
} UA_CertificateFormat;

/**
 * Create a self-signed certificate
 *
 * It is recommended to store the generated certificate on disk for reuse, so the
 * application can be recognized across several executions.
 *
 * \param subject Elements for the subject,
 *                  e.g. ["C=DE", "O=SampleOrganization", "CN=Open62541Server@localhost"]
 * \param subjectAltName Elements for SubjectAltName,
 *                  e.g. ["DNS:localhost", "URI:urn:open62541.server.application"]
 * \param params key value map with optional parameters:
 *                  - expires-in-days (UA_UInt16) Duration of the validity in days
 *                    from valid-from, or the creation time if omitted. default: 365.
 *                  - valid-from (UA_DateTime) Start of the validity. default: the
 *                    creation time. An earlier start lets peers whose clock runs
 *                    behind accept the certificate.
 *                  - key-size-bits Size of the generated RSA key in bits. Possible
 *                    values are: [0, 1024 (deprecated), 2048, 4096] default: 4096.
 *                    Ignored when key-type is set to "EC".
 *                  - key-type (UA_String) "RSA" or "EC". default: "RSA".
 *                    When "EC", an ECC key is generated for the curve specified
 *                    by the ecc-curve parameter. The certificate key usage is set
 *                    to include keyAgreement (required for ECDH).
 *                  - ecc-curve (UA_String) The EC curve name. Possible values:
 *                    "prime256v1" (NIST P-256, default when key-type is "EC"),
 *                    "secp384r1" (NIST P-384),
 *                    "brainpoolP256r1", "brainpoolP384r1",
 *                    "ed25519", "ed448" (OpenSSL only).
 */
UA_StatusCode UA_EXPORT
UA_CreateCertificate(const UA_Logger *logger, const UA_String *subject,
                     size_t subjectSize, const UA_String *subjectAltName,
                     size_t subjectAltNameSize, UA_CertificateFormat certFormat,
                     UA_KeyValueMap *params, UA_ByteString *outPrivateKey,
                     UA_ByteString *outCertificate);
#endif

_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/plugin/historydata/history_data_backend.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 *    Copyright 2018 (c) basysKom GmbH <opensource@basyskom.com> (Author: Peter Rustler)
 */



_UA_BEGIN_DECLS

typedef enum {
    MATCH_EQUAL, /* Match with the exact timestamp. */
    MATCH_AFTER, /* Match the value with the timestamp in the
                    database that is the first later in time from the provided timestamp. */
    MATCH_EQUAL_OR_AFTER, /* Match exactly if possible, or the first timestamp
                             later in time from the provided timestamp. */
    MATCH_BEFORE, /* Match the first timestamp in the database that is earlier
                     in time from the provided timestamp. */
    MATCH_EQUAL_OR_BEFORE /* Match exactly if possible, or the first timestamp
                             that is earlier in time from the provided timestamp. */
} MatchStrategy;

typedef struct UA_HistoryDataBackend UA_HistoryDataBackend;

struct UA_HistoryDataBackend {
    void *context;

    void
    (*deleteMembers)(UA_HistoryDataBackend *backend);

    /* This function sets a DataValue for a node in the historical data storage.
     *
     * server is the server the node lives in.
     * hdbContext is the context of the UA_HistoryDataBackend.
     * sessionId and sessionContext identify the session that wants to read historical data.
     * nodeId is the node for which the value shall be stored.
     * value is the value which shall be stored.
     * historizing is the historizing flag of the node identified by nodeId.
     * If sessionId is NULL, the historizing flag is invalid and must not be used. */
    UA_StatusCode
    (*serverSetHistoryData)(UA_Server *server,
                            void *hdbContext,
                            const UA_NodeId *sessionId,
                            void *sessionContext,
                            const UA_NodeId *nodeId,
                            UA_Boolean historizing,
                            const UA_DataValue *value);

    /* This function is the high level interface for the ReadRaw operation. Set
     * it to NULL if you use the low level API for your plugin. It should be
     * used if the low level interface does not suite your database. It is more
     * complex to implement the high level interface but it also provide more
     * freedom. If you implement this, then set all low level api function
     * pointer to NULL.
     *
     * server is the server the node lives in.
     * hdbContext is the context of the UA_HistoryDataBackend.
     * sessionId and sessionContext identify the session that wants to read historical data.
     * backend is the HistoryDataBackend whose storage is to be queried.
     * start is the start time of the HistoryRead request.
     * end is the end time of the HistoryRead request.
     * nodeId is the node id of the node for which historical data is requested.
     * maxSizePerResponse is the maximum number of items per response the server can provide.
     * numValuesPerNode is the maximum number of items per response the client wants to receive.
     * returnBounds determines if the client wants to receive bounding values.
     * timestampsToReturn contains the time stamps the client is interested in.
     * range is the numeric range the client wants to read.
     * releaseContinuationPoints determines if the continuation points shall be released.
     * continuationPoint is the continuation point the client wants to release or start from.
     * outContinuationPoint is the continuation point that gets passed to the
     *                      client by the HistoryRead service.
     * result contains the result histoy data that gets passed to the client. */
    UA_StatusCode
    (*getHistoryData)(UA_Server *server,
                      const UA_NodeId *sessionId,
                      void *sessionContext,
                      const UA_HistoryDataBackend *backend,
                      const UA_DateTime start,
                      const UA_DateTime end,
                      const UA_NodeId *nodeId,
                      size_t maxSizePerResponse,
                      UA_UInt32 numValuesPerNode,
                      UA_Boolean returnBounds,
                      UA_TimestampsToReturn timestampsToReturn,
                      UA_NumericRange range,
                      UA_Boolean releaseContinuationPoints,
                      const UA_ByteString *continuationPoint,
                      UA_ByteString *outContinuationPoint,
                      UA_HistoryData *result);

    /* This function is part of the low level HistoryRead API. It returns the
     * index of a value in the database which matches certain criteria.
     *
     * server is the server the node lives in.
     * hdbContext is the context of the UA_HistoryDataBackend.
     * sessionId and sessionContext identify the session that wants to read historical data.
     * nodeId is the node id of the node for which the matching value shall be found.
     * timestamp is the timestamp of the requested index.
     * strategy is the matching strategy which shall be applied in finding the index. */
    size_t
    (*getDateTimeMatch)(UA_Server *server,
                        void *hdbContext,
                        const UA_NodeId *sessionId,
                        void *sessionContext,
                        const UA_NodeId *nodeId,
                        const UA_DateTime timestamp,
                        const MatchStrategy strategy);

    /* This function is part of the low level HistoryRead API. It returns the
     * index of the element after the last valid entry in the database for a
     * node.
     *
     * server is the server the node lives in.
     * hdbContext is the context of the UA_HistoryDataBackend.
     * sessionId and sessionContext identify the session that wants to read historical data.
     * nodeId is the node id of the node for which the end of storage shall be returned. */
    size_t
    (*getEnd)(UA_Server *server,
              void *hdbContext,
              const UA_NodeId *sessionId,
              void *sessionContext,
              const UA_NodeId *nodeId);

    /* This function is part of the low level HistoryRead API. It returns the
     * index of the last element in the database for a node.
     *
     * server is the server the node lives in.
     * hdbContext is the context of the UA_HistoryDataBackend.
     * sessionId and sessionContext identify the session that wants to read historical data.
     * nodeId is the node id of the node for which the index of the last element
     *        shall be returned. */
    size_t
    (*lastIndex)(UA_Server *server,
                 void *hdbContext,
                 const UA_NodeId *sessionId,
                 void *sessionContext,
                 const UA_NodeId *nodeId);

    /* This function is part of the low level HistoryRead API. It returns the
     * index of the first element in the database for a node.
     *
     * server is the server the node lives in.
     * hdbContext is the context of the UA_HistoryDataBackend.
     * sessionId and sessionContext identify the session that wants to read historical data.
     * nodeId is the node id of the node for which the index of the first
     *        element shall be returned. */
    size_t
    (*firstIndex)(UA_Server *server,
                  void *hdbContext,
                  const UA_NodeId *sessionId,
                  void *sessionContext,
                  const UA_NodeId *nodeId);

    /* This function is part of the low level HistoryRead API. It returns the
     * number of elements between startIndex and endIndex including both.
     *
     * server is the server the node lives in.
     * hdbContext is the context of the UA_HistoryDataBackend.
     * sessionId and sessionContext identify the session that wants to read historical data.
     * nodeId is the node id of the node for which the number of elements shall be returned.
     * startIndex is the index of the first element in the range.
     * endIndex is the index of the last element in the range. */
    size_t
    (*resultSize)(UA_Server *server,
                  void *hdbContext,
                  const UA_NodeId *sessionId,
                  void *sessionContext,
                  const UA_NodeId *nodeId,
                  size_t startIndex,
                  size_t endIndex);

    /* This function is part of the low level HistoryRead API. It copies data
     * values inside a certain range into a buffer.
     *
     * server is the server the node lives in.
     * hdbContext is the context of the UA_HistoryDataBackend.
     * sessionId and sessionContext identify the session that wants to read historical data.
     * nodeId is the node id of the node for which the data values shall be copied.
     * startIndex is the index of the first value in the range.
     * endIndex is the index of the last value in the range.
     * reverse determines if the values shall be copied in reverse order.
     * valueSize is the maximal number of data values to copy.
     * range is the numeric range which shall be copied for every data value.
     * releaseContinuationPoints determines if the continuation points shall be released.
     * continuationPoint is a continuation point the client wants to release or start from.
     * outContinuationPoint is a continuation point which will be passed to the client.
     * providedValues contains the number of values that were copied.
     * values contains the values that have been copied from the database. */
    UA_StatusCode
    (*copyDataValues)(UA_Server *server,
                      void *hdbContext,
                      const UA_NodeId *sessionId,
                      void *sessionContext,
                      const UA_NodeId *nodeId,
                      size_t startIndex,
                      size_t endIndex,
                      UA_Boolean reverse,
                      size_t valueSize,
                      UA_NumericRange range,
                      UA_Boolean releaseContinuationPoints,
                      const UA_ByteString *continuationPoint,
                      UA_ByteString *outContinuationPoint,
                      size_t *providedValues,
                      UA_DataValue *values);

    /* This function is part of the low level HistoryRead API. It returns the
     * data value stored at a certain index in the database.
     *
     * server is the server the node lives in.
     * hdbContext is the context of the UA_HistoryDataBackend.
     * sessionId and sessionContext identify the session that wants to read historical data.
     * nodeId is the node id of the node for which the data value shall be returned.
     * index is the index in the database for which the data value is requested. */
    const UA_DataValue*
    (*getDataValue)(UA_Server *server,
                    void *hdbContext,
                    const UA_NodeId *sessionId,
                    void *sessionContext,
                    const UA_NodeId *nodeId,
                    size_t index);

    /* This function returns UA_TRUE if the backend supports returning bounding
     * values for a node. This function is mandatory.
     *
     * server is the server the node lives in.
     * hdbContext is the context of the UA_HistoryDataBackend.
     * sessionId and sessionContext identify the session that wants to read
     *           historical data.
     * nodeId is the node id of the node for which the capability to return
     *        bounds shall be queried. */
    UA_Boolean
    (*boundSupported)(UA_Server *server,
                      void *hdbContext,
                      const UA_NodeId *sessionId,
                      void *sessionContext,
                      const UA_NodeId *nodeId);

    /* This function returns UA_TRUE if the backend supports returning the
     * requested timestamps for a node. This function is mandatory.
     *
     * server is the server the node lives in.
     * hdbContext is the context of the UA_HistoryDataBackend.
     * sessionId and sessionContext identify the session that wants to read historical data.
     * nodeId is the node id of the node for which the capability to return
     *        certain timestamps shall be queried. */
    UA_Boolean
    (*timestampsToReturnSupported)(UA_Server *server,
                                   void *hdbContext,
                                   const UA_NodeId *sessionId,
                                   void *sessionContext,
                                   const UA_NodeId *nodeId,
                                   const UA_TimestampsToReturn timestampsToReturn);

    UA_StatusCode
    (*insertDataValue)(UA_Server *server,
                       void *hdbContext,
                       const UA_NodeId *sessionId,
                       void *sessionContext,
                       const UA_NodeId *nodeId,
                       const UA_DataValue *value);
    UA_StatusCode
    (*replaceDataValue)(UA_Server *server,
                        void *hdbContext,
                        const UA_NodeId *sessionId,
                        void *sessionContext,
                        const UA_NodeId *nodeId,
                        const UA_DataValue *value);
    UA_StatusCode
    (*updateDataValue)(UA_Server *server,
                       void *hdbContext,
                       const UA_NodeId *sessionId,
                       void *sessionContext,
                       const UA_NodeId *nodeId,
                       const UA_DataValue *value);
    UA_StatusCode
    (*removeDataValue)(UA_Server *server,
                       void *hdbContext,
                       const UA_NodeId *sessionId,
                       void *sessionContext,
                       const UA_NodeId *nodeId,
                       UA_DateTime startTimestamp,
                       UA_DateTime endTimestamp);
};

_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/plugin/historydata/history_data_gathering.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 *    Copyright 2018 (c) basysKom GmbH <opensource@basyskom.com> (Author: Peter Rustler)
 */



_UA_BEGIN_DECLS

typedef enum {
    UA_HISTORIZINGUPDATESTRATEGY_USER     = 0x00, /* The user of the api stores the values to the database himself.
                                                     The api will not store any value to the database. */
    UA_HISTORIZINGUPDATESTRATEGY_VALUESET = 0x01, /* Values will be stored when a node's value is set.
                                                     The values will be stored when a node is updated via write service.*/
    UA_HISTORIZINGUPDATESTRATEGY_POLL     = 0x02  /* The value of the node will be read periodically.
                                                     This is mainly relevant for datasource nodes which do
                                                     not use the write service.
                                                     Values will not be stored if the value is
                                                     equal to the old value. */
} UA_HistorizingUpdateStrategy;

typedef struct {
    UA_HistoryDataBackend historizingBackend; /* The database backend used for this node. */
    size_t maxHistoryDataResponseSize; /* The maximum number of values returned by the server in one response.
                                          If the result has more values, continuation points will be used. */
    UA_HistorizingUpdateStrategy historizingUpdateStrategy; /* Defines how the values in the database will be updated.
                                                               See UA_HistorizingUpdateStrategy for details. */
    size_t pollingInterval; /* The polling interval for UA_HISTORIZINGUPDATESTRATEGY_POLL. */
    void *userContext; /* A pointer to store your own settings. */
} UA_HistorizingNodeIdSettings;

typedef struct UA_HistoryDataGathering UA_HistoryDataGathering;
struct UA_HistoryDataGathering {
    void *context;

    void
    (*deleteMembers)(UA_HistoryDataGathering *gathering);

    /* This function registers a node for the gathering of historical data.
     *
     * server is the server the node lives in.
     * hdgContext is the context of the UA_HistoryDataGathering.
     * nodeId is the node id of the node to register.
     * setting contains the gatering settings for the node to register. */
    UA_StatusCode
    (*registerNodeId)(UA_Server *server,
                      void *hdgContext,
                      const UA_NodeId *nodeId,
                      const UA_HistorizingNodeIdSettings setting);

    /* This function stops polling a node for value changes.
     *
     * server is the server the node lives in.
     * hdgContext is the context of the UA_HistoryDataGathering.
     * nodeId is id of the node for which polling shall be stopped.
     * setting contains the gatering settings for the node. */
    UA_StatusCode
    (*stopPoll)(UA_Server *server,
                void *hdgContext,
                const UA_NodeId *nodeId);

    /* This function starts polling a node for value changes.
     *
     * server is the server the node lives in.
     * hdgContext is the context of the UA_HistoryDataGathering.
     * nodeId is the id of the node for which polling shall be started. */
    UA_StatusCode
    (*startPoll)(UA_Server *server,
                 void *hdgContext,
                 const UA_NodeId *nodeId);

    /* This function modifies the gathering settings for a node.
     *
     * server is the server the node lives in.
     * hdgContext is the context of the UA_HistoryDataGathering.
     * nodeId is the node id of the node for which gathering shall be modified.
     * setting contains the new gatering settings for the node. */
    UA_Boolean
    (*updateNodeIdSetting)(UA_Server *server,
                           void *hdgContext,
                           const UA_NodeId *nodeId,
                           const UA_HistorizingNodeIdSettings setting);

    /* Returns the gathering settings for a node.
     *
     * server is the server the node lives in.
     * hdgContext is the context of the UA_HistoryDataGathering.
     * nodeId is the node id of the node for which the gathering settings shall
     *        be retrieved. */
    const UA_HistorizingNodeIdSettings*
    (*getHistorizingSetting)(UA_Server *server,
                             void *hdgContext,
                             const UA_NodeId *nodeId);

    /* Sets a DataValue for a node in the historical data storage.
     *
     * server is the server the node lives in.
     * hdgContext is the context of the UA_HistoryDataGathering.
     * sessionId and sessionContext identify the session which wants to set this value.
     * nodeId is the node id of the node for which a value shall be set.
     * historizing is the historizing flag of the node identified by nodeId.
     * value is the value to set in the history data storage. */
    void
    (*setValue)(UA_Server *server,
                void *hdgContext,
                const UA_NodeId *sessionId,
                void *sessionContext,
                const UA_NodeId *nodeId,
                UA_Boolean historizing,
                const UA_DataValue *value);
};

_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/plugin/historydata/history_database_default.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 *    Copyright 2018 (c) basysKom GmbH <opensource@basyskom.com> (Author: Peter Rustler)
 */




_UA_BEGIN_DECLS

UA_HistoryDatabase UA_EXPORT
UA_HistoryDatabase_default(UA_HistoryDataGathering gathering);

_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/plugin/historydata/history_data_gathering_default.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 *    Copyright 2018 (c) basysKom GmbH <opensource@basyskom.com> (Author: Peter Rustler)
 *    Copyright 2021 (c) luibass92 <luibass92@live.it> (Author: Luigi Bassetta)
 */



_UA_BEGIN_DECLS

UA_HistoryDataGathering UA_EXPORT
UA_HistoryDataGathering_Default(size_t initialNodeIdStoreSize);

/* This function construct a UA_HistoryDataGathering which implements a circular buffer in memory.
 *
 * initialNodeIdStoreSize is the maximum number of NodeIds for which the data will be gathered. This number cannot be overcomed.
 */
UA_HistoryDataGathering UA_EXPORT
UA_HistoryDataGathering_Circular(size_t initialNodeIdStoreSize);

/**
 * Pauses historical data recording for a specific NodeId.
 *
 * @param gathering The history data gathering context.
 * @param nodeId The NodeId for which recording should be paused or resumed.
 * @param pause If true, pauses recording; if false, resumes recording.
 *
 * When paused, new values for the specified NodeId will not be stored in the historical database,
 * but existing historical data will remain unaffected.
 */
void gathering_default_pauseRecording(UA_HistoryDataGathering *gathering, const UA_NodeId *nodeId, UA_Boolean pause);
_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/plugin/historydata/history_data_backend_memory.h" ****/

/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/.
 *
 *    Copyright 2018 (c) basysKom GmbH <opensource@basyskom.com> (Author: Peter Rustler)
 *    Copyright 2021 (c) luibass92 <luibass92@live.it> (Author: Luigi Bassetta)
 */



_UA_BEGIN_DECLS

#define INITIAL_MEMORY_STORE_SIZE 1000

UA_HistoryDataBackend UA_EXPORT
UA_HistoryDataBackend_Memory(size_t initialNodeIdStoreSize, size_t initialDataStoreSize);

/* This function construct a UA_HistoryDataBackend which implements a circular buffer in memory.
 *
 * initialNodeIdStoreSize is the maximum number of NodeIds that will be historized. This number cannot be overcomed.
 * initialDataStoreSize is the maximum number of UA_DataValueMemoryStoreItem that will be saved in the circular buffer for a particular NodeId.
 *                      Subsequent UA_DataValueMemoryStoreItem will be saved replacing the oldest ones following the logic of circular buffers.
 */
UA_HistoryDataBackend UA_EXPORT
UA_HistoryDataBackend_Memory_Circular(size_t initialNodeIdStoreSize, size_t initialDataStoreSize);

void UA_EXPORT
UA_HistoryDataBackend_Memory_clear(UA_HistoryDataBackend *backend);

_UA_END_DECLS


/**** amalgamated original file "/plugins/include/open62541/plugin/log_syslog.h" ****/

/* This work is licensed under a Creative Commons CCZero 1.0 Universal License.
 * See http://creativecommons.org/publicdomain/zero/1.0/ for more information.
 *
 *    Copyright 2020 (c) Fraunhofer IOSB (Author: Julius Pfrommer)
 */



_UA_BEGIN_DECLS

/* Syslog-logging is available only for Linux/Unices.
 *
 * open62541 log levels are translated to syslog levels as follows:
 *
 * UA_LOGLEVEL_TRACE   => not available for syslog
 * UA_LOGLEVEL_DEBUG   => LOG_DEBUG
 * UA_LOGLEVEL_INFO    => LOG_INFO
 * UA_LOGLEVEL_WARNING => LOG_WARNING
 * UA_LOGLEVEL_ERROR   => LOG_ERR
 * UA_LOGLEVEL_FATAL   => LOG_CRIT
 */

#if defined(__linux__) || defined(__unix__)

/* Returns a syslog-logger for messages up to the specified level.
 * The program must call openlog(3) before using this logger. */
UA_EXPORT UA_Logger
UA_Log_Syslog_withLevel(UA_LogLevel minlevel);

/* Allocates memory for the logger. Automatically cleared up via _clear. */
UA_EXPORT UA_Logger *
UA_Log_Syslog_new(UA_LogLevel minlevel);

/* Log all warning levels supported by syslog (no trace-warnings).
 * The program must call openlog(3) before using this logger. */
UA_EXPORT UA_Logger
UA_Log_Syslog(void);

#endif

UA_EXPORT UA_StatusCode UA_THREADSAFE
UA_Server_getSessionHelEndpointUrl(UA_Server *server, const UA_NodeId *sessionId,
                                   UA_String *outEndpointUrl);

_UA_END_DECLS

#endif /* OPEN62541_H_ */
