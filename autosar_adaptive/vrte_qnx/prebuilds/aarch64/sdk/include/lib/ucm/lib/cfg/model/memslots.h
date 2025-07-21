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

/// @file         ucm/lib/cfg/model/memslots.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__MEMSLOTSFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__MEMSLOTSFBS_H_

#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/cfg/model/associated_devices_list.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class Memslot memslots.h ucm/lib/cfg/model/memslots.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class MemSlot final
{
public:
    using MemSlotType   = UCMSFlatBuffer::MemSlot;
    using PartitionType = UCMSFlatBuffer::PartitionEnum;

    explicit MemSlot(const UCMSFlatBuffer::MemSlot& memSlot) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    MemSlot(MemSlot&&)      = default;
    MemSlot(const MemSlot&) = delete;

    MemSlot& operator=(MemSlot&&)      = delete;
    MemSlot& operator=(const MemSlot&) = delete;

    ~MemSlot() = default;

    lib::err::Error parse() const noexcept;

    PartitionType partition() const noexcept;

    uint64_t offset() const noexcept;

    const AssociatedDevicesList associated_devices() const noexcept;

private:
    const UCMSFlatBuffer::MemSlot& memSlot_;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__MEMSLOTSFBS_H_
