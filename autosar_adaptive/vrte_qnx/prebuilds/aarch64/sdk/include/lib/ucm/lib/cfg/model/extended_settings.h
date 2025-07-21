//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/cfg/model/extended_settings.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__EXTSETFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__EXTSETFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/cfg/model/general.h"
#include "ucm/lib/cfg/model/pipeline.h"
#include "ucm/lib/cfg/model/devices.h"
#include "ucm/lib/cfg/model/devices_list.h"
#include "ucm/lib/cfg/model/images.h"
#include "ucm/lib/cfg/model/images_list.h"
#include "ucm/lib/cfg/model/policy_list.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class ExtendedSettings extended_settings.h ucm/lib/cfg/model/extended_settings.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class ExtendedSettings final
{
public:
    explicit ExtendedSettings(
        const UCMSFlatBuffer::ExtendedSettings& ext_sett) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    ExtendedSettings(ExtendedSettings&&)      = default;
    ExtendedSettings(const ExtendedSettings&) = delete;

    ExtendedSettings& operator=(ExtendedSettings&&)      = delete;
    ExtendedSettings& operator=(const ExtendedSettings&) = delete;

    ~ExtendedSettings() = default;

    lib::err::Error parse() const noexcept;

    /// @brief General table from the model
    /// @return General object
    General general() const noexcept;

    /// @brief Pipeline table from the model
    /// @return Pipeline object
    Pipeline pipeline() const noexcept;

    /// @brief Device table from the model
    /// @return Devices object
    DevicesList devices() const noexcept;

    /// @brief Image table from the model
    /// @return Images object
    ImagesList images() const noexcept;

    /// @brief Policy table from the model
    /// @return Policies object
    PolicyList swc_category_policies() const noexcept;

private:
    const UCMSFlatBuffer::ExtendedSettings& ext_sett_;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__EXTSETFBS_H_
