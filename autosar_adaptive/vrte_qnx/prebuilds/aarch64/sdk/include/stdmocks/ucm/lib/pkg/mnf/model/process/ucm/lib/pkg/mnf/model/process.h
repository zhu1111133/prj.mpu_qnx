// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/mnf/model/process/ucm/lib/pkg/mnf/model/process.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__PROCESS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__PROCESS_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/pkg/mnf/model/types.h"
#include "ucm/lib/pkg/mnf/model/per/fs_mapping_list.h"
#include "ucm/lib/pkg/mnf/model/per/kvs_mapping_list.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

class Process : protected virtual mock::Sequence
{
public:
    explicit Process(const UPDFlatBuffer::Process&) noexcept {}

    Process(Process&&)      = default;
    Process(const Process&) = delete;

    Process& operator=(Process&&)      = delete;
    Process& operator=(const Process&) = delete;

    ~Process() = default;

    fun::string_view short_name() const noexcept
    {
        return pop<fun::string_view>();
    }

    uint32_t target_uid() const noexcept { return pop<uint32_t>(); }

    uint32_t target_gid() const noexcept { return pop<uint32_t>(); }

    fun::string_view target_path() const noexcept
    {
        return pop<fun::string_view>();
    }

    fun::string_view executable_name() const noexcept
    {
        return pop<fun::string_view>();
    }

    PersistencyFileStorageMappingList fs_mapping_list() const noexcept
    {
        return pop<PersistencyFileStorageMappingList>();
    }

    PersistencyKeyValueStorageMappingList kvs_mapping_list() const noexcept
    {
        return pop<PersistencyKeyValueStorageMappingList>();
    }
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__PROCESS_H_
