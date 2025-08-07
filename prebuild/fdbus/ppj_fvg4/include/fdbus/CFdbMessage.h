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

#ifndef _CFDBMESSAGE_H_
#define _CFDBMESSAGE_H_

#include <vector>
#include <string>
#include <functional>
#include "common_defs.h"
#include "CBaseJob.h"
#include "CFDBusMessage.h"
#include "CSOMEIPMessage.h"

namespace ipc {
namespace fdbus {

class CMessageTimer;
class CBaseConnection;
class CFdbBaseObject;
class CBaseEndpoint;
class CFdbBaseContext;
class IFdbMsgBuilder;
class IFdbMsgParser;
class E2EProtectorBase;

enum FdbMsgStatusCode
{
    FDB_ST_OK              = 0,
    FDB_ST_AUTO_REPLY_OK   = -11,
    FDB_ST_SUBSCRIBE_OK    = -12,
    FDB_ST_SUBSCRIBE_FAIL  = -13,
    FDB_ST_UNSUBSCRIBE_OK  = -14,
    FDB_ST_UNSUBSCRIBE_FAIL= -15,
    FDB_ST_TIMEOUT         = -16,
    FDB_ST_INVALID_ID      = -17,
    FDB_ST_PEER_VANISH     = -18,
    FDB_ST_DEAD_LOCK       = -19,
    FDB_ST_UNABLE_TO_SEND  = -20,

    FDB_ST_NON_EXIST       = -21,
    FDB_ST_ALREADY_EXIST   = -22,
    FDB_ST_MSG_DECODE_FAIL = -23,
    FDB_ST_BAD_PARAMETER   = -24,
    FDB_ST_NOT_AVAILABLE   = -25,
    FDB_ST_INTERNAL_FAIL   = -26,
    FDB_ST_OUT_OF_MEMORY   = -27,
    FDB_ST_NOT_IMPLEMENTED = -28,

    FDB_ST_OBJECT_NOT_FOUND= -29,
    FDB_ST_AUTHENTICATION_FAIL = -30,
    FDB_ST_NO_RESOURCE = -31,

    FDB_ST_E2E_FAIL = -32,

    FDB_ST_UNKNOWN = -128
};

enum EFdbMessageType {
    FDB_MT_UNKNOWN = 0,
    FDB_MT_REQUEST = 1,
    FDB_MT_REPLY = 2,
    FDB_MT_SUBSCRIBE_REQ = 3,
    FDB_MT_BROADCAST = 4,
    FDB_MT_SIDEBAND_REQUEST = 5,
    FDB_MT_SIDEBAND_REPLY = 6,
    FDB_MT_STATUS = 7,
    FDB_MT_GET_EVENT = 8,
    FDB_MT_RETURN_EVENT = 9,
    FDB_MT_PUBLISH = 10,
    FDB_MT_SET_EVENT = 11,
    FDB_MT_MAX = 11
};

#define FDB_MESSAGE_TYPE_NAME                       \
                              "Unknown"             \
                            , "Request"             \
                            , "Reply"               \
                            , "Subscribe"           \
                            , "Broadcast"           \
                            , "SidebandRequest"     \
                            , "SidebandReply"       \
                            , "Status"              \
                            , "Get"                 \
                            , "Return"              \
                            , "Publish"             \
                            , "Set"

enum EFdbSidebandMessage
{
    FDB_SIDEBAND_AUTH = 0,
    FDB_SIDEBAND_SESSION_INFO = 2,
    FDB_SIDEBAND_QUERY_SESSION_INFO = 3,
    FDB_SIDEBAND_QUERY_EVT_CACHE = 4,
    FDB_SIDEBAND_KICK_WATCHDOG = 5,
    FDB_SIDEBAND_FEED_WATCHDOG = 6,
    FDB_SIDEBAND_QUERY_PEER_SESSION_INFO = 7,
    FDB_SIDEBAND_SYSTEM_MAX = 4095,
    FDB_SIDEBAND_USER_MIN = FDB_SIDEBAND_SYSTEM_MAX + 1
};

struct CFdbMsgMetadata
{
    CFdbMsgMetadata()
        : mSendTime(0)
        , mArriveTime(0)
        , mReplyTime(0)
        , mReceiveTime(0)
    {
    }
    CFdbMsgMetadata(const CFdbMsgMetadata *md)
        : mSendTime(md->mSendTime)
        , mArriveTime(md->mArriveTime)
        , mReplyTime(md->mReplyTime)
        , mReceiveTime(md->mReceiveTime)
    {
    }
    uint64_t mSendTime;     // the time when message is sent from client
    uint64_t mArriveTime;   // the time when message is arrived at server
    uint64_t mReplyTime;    // the time when message is replied by server
    uint64_t mReceiveTime;     // the time when message is received by client
};

typedef int32_t FdbMessageType_t;
#define FDB_MSG_TYPE_SYSTEM       0

struct CRxParams
{
public:
    CRxParams()
        : mSenderEpid(FDB_INVALID_ID)
        , mReceiverEpid(FDB_INVALID_ID)
        , mObjId(FDB_INVALID_ID)
        , mSendArriveTime(0)
        , mReplyTime(0)
        , mCtrlFlag(0)
        , mInterfaceVersion(0)
        , mOptions(0)
    {}

