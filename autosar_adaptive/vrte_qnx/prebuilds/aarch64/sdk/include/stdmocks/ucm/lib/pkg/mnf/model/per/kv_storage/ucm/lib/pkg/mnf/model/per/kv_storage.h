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

/// @file         stdmocks/ucm/lib/pkg/mnf/model/per/kv_storage/ucm/lib/pkg/mnf/model/per/kv_storage.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KV_STORAGE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KV_STORAGE_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/pkg/mnf/model/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

class PersistencyKeyValueStorage final : protected virtual mock::Sequence
{
public:
    explicit PersistencyKeyValueStorage(
        const UPDFlatBuffer::PersistencyKeyValueStorage&) noexcept {}
    PersistencyKeyValueStorage(PersistencyKeyValueStorage&&)      = default;
    PersistencyKeyValueStorage(const PersistencyKeyValueStorage&) = delete;

    PersistencyKeyValueStorage&
    operator=(PersistencyKeyValueStorage&&) = delete;
    PersistencyKeyValueStorage&
    operator=(const PersistencyKeyValueStorage&) = delete;

    ~PersistencyKeyValueStorage() = default;

    fun::string_view process_short_name() const noexcept
    {
        return pop<fun::string_view>();
    }

    fun::string_view persistency_short_name() const noexcept
    {
        return pop<fun::string_view>();
    }

    fun::string_view persistency_uri() const noexcept
    {
        return pop<fun::string_view>();
    }
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_MODEL_PER__KV_STORAGE_H_
