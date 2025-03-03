//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

#ifndef ARA_CRYPTO_CERT_X509_PUBLICK_KEY_INFO_IMPL_H_
#define ARA_CRYPTO_CERT_X509_PUBLICK_KEY_INFO_IMPL_H_

#include "CryptoPrimitiveIdImpl.hpp"
#include "ara/crypto/cryp/crypto_provider.h"
#include "ara/crypto/keys/key_slot_content_props.h"
#include "ara/crypto/x509/x509_public_key_info.h"
#include "util/AdaptiveCryptoUtils.hpp"

namespace ara
{
namespace crypto
{
namespace x509
{
class X509PublicKeyInfoImpl : public X509PublicKeyInfo
{
public:
    const std::size_t kMaxPublicKeySize = 4096U;

    class PublicKeyInfoProps;

    /* RULECHECKER_comment(4, 3, check_expensive_to_copy_in_parameter,
    "Fine here. object of class X509PublicKeyInfoImpl has to take over ownership of the \
    unique_ptr created when function CertificateImpl::SubjectPubKey is called ",true) */
    X509PublicKeyInfoImpl(
        cryp::CryptoProvider::Uptr provider,
        std::unique_ptr<ara::crypto::x509::X509PublicKeyInfoImpl::PublicKeyInfoProps>
            publicKeyInfoProps,
        ara::crypto::ReadOnlyMemRegion rawKey);

    X509PublicKeyInfoImpl(const X509PublicKeyInfoImpl&) = delete;
    X509PublicKeyInfoImpl(X509PublicKeyInfoImpl&&) = delete;
    X509PublicKeyInfoImpl& operator=(const X509PublicKeyInfoImpl&) = delete;
    X509PublicKeyInfoImpl& operator=(X509PublicKeyInfoImpl&&) = delete;

    ~X509PublicKeyInfoImpl() override;

    // Serializable
    core::Result<core::Vector<core::Byte>>
    ExportPublicly(FormatId formatId = kFormatDefault) const noexcept override;

    // X509PublicKeyInfo
    cryp::CryptoPrimitiveId::Uptrc GetAlgorithmId() override;
    std::size_t GetRequiredHashSize() const noexcept override;
    CryptoAlgId GetRequiredHashAlgId() const noexcept override;
    std::size_t GetSignatureSize() const noexcept override;

    core::Result<cryp::PublicKey::Uptrc> GetPublicKey() const noexcept override;
    bool IsSameKey(const cryp::PublicKey& publicKey) const noexcept override;

    /// @brief Custom new
    static void* operator new(std::size_t count) noexcept;
    /// @brief Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    cryp::CryptoProvider::Uptr mProvider;
    ara::crypto::ReadOnlyMemRegion mRawKey;
    std::unique_ptr<PublicKeyInfoProps> mPublicKeyInfoProps;
    mutable ara::crypto::VolatileTrustedContainer::Uptr mKeyContainer;
    core::Result<ara::core::Vector<std::uint8_t>> encodePublicKey() const noexcept;
};

class X509PublicKeyInfoImpl::PublicKeyInfoProps
{
public:
    ara::crypto::keys::KeySlotContentProps keySlotContentProps{};
    cryp::CryptoPrimitiveId::AlgId hashAlgId{ara::crypto::kAlgIdUndefined};
    cryp::CryptoPrimitiveId::AlgId signatureAlgId{ara::crypto::kAlgIdUndefined};
    size_t hashSize{0U};
    size_t signatureSize{0U};
};

} // namespace x509
} // namespace crypto
} // namespace ara

#endif // ARA_CRYPTO_CERT_X509_PUBLICK_KEY_INFO_IMPL_H_
