#ifndef _CRYPTO_IPC_SERVER_SRC_ACCEPTHANDLER_HPP_
#define _CRYPTO_IPC_SERVER_SRC_ACCEPTHANDLER_HPP_

#include <thread>
#include <unordered_map>
#include <vector>

#include "Listener.hpp"
#include "PollEventList.hpp"
#include "Syscaller.hpp"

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
    AcceptHandler(const Syscaller& sys);
    ~AcceptHandler();

    AcceptHandler(const AcceptHandler&) = delete;
    AcceptHandler& operator=(const AcceptHandler&) = delete;

    AcceptHandler(AcceptHandler&&) = delete;
    AcceptHandler& operator=(AcceptHandler&&) = delete;

    void Run(int listenFd, int exitFd, const ConnectionHandler& connHandler);

private:
    int handleConnection();
    void handleExit();

    void stopHandler(int clientExitFd);

    int mListenFd{-1};
    int mExitFd{-1};

    const Syscaller& mSys;

    EventList mEvents;
    std::unordered_map<int, std::thread> mHandlers{};

    ConnectionHandler mConnHandler{};
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
