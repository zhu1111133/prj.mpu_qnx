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

/// @file         ucm/lib/pkg/mnf/update_manifest_validator.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__UPDATE_MANIFEST_VALIDATOR_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__UPDATE_MANIFEST_VALIDATOR_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/model/manifest.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @class UpdateManifestValidator
/// @brief Abstract base class for validating update manifests.
class UpdateManifestValidator
{
public:
    /// @brief Destructor for UpdateManifestValidator.
    virtual ~UpdateManifestValidator() = default;

    /// @brief Validates the SWC category in the given manifest.
    /// @param manifest The manifest to validate.
    /// @return Error object indicating success or failure.
    virtual lib::err::Error
    validate(const lib::pkg::mnf::Manifest& manifest) noexcept = 0;

    /// @brief Validates the SWC category in the given manifest.
    /// @param manifest The manifest to validate.
    /// @return Error object indicating success or failure.
    virtual lib::err::Error
    validate_swc_category(const lib::pkg::mnf::Manifest& manifest) noexcept = 0;

    /// @brief Validates the SWP delta version in the given manifest against the installed SWC version from the database.
    /// @param manifest The manifest to validate.
    /// @return Error object indicating success or failure.
    virtual lib::err::Error
    validate_swp_delta(const lib::pkg::mnf::Manifest& manifest) noexcept = 0;

protected:
    /// @brief Default constructor for UpdateManifestValidator.
    UpdateManifestValidator() = default;

    /// @brief Move constructor for UpdateManifestValidator.
    UpdateManifestValidator(UpdateManifestValidator&&) = default;

    /// @brief Copy constructor for UpdateManifestValidator.
    UpdateManifestValidator(const UpdateManifestValidator&) = default;

    /// @brief Move assignment operator for UpdateManifestValidator.
    /// @return Reference to the assigned object.
    UpdateManifestValidator& operator=(UpdateManifestValidator&&) = default;

    /// @brief Copy assignment operator for UpdateManifestValidator.
    /// @return Reference to the assigned object.
    UpdateManifestValidator& operator=(const UpdateManifestValidator&) = default;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__UPDATE_MANIFEST_VALIDATOR_H_
