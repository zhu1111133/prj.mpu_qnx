/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "ConnectionServer.hpp"

#include "CryptoLog.hpp"
#include "qnx/Message.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
namespace
{
void NotifyListener(const Syscaller& sys, int channelId, int listenerCoid)
{
    if (channelId == -1)
    {
        LOG_ERROR << "invalid channelId";
        return;
    }

    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type - #60503 #60506", false)
    // clang-format on
    Message<IPCHandshakeRequest> req{};
    req.type = MessageType::kConnClosed;
    // reuse the same struct for notifying connection closed
    req.payload.algId = static_cast<CryptoAlgId>(channelId);

    LOG_DEBUG << "notify listener";

    static_cast<void>(sys.MsgSend(listenerCoid, &req, sizeof(req), nullptr, 0U));
}

} // namespace

// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ConnectionServer::ConnectionServer(const Syscaller& sys,
                                   const Acl& acl,
                                   int listenerCoid,
                                   int channelId,
                                   std::uint64_t connectionId,
                                   IPCHandshakeRequest handshake,
                                   PeerCredentials credentials):
    ConnectionImpl{sys, acl},
    mListenerCoid(listenerCoid),
    mCredentials{credentials}
{
    mCoid = channelId;
    mConnectionId = connectionId;

    mCtxId = handshake.ctxId;
    mServiceProvider = handshake.serviceProvider;
    mAlgId = handshake.algId;
}

bool ConnectionServer::GetPeerCredentials(PeerCredentials& credentials) const
{
    credentials = mCredentials;
    return true;
}

ConnectionServer::~ConnectionServer()
{
    static_cast<void>(Deinit());
}

core::Result<void> ConnectionServer::Init()
{
    bool status{false};
    std::tie(mShm, status) = shm::Create(mSys,
                                         mAcl,
                                         mConnectionId,
                                         sizeof(CryptoDataType),
                                         mCredentials.Gid,
                                         mCredentials.Uid);
    if (!status)
    {
        LOG_ERROR << "failed to create shm";
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    LOG_INFO << "new conn: fd=" << mCoid << ", id=" << mConnectionId
             << ", ctx=" << static_cast<uint16_t>(mCtxId);

    mIsInitDone = true;

    return {};
}

bool ConnectionServer::Deinit()
{
    if (!mIsInitDone)
    {
        return false;
    }

    if (mShouldNotifyLisenter)
    {
        NotifyListener(mSys, mCoid, mListenerCoid);
    }

    if (mCoid != -1)
    {
        static_cast<void>(mSys.ChannelDestroy(mCoid));
    }

    LOG_INFO << "done: " << mCoid << mConnectionId;

    mCoid = -1;

    if (!shm::Destroy(mSys, mShm))
    {
        LOG_ERROR << "shm destroy failed";
    }

    mIsInitDone = false;

    return true;
}

bool ConnectionServer::Send(const void* buf, size_t bufSize)
{
    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type - #60503 #60506", false)
    // clang-format on
    Message<IPCResponse> rsp{};

    if (buf == nullptr)
    {
        LOG_ERROR << "null buffer";
        return false;
    }
    if (bufSize > sizeof(rsp.payload))
    {
        LOG_ERROR << "buffer size bigger than payload:" << bufSize << sizeof(rsp.payload);
        return false;
    }

    static_cast<void>(memcpy(&rsp.payload, buf, bufSize));

    int rc{mSys.MsgReply(mRcvid, EOK, &rsp, sizeof(rsp))};
    if (rc == -1)
    {
        LOG_ERROR << "MsgReply:" << strerror(errno);
        return false;
    }

    return true;
}

bool ConnectionServer::Recv(void* buf, size_t& bufSize)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    constexpr uint16_t reqPayloadSize{static_cast<uint16_t>(sizeof(IPCRequest))};
    if (buf == nullptr)
    {
        LOG_ERROR << "null buffer";
        return false;
    }
    if (reqPayloadSize > bufSize)
    {
        LOG_ERROR << "out buffer is too small: need" << reqPayloadSize << ", have" << bufSize;
        return false;
    }

    for (;;)
    {
        // clang-format off
        // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type - #60503 #60506", false)
        // clang-format on
        Message<IPCRequest> req{};
        struct _msg_info msgInfo;

        int rcvid{mSys.MsgReceive(mCoid, &req, sizeof(req), &msgInfo)};

        // handle error
        if (rcvid < 0)
        {
            const int err{errno};
            if (err == ESRCH)
            {
                LOG_INFO << "channel closed => exiting";
            }
            else
            {
                LOG_ERROR << "MsgReceive:" << strerror(err);
            }
            return false;
        }

        // handle pulse
        if (rcvid == 0)
        {
            // Pulse received
            if (req.pulse.code == _PULSE_CODE_DISCONNECT)
            {
                LOG_INFO << "client disconnected";
                return false;
            }

            LOG_ERROR << "unknown pulse:" << req.pulse.code;

            continue;
        }

        // handle message
        if (rcvid > 0)
        {
            struct _client_info clientInfo;

            if (mSys.ConnectClientInfo(msgInfo.scoid, &clientInfo, 0) == -1)
            {
                LOG_ERROR << "ConnectClientInfo:" << strerror(errno);
                static_cast<void>(mSys.MsgError(rcvid, ENOSYS));
                continue;
            }

            if (clientInfo.cred.euid != mCredentials.Uid)
            {
                LOG_ERROR << "different user IDs:" << clientInfo.cred.euid << mCredentials.Uid;
                static_cast<void>(mSys.MsgError(rcvid, ENOSYS));
                continue;
            }

            // ignore system messages
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] Converting "req.pulse.type" from uint16_t to  "_msg_bases" won't lead to data loss.
            if ((req.pulse.type > _IO_BASE) && (req.pulse.type <= _IO_MAX))
            // clang-format on
            {
                LOG_ERROR << "received system message:" << req.pulse.type;
                static_cast<void>(mSys.MsgError(rcvid, ENOSYS));
                continue;
            }

            // handle client message
            static_cast<void>(memcpy(buf, &req.payload, sizeof(req.payload)));

            mRcvid = rcvid; // save it for when Send() is called

            return true;
        }
    }
}

void ConnectionServer::ShouldNotifyListener(bool v)
{
    mShouldNotifyLisenter = v;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
