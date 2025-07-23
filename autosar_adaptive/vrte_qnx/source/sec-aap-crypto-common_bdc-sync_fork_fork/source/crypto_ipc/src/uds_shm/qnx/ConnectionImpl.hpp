/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_IPC_SRC_UDSSHM_QNX_CONNECTIONIMPL_HPP
#define CRYPTO_IPC_SRC_UDSSHM_QNX_CONNECTIONIMPL_HPP

#include "Connection.hpp"
#include "Shm.hpp"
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
class ConnectionImpl : public Connection
{
public:
    ConnectionImpl(const Syscaller& sys, const Acl& acl);

    CryptoDataType* GetTargetMem() const override;

    CtxID GetCtxId() const override;

    crypto_providers::CryptoProviderId GetServiceProvider() const override;

    std::uint64_t GetConnectionID() const override;

    CryptoAlgId GetAlgId() const override;

    /**
     * @brief Acquire needed resources(create unix socket, init shm etc.)
     * @param[in] id: id of calling the context
     * @return true on success, false otherwise
     */
    virtual core::Result<void> Init() = 0;

    /**
     * @brief Cleanup resources(close socket, release shm etc.)
     * @return true on success, false otherwise
     */
    virtual bool Deinit() = 0;

protected:
    int mCoid{-1};

    std::uint64_t mConnectionId{0UL};

    CtxID mCtxId{CtxID::Invalid};

    crypto_providers::CryptoProviderId mServiceProvider{crypto_providers::PROVIDER_NOT_DEFINED};

    shm::Shm mShm{};

    const Syscaller& mSys;
    const Acl& mAcl;

    CryptoAlgId mAlgId{kAlgIdUndefined};
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
