// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/memslots/ucm/lib/cfg/model/memslots.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__MEMSLOTSFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__MEMSLOTSFBS_H_

#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/cfg/model/associated_devices_list.h"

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
class MemSlot final : protected virtual mock::Sequence
{
public:
    using MemSlotType   = UCMSFlatBuffer::MemSlot;
    using PartitionType = UCMSFlatBuffer::PartitionEnum;

    explicit MemSlot(const UCMSFlatBuffer::MemSlot&) noexcept {}

    MemSlot(MemSlot&&)      = default;
    MemSlot(const MemSlot&) = delete;

    MemSlot& operator=(MemSlot&&)      = delete;
    MemSlot& operator=(const MemSlot&) = delete;

    ~MemSlot() = default;

    lib::err::Error parse() noexcept { return pop<lib::err::Error>(); }

    PartitionType partition() const noexcept { return pop<PartitionType>(); }

    ssize_type offset() const noexcept { return pop<ssize_type>(); }

    const AssociatedDevicesList associated_devices() const noexcept
    {
        return pop<AssociatedDevicesList>();
    };
};
#else

class MemSlot final
{
public:
    using MemSlotType   = UCMSFlatBuffer::MemSlot;
    using PartitionType = UCMSFlatBuffer::PartitionEnum;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

    class MemSlot_Mock
    {
    public:
        MOCK_METHOD(lib::err::Error, parse, (), (noexcept));
        MOCK_METHOD(PartitionType, partition, (), (const, noexcept));
        MOCK_METHOD(ssize_type, offset, (), (const, noexcept));
        MOCK_METHOD(AssociatedDevicesList, associated_devices, (),
                    (const, noexcept));

        MemSlot_Mock()
        {
            using ::testing::ByMove;
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, parse())
                .WillByDefault(Return(lib::err::no_ucm_error()));
            ON_CALL(*this, partition()).WillByDefault(Return(PartitionType{}));
            ON_CALL(*this, offset()).WillByDefault(Return(ssize_type{}));
            ON_CALL(*this, associated_devices())
                .WillByDefault(Return(ByMove(AssociatedDevicesList{{}})));
        }
    };
#pragma GCC diagnostic pop

    using MemSlot_NiceMock = ::testing::NiceMock<MemSlot_Mock>;
    using MemSlot_MockPtr  = std::unique_ptr<MemSlot_NiceMock>;
    static MemSlot_MockPtr MemSlot_mock;

    static void make_mock()
    {
        if (not MemSlot_mock) {
            MemSlot_mock = std::make_unique<MemSlot_NiceMock>();
        }
    }
    static MemSlot_Mock& mock() { return *MemSlot_mock; }

    explicit MemSlot(const UCMSFlatBuffer::MemSlot&) noexcept { make_mock(); }

    MemSlot(MemSlot&&)      = default;
    MemSlot(const MemSlot&) = delete;

    MemSlot& operator=(MemSlot&&)      = delete;
    MemSlot& operator=(const MemSlot&) = delete;

    ~MemSlot() = default;

    lib::err::Error parse() noexcept { return mock().parse(); }

    PartitionType partition() const noexcept { return mock().partition(); }

    ssize_type offset() const noexcept { return mock().offset(); }

    const AssociatedDevicesList associated_devices() const noexcept
    {
        return mock().associated_devices();
    };
};

#endif

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__MEMSLOTSFBS_H_
