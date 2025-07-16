//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/app/pkg/mnf/update_manifest_validator.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__UPDATE_MANIFEST_VALIDATOR_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__UPDATE_MANIFEST_VALIDATOR_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/cfg/service.h"
#include "ucm/lib/pkg/mnf/model/manifest.h"
#include "ucm/lib/pkg/mnf/update_manifest_validator.h"
#include "ucm/lib/swc/db/service.h"
#include "ucm/lib/swc/db/transaction.h"
#include "ucm/app/pkg/mnf/swc_category_validator.h"
#include "ucm/app/pkg/mnf/swp_delta_validator.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace mnf {

/// @class UpdateManifestValidator
/// @brief Validates an update manifest
class UpdateManifestValidator final
    : public lib::pkg::mnf::UpdateManifestValidator
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_action_type_1);
#endif

public:
    /// @brief Constructor for UpdateManifestValidator.
    /// @param [in] is_db_init Indicates if the database is initialized.
    /// @param [in] cfg_service Reference to the configuration service.
    /// @param [in] sdb_service Reference to the SWC database service.
    UpdateManifestValidator(bool is_db_init, lib::cfg::Service& cfg_service,
                            lib::swc::db::Service& sdb_service)
        : lib::pkg::mnf::UpdateManifestValidator()
        , swc_category_validator_{is_db_init, cfg_service, sdb_service}
        , swp_delta_validator_{sdb_service}
    {}

    lib::err::Error
    validate(const lib::pkg::mnf::Manifest& manifest) noexcept override;

    /// @brief Validates the SWC category in the given manifest.
    /// @param [in] manifest The manifest to validate.
    /// @return Error object indicating success or failure.
    lib::err::Error validate_swc_category(
        const lib::pkg::mnf::Manifest& manifest) noexcept override;

    /// @brief Validates the swp delta version in the given manifest against the installed swc version from the database
    /// @param [in] manifest The manifest to validate.
    /// @return Error object indicating success or failure.
    lib::err::Error validate_swp_delta(
        const lib::pkg::mnf::Manifest& manifest) noexcept override;

private:
    app::pkg::mnf::SwCCategoryValidator swc_category_validator_; ///< SwCCategoryValidator instance.
    app::pkg::mnf::SwPkgDeltaValidator swp_delta_validator_;     ///< SwPkgDeltaValidator instance.
};

}  // namespace mnf
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__UPDATE_MANIFEST_VALIDATOR_H_