    EFdbMessageType type() const
    {
        return mType;
    }
    void set_type(EFdbMessageType type)
    {
        mType = type;
    }
    int32_t serial_number() const
    {
        return mSn;
    }
    void set_serial_number(int32_t sn)
    {
        mSn = sn;
    }
    int32_t code() const
    {
        return mCode;
    }
    void set_code(int32_t code)
    {
        mCode = code;
    }
    uint32_t flag() const
    {
        return mFlag;
    }
    void set_flag(uint32_t flag)
    {
        mFlag = flag;
    }
    FdbEndpointId_t sender_epid() const
    {
        return mSenderEpid;
    }
    void set_sender_epid(FdbEndpointId_t epid)
    {
        mSenderEpid = epid;
    }
    FdbEndpointId_t receiver_epid() const
    {
        return mReceiverEpid;
    }
    void set_receiver_epid(FdbEndpointId_t epid)
    {
        mReceiverEpid = epid;
    }
    FdbObjectId_t object_id() const
    {
        return mObjId;
    }
    void set_object_id(FdbObjectId_t obj_id)
    {
        mObjId = obj_id;
    }
    uint32_t payload_size() const
    {
        return mPayloadSize;
    }
    void set_payload_size(uint32_t payload_size)
    {
        mPayloadSize = payload_size;
    }
    FdbControlFlag_t ctrl_flag() const
    {
        return mCtrlFlag;
    }
    void ctrl_flag(FdbControlFlag_t ctrl_flag)
    {
        mCtrlFlag = ctrl_flag;
    }
    bool has_broadcast_topic() const
    {
        return !!(mOptions & mMaskHeadFilter);
    }
    const std::string &broadcast_topic() const
    {
        return mTopic;
    }
    void set_broadcast_topic(const char *topic)
    {
        mTopic.assign(topic);
        mOptions |= mMaskHeadFilter;
    }
    bool has_send_or_arrive_time() const
    {
        return !!(mOptions & mMaskSenderArriveTime);
    }
    uint64_t send_or_arrive_time() const
    {
        return mSendArriveTime;
    }
    void set_send_or_arrive_time(uint64_t send_or_arrive_time)
    {
        mSendArriveTime = send_or_arrive_time;
        mOptions |= mMaskSenderArriveTime;
    }
    bool has_reply_time() const
    {
        return !!(mOptions & mMaskReplyTime);
    }
    uint64_t reply_time() const
    {
        return mReplyTime;
    }
    void set_reply_time(uint64_t reply_time)
    {
        mReplyTime = reply_time;
        mOptions |= mMaskReplyTime;
    }
    void swap_sender_receiver()
    {
        auto tmp = mReceiverEpid;
        mReceiverEpid = mSenderEpid;
        mSenderEpid = tmp;
    }

    uint32_t get_interface_version() const
    {
        return mInterfaceVersion;
    }

    void set_interface_version(uint32_t version)
    {
        mInterfaceVersion = version;
    }

    EFdbMessageType mType;
    int32_t mSn;
    int32_t mCode;
    uint32_t mFlag;
    FdbEndpointId_t mSenderEpid;
    FdbEndpointId_t mReceiverEpid;
    FdbObjectId_t mObjId;
    uint32_t mPayloadSize;
    std::string mTopic;
    uint64_t mSendArriveTime;
    uint64_t mReplyTime;
    FdbControlFlag_t mCtrlFlag;
    uint32_t mInterfaceVersion;

