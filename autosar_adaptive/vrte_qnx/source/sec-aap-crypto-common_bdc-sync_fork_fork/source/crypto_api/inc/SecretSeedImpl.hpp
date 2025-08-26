/// @copyright 2019 DENSO CORPORATION. All rights reserved.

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
/// See parent SecretSeed
class SecretSeedImpl : public SecretSeed
{
public:
    /// Constructor
    SecretSeedImpl(CryptoPrimitiveId::AlgId iAlgId,
                   Usage iUsage,
                   CryptoProvider* cryptoProvider,
                   ipc::Connection::Uptr&& conn) noexcept;

    /// Destructor
    ~SecretSeedImpl() override;

    /// See parent CryptoObject copy constructor
    SecretSeedImpl(const SecretSeedImpl&) = delete;
    /// See parent CryptoObject assignment operator
    SecretSeedImpl& operator=(const SecretSeedImpl&) = delete;

    /// See parent CryptoObject move constructor
    SecretSeedImpl(SecretSeedImpl&&) = delete;
    /// See parent CryptoObject move assignment
    SecretSeedImpl& operator=(SecretSeedImpl&&) = delete;

    /// See parent SecretSeed::Clone(ReadOnlyMemRegion xorDelta = ReadOnlyMemRegion())
    core::Result<SecretSeed::Uptr>
    Clone(ReadOnlyMemRegion xorDelta = ReadOnlyMemRegion()) const noexcept override;
    /// See parent SecretSeed::JumpFrom(const SecretSeed& from, std::int64_t steps)
    core::Result<void> JumpFrom(const SecretSeed& from, std::int64_t steps) noexcept override;
    /// See parent SecretSeed::Next
    SecretSeed& Next() noexcept override;
    /// See parent SecretSeed::Jump(std::int64_t steps)
    SecretSeed& Jump(std::int64_t steps) noexcept override;

    /// See parent SecretSeed::operator^=(const SecretSeed& source)
    // clang-format off
    // RULECHECKER_comment(2, 3, check_assignment_operator_return_type, "cannot change AR header", false)
    // clang-format on
    SecretSeed& operator^=(const SecretSeed& source) noexcept override;

    /// See parent SecretSeed::operator^=(ReadOnlyMemRegion source)
    SecretSeed& operator^=(ReadOnlyMemRegion source) noexcept override;

    /// See parent RestrictedUseObject::GetAllowedUsage
    Usage GetAllowedUsage() const noexcept override;
    /// See parent CryptoObject::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;
    /// See parent CryptoObject::IsSession
    bool IsSession() const noexcept override;
    /// See parent CryptoObject::IsExportable
    bool IsExportable() const noexcept override;
    /// See parent CryptoObject::GetObjectId
    COIdentifier GetObjectId() const noexcept override;
    /// See parent CryptoObject::HasDependence
    COIdentifier HasDependence() const noexcept override;
    /// See parent CryptoObject::GetPayloadSize
    std::size_t GetPayloadSize() const noexcept override;
    /// See parent CryptoObject::Save(IOInterface& container)
    core::Result<void> Save(IOInterface& container) const noexcept override;

    /// Set the crypto object identifier
    void setCOIdentifier(const crypto ::cryp ::CryptoObject ::COIdentifier& iValue)
    {
        m_Coid = iValue;
    }

    /// Set the key size
    void setActualKeySize(const std ::size_t iValue)
    {
        m_ActualKeySize = iValue;
    }

    /// Set the exportability attribute of the crypto object.
    ///  An exportable object must have an assigned @a COUID (see @c GetObjectId()).
    void setExportable(const bool iValue)
    {
        m_Exportable = iValue;
    }

    /// Set the "session" (or "temporary") attribute of the object.
    /// A non-session object must have an assigned @a COUID (see @c GetObjectId()).
    /// Set true if the object is temporary (i.e. its life time is limited by the current
    /// session only)
    void setSession(const bool iValue)
    {
        m_Session = iValue;
    }

    static void* operator new(std::size_t count) noexcept;
    static void operator delete(void* ptr) noexcept;

private:
    /// key usage flags
    Usage m_Usage{};

    /// object identifier
    CryptoObject::COIdentifier m_Coid{};

    /// the key size
    std::size_t m_ActualKeySize{};

    /// the exportability attribute for the target key
    bool m_Exportable{};

    /// the "session" (or "temporary") attribute for the target key
    bool m_Session{};

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// handler of CryptoObject
    CryptoObjectHandler m_handler{nullptr};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SECRETSEEDIMPL_HPP_ */
