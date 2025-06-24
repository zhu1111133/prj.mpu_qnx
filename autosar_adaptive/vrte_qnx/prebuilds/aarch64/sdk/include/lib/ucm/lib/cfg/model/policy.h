//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/cfg/model/policy.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__SWC_POLICY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__SWC_POLICY_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/fun/string_view.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class policy.h ucm/lib/cfg/model/policy.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class Policy final
{
public:
    explicit Policy(const UCMSFlatBuffer::Policy& policy) noexcept;
    explicit Policy(lib::fun::string name, uint32_t max_count,
                    bool action_type_install, bool action_type_update,
                    bool action_type_remove, bool update_type_application,
                    bool update_type_image) noexcept;

    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Policy(Policy&&)      = default;
    Policy(const Policy&) = delete;

    Policy& operator=(Policy&&)      = delete;
    Policy& operator=(const Policy&) = delete;

    ~Policy() = default;

    lib::err::Error parse() const noexcept;

    /// @brief Returns the name of the Policy Category.
    /// @return A string_view containing the name of the Policy category.
    lib::fun::string_view name() const noexcept;

    /// @brief Returns the maximum number of installs allowed per category.
    /// @return A unsigned integer of the number of installs that are allowed per category.
    uint32_t max_count() const noexcept;

    bool action_type_install() const noexcept;

    bool action_type_update() const noexcept;

    bool action_type_remove() const noexcept;

    bool update_type_application() const noexcept;

    bool update_type_image() const noexcept;

private:
    lib::fun::string name_{};
    uint32_t max_count_{0U};
    bool action_type_install_{false};
    bool action_type_update_{false};
    bool action_type_remove_{false};
    bool update_type_application_{false};
    bool update_type_image_{false};
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__SWC_POLICY_H_
