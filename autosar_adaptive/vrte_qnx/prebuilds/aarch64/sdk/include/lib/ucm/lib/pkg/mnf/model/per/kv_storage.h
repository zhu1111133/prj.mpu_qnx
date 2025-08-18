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

/// @file         ucm/lib/pkg/mnf/model/per/kv_storage.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KV_STORAGE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KV_STORAGE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/model/types.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf_per__PersistencyKeyValueStorage
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf_per
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Models PersistencyKeyValueStorage manifest table
class PersistencyKeyValueStorage
{
public:
    explicit PersistencyKeyValueStorage(
        const UPDFlatBuffer::PersistencyKeyValueStorage& per_kvs) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    PersistencyKeyValueStorage(PersistencyKeyValueStorage&&)      = default;
    PersistencyKeyValueStorage(const PersistencyKeyValueStorage&) = delete;

    PersistencyKeyValueStorage&
    operator=(PersistencyKeyValueStorage&&) = delete;
    PersistencyKeyValueStorage&
    operator=(const PersistencyKeyValueStorage&) = delete;

    ~PersistencyKeyValueStorage() = default;

    /// @brief PersistencyKeyValueStorage Process name
    /// @return name string
    fun::string_view process_short_name() const noexcept;

    /// @brief PersistencyKeyValueStorage short name
    /// @return name string
    fun::string_view persistency_short_name() const noexcept;

    /// @brief PersistencyKeyValueStorage URI
    /// @return URI string
    fun::string_view persistency_uri() const noexcept;

private:
    const UPDFlatBuffer::PersistencyKeyValueStorage& per_kvs_;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KV_STORAGE_H_
