/*
 * Copyright (C) 2015   Jeremy Chen jeremyczhen@163.com
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef _CFDBBASEOBJECT_H_
#define _CFDBBASEOBJECT_H_

#include <map>
#include <functional>
#include "CEventSubscribeHandle.h"
#include "CFdbMsgDispatcher.h"
#include "CMethodJob.h"
#include "CFdbMsgSubscribe.h"

namespace ipc {
namespace fdbus {
enum EObjectRole
{
    FDB_OBJECT_ROLE_SERVER,
    FDB_OBJECT_ROLE_NS_SERVER,
    FDB_OBJECT_ROLE_CLIENT,
    FDB_OBJECT_ROLE_UNKNOWN
};

class CBaseWorker;
class CBaseConnection;
class CBaseEndpoint;
class IFdbMsgBuilder;
class CFdbMessage;
struct CFdbSessionInfo;
class CFdbMsgProcessList;
class CFdbMsgSubscribeList;

struct CFdbOnlineInfo
{
    // connection ID
    FdbConnectionId_t mConnId;
    bool mFirstOrLast;
    FdbControlFlag_t mCtrlFlag;
};

enum SubscriptionStatus
{
    SUB_NACK,
    SUB_SENT,
    SUB_ACKED
};

struct CSubscriptionControl
{
    CSubscriptionControl()
    {
        reset();
    }
    void reset()
    {
        mStatus = SUB_NACK;
        mRetryCount = 4;
    }
    SubscriptionStatus mStatus;
    int32_t mRetryCount;
};

class CFdbBaseObject
{
private:
    typedef void (CFdbBaseObject::*tRemoteCallback)(CBaseJob::Ptr &msg_ref);
public:
    typedef std::map<FdbMsgCode_t, std::map<std::string, CSubscriptionControl> > tEnabledEventTbl;
#define FDB_OBJ_ENABLED_MIGRATE         (1 << 0)
#define FDB_OBJ_ENABLE_LOG              (1 << 1)
#define FDB_OBJ_ENABLE_EVENT_CACHE      (1 << 2)
#define FDB_OBJ_ENABLE_TIMESTAMP        (1 << 3)
#define FDB_OBJ_ENABLE_EVENT_ROUTE      (1 << 4)
#define FDB_OBJ_ENABLE_LOCAL_SUBSCRIPTION (1 << 5)
#define FDB_OBJ_AUTO_REMOVE             (1 << 6)
#define FDB_OBJ_AUTO_CREATE_EVENT_CACHE (1 << 7)

    typedef uint32_t tRegEntryId;
    typedef std::function<void(CFdbBaseObject *obj, const CFdbOnlineInfo &info, bool is_online)> tConnCallbackFn;
    struct CConnCbRegistryItem
    {
        tConnCallbackFn mCallback;
        CBaseWorker *mWorker;
    };
    typedef std::map<tRegEntryId, CConnCbRegistryItem> tConnCallbackTbl;

    typedef std::function<void(CBaseJob::Ptr &, CFdbBaseObject *)> tInvokeCallbackFn;

    CFdbBaseObject(const char *name = 0, CBaseWorker *worker = 0, CFdbBaseContext *dummy = 0,
                   EObjectRole role = FDB_OBJECT_ROLE_UNKNOWN);
    virtual ~CFdbBaseObject();

    /*
     * invoke[1]
     * Invoke method call at receiver asynchronously. It can be called from client
     * to server or from server to client.
     * @iparam receiver: the receiver the request is sent to
     * @iparam code: the message code
     * @iparam data: the message data sent to receiver
     * @iparam timeout: timeout in unit of ms; 0 if no timer is specified
     *
     * CBaseServer::onInvoke() or CBaseClient::onInvoke() will be called to
     * process the request and reply will be sent after the request is
     * processed, which trigger invokation of onResponse() of the message;
     * If timeout is specified but receiver doesn't reply within specified time,
     * status is returned with error code being FDB_ST_TIMEOUT.
     */
    bool invoke(FdbConnectionId_t receiver
                , FdbMsgCode_t code
                , IFdbMsgBuilder &data
                , int32_t timeout = 0
                , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);

    /*
     * invoke[1.1]
     * Similiar to invoke[1] but instead of passing message code, message
     * object is given. Usually the object is subclass of CFdbMessage so
     * that extra data can be attached.
     * In onInvoke(CBaseJob::Ptr &msg_ref), castToMessage() can be used to
     * convert msg_ref to subclass of CFdbMessage so that the extra data
     * can be retrieved.
     */
    bool invoke(FdbConnectionId_t receiver
                , CFdbMessage *msg
                , IFdbMsgBuilder &data
                , int32_t timeout = 0);

    /*
     * invoke[2]
     * Similiar to invoke[1] without parameter 'receiver'. The method is called at
     * CBaseClient to invoke method upon connected server.
     */
    bool invoke(FdbMsgCode_t code
                , IFdbMsgBuilder &data
                , int32_t timeout = 0
                , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);

    /*
     * invoke[2.1]
     * Similiar to invoke[1.1] without parameter 'receiver'. The method is called at
     * CBaseClient to invoke method upon connected server.
     */
    bool invoke(CFdbMessage *msg
                , IFdbMsgBuilder &data
                , int32_t timeout = 0);

    /*
     * invoke[3]
     * Similiar to invoke[1] but is synchronous, which means the method blocks
     * until receiver reply. The added parameter 'msg_ref' is used to pass
     * (subclass of) CFdbMessage object in when called, and pass the same object
     * out, in which return data can be retrieved.
     *
     * @ioparam msg_ref: input - object of CFdbMessage or its subclass
     *                   output - the same object containing return data
     */
    bool invoke(FdbConnectionId_t receiver
                , CBaseJob::Ptr &msg_ref
                , IFdbMsgBuilder &data
                , int32_t timeout = 0);

    /*
     * invoke[4]
     * Similiar to invoke[3] but 'receiver' is not specified. The method is
     * called by CBaseClient to invoke method upon connected server.
     */
    bool invoke(CBaseJob::Ptr &msg_ref
                , IFdbMsgBuilder &data
                , int32_t timeout = 0);

    /*
     * invoke[5]
     * Similiar to invoke[1] but raw data is sent rather than proto-buffer.
     * @iparam buffer: buffer holding raw data
     * @iparam size: size of buffer
     */
    bool invoke(FdbConnectionId_t receiver
                , FdbMsgCode_t code
                , const uint8_t *buffer = 0
                , int32_t size = 0
                , int32_t timeout = 0
                , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG
                , const char *log_info = 0);

    bool invoke(FdbConnectionId_t receiver
                , CFdbMessage *msg
                , const uint8_t *buffer = 0
                , int32_t size = 0
                , int32_t timeout = 0);

    /*
     * invoke[6]
     * Similiar to invoke[2] but raw data is sent rather than proto-buffer.
     * @iparam buffer: buffer holding raw data
     * @iparam size: size of buffer
     */
    bool invoke(FdbMsgCode_t code
                , const uint8_t *buffer = 0
                , int32_t size = 0
                , int32_t timeout = 0
                , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG
                , const char *log_data = 0);

    bool invoke(CFdbMessage *msg
                , const uint8_t *buffer = 0
                , int32_t size = 0
                , int32_t timeout = 0);

    /*
     * invoke[7]
     * Similiar to invoke[3] but raw data is sent rather than proto-buffer.
     * @iparam buffer: buffer holding raw data
     * @iparam size: size of buffer
     */
    bool invoke(FdbConnectionId_t receiver
                , CBaseJob::Ptr &msg_ref
                , const uint8_t *buffer = 0
                , int32_t size = 0
                , int32_t timeout = 0);

    /*
     * invoke[8]
     * Similiar to invoke[4] but raw data is sent rather than proto-buffer.
     * @iparam buffer: buffer holding raw data
     * @iparam size: size of buffer
     */
    bool invoke(CBaseJob::Ptr &msg_ref
                , const uint8_t *buffer = 0
                , int32_t size = 0
                , int32_t timeout = 0);

    // invoke[9]
    // async invoke with callback: it is similiar to CFdbBaseObject::invoke[2.1] except
    // that it accepts a callback which will be triggered when server replies
    bool invoke(FdbMsgCode_t code
                , IFdbMsgBuilder &data
                , tInvokeCallbackFn callback
                , CBaseWorker *worker = 0
                , int32_t timeout = 0
                , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);

    // invoke[10]
    // async invoke with callback: it is similiar to CFdbBaseObject::invoke[6] except
    // that it accepts a callback which will be triggered when server replies
    bool invoke(FdbMsgCode_t code
                , tInvokeCallbackFn callback
                , const uint8_t *buffer = 0
                , int32_t size = 0
                , CBaseWorker *worker = 0
                , int32_t timeout = 0
                , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG
                , const char *log_info = 0);

    /*
     * send[1]
     * send protocol buffer to receiver. No reply is expected; just one-shot
     * @iparam receiver: the receiver to get the message
     * @iparam code: message code
     * @iparam data: message in protocol buffer format
     * @iparam ctrl_flag:  control flags for transport
     */
    bool send(FdbConnectionId_t receiver
              , FdbMsgCode_t code
              , IFdbMsgBuilder &data
              , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);
              
    /*
     * send[2]
     * Similiar to send[1] without parameter 'receiver'. The method is called
     * from CBaseClient to send message to the connected server.
     */
    bool send(FdbMsgCode_t code, IFdbMsgBuilder &data, FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);

    bool set(FdbMsgCode_t code, IFdbMsgBuilder &data, FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);

    /*
     * send[3]
     * Similiar to send[1] but raw data is sent.
     * @iparam buffer: buffer holding raw data
     * @iparam size: size of buffer
     * @iparam ctrl_flag:  control flags for transport
     * @iparam log_data: text collected by log service to show the message
     */
    bool send(FdbConnectionId_t receiver
              , FdbMsgCode_t code
              , const uint8_t *buffer = 0
              , int32_t size = 0
              , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG
              , const char *log_data = 0);
    /*
     * send[4]
     * Similiar to send[2] but raw data is sent.
     * @iparam buffer: buffer holding raw data
     * @iparam size: size of buffer
     */
    bool send(FdbMsgCode_t code
              , const uint8_t *buffer = 0
              , int32_t size = 0
              , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG
              , const char *log_data = 0);

    bool set(FdbMsgCode_t code
              , const uint8_t *buffer
              , int32_t size
              , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG
              , const char *log_data = 0);

    /*
     * publish[1]
     * Similiar to send()[1] but topic is added.
     * @topic: topic to be send
     */
    bool publish(FdbMsgCode_t code
                 , IFdbMsgBuilder &data
                 , const char *topic = 0
                 , bool force_update = true
                 , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);

    /*
     * publish[2]
     * Similiar to send()[4] but topic is added.
     * @topic: topic to be send
     */
    bool publish(FdbMsgCode_t code
                , const uint8_t *buffer = 0
                , int32_t size = 0
                , const char *topic = 0
                , bool force_update = true 
                , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG
                , const char *log_data = 0);

    /*
     * get[1]
     * Get current value of event code/topic pair asynchronously
     * The value is returned in the same way as invoke(), i.e., from onReply()
     */
    bool get(FdbMsgCode_t code
             , const char *topic = 0
             , int32_t timeout = 0
             , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);

    /*
     * get[2]
     * The same as get[1] except that the given 'msg' can convery extra user
     *     that can be retrieved from onReply()
     * The value is returned in the same way as invoke(), i.e., from onReply()
     */
    bool get(CFdbMessage *msg
             , const char *topic = 0
             , int32_t timeout = 0);

    /*
     * get[3]
     * Get current value of event code/topic pair synchronously 
     * Once return, the value is containd in msg_ref
     */
    bool get(CBaseJob::Ptr &msg_ref, const char *topic = 0, int32_t timeout = 0);

    /*
     * broadcast[1]
     * broadcast message to all connected clients.
     * The clients should have already registered message 'code' with
     * optional topic.
     * @iparam code: code of the message to be broadcasted
     * @iparam data: message of protocol buffer
     * @iparam ctrl_flag:  control flags for transport
     * @iparam topic: the topic associated with the broadcasting
     */
    bool broadcast(FdbMsgCode_t code
                   , IFdbMsgBuilder &data
                   , const char *topic = 0
                   , bool force_update = true
                   , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);
    /*
     * broadcast[3]
     * Similiar to broadcast[1] except that raw data is broadcasted.
     * @iparam buffer: buffer holding raw data
     * @iparam size: size of buffer
     * @iparam ctrl_flag:  control flags for transport
     * @iparam topic: the topic associated with the broadcasting
     * @iparam log_data: text collected by log service to show the message
     */
    bool broadcast(FdbMsgCode_t code
                   , const uint8_t *buffer = 0
                   , int32_t size = 0
                   , const char *topic = 0
                   , bool force_update = true
                   , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG
                   , const char *log_data = 0);

    /*
     * subscribe[1]
     * Subscribe a list of messages so that the messages can be received
     *      when the server broadcast a message.
     * The method doesn't block and is asynchronous. Once completed, onStatus()
     *      will be called with CFdbMessage::isSubscribe() being true.
     *
     *   server                                  client
     *     |                            /-----------|
     *     |                list.addNotifyItem(...) |
     *     |                            \---------->|
     *     |<------------subscribe(list,...)--------|
     *     |----CFdbMessage::broadcast(event1)----->|
     *     |                            /-----------|
     *     |                       onBroadcast()    |
     *     |                            \---------->|
     *     |----CFdbMessage::broadcast(event2)----->|
     *     |                            /-----------|
     *     |                       onBroadcast()    |
     *     |                            \---------->|
     *     |------status()[auto reply]------------->|
     *     |                    /-------------------|
     *     |     onStatus()[isSubscribe()==true]    |
     *     |                    \------------------>|
     *     |                                        |
     *     |---CBaseServer::broadcast(event1)------>|
     *     |                            /-----------|
     *     |                       onBroadcast()    |
     *     |                            \---------->|
     *     |                                        |
     *
     * @iparam msg_list: list of messages to be subscribed
     * @iparam timeout: optional timeout
     */
    bool subscribe(CFdbMsgSubscribeList &msg_list
                   , int32_t timeout = 0
                   , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);

    /*
     * subscribe[1.1]
     * Similiar to subscribe[1] but additional parameter msg is given. The
     *      msg is object of subclass of CFdbMessage allowing extra data to be
     *      attached with the transaction.
     * in onStatus() with CFdbMessage::isSubscribe() being true, the object
     *      can be retrieved with castToMessage().
     *
     * @iparam msg_ist: list of messages to be retrieved
     * @iparam msg: (subclass of) CFdbMessage containing transaction-
     *      specific data
     * @iparam timeout: a timer expires if response is not received from
     *      server with the specified time.
     */
    bool subscribe(CSubscriptionMessage *msg
                   , int32_t timeout = 0);

    /*
     * subscribeSync
     * Similiar to subscribe[1] but is synchronous. It will block until the
     *      server has registered all messages in list.
     *     A key feature of subscribeSync() is that it can guarantee all
     *     onBroadcast() is called before returning. This means all events are
     *     initialized once return from the call.
     *
     * @iparam msg_ist: list of messages to be retrieved
     * @iparam timeout: timer of the transaction
     */
    bool subscribeSync(CFdbMsgSubscribeList &msg_list
                       , int32_t timeout = 0
                       , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);

    /*
     * Unsubscribe messages listed in msg_list
     */
    bool unsubscribe(CFdbMsgSubscribeList &msg_list
                     , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);
    
    /*
     * Unsubscribe the whole object
     */
    bool unsubscribe(FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);

    /*
     * Bind a server object to endpoint.
     *      @endpoint - the endpoint bind to
     *      @oid - specify id of the object. If FDB_INVALID_ID, object id is
     *          allocated dynamically
     *      @return - id of the object
     */
    FdbObjectId_t bind(CBaseEndpoint *endpoint, FdbObjectId_t oid = FDB_INVALID_ID);
    /*
     * Connect a client object to endpoint.
     *      @endpoint - the endpoint connect to
     *      @oid - specify id of the object. If FDB_INVALID_ID, object id is
     *          allocated dynamically
     *      @return - id of the object
     */
    FdbObjectId_t connect(CBaseEndpoint *endpoint, FdbObjectId_t oid = FDB_INVALID_ID);

    void unbind();
    void disconnect();

    const std::string &name() const
    {
        return mName;
    }

    void name(const char *name)
    {
        if (name)
        {
            mName = name;
        }
    }

    /*
     * Get a list of subscribed messages.
     * Warning: not thread-safe!!! MUST be used within CONTEXT!!!
     */
    void getSubscribeTable(tFdbSubscribeMsgTbl &table);
    void getSubscribeTable(FdbMsgCode_t code, tFdbSubscripInfoTbl &info_tbl);
    void getSubscribeTable(FdbMsgCode_t code, const char *topic,
                            tSubscribedSessionSets &session_tbl);

    CBaseWorker *worker() const
    {
        return mWorker;
    }

    // Warning: Not thread safe and should be set before working!!
    void worker(CBaseWorker *worker)
    {
        mWorker = worker;
    }

    FdbObjectId_t objId() const
    {
        return mObjId;
    }

    EObjectRole role() const
    {
        return mRole;
    }

    bool enableMigrate() const
    {
        return !!(mFlag & FDB_OBJ_ENABLED_MIGRATE);
    }

    void enableMigrate(bool enb)
    {
        if (enb)
        {
            mFlag |= FDB_OBJ_ENABLED_MIGRATE;
        }
        else
        {
            mFlag &= ~FDB_OBJ_ENABLED_MIGRATE;
        }
    }

    void enableEventCache(bool active)
    {
        if (active)
        {
            mFlag |= FDB_OBJ_ENABLE_EVENT_CACHE;
        }
        else
        {
            mFlag &= ~FDB_OBJ_ENABLE_EVENT_CACHE;
        }
    }

    bool eventCacheEnabled() const
    {
        return !!(mFlag & FDB_OBJ_ENABLE_EVENT_CACHE);
    }

    void enableTimeStamp(bool active)
    {
        if (active)
        {
            mFlag |= FDB_OBJ_ENABLE_TIMESTAMP;
        }
        else
        {
            mFlag &= ~FDB_OBJ_ENABLE_TIMESTAMP;
        }
    }

    bool timeStampEnabled() const
    {
        return !!(mFlag & FDB_OBJ_ENABLE_TIMESTAMP);
    }

    void enableEventRoute(bool active)
    {
        if (active)
        {
            mFlag |= FDB_OBJ_ENABLE_EVENT_ROUTE;
        }
        else
        {
            mFlag &= ~FDB_OBJ_ENABLE_EVENT_ROUTE;
        }
    }

    void enableLog(bool active)
    {
        if (active)
        {
            mFlag |= FDB_OBJ_ENABLE_LOG;
        }
        else
        {
            mFlag &= ~FDB_OBJ_ENABLE_LOG;
        }
    }

    bool logEnabled() const
    {
        return !!(mFlag & FDB_OBJ_ENABLE_LOG);
    }

    bool eventRouteEnabled() const
    {
        return !!(mFlag & FDB_OBJ_ENABLE_EVENT_ROUTE);
    }

    void autoRemove(bool enb)
    {
        if (enb)
        {
            mFlag |= FDB_OBJ_AUTO_REMOVE;
        }
        else
        {
            mFlag &= ~FDB_OBJ_AUTO_REMOVE;
        }
    }

    bool autoRemove() const
    {
        return !!(mFlag & FDB_OBJ_AUTO_REMOVE);
    }

    void autoCreateEventCache(bool enb)
    {
        if (enb)
        {
            mFlag |= FDB_OBJ_AUTO_CREATE_EVENT_CACHE;
        }
        else
        {
            mFlag &= ~FDB_OBJ_AUTO_CREATE_EVENT_CACHE;
        }
    }

    bool autoCreateEventCache() const
    {
        return !!(mFlag & FDB_OBJ_AUTO_CREATE_EVENT_CACHE);
    }

    void enableLocalSubscription(bool active)
    {
        if (active)
        {
            mFlag |= FDB_OBJ_ENABLE_LOCAL_SUBSCRIPTION;
        }
        else
        {
            mFlag &= ~FDB_OBJ_ENABLE_LOCAL_SUBSCRIPTION;
        }
    }

    bool localSubscriptionEnabled() const
    {
        return !!(mFlag & FDB_OBJ_ENABLE_LOCAL_SUBSCRIPTION);
    }

    void initEventCache(FdbMsgCode_t event,
                        const char *topic,
                        IFdbMsgBuilder &data,
                        bool allow_event_route = false,
                        bool allow_event_cache = true);

    void initEventCache(FdbMsgCode_t event,
                        const char *topic,
                        const uint8_t *buffer,
                        int32_t size,
                        bool allow_event_route = false,
                        bool allow_event_cache = true);

    // Internal use only!!!
    bool broadcast(FdbConnectionId_t cid
                  , FdbMsgCode_t code
                  , IFdbMsgBuilder &data
                  , const char *topic = 0
                  , bool force_update = true
                  , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);

    // Internal use only!!!
    bool broadcast(FdbConnectionId_t cid
                  , FdbMsgCode_t code
                  , const uint8_t *buffer = 0
                  , int32_t size = 0
                  , const char *topic = 0
                  , bool force_update = true
                  , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG
                  , const char *log_data = 0);

    // Internal use only!!!
    bool broadcast(CFdbMessage *msg, CBaseConnection *connection);
    bool publish(CFdbMessage *msg, CBaseConnection *connection);

    /*
     * request-reply through side band.
     * Note: Only used internally for FDBus!!!
     */
    bool invokeSideband(FdbMsgCode_t code
                      , IFdbMsgBuilder &data
                      , int32_t timeout = 0
                      , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);
    bool invokeSideband(FdbMsgCode_t code
                      , const uint8_t *buffer = 0
                      , int32_t size = 0
                      , int32_t timeout = 0
                      , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);
    bool invokeSideband(FdbConnectionId_t receiver
                       , CFdbMessage *msg
                       , const uint8_t *buffer = 0
                       , int32_t size = 0
                       , int32_t timeout = 0);

    virtual void prepareDestroy();

    void setOnlineChannelType(EFdbSecureType type)
    {
        mOnlineChannelType = type;
    }

    tRegEntryId registerConnNotification(tConnCallbackFn callback, CBaseWorker *worker = 0);

    bool registerEventHandle(const CEvtHandleTbl &evt_tbl,
                             tRegistryHandleTbl *reg_handle = 0);

    bool registerMsgHandle(const CMsgHandleTbl &msg_tbl);
    bool registerSetEvtHandle(const CEvtHandleTbl &setevt_tbl);

    void objId(FdbObjectId_t obj_id)
    {
        mObjId = obj_id;
    }

    CBaseEndpoint *endpoint() const
    {
        return mEndpoint;
    }

    // Only be used within context!
    void addLocalSubsciption(CFdbMessage *msg);

    tEnabledEventTbl &getEnabledEvents()
    {
        return mEnabledEvents;
    }

