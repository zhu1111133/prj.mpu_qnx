// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/pkg/mnf/model/dependency_list.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__DEPENDENCY_LIST_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__DEPENDENCY_LIST_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fbs/iterable.h"
#include "ucm/lib/pkg/mnf/model/types.h"
#include "ucm/lib/pkg/mnf/model/dependency.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf__DependencyList
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

using DependencyIterable =
    lib::fbs::Iterable<UPDFlatBuffer::Dependency, Dependency>;

/// @brief Iterable wrapper for model Dependency items
class DependencyList final : public DependencyIterable
{
public:

    using DependencyIterable::DependencyIterable;

    DependencyList(DependencyList&&)      = default;
    DependencyList(const DependencyList&) = delete;

    DependencyList& operator=(DependencyList&&)      = delete;
    DependencyList& operator=(const DependencyList&) = delete;

    ~DependencyList() override = default;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__DEPENDENCY_LIST_H_
