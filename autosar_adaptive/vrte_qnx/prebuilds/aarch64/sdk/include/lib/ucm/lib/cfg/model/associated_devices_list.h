//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/cfg/model/associated_devices_list.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__ASSOCIATED_DEVICES_LISTFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__ASSOCIATED_DEVICES_LISTFBS_H_

#include "ucm/lib/fbs/iterable.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/cfg/model/associated_device.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class AssociatedDevicesList associated_device_list.h ucm/lib/cfg/model/associated_device_list.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

using AssociatedDeviceIterable =
    lib::fbs::Iterable<UCMSFlatBuffer::AssociatedDevices, AssociatedDevice>;

class AssociatedDevicesList final : public AssociatedDeviceIterable
{
public:
    using AssociatedDeviceIterable::AssociatedDeviceIterable;

    AssociatedDevicesList(AssociatedDevicesList&&)      = default;
    AssociatedDevicesList(const AssociatedDevicesList&) = delete;

    AssociatedDevicesList& operator=(AssociatedDevicesList&&)      = delete;
    AssociatedDevicesList& operator=(const AssociatedDevicesList&) = delete;

    ~AssociatedDevicesList() override = default;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__ASSOCIATED_DEVICES_LISTFBS_H_