    uint8_t mOptions;
        static const uint8_t mMaskHeadFilter = 1 << 1;
        static const uint8_t mMaskSenderArriveTime = 1 << 2;
        static const uint8_t mMaskReplyTime = 1 << 3;
};

class CFdbMessage : public CFunctionJob
{
#define FDB_CODE_SUBSCRIBE          0
#define FDB_CODE_UNSUBSCRIBE        1

#define MSG_LOCAL_FLAG_SHIFT        24
#define MSG_GLOBAL_FLAG_MASK        0xffffff

#define MSG_FLAG_NOREPLY_EXPECTED   (1 << 0)
#define MSG_FLAG_UNICAST_EXPECTED   (1 << 1)
#define MSG_FLAG_SYNC_REPLY         (1 << 2)
#define MSG_FLAG_ERROR              (1 << 4)
#define MSG_FLAG_STATUS             (1 << 5)
#define MSG_FLAG_INITIAL_RESPONSE   (1 << 6)
#define MSG_FLAG_FORCE_UPDATE       (1 << 8)

#define MSG_FLAG_UPDATE_MASK        (MSG_FLAG_ERROR | MSG_FLAG_STATUS)

#define MSG_FLAG_REPLIED            (1 << (MSG_LOCAL_FLAG_SHIFT + 2))
#define MSG_FLAG_ENABLE_LOG         (1 << (MSG_LOCAL_FLAG_SHIFT + 3))
#define MSG_FLAG_MANUAL_UPDATE      (1 << (MSG_LOCAL_FLAG_SHIFT + 6))
#define MSG_FLAG_MULTICAST          (1 << (MSG_LOCAL_FLAG_SHIFT + 1))

public:
    CFdbMessage(FdbMsgCode_t code = FDB_INVALID_ID, FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG);
    CFdbMessage(const CRxParams &rx_params, CBaseConnection *connection,
                int32_t head_size, uint8_t *data_buffer);
    CFdbMessage(const CFdbMessage *msg);
    virtual ~CFdbMessage();

    /*
     * reply[1]
     * Send reply to sender of the message
     * @iparam msg_ref: reference to the incoming message
     * @iparam data: message in protocol buffer
     */
    static bool reply(CBaseJob::Ptr &msg_ref, IFdbMsgBuilder &data, CFdbBaseObject *obj = 0);
    /*
     * reply[2]
     * Similiar to reply[1] but raw data is sent
     * @iparam buffer: buffer holding raw data
     * @iparam size: size of data in buffer
     */
    static bool reply(CBaseJob::Ptr &msg_ref
                    , const uint8_t *buffer = 0
                    , int32_t size = 0
                    , CFdbBaseObject *obj = 0
                    , const char *log_data = 0);
    /*
     * Act as reply but just reply error_code and description to the sender.
     *      Usually used when no data but status should be replied to the sender
     * @iparam msg_ref: reference to the incoming message
     * @iparam error_code: error code and must be > 0
     * @iparam desctiption: optional description of the error
     */
    static bool status(CBaseJob::Ptr &msg_ref, int32_t error_code, const char *description = 0);
    static bool statusf(CBaseJob::Ptr &msg_ref, int32_t error_code, ...);

    bool broadcast(FdbMsgCode_t code
                   , IFdbMsgBuilder &data
                   , const char *topic = 0
                   , CFdbBaseObject *obj = 0);
                   
    bool broadcast(FdbMsgCode_t code
                   , const uint8_t *buffer = 0
                   , int32_t size = 0
                   , const char *topic = 0
                   , CFdbBaseObject *obj = 0
                   , const char *log_data = 0);
    /*
     * Deserialize received buffer into protocol buffer of particular type.
     * @return true - successfully decoded into protocol buffer
     *         false - unable to decode
     */
    bool deserialize(IFdbMsgParser &payload) const;
    /*
     *=========================================================
     * buffer structure:
     * +-----+-----+-------+--------------+----------+
     * |  1  |  2  |   3   |      4       |     5    |
     * +-----+-----+-------+--------------+----------+
     *
     * 1: offset; paddings
     * 2: prefix; 0 - 3 bytes: total length (2+3+4+5)
     *            4 - 7 bytes: length of head (3)
     * 3: head
     * 4: payload
     * 5: extra data
     */

