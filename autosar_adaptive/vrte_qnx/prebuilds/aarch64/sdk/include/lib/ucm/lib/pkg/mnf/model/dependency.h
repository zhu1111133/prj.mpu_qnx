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

/// @file         ucm/lib/pkg/mnf/model/dependency.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__DEPENDENCY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__DEPENDENCY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/model/types.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf__Dependency
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Models Dependency manifest table
class Dependency
{
public:
    explicit Dependency(const UPDFlatBuffer::Dependency& dep) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Dependency(Dependency&&)      = default;
    Dependency(const Dependency&) = delete;

    Dependency& operator=(Dependency&&)      = delete;
    Dependency& operator=(const Dependency&) = delete;

    ~Dependency() = default;

    /// @brief Dependency name
    /// @return name string
    fun::string_view name() const noexcept;

    /// @brief Dependency version
    /// @return version string
    fun::string_view version() const noexcept;

    lib::err::Error parse() const noexcept;

private:
    const UPDFlatBuffer::Dependency& dep_;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__DEPENDENCY_H_
