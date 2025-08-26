//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/associated_device/ucm/lib/cfg/model/associated_device.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__ASSOCIATEDDEVICESFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__ASSOCIATEDDEVICESFBS_H_

#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/cfg/model/supported_artefacts_list.h"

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
class AssociatedDevice final : protected virtual mock::Sequence
{
public:
    using AssociatedDeviceType = UCMSFlatBuffer::AssociatedDevices;

    explicit AssociatedDevice(const AssociatedDeviceType&) noexcept {};
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    AssociatedDevice(AssociatedDevice&&)      = default;
    AssociatedDevice(const AssociatedDevice&) = delete;

    AssociatedDevice& operator=(AssociatedDevice&&)      = delete;
    AssociatedDevice& operator=(const AssociatedDevice&) = delete;

    ~AssociatedDevice() = default;

    lib::err::Error parse() const noexcept { return pop<lib::err::Error>(); }

    uint32_t device_id() const noexcept { return pop<uint32_t>(); }

    UCMSFlatBuffer::AccessModeEnum access_mode() const noexcept
    {
        return pop<UCMSFlatBuffer::AccessModeEnum>();
    }

    const SupportedArtefactsList supported_artefacts() const noexcept
    {
        return pop<SupportedArtefactsList>();
    }
};
#else

class AssociatedDevice final
{
public:
    using AssociatedDeviceType = UCMSFlatBuffer::AssociatedDevices;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class AssociatedDevice_Mock
    {
    public:
        MOCK_METHOD(lib::err::Error, parse, (), (const, noexcept));
        MOCK_METHOD(uint32_t, device_id, (), (const, noexcept));
        MOCK_METHOD(UCMSFlatBuffer::AccessModeEnum, access_mode, (),
                    (const, noexcept));
        MOCK_METHOD(SupportedArtefactsList, supported_artefacts, (),
                    (const, noexcept));

        AssociatedDevice_Mock()
        {
            using ::testing::ByMove;
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, parse())
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, device_id()).WillByDefault(Return(0));
            ON_CALL(*this, access_mode())
                .WillByDefault(Return(UCMSFlatBuffer::AccessModeEnum{}));
            ON_CALL(*this, supported_artefacts())
                .WillByDefault(Return(ByMove(SupportedArtefactsList{{}})));
        }
    };
#pragma GCC diagnostic pop
    using AssociatedDevice_NiceMock =
        ::testing::NiceMock<AssociatedDevice_Mock>;
    using AssociatedDevice_MockPtr = std::unique_ptr<AssociatedDevice_NiceMock>;
    static AssociatedDevice_MockPtr AssociatedDevice_mock;

    static void make_mock()
    {
        if (not AssociatedDevice_mock) {
            AssociatedDevice_mock =
                std::make_unique<AssociatedDevice_NiceMock>();
        }
    }

    static AssociatedDevice_Mock& mock() { return *AssociatedDevice_mock; }

    explicit AssociatedDevice(const AssociatedDeviceType&) noexcept
    {
        make_mock();
    }
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    AssociatedDevice(AssociatedDevice&&)      = default;
    AssociatedDevice(const AssociatedDevice&) = delete;

    AssociatedDevice& operator=(AssociatedDevice&&)      = delete;
    AssociatedDevice& operator=(const AssociatedDevice&) = delete;

    ~AssociatedDevice() = default;

    lib::err::Error parse() const noexcept { return mock().parse(); }

    uint32_t device_id() const noexcept { return mock().device_id(); }

    UCMSFlatBuffer::AccessModeEnum access_mode() const noexcept
    {
        return mock().access_mode();
    }

    const SupportedArtefactsList supported_artefacts() const noexcept
    {
        return mock().supported_artefacts();
    }
};

#endif

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__ASSOCIATEDDEVICESFBS_H_
