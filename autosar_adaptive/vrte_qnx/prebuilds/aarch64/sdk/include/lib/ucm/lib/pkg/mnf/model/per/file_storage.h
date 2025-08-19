//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/pkg/mnf/model/per/file_storage.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__FILE_STORAGE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__FILE_STORAGE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/model/types.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf_per__PersistencyFileStorage
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf_per
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Models PersistencyFileStorage manifest table
class PersistencyFileStorage
{
public:
    explicit PersistencyFileStorage(
        const UPDFlatBuffer::PersistencyFileStorage& per_fs) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    PersistencyFileStorage(PersistencyFileStorage&&)      = default;
    PersistencyFileStorage(const PersistencyFileStorage&) = delete;

    PersistencyFileStorage& operator=(PersistencyFileStorage&&)      = delete;
    PersistencyFileStorage& operator=(const PersistencyFileStorage&) = delete;

    ~PersistencyFileStorage() = default;

    /// @brief PersistencyFileStorage Process name
    /// @return name string
    fun::string_view process_short_name() const noexcept;

    /// @brief PersistencyFileStorage short name
    /// @return name string
    fun::string_view persistency_short_name() const noexcept;

    /// @brief PersistencyFileStorage URI
    /// @return URI string
    fun::string_view persistency_uri() const noexcept;

private:
    const UPDFlatBuffer::PersistencyFileStorage& per_fs_;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__FILE_STORAGE_H_