protected:
    std::string mName;
    CBaseEndpoint *mEndpoint; // Which endpoint the object belongs to
    uint32_t mFlag;
    EFdbSecureType mOnlineChannelType;

    /*
     * Implemented by server: called when client subscribe a message
     *      IMPORTANT: in the callback, current value must sent to the
     *      client represented by cid using unicast version of
     *      broadcast() so that client can be updated asap.
     * @iparam cid - the connection subscribing the message
     * @iparam msg_code - the message subscribed
     * @iparam topic - the topic subscribed
     */
    virtual void onSubscribe(CBaseJob::Ptr &msg_ref)
    {}
    /*
     * Implemented by client: called when server broadcast a message.
     * @iparam msg_ref: reference to a message. Using castToMessage()
     *      to convert it to CFdbMessage.
     */
    virtual void onBroadcast(CBaseJob::Ptr &msg_ref);
    /*
     * Implemented by either client or server: called at receiver when
     *      the sender call invoke() or send() upon the receiver.
     */
    virtual void onInvoke(CBaseJob::Ptr &msg_ref);

    /*
     * Implemented by either client or server: called when a connection
     *      is destroyed.
     * @iparam cid: id of the connection being destroyed
     * @iparam is_last: true when it is the last connection to be destroyed
     */
    virtual void onOffline(const CFdbOnlineInfo &info);
    /*
     * Implemented by either client or server: called when a connection
     *      is created.
     * @iparam cid: id of the connection created
     * @iparam is_first: true when it is the first connection to create
     */
    virtual void onOnline(const CFdbOnlineInfo &info);
    /*
     * Implemented by either client or server: called when
     *      CFdbMessage::reply() is called by the sender
     */
    virtual void onReply(CBaseJob::Ptr &msg_ref)
    {}
    /*
     * Implemented by client: response to get()
     *      method when event is returned from server
     */
    virtual void onGetEvent(CBaseJob::Ptr &msg_ref)
    {}
    /*
     * Implemented by server: called when get()
     *      method is invoked by client
     */
    virtual void onSetEvent(CBaseJob::Ptr &msg_ref);
    /*
     * Implemented by either client or server: called when
     *      CFdbMessage::status() is called by the sender
     */
    virtual void onStatus(CBaseJob::Ptr &msg_ref
                          , int32_t error_code
                          , const char *description)
    {}

    virtual void onSubscribeAck(CBaseJob::Ptr &msg_ref)
    {}   

    void role(EObjectRole role)
    {
        mRole = role;
    }

    bool isPrimary()
    {
        return mObjId == FDB_OBJECT_MAIN;
    }

    virtual bool authentication(CBaseConnection *connection)
    {
        return true;
    }

    virtual void onSidebandInvoke(CBaseJob::Ptr &msg_ref);
    virtual void onSidebandReply(CBaseJob::Ptr &msg_ref)
    {}
    virtual void onPublish(CBaseJob::Ptr &msg_ref)
    {}

    virtual void onSubscribeHook(CBaseJob::Ptr &msg_ref)
    {}
    virtual void onUnsubscribeHook(CBaseJob::Ptr &msg_ref)
    {}

    // Warning: only used by FDBus internally!!!!!!!
    void broadcastLogNoQueue(FdbMsgCode_t code, const uint8_t *data, int32_t size,
                             const char *topic, FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);

    bool publishNoQueue(FdbMsgCode_t code, const char *topic, const uint8_t *buffer, int32_t size,
                        const char *log_data, bool force_update, FdbControlFlag_t ctrl_flag);
    bool publishNoQueue(FdbMsgCode_t code, const char *topic, const uint8_t *buffer,
                        int32_t size, CBaseConnection *connection);
    bool publishNoQueue(CFdbMessage *msg);
    bool setNoQueue(CFdbMessage *msg);
    void publishCachedEvents(CBaseConnection *connection);
