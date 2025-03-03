#include "AcceptHandler.hpp"

#include <unistd.h>

#include "ConnectionId.hpp"
#include "CryptoLog.hpp"
#include "qnx/ConnectionServer.hpp"
#include "qnx/Message.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

AcceptHandler::AcceptHandler(const Syscaller& sys): mSys{sys}
{
}

void AcceptHandler::Run(int channelId, int channelCoid, const ConnectionHandler& connHandler)
{
    mConnHandler = connHandler;
    mChannelId = channelId;
    mChannelCoid = channelCoid;

    mainLoop();
}

void AcceptHandler::mainLoop()
{
    for (;;)
    {
        // clang-format off
        // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type", false)
        // clang-format on
        Message<IPCHandshakeRequest> req;
        struct _msg_info msgInfo;

        CLOG_INFO("waiting...");

        int rcvid = mSys.MsgReceive(mChannelId, &req, sizeof(req), &msgInfo);
        if (rcvid < 0)
        {
            handleError(errno);
            break;
        }
        if (rcvid == 0)
        {
            handlePulse(req);
        }
        else
        {
            handleMessage(rcvid, msgInfo, req);
        }
    }
}

void AcceptHandler::handleError(int err)
{
    if (err == ESRCH)
    {
        CLOG_INFO("channel closed => exiting");
    }
    else
    {
        CLOG_ERROR("MsgReceive: %s", strerror(err));
    }
    doCleanup();
}

void AcceptHandler::handlePulse(const Message<IPCHandshakeRequest>& req) const
{
    if (req.pulse.code == _PULSE_CODE_DISCONNECT)
    {
        // A client disconnected all its connections (called name_close() for each name_open() of
        // our name) or terminated
        CLOG_INFO("client disconnected");
        static_cast<void>(mSys.ConnectDetach(req.pulse.scoid));
    }
    else
    {
        // A pulse sent by one of your processes or a _PULSE_CODE_COIDDEATH or
        // _PULSE_CODE_THREADDEATH from the kernel?
        // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("unknown pulse %hhd", req.pulse.code);
    }
}

void AcceptHandler::handleMessage(int rcvid,
                                  const struct _msg_info& msgInfo,
                                  const Message<IPCHandshakeRequest>& req)
{
    // ignore system messages
    if ((req.pulse.type > _IO_BASE) && (req.pulse.type <= _IO_MAX))
    {
        // RULECHECKER_comment(2, 2, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("received system message %hu", req.pulse.type);
        static_cast<void>(mSys.MsgError(rcvid, ENOSYS));
        return;
    }

    // acknowledge _IO_CONNECT message when client calls name_open
    if (req.pulse.type == _IO_CONNECT)
    {
        static_cast<void>(mSys.MsgReply(rcvid, EOK, nullptr, 0U));
        return;
    }

    switch (req.type)
    {
    case MessageType::kHandshake:
    {
        handleHandshakeMessage(rcvid, msgInfo, req);
    }
    break;
    case MessageType::kConnClosed:
    {
        handleConnClosedMessage(rcvid, req);
    }
    break;
    default:
    {
        // RULECHECKER_comment(2, 2, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("unknown message type: %hhu", static_cast<uint8_t>(req.type));
        static_cast<void>(mSys.MsgError(rcvid, ENOSYS));
    }
    break;
    }
}

void AcceptHandler::handleHandshakeMessage(int rcvid,
                                           const struct _msg_info& msgInfo,
                                           const Message<IPCHandshakeRequest>& req)
{
    const auto connectionId = connection_id::Next();

    int handlerChannelId = mSys.ChannelCreate(_NTO_CHF_DISCONNECT);
    if (handlerChannelId == -1)
    {
        CLOG_ERROR("ChannelCreate: %s", strerror(errno));
        static_cast<void>(mSys.MsgError(rcvid, EPROTO));
        return;
    }

    // get peer credentials
    struct _client_info clientInfo;
    if (mSys.ConnectClientInfo(msgInfo.scoid, &clientInfo, 0) == -1)
    {
        CLOG_ERROR("ConnectClientInfo: %s", strerror(errno));
        static_cast<void>(mSys.MsgError(rcvid, EPROTO));
        return;
    }

    PeerCredentials credentials;
    credentials.Uid = clientInfo.cred.euid;
    credentials.Gid = clientInfo.cred.egid;

    auto conn = std::make_unique<ConnectionServer>(mSys,
                                                   mChannelCoid,
                                                   handlerChannelId,
                                                   connectionId,
                                                   req.payload,
                                                   credentials);
    if (!conn->Init())
    {
        CLOG_ERROR("failed to init connection");
        static_cast<void>(mSys.MsgError(rcvid, EPROTO));
        return;
    }

    mHandlers[handlerChannelId] = std::thread{mConnHandler, std::move(conn)};

    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type", false)
    // clang-format on
    Message<HandshakeResponse> rsp;
    rsp.payload.base.connectionId = connectionId;
    rsp.payload.channelId = handlerChannelId;
    rsp.payload.pid = getpid();

    static_cast<void>(mSys.MsgReply(rcvid, EOK, &rsp, sizeof(rsp)));
}

void AcceptHandler::handleConnClosedMessage(int rcvid, const Message<IPCHandshakeRequest>& req)
{
    // reuse the same struct for notifying connection closed
    const auto channelId = static_cast<int>(req.payload.algId);

    CLOG_INFO("cleanup for %d", channelId);

    auto it = mHandlers.find(channelId);
    if (it == mHandlers.end())
    {
        CLOG_ERROR("cannot find handler data for %d", channelId);
        static_cast<void>(mSys.MsgError(rcvid, EINVAL));
        return;
    }

    static_cast<void>(mSys.MsgReply(rcvid, EOK, nullptr, 0U));

    it->second.join();
    static_cast<void>(mHandlers.erase(it));
}

void AcceptHandler::doCleanup()
{
    for (auto& it: mHandlers)
    {
        const auto channelId = it.first;

        auto& thread = it.second;
        static_cast<void>(mSys.ChannelDestroy(channelId));
        thread.join();
    }
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
