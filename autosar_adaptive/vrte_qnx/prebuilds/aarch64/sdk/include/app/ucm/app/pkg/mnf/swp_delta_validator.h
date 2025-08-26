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

/// @file         ucm/app/pkg/mnf/swc_category_validator.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__SWP_DELTA_VALIDATOR_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__SWP_DELTA_VALIDATOR_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/model/manifest.h"
#include "ucm/lib/swc/db/transaction.h"
#include "ucm/lib/pkg/mnf/swp_delta_validator.h"
#include "ucm/lib/cfg/service.h"
#include "ucm/lib/swc/db/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace mnf {

/// @class SwPkgDeltaValidator
/// @brief Validates the swp delta version in the given manifest against the installed swc version from the database
class SwPkgDeltaValidator final : public lib::pkg::mnf::SwPkgDeltaValidator
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_pkg_mnf__SwCCategoryValidator,
                validate_action_type_1);
#endif

public:
    /// @brief Constructor for SwPkgDeltaValidator.
    /// @param [in] sdb_service Reference to the SWC database service.
    SwPkgDeltaValidator(lib::swc::db::Service& sdb_service)
        : lib::pkg::mnf::SwPkgDeltaValidator()
        , sdb_service_(sdb_service)
    {}

    /// @brief Validates the swp delta version in the given manifest against the installed swc version from the database
    /// @param [in] manifest The manifest to validate.
    /// @return Error object indicating success or failure.
    lib::err::Error
    validate(const lib::pkg::mnf::Manifest& manifest) noexcept override;

private:
    /// @brief Validates the swp delta version in the given manifest against the installed swc version from the database
    /// @param [in] manifest The manifest to validate.
    /// @return Error object indicating success or failure.
    lib::err::Error
    validate_delta_version(const lib::pkg::mnf::Manifest& manifest) noexcept;

private:
    /// Reference to the SWC database service.
    lib::swc::db::Service& sdb_service_;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__SWP_DELTA_VALIDATOR_H_
