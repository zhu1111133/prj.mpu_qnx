/*
 * SecretSeedImpl.hpp
 *
 *  Created on: Aug 12, 2019
 *      Author: silvi
 */

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SECRETSEEDIMPL_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SECRETSEEDIMPL_HPP_

#include "CryptoObjectHandler.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "cryobj/secret_seed.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class SecretSeedImpl : public SecretSeed
{
public:
    SecretSeedImpl(CryptoPrimitiveId::AlgId iAlgId,
                   Usage iUsage,
                   CryptoProvider* cryptoProvider,
                   ipc::Connection::Uptr&& conn) noexcept;

    ~SecretSeedImpl() override;

    SecretSeedImpl(const SecretSeedImpl&) = delete;
    SecretSeedImpl& operator=(const SecretSeedImpl&) = delete;

    SecretSeedImpl(SecretSeedImpl&&) = delete;
    SecretSeedImpl& operator=(SecretSeedImpl&&) = delete;

    core::Result<SecretSeed::Uptr>
    Clone(ReadOnlyMemRegion xorDelta = ReadOnlyMemRegion()) const noexcept override;
    core::Result<void> JumpFrom(const SecretSeed& from, std::int64_t steps) noexcept override;
    SecretSeed& Next() noexcept override;
    SecretSeed& Jump(std::int64_t steps) noexcept override;
    // clang-format off
    // RULECHECKER_comment(2, 2, check_assignment_operator_return_type, "cannot change AR header", false)
    // clang-format on
    SecretSeed& operator^=(const SecretSeed& source) noexcept override;
    SecretSeed& operator^=(ReadOnlyMemRegion source) noexcept override;

    Usage GetAllowedUsage() const noexcept override;
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;
    bool IsSession() const noexcept override;
    bool IsExportable() const noexcept override;
    COIdentifier GetObjectId() const noexcept override;
    COIdentifier HasDependence() const noexcept override;
    std::size_t GetPayloadSize() const noexcept override;
    core::Result<void> Save(IOInterface& container) const noexcept override;

    void setCOIdentifier(const crypto ::cryp ::CryptoObject ::COIdentifier& iValue)
    {
        m_Coid = iValue;
    }

    void setActualKeySize(const std ::size_t iValue)
    {
        m_ActualKeySize = iValue;
    }

    void setExportable(const bool iValue)
    {
        m_Exportable = iValue;
    }

    void setSession(const bool iValue)
    {
        m_Session = iValue;
    }

private:
    Usage m_Usage;

    crypto ::cryp ::CryptoObject ::COIdentifier m_Coid;
    std ::size_t m_ActualKeySize;
    bool m_Exportable;
    bool m_Session;

    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId;
    CryptoObjectHandler m_handler;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SECRETSEEDIMPL_HPP_ */
