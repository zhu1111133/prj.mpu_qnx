//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/pkg/mnf/model/sw_package.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__SW_PACKAGE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__SW_PACKAGE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/pkg/mnf/model/types.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf__SwPackage
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Models SwPackage manifest table
class SwPackage final
{
public:
    using Action           = UPDFlatBuffer::SoftwarePackageActionTypeEnum;
    using ActivationAction = UPDFlatBuffer::SoftwarePackageActivationActionEnum;

    explicit SwPackage(const UPDFlatBuffer::SWPackage& swp) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    SwPackage(SwPackage&&)      = default;
    SwPackage(const SwPackage&) = delete;

    SwPackage& operator=(SwPackage&&)      = delete;
    SwPackage& operator=(const SwPackage&) = delete;

    ~SwPackage() = default;

    /// @brief Verifies consistency of SwPackage manifest table
    /// @return Error in case of failure
    lib::err::Error parse() const noexcept;

    /// @brief Action to perform on Sw Package (Update, Install, Remove)
    /// @return Action enum value
    Action action_type() const noexcept;

    /// @brief Action to perform on Sw Package activation (Reboot, RestartApplication, Nothing)
    /// @return ActivationAction enum value
    ActivationAction activation_action() const noexcept;

    /// @brief The compressed Sw Package size
    /// @return size
    std::size_t compressed_software_package_size() const noexcept;

    /// @brief The un-compressed Sw Package size
    /// @return size
    std::size_t uncompressed_software_cluster_size() const noexcept;

    /// @brief The estimated duration of the operation
    /// @return duration
    uint32_t estimated_duration_of_operation() const noexcept;

    /// @brief Minimum supported pkgmanager version
    /// @return version string
    fun::string_view minimum_supported_version() const noexcept;

    /// @brief Applicable version for delta package
    /// @return version string
    fun::string_view delta_package_applicable_version() const noexcept;

private:
    const UPDFlatBuffer::SWPackage& swp_;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__SW_PACKAGE_H_
