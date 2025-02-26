/// @copyright 2023 DENSO CORPORATION. All rights reserved.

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
AcceptHandler::AcceptHandler(const Syscaller& sys, const Acl& acl): mSys{sys}, mAcl{acl}
{
}

// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
void AcceptHandler::Run(int channelId,
                        int channelCoid,
                        const InitHandler& initHandler,
                        const ConnectionHandler& connectionHandler)
{
    mInitHandler = initHandler;
    mConnHandler = connectionHandler;
    mChannelId = channelId;
    mChannelCoid = channelCoid;

    mainLoop();
}

void AcceptHandler::mainLoop()
{
    for (;;)
    {
        // clang-format off
        // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type - #60503 #60506", false)
        // clang-format on
        Message<IPCHandshakeRequest> req{};
        struct _msg_info msgInfo;

        LOG_DEBUG << "waiting...";

        int rcvid{mSys.MsgReceive(mChannelId, &req, sizeof(req), &msgInfo)};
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
        LOG_INFO << "channel closed => exiting";
    }
    else
    {
        LOG_ERROR << "MsgReceive:" << strerror(err);
    }
    doCleanup();
}

void AcceptHandler::handlePulse(const Message<IPCHandshakeRequest>& req) const
{
    if (req.pulse.code == _PULSE_CODE_DISCONNECT)
    {
        // A client disconnected all its connections
        // (called name_close() for each name_open() of our name)
        // or terminated
        LOG_INFO << "client disconnected";
        static_cast<void>(mSys.ConnectDetach(req.pulse.scoid));
    }
    else
    {
        // A pulse sent by one of your processes or a _PULSE_CODE_COIDDEATH or
        // _PULSE_CODE_THREADDEATH from the kernel?
        LOG_ERROR << "unknown pulse:" << req.pulse.code;
    }
}

void AcceptHandler::handleMessage(int rcvid,
                                  const struct _msg_info& msgInfo,
                                  const Message<IPCHandshakeRequest>& req)
{
    // ignore system messages
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] Converting "req.pulse.type" from uint16_t to  "_msg_bases" won't lead to data loss.
    if ((req.pulse.type > _IO_BASE) && (req.pulse.type <= _IO_MAX))
    // clang-format on
    {
        LOG_ERROR << "received system message:" << req.pulse.type;
        static_cast<void>(mSys.MsgError(rcvid, ENOSYS));
        return;
    }

    // acknowledge _IO_CONNECT message when client calls name_open
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] Converting "req.pulse.type" from uint16_t to "_io__Uint16types" won't lead to data loss.
    if (req.pulse.type == _IO_CONNECT)
    // clang-format on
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
        LOG_ERROR << "unknown message type:" << static_cast<uint8_t>(req.type);
        static_cast<void>(mSys.MsgError(rcvid, ENOSYS));
    }
    break;
    }
}

void AcceptHandler::handleHandshakeMessage(int rcvid,
                                           const struct _msg_info& msgInfo,
                                           const Message<IPCHandshakeRequest>& req)
{
    const int handlerChannelId{mSys.ChannelCreate(_NTO_CHF_DISCONNECT)};
    if (handlerChannelId == -1)
    {
        LOG_ERROR << "ChannelCreate:" << strerror(errno);
        static_cast<void>(mSys.MsgError(rcvid, EPROTO));
        return;
    }

    // get peer credentials
    struct _client_info clientInfo;
    if (mSys.ConnectClientInfo(msgInfo.scoid, &clientInfo, 0) == -1)
    {
        LOG_ERROR << "ConnectClientInfo:" << strerror(errno);
        static_cast<void>(mSys.MsgError(rcvid, EPROTO));
        return;
    }

    PeerCredentials credentials{};
    credentials.Uid = clientInfo.cred.euid;
    credentials.Gid = clientInfo.cred.egid;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto connectionId = connection_id::Next();
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = std::make_unique<ConnectionServer>(mSys,
                                                   mAcl,
                                                   mChannelCoid,
                                                   handlerChannelId,
                                                   connectionId,
                                                   req.payload,
                                                   credentials);
    if (!conn->Init())
    {
        connection_id::Decrement();

        LOG_ERROR << "failed to init connection";

        // clang-format off
        // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type - #60503 #60506", false)
        // clang-format on
        Message<HandshakeResponse> rsp{};
        rsp.payload.base.returnCode = IPCReturnCode::SERVER_CONN_INIT_FAILED;
        static_cast<void>(mSys.MsgReply(rcvid, EOK, &rsp, sizeof(rsp)));

        return;
    }

    // avoid deadlock
    conn->ShouldNotifyListener(false);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto initErr = mInitHandler(*conn);
    if (initErr != CryptoErrc::kNoError)
    {
        connection_id::Decrement();

        LOG_ERROR << "init callback failed:" << MakeErrorCode(initErr, 0).Message();

        // clang-format off
        // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type - #60503 #60506", false)
        // clang-format on
        Message<HandshakeResponse> rsp{};
        rsp.payload.base.error = initErr;
        static_cast<void>(mSys.MsgReply(rcvid, EOK, &rsp, sizeof(rsp)));

        return;
    }

    // no deadlock since conn will be passed to different thread
    conn->ShouldNotifyListener(true);

    mHandlers[handlerChannelId] = std::thread{mConnHandler, std::move(conn)};

    // clang-format off
    // RULECHECKER_comment(2, 1, check_union_object, "the union is used by _pulse, which is a QNX type - #60503 #60506", false)
    // clang-format on
    Message<HandshakeResponse> rsp{};
    HandshakeResponse hrsp{};
    IPCHandshakeResponse ipcrsp{};

    // coverity[autosar_cpp14_m0_1_9_violation] value is used
    ipcrsp.connectionId = connectionId;
    // coverity[autosar_cpp14_m0_1_9_violation] value is used
    hrsp.base = ipcrsp;
    // coverity[autosar_cpp14_m0_1_9_violation] value is used
    hrsp.channelId = handlerChannelId;
    hrsp.pid = getpid();

    rsp.payload = hrsp;

    static_cast<void>(mSys.MsgReply(rcvid, EOK, &rsp, sizeof(rsp)));
}

void AcceptHandler::handleConnClosedMessage(int rcvid, const Message<IPCHandshakeRequest>& req)
{
    // reuse the same struct for notifying connection closed
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] static_cast<int>(req.payload.algId) will not lead to data loss
    const int channelId{static_cast<int>(req.payload.algId)};
    // clang-format on

    LOG_INFO << "cleanup for" << channelId;

    const auto it = mHandlers.find(channelId);
    if (it == mHandlers.end())
    {
        LOG_ERROR << "cannot find handler data for:" << channelId;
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
        const int channelId = it.first;
        auto& thread = it.second;
        static_cast<void>(mSys.ChannelDestroy(channelId));
        thread.join();
    }
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
