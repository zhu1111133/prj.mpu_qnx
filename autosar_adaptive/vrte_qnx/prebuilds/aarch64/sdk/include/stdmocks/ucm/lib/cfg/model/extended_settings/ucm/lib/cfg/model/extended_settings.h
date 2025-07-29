// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/extended_settings/ucm/lib/cfg/model/extended_settings.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__EXTSETFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__EXTSETFBS_H_

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

#include "ucm/lib/fun/string.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/cfg/model/general.h"
#include "ucm/lib/cfg/model/pipeline.h"
#include "ucm/lib/cfg/model/devices.h"
#include "ucm/lib/cfg/model/devices_list.h"
#include "ucm/lib/cfg/model/images.h"
#include "ucm/lib/cfg/model/images_list.h"
#include "ucm/lib/cfg/model/policy_list.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

#ifndef UCMS_GMOCK_TESTING

class ExtendedSettings final : protected virtual mock::Sequence
{
public:
    explicit ExtendedSettings(const UCMSFlatBuffer::ExtendedSettings&) noexcept
    {}

    explicit ExtendedSettings() noexcept {}

    ExtendedSettings(ExtendedSettings&&)      = default;
    ExtendedSettings(const ExtendedSettings&) = delete;

    ExtendedSettings& operator=(ExtendedSettings&&)      = delete;
    ExtendedSettings& operator=(const ExtendedSettings&) = delete;

    virtual ~ExtendedSettings() = default;

    lib::err::Error parse() noexcept { return pop<lib::err::Error>(); }

    General general() const noexcept { return pop<General>(); }

    Pipeline pipeline() const noexcept { return pop<Pipeline>(); }

    DevicesList devices() const noexcept { return pop<DevicesList>(); }

    ImagesList images() const noexcept { return pop<ImagesList>(); }

    PolicyList swc_category_policies() const noexcept
    {
        return pop<PolicyList>();
    }
};

#else

class ExtendedSettings final
{
public:

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class ExtendedSettings_Mock
    {
    public:
        MOCK_METHOD(lib::err::Error, parse, (), (const, noexcept));
        MOCK_METHOD(General, general, (), (const, noexcept));
        MOCK_METHOD(Pipeline, pipeline, (), (const, noexcept));
        MOCK_METHOD(DevicesList, devices, (), (const, noexcept));
        MOCK_METHOD(ImagesList, images, (), (const, noexcept));
        MOCK_METHOD(PolicyList, swc_category_policies, (), (const, noexcept));

        ExtendedSettings_Mock()
        {
            using ::testing::ByMove;
            using ::testing::Return;
            ON_CALL(*this, parse())
                .WillByDefault(
                    Return(lib::err::Error{lib::err::no_ara_error()}));
            ON_CALL(*this, general).WillByDefault([&]() {
                return General{general_};
            });
            ON_CALL(*this, pipeline).WillByDefault([&]() {
                return Pipeline{pipeline_};
            });
            ON_CALL(*this, devices).WillByDefault([&]() {
                return DevicesList{nullptr};
            });
            ON_CALL(*this, images).WillByDefault([&]() {
                return ImagesList{nullptr};
            });
            ON_CALL(*this, swc_category_policies).WillByDefault([&]() {
                return PolicyList{nullptr};
            });
        }

    private:
        UCMSFlatBuffer::General general_{};
        UCMSFlatBuffer::Pipeline pipeline_{};
    };

#pragma GCC diagnostic pop

    using ExtendedSettings_NiceMock =
        ::testing::NiceMock<ExtendedSettings_Mock>;
    using ExtendedSettings_MockPtr = std::unique_ptr<ExtendedSettings_NiceMock>;
    static ExtendedSettings_MockPtr ExtendedSettings_mock;

    static void make_mock()
    {
        ExtendedSettings_mock = std::make_unique<ExtendedSettings_NiceMock>();
    }

    static ExtendedSettings_Mock& mock() { return *ExtendedSettings_mock; }

public:
    explicit ExtendedSettings(const UCMSFlatBuffer::ExtendedSettings&) noexcept
    {
        make_mock();
    }

    ExtendedSettings(ExtendedSettings&&)      = default;
    ExtendedSettings(const ExtendedSettings&) = delete;

    ExtendedSettings& operator=(ExtendedSettings&&)      = delete;
    ExtendedSettings& operator=(const ExtendedSettings&) = delete;

    ~ExtendedSettings() = default;

    lib::err::Error parse() const noexcept { return mock().parse(); }

    General general() const noexcept { return mock().general(); }

    Pipeline pipeline() const noexcept { return mock().pipeline(); }

    DevicesList devices() const noexcept { return mock().devices(); }

    ImagesList images() const noexcept { return mock().images(); }

    PolicyList swc_category_policies() const noexcept
    {
        return mock().swc_category_policies();
    }
};

#endif
}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__EXTSETFBS_H_
