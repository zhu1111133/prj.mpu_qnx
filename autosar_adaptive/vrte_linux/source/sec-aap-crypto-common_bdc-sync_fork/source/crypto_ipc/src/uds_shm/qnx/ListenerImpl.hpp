#ifndef CRYPTO_IPC_SRC_UDSSHM_QNX_LISTENERIMPL_HPP
#define CRYPTO_IPC_SRC_UDSSHM_QNX_LISTENERIMPL_HPP

#include <sys/dispatch.h>

#include <thread>

#include "AcceptHandler.hpp"
#include "Listener.hpp"
#include "Syscaller.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

class ListenerImpl final : public Listener
{
public:
    ListenerImpl(const Syscaller& sys);

    ~ListenerImpl() override;

    ListenerImpl(const ListenerImpl&) = delete;
    ListenerImpl& operator=(const ListenerImpl&) = delete;
    ListenerImpl(ListenerImpl&&) = delete;
    ListenerImpl& operator=(ListenerImpl&&) = delete;

    void Start(const ConnectionHandler& handler) override;
    void Stop() override;

    bool Init();
    bool Deinit();

private:
    name_attach_t* mChannel{nullptr};

    int mChannelCoid{-1};

    std::thread mAcceptThread{};

    const Syscaller& mSys;

    AcceptHandler mAcceptHandler;
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
