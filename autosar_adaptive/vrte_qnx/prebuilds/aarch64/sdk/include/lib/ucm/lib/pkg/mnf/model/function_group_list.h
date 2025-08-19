// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/pkg/mnf/model/function_group_list.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__FUNCTION_GROUP_LIST_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__FUNCTION_GROUP_LIST_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fbs/iterable.h"
#include "ucm/lib/pkg/mnf/model/types.h"
#include "ucm/lib/pkg/mnf/model/function_group.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf__FunctionGroupList
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

using FGIterable =
    lib::fbs::Iterable<UPDFlatBuffer::FunctionGroup, FunctionGroup>;

/// @brief Iterable wrapper for model FunctionGroup items
class FunctionGroupList final : public FGIterable
{
public:
    
    using FGIterable::FGIterable;

    FunctionGroupList(FunctionGroupList&&)      = default;
    FunctionGroupList(const FunctionGroupList&) = delete;

    FunctionGroupList& operator=(FunctionGroupList&&)      = delete;
    FunctionGroupList& operator=(const FunctionGroupList&) = delete;

    ~FunctionGroupList() override = default;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__FUNCTION_GROUP_LIST_H_
