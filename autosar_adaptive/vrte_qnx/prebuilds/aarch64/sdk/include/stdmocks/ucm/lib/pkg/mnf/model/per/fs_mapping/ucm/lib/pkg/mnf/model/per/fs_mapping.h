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

/// @file         stdmocks/ucm/lib/pkg/mnf/model/per/file_storage/ucm/lib/pkg/mnf/model/per/file_storage.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__FS_MAPPING_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__FS_MAPPING_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/pkg/mnf/model/types.h"
#include "ucm/lib/pkg/mnf/model/per/file_storage.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

class PersistencyFileStorageMapping final : protected virtual mock::Sequence
{
public:
    explicit PersistencyFileStorageMapping(
        const UPDFlatBuffer::PersistencyPortPrototypeToFileStorageMapping&) noexcept {}
    PersistencyFileStorageMapping(PersistencyFileStorageMapping&&) = default;
    PersistencyFileStorageMapping(const PersistencyFileStorageMapping&) =
        delete;

    PersistencyFileStorageMapping&
    operator=(PersistencyFileStorageMapping&&) = delete;
    PersistencyFileStorageMapping&
    operator=(const PersistencyFileStorageMapping&) = delete;

    ~PersistencyFileStorageMapping() = default;

    PersistencyFileStorage file_storage() const noexcept
	{
		return pop<PersistencyFileStorage>();
	}
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__FS_MAPPING_H_
