//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/devices_list/ucm/lib/cfg/model/devices_list.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__DEVISESLISTFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__DEVISESLISTFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fbs/iterable.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/cfg/model/devices.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

using DevicesIterable = lib::fbs::Iterable<UCMSFlatBuffer::Device, Device>;

class DevicesList final : public DevicesIterable
{
public:
    explicit DevicesList(DevicesIterable::VectorPtr v) noexcept
        : DevicesIterable(v)
    {}

    DevicesList(DevicesList&&)      = default;
    DevicesList(const DevicesList&) = delete;

    DevicesList& operator=(DevicesList&&)      = delete;
    DevicesList& operator=(const DevicesList&) = delete;

    ~DevicesList() override = default;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__DEVISESLISTFBS_H_
