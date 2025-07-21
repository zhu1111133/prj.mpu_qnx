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

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__AUTOSARSETFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__AUTOSARSETFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string_view.h"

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
class AutosarSettings final : protected virtual mock::Sequence
{
public:
    explicit AutosarSettings(const UCMSFlatBuffer::AutosarSettings&) noexcept {}

    AutosarSettings(AutosarSettings&&)      = default;
    AutosarSettings(const AutosarSettings&) = delete;

    AutosarSettings& operator=(AutosarSettings&&)      = delete;
    AutosarSettings& operator=(const AutosarSettings&) = delete;

    virtual ~AutosarSettings() = default;

    lib::err::Error parse() noexcept { return pop<lib::err::Error>(); }

    lib::fun::string_view identifier() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    uint32_t max_number_of_parallel_transfers() const noexcept
    {
        return pop<uint32_t>();
    }

    lib::fun::string_view ucm_software_version() const noexcept
    {
        return pop<lib::fun::string_view>();
    }
};
#else

class AutosarSettings final
{
public:
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class AutosarSettings_Mock
    {
    public:
        MOCK_METHOD(lib::err::Error, parse, (), (noexcept));
        MOCK_METHOD(lib::fun::string_view, identifier, (), (const, noexcept));
        MOCK_METHOD(uint32_t, max_number_of_parallel_transfers, (),
                    (const, noexcept));
        MOCK_METHOD(lib::fun::string_view, ucm_software_version, (),
                    (const, noexcept));

        AutosarSettings_Mock()
        {
            using ::testing::ByMove;
            using ::testing::Return;
            ON_CALL(*this, parse).WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, identifier)
                .WillByDefault(Return(lib::fun::string_view{}));
            ON_CALL(*this, max_number_of_parallel_transfers)
                .WillByDefault(Return(0));
            ON_CALL(*this, ucm_software_version)
                .WillByDefault(Return(lib::fun::string_view{}));
        }
    };
#pragma GCC diagnostic pop

    using AutosarSettings_NiceMock = ::testing::NiceMock<AutosarSettings_Mock>;
    using AutosarSettings_MockPtr  = std::unique_ptr<AutosarSettings_NiceMock>;
    static AutosarSettings_MockPtr AutosarSettings_mock;

    static void make_mock()
    {
        if (not AutosarSettings_mock) {
            AutosarSettings_mock = std::make_unique<AutosarSettings_NiceMock>();
        }
    }

    static AutosarSettings_Mock& mock() { return *AutosarSettings_mock; }

    explicit AutosarSettings(const UCMSFlatBuffer::AutosarSettings&) noexcept
    {
        make_mock();
    }

    AutosarSettings(AutosarSettings&&)      = default;
    AutosarSettings(const AutosarSettings&) = delete;

    AutosarSettings& operator=(AutosarSettings&&)      = delete;
    AutosarSettings& operator=(const AutosarSettings&) = delete;

    virtual ~AutosarSettings() = default;

    lib::err::Error parse() noexcept { return mock().parse(); }

    lib::fun::string_view identifier() const noexcept
    {
        return mock().identifier();
    }

    uint32_t max_number_of_parallel_transfers() const noexcept
    {
        return mock().max_number_of_parallel_transfers();
    }

    lib::fun::string_view ucm_software_version() const noexcept
    {
        return mock().ucm_software_version();
    }
};

#endif

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__AUTOSARSETFBS_H_
