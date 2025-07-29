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

/// @file         ucm/lib/pkg/mnf/model/per/kvs_mapping.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KVS_MAPPING_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KVS_MAPPING_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/model/types.h"
#include "ucm/lib/pkg/mnf/model/per/kv_storage.h"
/// @defgroup bosch_vrte_ucm_lib_pkg_mnf_per__PersistencyKeyValueStorageMapping
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf_per
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Models PersistencyKeyValueStorageMapping manifest table
class PersistencyKeyValueStorageMapping
{
public:
    explicit PersistencyKeyValueStorageMapping(
        const UPDFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping&
		per_kvs_mapping) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    PersistencyKeyValueStorageMapping(PersistencyKeyValueStorageMapping&&) =
        default;
    PersistencyKeyValueStorageMapping(
        const PersistencyKeyValueStorageMapping&) = delete;

    PersistencyKeyValueStorageMapping&
    operator=(PersistencyKeyValueStorageMapping&&) = delete;
    PersistencyKeyValueStorageMapping&
    operator=(const PersistencyKeyValueStorageMapping&) = delete;

    ~PersistencyKeyValueStorageMapping() = default;

    fun::string_view rule_context_key() const noexcept;

    /// @brief PersistencyKeyValueStorageMapping KeyValueStorage
    /// @return kvs KeyValueStorage
    PersistencyKeyValueStorage key_value_storage() const noexcept;

private:
    const UPDFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping&
        per_kvs_mapping_;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KVS_MAPPING_H_
