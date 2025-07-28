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

/// @file         ucm/lib/pkg/mnf/model/per/kv_storage_list.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KVS_MAPPING_LIST_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KVS_MAPPING_LIST_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fbs/iterable.h"
#include "ucm/lib/pkg/mnf/model/types.h"
#include "ucm/lib/pkg/mnf/model/per/kvs_mapping.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf_per__PersistencyKeyValueStorageMappingList
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf_per
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

using PersistencyKeyValueStorageMappingIterable = lib::fbs::Iterable<
    UPDFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping,
    PersistencyKeyValueStorageMapping>;

/// @brief Iterable wrapper for model PersistencyKeyValueStorage items
class PersistencyKeyValueStorageMappingList final
    : public PersistencyKeyValueStorageMappingIterable
{
public:
    using PersistencyKeyValueStorageMappingIterable::
        PersistencyKeyValueStorageMappingIterable;

    PersistencyKeyValueStorageMappingList(
        PersistencyKeyValueStorageMappingList&&) = default;
    PersistencyKeyValueStorageMappingList(
        const PersistencyKeyValueStorageMappingList&) = delete;

    PersistencyKeyValueStorageMappingList&
    operator=(PersistencyKeyValueStorageMappingList&&) = delete;
    PersistencyKeyValueStorageMappingList&
    operator=(const PersistencyKeyValueStorageMappingList&) = delete;

    ~PersistencyKeyValueStorageMappingList() override = default;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KVS_MAPPING_LIST_H_
