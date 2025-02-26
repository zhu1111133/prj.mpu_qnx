/*
 * ListenerImpl.hpp
 *
 *  Created on: Jan 29, 2021
 *      Author: silvi
 */

#ifndef AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_SERVER_SRC_LISTENERIMPL_HPP_
#define AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_SERVER_SRC_LISTENERIMPL_HPP_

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
    bool createSocket();

    int mSocket{-1};
    int mAcceptThreadPipeWrite{-1};
    int mAcceptThreadPipeRead{-1};

    std::thread mAcceptThread{};

    const Syscaller& mSys;

    AcceptHandler mAcceptHandler;
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_SERVER_SRC_LISTENERIMPL_HPP_ */