private:
    struct CEventData
    {
        uint8_t *mBuffer;
        int32_t mSize;
        bool mAllowRoute;
        bool mAllowCache;

        bool setEventCache(const uint8_t *buffer, int32_t size);
        void replaceCacheData(uint8_t *buffer, int32_t size);
        bool empty() const
        {
            return !mBuffer || !mSize;
        }
        CEventData();
        ~CEventData();
    };
    typedef std::map<std::string, CEventData> CacheDataTable_t;
    typedef std::map<FdbMsgCode_t, CacheDataTable_t> EventCacheTable_t;

    struct CEventCache
    {
        EventCacheTable_t mCacheData;

        bool add(FdbMsgCode_t event, const char *topic, IFdbMsgBuilder &data,
                 bool allow_event_route, bool allow_event_cache = true);
        bool add(FdbMsgCode_t event, const char *topic, const uint8_t *buffer, int32_t size,
                 bool allow_event_route, bool allow_event_cache = true);
        void erase(FdbMsgCode_t event, const char *topic);
        void replace(FdbMsgCode_t id, const char *topic, const uint8_t *buffer, int32_t size,
                     bool allow_event_route, bool allow_event_cache = true);
        CEventData *get(FdbMsgCode_t msg_code, const char *topic);
        int32_t update(CFdbMessage *msg, CFdbBaseObject *obj);
    };

    CBaseWorker *mWorker;
    CEventSubscribeHandle mEventSubscribeHandle;
    CEventSubscribeHandle mGroupSubscribeHandle;
    FdbObjectId_t mObjId;
    EObjectRole mRole;
    CEventCache mEventCache;

    CFdbEventDispatcher mEventDispather;
    CFdbMsgDispatcher mMsgDispather;
    CFdbSetEvtDispatcher mSetEvtDispather;

    tConnCallbackTbl mConnCallbackTbl;
    tRegEntryId mRegIdAllocator;

    tEnabledEventTbl mEnabledEvents;

    void subscribe(CBaseConnection *connection,
                   FdbMsgCode_t msg_code,
                   FdbEndpointId_t epid,
                   FdbObjectId_t obj_id,
                   const char *topic,
                   int32_t ttl = SOMEIP_TTL_INFINATE);

    void unsubscribe(CBaseConnection *connection,
                     FdbMsgCode_t msg_code,
                     FdbEndpointId_t epid,
                     FdbObjectId_t obj_id,
                     const char *topic);
    void unsubscribe(CBaseConnection *connection);
    void unsubscribe(FdbEndpointId_t epid, FdbObjectId_t obj_id);

    int32_t updateEventCache(CFdbMessage *msg);
    bool broadcastMsg(CFdbMessage *msg);
    bool broadcast(CFdbMessage *msg);

    void getSubscribeTable(FdbMsgCode_t code, CBaseConnection *connection, tFdbSubscripInfoTbl &info_tbl);

    void callOnOnline(CMethodJob<CFdbBaseObject> *job, CBaseJob::Ptr &ref);
    void callBindObject(CMethodJob<CFdbBaseObject> *job, CBaseJob::Ptr &ref);
    void callConnectObject(CMethodJob<CFdbBaseObject> *job, CBaseJob::Ptr &ref);
    void callUnbindObject(CMethodJob<CFdbBaseObject> *job, CBaseJob::Ptr &ref);
    void callDisconnectObject(CMethodJob<CFdbBaseObject> *job, CBaseJob::Ptr &ref);
    void callPrepareDestroy(CMethodJob<CFdbBaseObject> *job, CBaseJob::Ptr &ref);

    // migrate onXXX() callbacks to worker thread
    void migrateToWorker(CBaseJob::Ptr &msg_ref, tRemoteCallback callback, CBaseWorker *worker = 0);
    void migrateToWorker(const CFdbOnlineInfo &info, bool online, CBaseWorker *worker = 0);
    void migrateToWorker(const CFdbOnlineInfo &info, bool online, tConnCallbackFn &callback,
                         CBaseWorker *worker = 0);

    void doSubscribe(CBaseJob::Ptr &msg_ref);
    void doUnsubscribe(CBaseJob::Ptr &msg_ref);
    void doBroadcast(CBaseJob::Ptr &msg_ref);
    void doInvoke(CBaseJob::Ptr &msg_ref);
    void doGetEvent(CBaseJob::Ptr &msg_ref);
    void doSetEvent(CBaseJob::Ptr &msg_ref);
    void doReply(CBaseJob::Ptr &msg_ref);
    void doReturnEvent(CBaseJob::Ptr &msg_ref);
    void doStatus(CBaseJob::Ptr &msg_ref);
    void doPublish(CBaseJob::Ptr &msg_ref);
    void doSubscribeAck(CBaseJob::Ptr &msg_ref);
    void dispatchResponse(CBaseJob::Ptr &msg_ref, EFdbMessageType request_type);

    FdbObjectId_t addToEndpoint(CBaseEndpoint *endpoint, FdbObjectId_t obj_id);
    void removeFromEndpoint();
    FdbObjectId_t doBind(CBaseEndpoint *endpoint, FdbObjectId_t obj_id); // Server object
    FdbObjectId_t doConnect(CBaseEndpoint *endpoint, FdbObjectId_t obj_id); // Client object
    void doUnbind();
    void doDisconnect();
    void notifyOnline(CBaseConnection *connection, bool is_first);
    void notifyOffline(CBaseConnection *connection, bool is_last);

    template <typename T = CFdbMessage>
    void broadcastCached(CBaseJob::Ptr &msg_ref);
    const CEventData *getCachedEventData(FdbMsgCode_t msg_code, const char *topic);

    void callDispOnOnline(CMethodJob<CFdbBaseObject> *job, CBaseJob::Ptr &ref);
    void callInvoke(CBaseJob::Ptr &msg_ref);
    void callSetEvent(CBaseJob::Ptr &msg_ref);
    void callBroadcast(CBaseJob::Ptr &msg_ref);
    void callStatus(CBaseJob::Ptr &msg_ref);
    void callSubscribe(CBaseJob::Ptr &msg_ref);
    void callReply(CBaseJob::Ptr &msg_ref);
    void callReturnEvent(CBaseJob::Ptr &msg_ref);
    void callOnline(const CFdbOnlineInfo &info, bool online);

    bool sendSidebandNoQueue(CBaseConnection *connection, CFdbMessage &msg, bool expect_reply);
    bool sendSideband(FdbMsgCode_t code, IFdbMsgBuilder &data, FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);
    bool sendSideband(FdbMsgCode_t code
                    , const uint8_t *buffer = 0
                    , int32_t size = 0
                    , FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);

    bool sendSideband(CBaseConnection *connection, FdbMsgCode_t code, IFdbMsgBuilder &data);
    bool sendSideband(CBaseConnection *connection
                    , FdbMsgCode_t code
                    , const uint8_t *buffer = 0
                    , int32_t size = 0);

    tRegEntryId doRegisterConnNotification(tConnCallbackFn callback, CBaseWorker *worker);
    bool doRegisterEventHandle(const CEvtHandleTbl &evt_tbl,
                               tRegistryHandleTbl *reg_handle);

    bool doRegisterMsgHandle(const CMsgHandleTbl &msg_tbl);
    bool doRegisterSetEvtHandle(const CEvtHandleTbl &setevt_tbl);

    void callRegisterConnNotification(CMethodJob<CFdbBaseObject> *job, CBaseJob::Ptr &ref);
    void callRegisterMsgHandle(CMethodJob<CFdbBaseObject> *job, CBaseJob::Ptr &ref);
    void callRegisterEventHandle(CMethodJob<CFdbBaseObject> *job, CBaseJob::Ptr &ref);
    void callRegisterSetEvtHandle(CMethodJob<CFdbBaseObject> *job, CBaseJob::Ptr &ref);

    bool subscribeNoQueue(CFdbMsgSubscribeList &msg_list
                        , CSubscriptionMessage *msg
                        , int32_t timeout = 0);
    bool subscribeNoQueue(CFdbMsgSubscribeList &subscribe_list,
                          tRegistryHandleTbl *reg_handle,
                          FdbControlFlag_t ctrl_flag,
                          int32_t timeout = 0);

    void replaceEventCache(FdbMsgCode_t id,
                           const char *topic,
                           const uint8_t *buffer,
                           int32_t size,
                           bool allow_event_route);

    void enableEvent(FdbMsgCode_t event, SubscriptionStatus status = SUB_NACK, const char *topic = "");
    void disableEvent(FdbMsgCode_t event, const char *topic = "");
    void updateEvent(FdbMsgCode_t event, SubscriptionStatus status, const char *topic);
    void resetEventStatus();

    friend class COnOnlineJob;
    friend class CBindObjectJob;
    friend class CConnectObjectJob;
    friend class CUnbindObjectJob;
    friend class CDisconnectObjectJob;
    friend class CPrepareDestroyJob;
    friend class CDispOnOnlineJob;

    friend class CBaseClient;
    friend class CBaseServer;
    friend class CBaseConnection;
    friend class CFdbMessage;
    friend class CSubscriptionMessage;
    friend class CBaseEndpoint;
    friend class CLogProducer;
    friend class CFdbEventRouter;
    friend class CSysFdWatch;
    friend class CFdbLogCache;
    friend class CLogServer;
    friend class CFdbAFComponent;
    friend class CRegisterEventHandleJob;
    friend class CRegisterMsgHandleJob;
    friend class CRegisterSetEvtHandleJob;
    friend class CRegisterConnNotificationJob;
    friend class CDpClient;
    friend class CDpServer;
    friend class CFDBusParser;
    friend class CBaseEventDispatcher;
    friend class CSOMEIPParser;
    friend class CSOMEIPSDParser;
};

}
}
#endif