    /*
     * Get size of payload data in buffer
     */
    int32_t getPayloadSize() const
    {
        return mPayloadSize;
    }

    int32_t getUserPayloadSize() const
    {
        return (mPayloadSize > mE2EHeadSize) ? (mPayloadSize - mE2EHeadSize) : 0;
    }

    int32_t getRawDataSize() const
    {
        return mPrefixSize + mHeadSize + mPayloadSize;
    }

    /*
     * Get offset of payload from the beginning of the buffer
     * returned by ownBuffer().
     */
    int32_t getPayloadOffset() const
    {
        return mOffset + mPrefixSize + mHeadSize;
    }

    int32_t getUserPayloadOffset() const
    {
        return mOffset + mPrefixSize + mHeadSize + mE2EHeadSize;
    }

    int32_t getE2EHeadSize() const
    {
        return mE2EHeadSize;
    }

    void setE2EHeadSize(int32_t size)
    {
        mE2EHeadSize = size;
    }

    uint8_t *getRawBuffer() const
    {
        return mBuffer ? (mBuffer + mOffset) : 0;
    }

    /*
     * Get raw buffer holding received payload
     */
    uint8_t *getPayloadBuffer() const
    {
        return mBuffer ? (mBuffer + getPayloadOffset()) : 0;
    }

    uint8_t *getUserPayloadBuffer() const
    {
        return mBuffer ? (mBuffer + getUserPayloadOffset()) : 0;
    }

    /*
     * Own the buffer (so that user should release it manually)
     */
    uint8_t *ownBuffer()
    {
        uint8_t *buf = mBuffer;
        mBuffer = 0;
        return buf;
    }

    /*
     * Release the buffer obtained from ownBuffer().
     */
    virtual void releaseBuffer(uint8_t *buffer)
    {
        if (buffer)
        {
            delete[] buffer;
        }
    }

    /*
     * Get message code
     */
    FdbMsgCode_t code() const
    {
        return mCode;
    }

    /*
     * Get serial number of the message
     */
    FdbMsgSn_t sn() const
    {
        return mSn;
    }

    /*
     * Get broadcast topic
     */
    const std::string &topic() const
    {
        return mTopic;
    }
    // for backward compatible; never use it anymore!!!
    const char *getFilter() const
    {
        return "Obsoleted!!!";
    }

    void topic(const char *tpc)
    {
        if (tpc)
        {
            mTopic = tpc;
        }
        else
        {
            mTopic.clear();
        }
    }

    /*
     * Get connection ID of the message
     */
    FdbConnectionId_t getConnectionId() const
    {
        return mConnId;
    }

    FdbEndpointId_t getPeerEpid() const
    {
        return mPeerEpid;
    }

    /*
     * in CBaseEndpoint::onReply(), if isStatus() return true, decode
     *      incoming message as error_code and description
     * @oparam error_code: the decoded error_code
     * @oparam description: description of the error
     */
    bool decodeStatus(int32_t &error_code, std::string &description);
    /*
     * in CBaseEndpoint::onReply(), check if the reply is caused by
     *      CBaseEndpoint::reply() (return false) or CBaseEndpoint::status
     *      (return true)
     */
    bool isStatus() const
    {
        return !!(mFlag & MSG_FLAG_STATUS);
    }
    /*
     * in CBaseEndpoint::onReply() if isStatus() return true, or in
     *      CBaseEndpoint::onStatus(), check if the reply indicates
     *      a successful result of fail result.
     */
    bool isError() const
    {
        return (mFlag & (MSG_FLAG_ERROR | MSG_FLAG_STATUS)) == (MSG_FLAG_ERROR | MSG_FLAG_STATUS);
    }
    /*
     * in CBaseEndpoint::onStatus(), check if the reply is automatical reply
     *      to CBaseEndpoint::subscribe().
     */
    bool isSubscribe() const
    {
        return (mType == FDB_MT_SUBSCRIBE_REQ) && (mCode == FDB_CODE_SUBSCRIBE);
    }

