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

/// @file         ucm/lib/pkg/mnf/swp_delta_validator.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_PKG_MNF__SWP_DELTA_VALIDATOR_H_
#define UCMS_PLATFORM__UCM_LIB_PKG_MNF__SWP_DELTA_VALIDATOR_H_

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

/// @class SwPkgDeltaValidator
/// @brief Interface for validating SWC categories in a manifest.
class SwPkgDeltaValidator
{
public:
    /// @brief Destructor for SwPkgDeltaValidator.
    virtual ~SwPkgDeltaValidator() = default;

    /// @brief Validates the swp delta version in the given manifest against the installed swc version from the database
    /// @param [in] manifest The manifest to validate.
    /// @return Error object indicating success or failure.
    virtual lib::err::Error
    validate(const lib::pkg::mnf::Manifest& manifest) noexcept = 0;

protected:
    /// @brief Default constructor for SwPkgDeltaValidator.
    SwPkgDeltaValidator() = default;

    /// @brief Move constructor for SwPkgDeltaValidator.
    SwPkgDeltaValidator(SwPkgDeltaValidator&&) = default;

    /// @brief Copy constructor for SwPkgDeltaValidator.
    SwPkgDeltaValidator(const SwPkgDeltaValidator&) = default;

    /// @brief Move assignment operator for SwPkgDeltaValidator.
    /// @return Reference to the assigned object.
    SwPkgDeltaValidator& operator=(SwPkgDeltaValidator&&) = default;

    /// @brief Copy assignment operator for SwPkgDeltaValidator.
    /// @return Reference to the assigned object.
    SwPkgDeltaValidator& operator=(const SwPkgDeltaValidator&) = default;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PKG_MNF__SWP_DELTA_VALIDATOR_H_
