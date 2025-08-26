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

/// @file         stdmocks/ucm/lib/pkg/mnf/model/per/kvs_mapping/ucm/lib/pkg/mnf/model/per/kvs_mapping.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KVS_MAPPING_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KVS_MAPPING_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/pkg/mnf/model/types.h"
#include "ucm/lib/pkg/mnf/model/per/kv_storage.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

class PersistencyKeyValueStorageMapping final : protected virtual mock::Sequence
{
public:
    explicit PersistencyKeyValueStorageMapping(
        const UPDFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping&) noexcept {}

    PersistencyKeyValueStorageMapping(PersistencyKeyValueStorageMapping&&) =
        default;
    PersistencyKeyValueStorageMapping(
        const PersistencyKeyValueStorageMapping&) = delete;

    PersistencyKeyValueStorageMapping&
    operator=(PersistencyKeyValueStorageMapping&&) = delete;
    PersistencyKeyValueStorageMapping&
    operator=(const PersistencyKeyValueStorageMapping&) = delete;

    ~PersistencyKeyValueStorageMapping() = default;

    fun::string_view rule_context_key() const noexcept
    {
        return pop<fun::string_view>();
    }

    PersistencyKeyValueStorage key_value_storage() const noexcept
    {
        return pop<PersistencyKeyValueStorage>();
    }
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KVS_MAPPING_H_