    bool isInitialResponse() const
    {
        return !!(mFlag & MSG_FLAG_INITIAL_RESPONSE);
    }

    bool isLogEnabled() const
    {
        return !!(mFlag & MSG_FLAG_ENABLE_LOG);
    }

    bool isForceUpdate() const
    {
        return !!(mFlag & MSG_FLAG_FORCE_UPDATE);
    }

    void setCtrlFlag(FdbControlFlag_t ctrl_flag)
    {
        mCtrlFlag = ctrl_flag;
    }

    FdbControlFlag_t getCtrlFlag() const
    {
        return mCtrlFlag;
    }

    /*
     * Retrieve metadata associated with the message.
     * @oparam metadata: retrieved metadata
     *      mSendTime - the time when message is sent
     *      mArriveTime - the time when message arrives at receiver
     *      mReplyTime - the time when message is replied by receiver
     *      mReceiveTime - the time when reply is received by the sender
     */
    const CFdbMsgMetadata *metadata() const;

    /*
     * Parse timestamp to time span.
     */
    static void parseTimestamp(const CFdbMsgMetadata *metadata
                             , uint64_t &client_to_server
                             , uint64_t &server_to_reply
                             , uint64_t &reply_to_client
                             , uint64_t &total);
    uint32_t maxReservedSize()
    {
        return mPrefixSize + mMaxHeadSize;
    }

    FdbObjectId_t objectId() const
    {
        return mOid;
    }

    EFdbMessageType type() const
    {
        return mType;
    }

    uint32_t flag() const
    {
        return mFlag;
    }

    bool sync() const
    {
        return !!(mFlag & MSG_FLAG_SYNC_REPLY);
    }


    bool oneway() const
    {
        return !!(mFlag & MSG_FLAG_NOREPLY_EXPECTED);
    }

    static const char *getMsgTypeName(EFdbMessageType type);

    void setLogData(const char *log_data);
    void clearLogData();

    void checkLogEnabled(const CFdbBaseObject *object);

    virtual FdbMessageType_t getTypeId()
    {
        return FDB_MSG_TYPE_SYSTEM;
    }

    void enableTimeStamp(bool active);

    static bool feedDog(CBaseJob::Ptr &msg_ref);
    static bool kickDog(CBaseJob::Ptr &msg_ref, CBaseWorker *worker, tJobCallable fn);

    bool needReply()
    {
        return (mFlag & (MSG_FLAG_REPLIED | MSG_FLAG_NOREPLY_EXPECTED)) == 0;
    }
    static void autoReply(CBaseJob::Ptr &msg_ref, int32_t error_code, const char *description = 0);
    void doAutoReply(CBaseJob::Ptr &msg_ref, int32_t error_code, const char *description);
    CFdbBaseContext *context() const
    {
        return mContext;
    }

    // Internal use only!!!
    CBaseConnection *getConnection();

    const std::string &senderName() const
    {
        return mStringData;
    }
    int32_t lifeTime() const
    {
        return mLifeTime;
    }
    void incLifeTime(int32_t delta)
    {
        mLifeTime += delta;
    }
    void resetLifeTime()
    {
        mLifeTime = 0;
    }
    int32_t getErrorCode() const
    {
        return mErrorCode;
    }

    // Internal used only!!!!!!
    bool expectReply() const
    {
        return !(mFlag & MSG_FLAG_NOREPLY_EXPECTED);
    }

    bool sendViaMCast() const
    {
        return !!(mFlag & MSG_FLAG_MULTICAST);
    }

    void sendViaMCast(bool active)
    {
        if (active)
        {
            mFlag |= MSG_FLAG_MULTICAST;
        }
        else
        {
            mFlag &= ~MSG_FLAG_MULTICAST;
        }
    }

    E2EProtectorBase *getE2EProtector(CBaseEndpoint *endpoint);
    E2EProtectorBase *getE2EProtector(CBaseEndpoint *endpoint, EFdbMessageType type);

private:
    virtual bool allocCopyRawBuffer(const uint8_t *src, int32_t payload_size);
    virtual void freeRawBuffer();
    virtual void onAsyncError(Ptr &ref, FdbMsgStatusCode code, const char *reason) {}

