#include "x509/X509DNImpl.hpp"

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "CryptoGlobalMemoryPool.hpp"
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
    mDN{"", GlobalMemoryPool::get().get_memory_resource()}
{
    MapAttributesWithValues();
}

X509DNImpl::X509DNImpl(X509Provider& provider, core::StringView dN) noexcept:
    X509DN{},
    m_X509Provider{provider},
    mAttrs{},
    mDN{dN, GlobalMemoryPool::get().get_memory_resource()}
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
// coverity[autosar_cpp14_a15_5_2_violation] The design of the program does not raise the std::terminate exception.
// coverity[autosar_cpp14_a15_5_3_violation] The design of the program does not raise the std::terminate exception.
// coverity[exn_spec_violation] No try-catch is required because the design of the program does not raise exceptions.
ara::core::Result<ara::core::String> X509DNImpl::GetDnString() const noexcept
{
    // coverity[autosar_cpp14_a15_4_2_violation] The design of the program does not raise the std::out_of_range exception.
    // coverity[uncaught_except_violation] No try-catch is required because the design of the program does not raise exceptions.
    return core::String{mDN.c_str()};
}

core::Result<void> X509DNImpl::SetDn(core::StringView dn) noexcept
{
    mDN = dn;

    parseDN();

    return ara::core::Result<void>::FromValue();
}

// coverity[autosar_cpp14_a15_5_3_violation] The design of the program does not raise the std::terminate exception.
// coverity[autosar_cpp14_a15_5_2_violation] The design of the program does not raise the std::terminate exception.
// coverity[UNCAUGHT_EXCEPT] The design of the program does not raise the std::terminate exception.
ara::core::Result<ara::core::String> X509DNImpl::GetAttribute(AttributeId id) const noexcept
{
    size_t i{static_cast<std::size_t>(id)};
    return core::String{mAttrs.at(i).second};
}

// coverity[autosar_cpp14_a15_5_3_violation] The design of the program does not raise the std::terminate exception.
// coverity[autosar_cpp14_a15_5_2_violation] The design of the program does not raise the std::terminate exception.
// coverity[UNCAUGHT_EXCEPT] The design of the program does not raise the std::terminate exception.
ara::core::Result<void> X509DNImpl::SetAttribute(AttributeId id,
                                                 ara::core::StringView attribute) noexcept
{
    // coverity[autosar_cpp14_m0_1_2_violation] Checks within the range of enum.
    if (id > AttributeId::kUserId)
    {
        // invalid id
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kUnknownIdentifier);
    }
// clang-format off
// RULECHECKER_comment(2, 3, check_implicit_non_void_lambda_return_type, "Return type is non void lamda", true);
// clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto isPrintable = std::count_if(attribute.begin(), attribute.end(), [](unsigned char c) {
        return std::isprint(static_cast<int>(c));
    });

    const std::int64_t isPrintable_count_if{0LL};
    if (isPrintable == isPrintable_count_if)
    {
        // string non printable, not valid for a DN
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kUnexpectedValue);
    }

    size_t i{static_cast<std::size_t>(id)};
    mAttrs.at(i).second = attribute;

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
    const char* const mDNquotes{""};
    mDN = mDNquotes;

    for (auto it: mAttrs)
    {
        if (!it.second.empty())
        {
            const char* const mDNslash{"/"};
            const char* const mDNequal{"="};
            mDN += mDNslash;
            mDN += it.first;
            mDN += mDNequal;
            mDN += it.second;
        }
    }
    parseDN();
}

static PmrVector<core::StringView> SplitStringView(core::StringView str, char delimiter)
{
    PmrVector<core::StringView> results{{GlobalMemoryPool::get().get_memory_resource()}};
    std::size_t start {0U};
    std::size_t end {str.find(delimiter)};
    while (end != core::StringView::npos)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] start is the previous end so no loss is possible
        results.push_back(str.substr(start, end - start));
        start = end + 1U;
        end = str.find(delimiter, start);
    }
    results.push_back(str.substr(start));
    return results;
}
void X509DNImpl::parseDN() const
{
    MapAttributesWithValues();

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    const auto resultsSlash = SplitStringView(mDN, '/');

    for(auto value: resultsSlash)
    {
        if (value.empty())
        {
                        continue;
        }

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        const auto resultsEqual = SplitStringView(value, '=');

        if (resultsEqual.size() != 2U)
        {
            continue;
        }

        const auto k = resultsEqual[0U];

        const auto v = resultsEqual[1U];

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto* it = std::find_if(mAttrs.begin(),
                                mAttrs.end(),
                                [k](std::pair<core::StringView, core::StringView>& attr) -> bool {
                                           return k == attr.first;
                                       });

        if (it != mAttrs.end())
        {
                    it->second = v;
        }
    }
}

} // namespace x509
} // namespace crypto
} // namespace ara
