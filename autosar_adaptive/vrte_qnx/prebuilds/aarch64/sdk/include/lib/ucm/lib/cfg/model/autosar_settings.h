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

/// @file         ucm/lib/cfg/model/autosar_settings.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__AUTOSARSETFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__AUTOSARSETFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string_view.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class AutosarSettings autosar_settings.h ucm/lib/cfg/model/autosar_settings.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class AutosarSettings final
{
public:
    explicit AutosarSettings(
        const UCMSFlatBuffer::AutosarSettings& autosar) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    AutosarSettings(AutosarSettings&&)      = default;
    AutosarSettings(const AutosarSettings&) = delete;

    AutosarSettings& operator=(AutosarSettings&&)      = delete;
    AutosarSettings& operator=(const AutosarSettings&) = delete;

    ~AutosarSettings() = default;

    lib::err::Error parse() const noexcept;

    /// @brief Retrieves the identifier associated with the object
    /// @return A string view representing the identifier
    lib::fun::string_view identifier() const noexcept;

    /// @brief Retrieves the maximum number of parallel transfers allowed
    /// @return The maximum number of parallel transfers as a 32-bit unsigned integer
    uint32_t max_number_of_parallel_transfers() const noexcept;

    /// @brief Retrieves the software version associated with the UCM
    /// @return A string view representing the UCM software version
    lib::fun::string_view ucm_software_version() const noexcept;

private:
    const UCMSFlatBuffer::AutosarSettings& autosar_;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__AUTOSARSETFBS_H_
