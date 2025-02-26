#include "ConnectionServer.hpp"

#include <string>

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
        CLOG_ERROR("invalid channelId");
        return;
    }

    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type", false)
    // clang-format on
    Message<IPCHandshakeRequest> req{};
    req.type = MessageType::kConnClosed;
    // reuse the same struct for notifying connection closed
    req.payload.algId = static_cast<CryptoAlgId>(channelId);

    static_cast<void>(sys.MsgSend(listenerCoid, &req, sizeof(req), nullptr, 0U));
}

} // namespace

ConnectionServer::ConnectionServer(const Syscaller& sys,
                                   int listenerCoid,
                                   int channelId,
                                   std::uint64_t connectionId,
                                   IPCHandshakeRequest handshake,
                                   PeerCredentials credentials):
    ConnectionImpl{sys},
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

bool ConnectionServer::Init()
{
    const auto shmName = shm::CreateShmFilename(mConnectionId);

    bool status = false;
    std::tie(mShm, status) = shm::Create(mSys, shmName, sizeof(CryptoDataType), mCredentials.Gid);
    if (!status)
    {
        CLOG_ERROR("failed to create shm");
        return false;
    }
    // RULECHECKER_comment(2, 4, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
    // RULECHECKER_comment(1, 4, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
    CLOG_INFO("new conn: fd=%d, id=%ld, ctx=%hu",
              mCoid,
              mConnectionId,
              static_cast<uint16_t>(mCtxId));

    mIsInitDone = true;

    return true;
}

bool ConnectionServer::Deinit()
{
    if (!mIsInitDone)
    {
        return false;
    }

    NotifyListener(mSys, mCoid, mListenerCoid);

    if (mCoid != -1)
    {
        static_cast<void>(mSys.ChannelDestroy(mCoid));
    }

    CLOG_INFO("done: %d %ld", mCoid, mConnectionId);

    mCoid = -1;

    if (!shm::Destroy(mSys, mShm))
    {
        CLOG_ERROR("shm destroy failed");
    }

    mIsInitDone = false;

    return true;
}

bool ConnectionServer::Send(const void* buf, size_t bufSize)
{
    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type", false)
    // clang-format on
    Message<IPCResponse> rsp;

    if (buf == nullptr)
    {
        CLOG_ERROR("null buffer");
        return false;
    }
    if (bufSize > sizeof(rsp.payload))
    {
        CLOG_ERROR("buffer size bigger than payload: %zu, %zu", bufSize, sizeof(rsp.payload));
        return false;
    }

    static_cast<void>(memcpy(&rsp.payload, buf, bufSize));

    int rc = mSys.MsgReply(mRcvid, EOK, &rsp, sizeof(rsp));
    if (rc == -1)
    {
        CLOG_ERROR("MsgReply: %s", strerror(errno));
        return false;
    }

    return true;
}

bool ConnectionServer::Recv(void* buf, size_t& bufSize)
{
    constexpr auto reqPayloadSize = sizeof(IPCRequest);
    if (buf == nullptr)
    {
        CLOG_ERROR("null buffer");
        return false;
    }
    if (reqPayloadSize > bufSize)
    {
        CLOG_ERROR("out buffer is too small: need %zu, have %zu", reqPayloadSize, bufSize);
        return false;
    }

    for (;;)
    {
        // clang-format off
        // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type", false)
        // clang-format on
        Message<IPCRequest> req;

        int rcvid = mSys.MsgReceive(mCoid, &req, sizeof(req), nullptr);

        // handle error
        if (rcvid < 0)
        {
            const auto err = errno;
            if (err == ESRCH)
            {
                CLOG_INFO("channel closed => exiting");
            }
            else
            {
                CLOG_ERROR("MsgReceive: %s", strerror(err));
            }
            return false;
        }

        // handle pulse
        if (rcvid == 0)
        {
            // Pulse received
            if (req.pulse.code == _PULSE_CODE_DISCONNECT)
            {
                CLOG_INFO("client disconnected");
                return false;
            }

            // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
            CLOG_ERROR("unknown pulse %hhd", req.pulse.code);

            continue;
        }

        // handle message
        if (rcvid > 0)
        {
            // ignore system messages
            if ((req.pulse.type > _IO_BASE) && (req.pulse.type <= _IO_MAX))
            {   
                // RULECHECKER_comment(2, 2, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
                // RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
                CLOG_ERROR("received system message %hu", req.pulse.type);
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

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
