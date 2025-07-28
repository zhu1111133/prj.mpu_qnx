#ifndef ARA_CRYPTO_CERT_X509_DN_IMPL_H_
#define ARA_CRYPTO_CERT_X509_DN_IMPL_H_

#include "ara/crypto/x509/x509_dn.h"

#include <array>
#include <cstdint>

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

    X509DNImpl(X509Provider& provider, const std::string& dN) noexcept;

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

    static const std::uint32_t kMaxAttributeId{23U};

    X509Provider& m_X509Provider;

    mutable std::array<std::pair<std::string, std::string>, kMaxAttributeId> mAttrs;
    mutable std::string mDN;
};

} // namespace x509
} // namespace crypto
} // namespace ara

#endif // ARA_CRYPTO_X509_X509_DN_IMPL_H_