    CFdbMessage(FdbMsgCode_t code
              , CFdbBaseObject *obj
              , FdbConnectionId_t dest_sid
              , FdbControlFlag_t ctrl_flag);

    CFdbMessage(FdbMsgCode_t code
              , CFdbMessage *msg
              , const char *topic);

    CFdbMessage(FdbMsgCode_t code
                , CFdbBaseObject *obj
                , const char *topic
                , FdbConnectionId_t dest_sid
                , FdbObjectId_t dest_oid
                , FdbControlFlag_t ctrl_flag);
    
    virtual CFdbMessage *clone(const CRxParams &rx_params
                               , CBaseConnection *connection
                               , int32_t head_size
                               , uint8_t *data_buffer)
    {
        return 0;
    }
    bool invoke(int32_t timeout = 0);
    static bool invoke(CBaseJob::Ptr &msg_ref, int32_t timeout = 0);
    bool get(int32_t timeout = 0);
    static bool get(CBaseJob::Ptr &msg_ref, int32_t timeout);
    void manualUpdate(bool active)
    {
        if (active)
        {
            mFlag |= MSG_FLAG_MANUAL_UPDATE;
        }
        else
        {
            mFlag &= ~MSG_FLAG_MANUAL_UPDATE;
        }
    }

    bool manualUpdate() const
    {
        return !!(mFlag & MSG_FLAG_MANUAL_UPDATE);
    }

    void enableLog(bool active)
    {
        if (active)
        {
            mFlag |= MSG_FLAG_ENABLE_LOG;
        }
        else
        {
            mFlag &= ~MSG_FLAG_ENABLE_LOG;
        }
    }

    void expectReply(bool active)
    {
        if (active)
        {
            mFlag &= ~MSG_FLAG_NOREPLY_EXPECTED;
        }
        else
        {
            mFlag |= MSG_FLAG_NOREPLY_EXPECTED;
        }
    }

    void forceUpdate(bool active)
    {
        if (active)
        {
            mFlag |= MSG_FLAG_FORCE_UPDATE;
        }
        else
        {
            mFlag &= ~MSG_FLAG_FORCE_UPDATE;
        }
    }

    bool send();
    bool set();
    bool publish();
    bool broadcast();

    bool buildMessage(CBaseConnection *connection);
    void updateReplyFlags(uint32_t input_flag);
    bool serialize(IFdbMsgBuilder &data, const CFdbBaseObject *object = 0);
    bool serialize(const uint8_t *buffer, int32_t size, const CFdbBaseObject *object = 0);

    bool submit(CBaseJob::Ptr &msg_ref
                , uint32_t tx_flag
                , int32_t timeout);
    bool invoke(CBaseJob::Ptr &msg_ref
                , uint32_t tx_flag
                , int32_t timeout);
    bool feedback(CBaseJob::Ptr &msg_ref
                , EFdbMessageType type);

    void sendRequest(Ptr &ref, CBaseConnection *connection, bool success, const char *reason);
    void doRequest(Ptr &ref);
    void doReply(Ptr &ref);
    void doBroadcast(Ptr &ref);
    void doPublish(Ptr &ref);
    void doSubscribe(Ptr &ref);

    void setStatusMsg(int32_t error_code,
                      const char *description = 0,
                      EFdbMessageType type = FDB_MT_UNKNOWN);

    void sendStatus(CBaseConnection *connection,
                    int32_t error_code,
                    const char *description = 0);
    void sendStatusf(CBaseConnection *connection, int32_t error_code, ...);
    static void autoReply(CBaseConnection *connection,
                          CBaseJob::Ptr &msg_ref,
                          int32_t error_code,
                          const char *description = 0);

    void releaseBuffer();
    void replaceBuffer(uint8_t *buffer,
                       int32_t payload_size = 0,
                       int32_t head_size = 0,
                       int32_t offset = 0);
    static void feedDogNoQueue(CBaseJob::Ptr &msg_ref);

    void code(FdbMsgCode_t code)
    {
        mCode = code;
    }
    void sn(FdbMsgSn_t sn)
    {
        mSn = sn;
    }

    void setConnectionId(FdbConnectionId_t conn_id)
    {
        mConnId = conn_id;
    }

    void setSelfEpid(FdbEndpointId_t epid)
    {
        mSelfEpid = epid;
    }

