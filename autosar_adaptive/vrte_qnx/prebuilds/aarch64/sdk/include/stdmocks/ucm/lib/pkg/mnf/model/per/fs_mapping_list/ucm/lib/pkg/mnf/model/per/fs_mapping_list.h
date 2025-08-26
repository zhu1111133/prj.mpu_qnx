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

/// @file         stdmocks/ucm/lib/pkg/mnf/model/per/file_storage_list/ucm/lib/pkg/mnf/model/per/file_storage_list.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__FS_MAPPING_LIST_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__FS_MAPPING_LIST_H_

#include "ucm/lib/err/error.h"
#include "ucm/lib/fbs/iterable.h"
#include "ucm/lib/pkg/mnf/model/types.h"
#include "ucm/lib/pkg/mnf/model/per/fs_mapping.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

using PersistencyFileStorageMappingIterable = lib::fbs::Iterable<
    UPDFlatBuffer::PersistencyPortPrototypeToFileStorageMapping,
    PersistencyFileStorageMapping>;

class PersistencyFileStorageMappingList final
    : public PersistencyFileStorageMappingIterable
{
public:
    explicit PersistencyFileStorageMappingList(PersistencyFileStorageMappingIterable::VectorPtr v) noexcept
        : PersistencyFileStorageMappingIterable(v)
    {}

    PersistencyFileStorageMappingList(PersistencyFileStorageMappingList&&) =
        default;
    PersistencyFileStorageMappingList(
        const PersistencyFileStorageMappingList&) = delete;

    PersistencyFileStorageMappingList&
    operator=(PersistencyFileStorageMappingList&&) = delete;
    PersistencyFileStorageMappingList&
    operator=(const PersistencyFileStorageMappingList&) = delete;

    ~PersistencyFileStorageMappingList() override = default;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__FS_MAPPING_LIST_H_
