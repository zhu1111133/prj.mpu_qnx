// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/autosar_settings/ucm/lib/cfg/model/autosar_settings.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__SECSETFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__SECSETFBS_H_

#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/cfg/model/crypto_certificate_list.h"
#include "ucm/lib/cfg/model/crypto_provider_list.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {
#ifndef UCMS_GMOCK_TESTING
class SecuritySettings final : protected virtual mock::Sequence
{
    using FBuffType = ucm::lib::cfg::fbs::Flatcfg;

public:
    explicit SecuritySettings(const FBuffType&) noexcept {}
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    SecuritySettings(SecuritySettings&&)      = default;
    SecuritySettings(const SecuritySettings&) = delete;

    SecuritySettings& operator=(SecuritySettings&&)      = delete;
    SecuritySettings& operator=(const SecuritySettings&) = delete;

    virtual ~SecuritySettings() = default;

    lib::err::Error parse() const noexcept
    {
        std::cout << "parse entered in mock sec sett" << std::endl;
        return pop<lib::err::Error>();
    }

    CryptoCertificateList crypto_certificates() const noexcept
    {
        return pop<CryptoCertificateList>();
    }

    CryptoProviderList crypto_providers() const noexcept
    {
        return pop<CryptoProviderList>();
    }
};
#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

class SecuritySettings_Mock
{
public:
    MOCK_METHOD(lib::err::Error, parse, (), (noexcept));
    MOCK_METHOD(CryptoCertificateList, crypto_certificates, (),
                (const, noexcept));
    MOCK_METHOD(CryptoProviderList, crypto_providers, (), (const, noexcept));

    SecuritySettings_Mock()
    {
        using ::testing::ByMove;
        using ::testing::Return;
        ON_CALL(*this, parse).WillByDefault(Return(lib::err::no_ucm_error()));
        ON_CALL(*this, crypto_certificates)
            .WillByDefault(Return(ByMove(CryptoCertificateList{nullptr})));
        ON_CALL(*this, crypto_providers)
            .WillByDefault(Return(ByMove(CryptoProviderList{nullptr})));
    }
};
#pragma GCC diagnostic pop

class SecuritySettings final
{
    using FBuffType = ucm::lib::cfg::fbs::Flatcfg;

public:
    using SecuritySettings_NiceMock =
        ::testing::NiceMock<SecuritySettings_Mock>;
    using SecuritySettings_MockPtr = std::unique_ptr<SecuritySettings_NiceMock>;
    static SecuritySettings_MockPtr SecuritySettings_mock;

    static void make_mock()
    {
        if (not SecuritySettings_mock) {
            SecuritySettings_mock =
                std::make_unique<SecuritySettings_NiceMock>();
        }
    }

    static SecuritySettings_Mock& mock() { return *SecuritySettings_mock; }

    explicit SecuritySettings(const FBuffType&) noexcept { make_mock(); }
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    SecuritySettings(SecuritySettings&&)      = default;
    SecuritySettings(const SecuritySettings&) = delete;

    SecuritySettings& operator=(SecuritySettings&&)      = delete;
    SecuritySettings& operator=(const SecuritySettings&) = delete;

    virtual ~SecuritySettings() = default;

    lib::err::Error parse() const noexcept { return mock().parse(); }

    CryptoCertificateList crypto_certificates() const noexcept
    {
        return mock().crypto_certificates();
    }

    CryptoProviderList crypto_providers() const noexcept
    {
        return mock().crypto_providers();
    }
};
#endif
}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__SECSETFBS_H_
