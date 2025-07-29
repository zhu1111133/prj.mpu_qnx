//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/cfg/model/devices_list.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__DEVISESLISTFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__DEVISESLISTFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fbs/iterable.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/cfg/model/devices.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class devices_list devices_list.h ucm/lib/cfg/model/devices_list.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

using DevicesIterable = lib::fbs::Iterable<UCMSFlatBuffer::Device, Device>;

class DevicesList final : public DevicesIterable
{
public:
    using DevicesIterable::DevicesIterable;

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

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__DEVISESLISTFBS_H_