    void setPeerEpid(FdbEndpointId_t epid)
    {
        mPeerEpid = epid;
    }

    void type(EFdbMessageType type)
    {
        mType = type;
    }

    void setDestination(CFdbBaseObject *obj, FdbConnectionId_t dest_sid = FDB_INVALID_ID);

    void setObjectId(FdbObjectId_t object_id)
    {
        mOid = object_id;
    }

    bool invokeSideband(int32_t timeout = 0);
    bool sendSideband();
    static bool replySideband(CBaseJob::Ptr &msg_ref, IFdbMsgBuilder &data);
    static bool replySideband(CBaseJob::Ptr &msg_ref, const uint8_t *buffer = 0, int32_t size = 0);
    void encodeDebugInfo(CRxParams &rx_params);
    void decodeDebugInfo(const CRxParams &rx_params);

    static bool replyEventCache(CBaseJob::Ptr &msg_ref , const uint8_t *buffer = 0 , int32_t size = 0);
    void dispatchMsg(Ptr &ref);
    void context(CFdbBaseContext *context)
    {
        mContext = context;
    }
    void senderName(const char *sender_name)
    {
        mStringData = sender_name ? "" : sender_name;
    }
    void callbackWithAutoReply(CBaseJob::Ptr &msg_ref, tJobCallable &func);

    static const int32_t mMaxHeadSize = 256;
    EFdbMessageType mType;
    FdbMsgCode_t mCode;
    FdbMsgSn_t mSn;
    int32_t mPayloadSize;
    int32_t mHeadSize;
    int32_t mPrefixSize;
    int32_t mOffset;
    int32_t mE2EHeadSize;
    FdbEndpointId_t mSelfEpid;
    FdbEndpointId_t mPeerEpid;
    FdbConnectionId_t mConnId;
    FdbObjectId_t mOid;
    uint8_t *mBuffer;
    uint32_t mFlag;
    CMessageTimer *mTimer;
    std::string mStringData;
    std::string mTopic;

    CFdbMsgMetadata *mTimeStamp;

    FdbControlFlag_t mCtrlFlag;
    CFdbBaseContext *mContext;
    union
    {
        int32_t mLifeTime;
        int32_t mErrorCode;
    };

    struct CProtocol
    {
    public:
        CProtocol(CFdbMessage *msg)
            : mFDBusMsg(msg)
            , mSOMEIPMsg(msg)
        {}
        CProtoMessage *getProtocol(FdbControlFlag_t ctrl_flag);
    private:
        CFDBusMessage mFDBusMsg;
        CSOMEIPMessage mSOMEIPMsg;
    };

    CProtocol mProtocol;

    E2EProtectorBase *mCachedE2EProtector;

    friend class CBaseConnection;
    friend class CTCPConnection;
    friend class CUDPConnection;
    friend class CFdbBaseObject;
    friend class CBaseEndpoint;
    friend class CBaseServer;
    friend class CBaseClient;
    friend class CLogProducer;
    friend class CLogPrinter;
    friend class CLogServer;
    friend class CLogClient;
    friend class CEventSubscribeHandle;
    friend class CFdbLogCache;
    friend class CFdbMsgDispatcher;
    friend class CFdbSetEvtDispatcher;
    friend class CDataPool;
    friend class CFDBusParser;
    friend class CFDBusPacketHandle;
    friend class CFDBusStreamHandle;
    friend class CFDBusMessage;
    friend class CSOMEIPMessage;
    friend class CSOMEIPParser;
    friend class CProtoMessage;
    friend class CSOMEIPSDParser;
    friend class CSubscriptionMessage;
};

struct CSubscriptionItem
{
    CSubscriptionItem(int32_t code, const char *topic, FdbConnectionId_t conn_id)
        : mCode(code)
        , mTopic(topic ? topic : "")
        , mConnId(conn_id)
    {}
    int32_t mCode;
    std::string mTopic;
    FdbConnectionId_t mConnId;
};

typedef std::vector<CSubscriptionItem> SubscriptionTbl_t;

class CFdbMsgSubscribeList
{
public:
    /*
     * Build subscribe list before calling subscribe().
     * The event added is updated by brocast() from server or update()
     * from client.
     *
     * @oparam msg_list: the list holding message sending subscribe
     *      request to server
     * @iparam evt_code: The message code to subscribe
     * @iparam topic: the topic associated with the message.
     */
    void addNotifyItem(FdbMsgCode_t evt_group_code,
                       FdbMsgCode_t evt_code,
                       const char *topic = 0,
                       uint32_t ctrl_flag = 0)
    {
        mEventTbl.emplace_back(CSubscriptionItem(fdbMakeEventCode(evt_group_code, evt_code),
                                              topic, ctrl_flag));
    }

