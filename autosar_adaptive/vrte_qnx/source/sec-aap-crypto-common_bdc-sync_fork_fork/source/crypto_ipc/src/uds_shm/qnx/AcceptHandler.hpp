/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_IPC_SRC_UDSSHM_QNX_ACCEPTHANDLER_HPP
#define CRYPTO_IPC_SRC_UDSSHM_QNX_ACCEPTHANDLER_HPP

#include <thread>
#include <unordered_map>

#include "Listener.hpp"
#include "Message.hpp"
#include "Syscaller.hpp"
#include "Acl.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

class AcceptHandler final
{
public:
    AcceptHandler(const Syscaller& sys, const Acl& acl);

    void Run(int channelId,
             int channelCoid,
             const InitHandler& initHandler,
             const ConnectionHandler& connectionHandler);

private:
    void mainLoop();

    void doCleanup();

    void handleError(int err);

    void handlePulse(const Message<IPCHandshakeRequest>& req) const;

    void handleMessage(int rcvid,
                       const struct _msg_info& msgInfo,
                       const Message<IPCHandshakeRequest>& req);

    void handleHandshakeMessage(int rcvid,
                                const struct _msg_info& msgInfo,
                                const Message<IPCHandshakeRequest>& req);

    void handleConnClosedMessage(int rcvid, const Message<IPCHandshakeRequest>& req);

    int mChannelId{-1};
    int mChannelCoid{-1};

    const Syscaller& mSys;
    const Acl& mAcl;

    std::unordered_map<int, std::thread> mHandlers{};

    InitHandler mInitHandler{};
    ConnectionHandler mConnHandler{};
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
