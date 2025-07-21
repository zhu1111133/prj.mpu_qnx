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

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/devices/ucm/lib/cfg/model/devices.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__DEVICEFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__DEVICEFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/cfg/model/memslots.h"
#include "ucm/lib/cfg/model/memslots_list.h"
#include "ucm/lib/fun/string_view.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

class Device final : protected virtual mock::Sequence
{
public:
    explicit Device(const UCMSFlatBuffer::Device&) noexcept {}

    Device(Device&&)      = default;
    Device(const Device&) = delete;

    Device& operator=(Device&&)      = delete;
    Device& operator=(const Device&) = delete;

    ~Device() = default;

    lib::err::Error parse() const noexcept { return pop<lib::err::Error>(); }

    int id() const noexcept { return pop<int>(); }

    lib::fun::string_view type() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    lib::fun::string_view node() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    bool exclusive_io() const noexcept { return pop<bool>(); }

    bool sync_io() const noexcept { return pop<bool>(); }

    bool align_io() const noexcept { return pop<bool>(); }

    bool erase() const noexcept { return pop<bool>(); }

    ssize_type size() const noexcept { return pop<ssize_type>(); }

    int block_size() const noexcept { return pop<int>(); }

    int erase_size() const noexcept { return pop<int>(); }

    ssize_type address() const noexcept { return pop<ssize_type>(); }
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__DEVICEFBS_H_