    void addNotifyItem(FdbMsgCode_t evt_code, const char *topic = 0, uint32_t ctrl_flag = 0)
    {
        mEventTbl.emplace_back(CSubscriptionItem(evt_code, topic, ctrl_flag));
    }

    /*
     * Build subscribe list before calling subscribe().
     * Instead of specific event, the whole event group is subscribed.
     * When broadcast() at server is called to broadcast an event, the
     * the clients subscribed the event group that the event belongs
     * to is notified (onBroadcast() is called).
     *
     * @oparam msg_list: the list holding message sending subscribe
     *      request to server
     * @iparam event_group: The event group to subscribe
     * @iparam topic: the topic associated with the message.
     */
    void addNotifyGroup(FdbEventGroup_t event_group_code, const char *topic = 0, uint32_t flag = 0)
    {
        addNotifyItem(fdbMakeGroupEvent(event_group_code), topic, flag);
    }

    SubscriptionTbl_t mEventTbl;
};

class CSubscriptionMessage : public CFdbMessage
{
public:
    CSubscriptionMessage(FdbMsgCode_t code = FDB_INVALID_ID, FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG)
        : CFdbMessage(code, ctrl_flag)
    {}

    CSubscriptionMessage(FdbMsgCode_t code
                         ,CFdbBaseObject *obj
                         ,FdbConnectionId_t dest_sid = FDB_INVALID_ID
                         ,FdbControlFlag_t ctrl_flag = FDB_DEFAULT_FLAG)
        : CFdbMessage(code, obj, dest_sid, ctrl_flag)
    {}
    
    CSubscriptionMessage(const CRxParams &rx_params
                        , CBaseConnection *connection
                        , int32_t head_size
                        , uint8_t *data_buffer)
        : CFdbMessage(rx_params, connection, head_size, data_buffer)
    {}
    void addNotifyItem(FdbMsgCode_t evt_code, const char *topic = 0, uint32_t ctrl_flag = 0)
    {
        mEventTbl.emplace_back(CSubscriptionItem(evt_code, topic, ctrl_flag));
    }
    void addNotifyGroup(FdbEventGroup_t event_group_code, const char *topic = 0, uint32_t flag = 0)
    {
        addNotifyItem(fdbMakeGroupEvent(event_group_code), topic, flag);
    }
    
    const SubscriptionTbl_t &getEventTable()
    {
        return mEventTbl;
    }
    void setEventTable(const SubscriptionTbl_t &from)
    {
        mEventTbl = from;
    }

    bool subscribe(CFdbBaseObject *object, int32_t timeout = 0);
    static bool subscribe(CBaseJob::Ptr &msg_ref, CFdbBaseObject *object, int32_t timeout = 0);
    bool unsubscribe(CFdbBaseObject *object);
    bool subscribeNoQueue(CFdbBaseObject *object, int32_t timeout);
    void enableEvents(CFdbBaseObject *object);
private:
    bool subscribe(CBaseJob::Ptr &msg_ref
                   , uint32_t tx_flag
                   , FdbMsgCode_t subscribe_code
                   , CFdbBaseObject *object
                   , int32_t timeout);
    SubscriptionTbl_t mEventTbl;
};

#define FDB_BEGIN_FOREACH_SIGNAL(_msg, _sub_item) do { \
    auto _subscribe_msg = fdb_dynamic_cast_if_available<CSubscriptionMessage *>(_msg); \
    if (_subscribe_msg) { \
        for (auto _it = _subscribe_msg->getEventTable().begin(); \
            _it != _subscribe_msg->getEventTable().end(); ++_it) { \
            _sub_item = &(*_it);


#define FDB_END_FOREACH_SIGNAL() \
        } \
    } \
} while (0);

}
}
#endif
