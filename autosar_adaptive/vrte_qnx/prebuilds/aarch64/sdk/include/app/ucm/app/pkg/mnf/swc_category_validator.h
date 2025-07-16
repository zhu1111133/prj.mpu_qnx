//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024-2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/app/pkg/mnf/swc_category_validator.h
/// @brief
/// @copyright    ETAS GmbH 2024-2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__SWC_CATEGORY_VALIDATOR_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__SWC_CATEGORY_VALIDATOR_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/model/manifest.h"
#include "ucm/lib/swc/db/transaction.h"
#include "ucm/lib/pkg/mnf/swc_category_validator.h"
#include "ucm/lib/cfg/service.h"
#include "ucm/lib/swc/db/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace mnf {

/// @class SwCCategoryValidator
/// @brief Validates SWC categories in a manifest.
class SwCCategoryValidator final : public lib::pkg::mnf::SwCCategoryValidator
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_action_type_1);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_action_type_2);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_action_type_3);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_action_type_4);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_action_type_5);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_action_type_6);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_action_type_7);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_action_type_8);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_action_type_9);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_action_type_10);

    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_update_type_1);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_update_type_2);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_update_type_3);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_update_type_4);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_update_type_5);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_update_type_6);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_update_type_7);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_update_type_8);

    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_max_count_1);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_max_count_2);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_max_count_3);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_max_count_4);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_max_count_5);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_max_count_6);

    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_category_name_1);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_category_name_2);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_category_name_3);

    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_category_update_1);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_category_update_2);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_category_update_3);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_category_update_4);

    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_swc_category_1);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_swc_category_2);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_swc_category_3);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_swc_category_4);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_swc_category_5);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_swc_category_6);
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_swc_category_7);
#endif

public:
    /// @brief Constructor for SwCCategoryValidator.
    /// @param [in] is_db_init Indicates if the database is initialized.
    /// @param [in] cfg_service Reference to the configuration service.
    /// @param [in] sdb_service Reference to the SWC database service.
    SwCCategoryValidator(bool is_db_init, lib::cfg::Service& cfg_service,
                         lib::swc::db::Service& sdb_service)
        : lib::pkg::mnf::SwCCategoryValidator()
        , is_db_init_(is_db_init)
        , sdb_service_(sdb_service)
        , policy_list_(cfg_service.table().ext_set_swc_category_policies())
    {}

    /// @brief Validates the SWC category in the given manifest.
    /// @param [in] manifest The manifest to validate.
    /// @return Error object indicating success or failure.
    lib::err::Error
    validate(const lib::pkg::mnf::Manifest& manifest) noexcept override;

private:
    /// @brief Validates the action type for a given category.
    /// @param [in] category The category to validate.
    /// @param [in] action The action to validate.
    /// @return Error object indicating success or failure.
    lib::err::Error
    validate_action_type(const lib::fun::string& category,
                         lib::pkg::mnf::SwPackage::Action action) noexcept;

    /// @brief Validates the update type for a given category.
    /// @param [in] category The category to validate.
    /// @param [in] update_type The update type to validate.
    /// @return Error object indicating success or failure.
    lib::err::Error validate_update_type(
        const lib::fun::string& category,
        lib::pkg::mnf::SwCluster::UpdateType update_type) noexcept;

    /// @brief Validates the maximum count for a given category.
    /// @param [in] category The category to validate.
    /// @return Error object indicating success or failure.
    lib::err::Error
    validate_max_count(const lib::fun::string& category) noexcept;

    /// @brief Validates the category name.
    /// @param [in] category The category name to validate.
    /// @return Error object indicating success or failure.
    lib::err::Error
    validate_category_name(const lib::fun::string& category) noexcept;

    /// @brief Validates if the category is being updated in the given manifest.
    /// @param [in] manifest The manifest to validate.
    /// @return Error object indicating success or failure.
    lib::err::Error
    validate_category_update(const lib::pkg::mnf::Manifest& manifest) noexcept;

private:
    bool
        is_db_init_;  ///< Indicates if the validation is being done during database initialization.
    lib::swc::db::Service&
        sdb_service_;  ///< Reference to the SWC database service.
    const lib::fun::vector<lib::cfg::Policy>&
        policy_list_;  ///< List of policies.
    size_t current_policy_index_{
        static_cast<size_t>(-1)};  ///< Current policy index.
};

}  // namespace mnf
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__SWC_CATEGORY_VALIDATOR_H_
