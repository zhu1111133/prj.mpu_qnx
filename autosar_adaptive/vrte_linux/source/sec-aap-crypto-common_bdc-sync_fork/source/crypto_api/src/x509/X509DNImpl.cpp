#include "x509/X509DNImpl.hpp"

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

#include <sstream>

namespace ara
{
namespace crypto
{
namespace x509
{
X509DNImpl::X509DNImpl(X509Provider& provider) noexcept:
    X509DN{},
    m_X509Provider{provider},
    mAttrs{},
    mDN{""}
{
    MapAttributesWithValues();
}

X509DNImpl::X509DNImpl(X509Provider& provider, const std::string& dN) noexcept:
    X509DN{},
    m_X509Provider{provider},
    mAttrs{},
    mDN{dN}
{
    MapAttributesWithValues();
}

X509Provider& X509DNImpl::MyProvider() const noexcept
{
    return m_X509Provider;
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
X509DNImpl::ExportPublicly(FormatId formatId) const noexcept
{
    // todo
    static_cast<void>(formatId);
    return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrorDomain::Errc::kUnsupported);
}

ara::core::Result<ara::core::String> X509DNImpl::GetDnString() const noexcept
{
    return core::String{mDN.c_str()};
}

core::Result<void> X509DNImpl::SetDn(core::StringView dn) noexcept
{
    mDN = std::string{dn.data(), dn.size()};

    parseDN();

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<ara::core::String> X509DNImpl::GetAttribute(AttributeId id) const noexcept
{
    auto i = static_cast<std::size_t>(id);
    return core::String{static_cast<std::string>(mAttrs.at(i).second.c_str())};
}

ara::core::Result<void> X509DNImpl::SetAttribute(AttributeId id,
                                                 ara::core::StringView attribute) noexcept
{
    if (id > AttributeId::kUserId)
    {
        // invalid id
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kUnknownIdentifier);
    }

    auto isPrintable = std::count_if(attribute.begin(), attribute.end(), [](unsigned char c) {
        return std::isprint(c);
    });

    if (isPrintable == 0)
    {
        // string non printable, not valid for a DN
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kUnexpectedValue);
    }

    auto i = static_cast<std::size_t>(id);
    mAttrs.at(i).second = std::string{attribute.data(), attribute.size()};

    DNToString();

    return core::Result<void>::FromValue();
}

ara::core::Result<ara::core::String> X509DNImpl::GetAttribute(AttributeId id,
                                                              unsigned index) const noexcept
{
    static_cast<void>(id);
    static_cast<void>(index);
    return core::String{};
}

ara::core::Result<void>
X509DNImpl::SetAttribute(AttributeId id, unsigned index, ara::core::StringView attribute) noexcept
{
    static_cast<void>(id);
    static_cast<void>(index);
    static_cast<void>(attribute);
    return core::Result<void>::FromValue();
}

bool X509DNImpl::operator==(const X509DN& other) const noexcept
{
    static_cast<void>(other);
    return false;
}

void X509DNImpl::MapAttributesWithValues() const noexcept
{
    mAttrs[static_cast<uint32_t>(AttributeId::kCommonName)] = {"CN", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kCountry)] = {"C", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kOrganization)] = {"O", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kDnQualifier)] = {"DNK", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kDns)] = {"DNS", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kDomainComponent)] = {"DC", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kEmail)] = {"emailAddress", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kGenerationQualifier)] = {"", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kGivenName)] = {"GN", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kHostName)] = {"UNSTRUCTUREDNAME", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kInitials)] = {"", ""}; // TODO find this
    mAttrs[static_cast<uint32_t>(AttributeId::kIpAddress)] = {"UNSTRUCTUREDADDRESS", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kLocality)] = {"L", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kOrgUnit)] = {"OU", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kPostalCode)] = {"PC", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kPseudonym)] = {"", ""}; // TODO find this
    mAttrs[static_cast<uint32_t>(AttributeId::kSerialNumbers)] = {"SERIALNUMBER", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kState)] = {"ST", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kStreet)] = {"STREET", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kSurname)] = {"SN", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kTitle)] = {"T", ""};
    mAttrs[static_cast<uint32_t>(AttributeId::kUri)] = {"", ""}; // TODO find this
    mAttrs[static_cast<uint32_t>(AttributeId::kUserId)] = {"UID", ""};
}

void X509DNImpl::DNToString() const
{
    mDN = "";

    for (auto it: mAttrs)
    {
        if (!it.second.empty())
        {
            mDN += "/" + it.first + "=" + it.second;
        }
    }
}

void X509DNImpl::parseDN() const
{
    MapAttributesWithValues();

    std::vector<std::string> results;
    std::string token;
    std::stringstream dnStream(mDN);

    while (std::getline(dnStream, token, '/'))
    {
        results.push_back(token);
    }

    for (auto value: results)
    {
        if (value.empty())
        {
            continue;
        }
        else
        {
            auto pos = value.find_first_of("=");
            if (pos == std::string::npos)
            {
                continue;
            }
            else
            {
                const std::string k = value.substr(0U, pos);
                const std::string v = value.substr(pos + 1U, value.length());

                auto it = std::find_if(mAttrs.begin(),
                                       mAttrs.end(),
                                       [k](std::pair<std::string, std::string>& attr) -> bool {
                                           return k == attr.first;
                                       });

                if (it != mAttrs.end())
                {
                    it->second = v;
                }
            }
        }
    }
}

} // namespace x509
} // namespace crypto
} // namespace ara
