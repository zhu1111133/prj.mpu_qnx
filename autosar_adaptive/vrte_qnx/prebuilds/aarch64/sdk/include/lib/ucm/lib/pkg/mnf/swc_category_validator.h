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

/// @file         ucm/lib/pkg/mnf/swc_category_validator.h
/// @brief
/// @copyright    ETAS GmbH 2024-2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__SWC_CATEGORY_VALIDATOR_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__SWC_CATEGORY_VALIDATOR_H_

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

/// @class SwCCategoryValidator
/// @brief Interface for validating SWC categories in a manifest.
class SwCCategoryValidator
{
public:
    /// @brief Destructor for SwCCategoryValidator.
    virtual ~SwCCategoryValidator() = default;

    /// @brief Validates the SWC category in the given manifest.
    /// @param [in] manifest The manifest to validate.
    /// @return Error object indicating success or failure.
    virtual lib::err::Error
    validate(const lib::pkg::mnf::Manifest& manifest) noexcept = 0;

protected:
    /// @brief Default constructor for SwCCategoryValidator.
    SwCCategoryValidator() = default;

    /// @brief Move constructor for SwCCategoryValidator.
    SwCCategoryValidator(SwCCategoryValidator&&) = default;

    /// @brief Copy constructor for SwCCategoryValidator.
    SwCCategoryValidator(const SwCCategoryValidator&) = default;

    /// @brief Move assignment operator for SwCCategoryValidator.
    /// @return Reference to the assigned object.
    SwCCategoryValidator& operator=(SwCCategoryValidator&&) = default;

    /// @brief Copy assignment operator for SwCCategoryValidator.
    /// @return Reference to the assigned object.
    SwCCategoryValidator& operator=(const SwCCategoryValidator&) = default;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__SWC_CATEGORY_VALIDATOR_H_
