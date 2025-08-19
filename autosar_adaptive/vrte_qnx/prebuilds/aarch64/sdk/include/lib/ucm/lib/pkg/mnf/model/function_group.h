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

/// @file         ucm/lib/pkg/mnf/model/function_group.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__FUNCTION_GROUP_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__FUNCTION_GROUP_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/model/types.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf__FunctionGroup
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Models FunctionGroup manifest table
class FunctionGroup
{
public:
    explicit FunctionGroup(const UPDFlatBuffer::FunctionGroup& fg) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    FunctionGroup(FunctionGroup&&)      = default;
    FunctionGroup(const FunctionGroup&) = delete;

    FunctionGroup& operator=(FunctionGroup&&)      = delete;
    FunctionGroup& operator=(const FunctionGroup&) = delete;

    ~FunctionGroup() = default;

    /// @brief FunctionGroup short name
    /// @return name string
    fun::string_view short_name() const noexcept;

private:
    const UPDFlatBuffer::FunctionGroup& fg_;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__FUNCTION_GROUP_H_
