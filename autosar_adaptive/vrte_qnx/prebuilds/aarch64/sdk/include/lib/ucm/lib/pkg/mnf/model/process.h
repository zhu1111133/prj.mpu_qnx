//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/pkg/mnf/model/process.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__PROCESS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__PROCESS_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/model/types.h"
#include "ucm/lib/pkg/mnf/model/per/fs_mapping_list.h"
#include "ucm/lib/pkg/mnf/model/per/kvs_mapping_list.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf__Process
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Models Process manifest table
class Process
{
public:
    explicit Process(const UPDFlatBuffer::Process& proc) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Process(Process&&)      = default;
    Process(const Process&) = delete;

    Process& operator=(Process&&)      = delete;
    Process& operator=(const Process&) = delete;

    ~Process() = default;

    /// @brief Process name
    /// @return name string
    fun::string_view short_name() const noexcept;

    /// @brief Process user id
    /// @return uid number
    uint32_t target_uid() const noexcept;

    /// @brief Process group id
    /// @return gid number
    uint32_t target_gid() const noexcept;

    /// @brief Process target path
    /// @return path string
    fun::string_view target_path() const noexcept;

    /// @brief Process executable name
    /// @return name string
    fun::string_view executable_name() const noexcept;

    /// @brief List of Persistent File Storage mappings
    /// @return mappings vector
    PersistencyFileStorageMappingList fs_mapping_list() const noexcept;

    /// @brief List of Persistent KeyValue Storage mappings
    /// @return mappings vector
    PersistencyKeyValueStorageMappingList kvs_mapping_list() const noexcept;

private:
    const UPDFlatBuffer::Process& proc_;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__PROCESS_H_
