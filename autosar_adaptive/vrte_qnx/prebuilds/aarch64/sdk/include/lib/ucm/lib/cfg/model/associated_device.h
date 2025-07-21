// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/cfg/model/associated_device.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__ASSOCIATEDDEVICESFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__ASSOCIATEDDEVICESFBS_H_

#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/cfg/model/supported_artefacts_list.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class AssociatedDevice associated_device.h ucm/lib/cfg/model/associated_device.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class AssociatedDevice final
{
public:
    using AssociatedDeviceType = UCMSFlatBuffer::AssociatedDevices;

    explicit AssociatedDevice(
        const AssociatedDeviceType& associatedDevice) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    AssociatedDevice(AssociatedDevice&&)      = default;
    AssociatedDevice(const AssociatedDevice&) = delete;

    AssociatedDevice& operator=(AssociatedDevice&&)      = delete;
    AssociatedDevice& operator=(const AssociatedDevice&) = delete;

    ~AssociatedDevice() = default;

    lib::err::Error parse() const noexcept;

    uint32_t device_id() const noexcept;

    UCMSFlatBuffer::AccessModeEnum access_mode() const noexcept;

    const SupportedArtefactsList supported_artefacts() const noexcept;

private:
    const UCMSFlatBuffer::AssociatedDevices& associated_device_;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__ASSOCIATEDDEVICESFBS_H_
