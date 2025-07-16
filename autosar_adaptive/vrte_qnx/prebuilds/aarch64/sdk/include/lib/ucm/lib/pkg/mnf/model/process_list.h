// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/pkg/mnf/model/process_list.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__PROCESS_LIST_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__PROCESS_LIST_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fbs/iterable.h"
#include "ucm/lib/pkg/mnf/model/types.h"
#include "ucm/lib/pkg/mnf/model/process.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf__ProcessList
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

using ProcessIterable = lib::fbs::Iterable<UPDFlatBuffer::Process, Process>;

/// @brief Iterable wrapper for model Process items
class ProcessList final : public ProcessIterable
{
public:
    using ProcessIterable::ProcessIterable;

    ProcessList(ProcessList&&)      = default;
    ProcessList(const ProcessList&) = delete;

    ProcessList& operator=(ProcessList&&)      = delete;
    ProcessList& operator=(const ProcessList&) = delete;

    ~ProcessList() override = default;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__PROCESS_LIST_H_
