#ifndef ARA_CRYPTO_CERT_X509_DN_IMPL_H_
#define ARA_CRYPTO_CERT_X509_DN_IMPL_H_

#include "ara/crypto/x509/x509_dn.h"

#include <array>
#include <cstdint>
#include "CryptoGlobalMemoryPool.hpp"

namespace ara
{
namespace crypto
{
namespace x509
{
class X509DNImpl : public X509DN
{
public:
    /// @brief Constructor.
    X509DNImpl(X509Provider& provider) noexcept;

    X509DNImpl(X509Provider& provider, core::StringView dN) noexcept;

    // X509Object
    X509Provider& MyProvider() const noexcept override;

    // Serializable
    ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ExportPublicly(FormatId formatId = kFormatDefault) const noexcept override;

    ara::core::Result<ara::core::String> GetDnString() const noexcept override;

    ara::core::Result<void> SetDn(ara::core::StringView dn) noexcept override;

    ara::core::Result<ara::core::String> GetAttribute(AttributeId id) const noexcept override;

    ara::core::Result<void> SetAttribute(AttributeId id,
                                         ara::core::StringView attribute) noexcept override;

    ara::core::Result<ara::core::String> GetAttribute(AttributeId id,
                                                      unsigned index) const noexcept override;

    ara::core::Result<void>
    SetAttribute(AttributeId id, unsigned index, ara::core::StringView attribute) noexcept override;

    bool operator==(const X509DN& other) const noexcept override;

private:
    /// @brief Maps attributes with values.
    void MapAttributesWithValues() const noexcept;
    /// @brief Retrieve the string information
    void DNToString() const;
    /// @brief Parse string
    void parseDN() const;
    // coverity[autosar_cpp14_a0_1_1_violation] Maximum attribute id 
    static const std::uint32_t kMaxAttributeId{23U};

    X509Provider& m_X509Provider;

    mutable std::array<std::pair<core::StringView, core::StringView>, kMaxAttributeId> mAttrs;
    mutable PmrString mDN;
};

} // namespace x509
} // namespace crypto
} // namespace ara

#endif // ARA_CRYPTO_X509_X509_DN_IMPL_H_
