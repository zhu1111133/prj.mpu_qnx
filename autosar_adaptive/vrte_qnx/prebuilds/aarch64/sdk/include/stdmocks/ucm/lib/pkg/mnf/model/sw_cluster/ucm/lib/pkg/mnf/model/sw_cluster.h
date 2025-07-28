//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024-2025 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/mnf/model/sw_cluster/ucm/lib/pkg/mnf/model/sw_cluster.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024-2025
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__SW_CLUSTER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__SW_CLUSTER_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/pkg/mnf/model/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

class SwCluster final : protected virtual mock::Sequence
{
public:
    using UpdateType       = UPDFlatBuffer::UpdateTypeEnum;
    using PassFGsToSTMEnum = UPDFlatBuffer::PassFGsToSTMEnum;

    explicit SwCluster() noexcept {}

    explicit SwCluster(const UPDFlatBuffer::SWCluster&) noexcept {}

    SwCluster(SwCluster&&)      = default;
    SwCluster(const SwCluster&) = delete;

    SwCluster& operator=(SwCluster&&)      = delete;
    SwCluster& operator=(const SwCluster&) = delete;

    ~SwCluster() = default;

    lib::err::Error parse() const noexcept { return pop<lib::err::Error>(); }

    fun::string_view name() const noexcept { return pop<fun::string_view>(); }

    fun::string_view category() const noexcept
    {
        return pop<fun::string_view>();
    }

    fun::string_view version() const noexcept
    {
        return pop<fun::string_view>();
    }

    fun::string_view type_approval() const noexcept
    {
        return pop<fun::string_view>();
    }

    fun::string_view license() const noexcept
    {
        return pop<fun::string_view>();
    }

    fun::string_view release_notes() const noexcept
    {
        return pop<fun::string_view>();
    }

    UpdateType update_type() const noexcept { return pop<UpdateType>(); }

    PassFGsToSTMEnum pass_fgs_to_stm() const noexcept
    {
        return pop<PassFGsToSTMEnum>();
    }

    bool delete_prior_to_update() const noexcept { return pop<bool>(); }
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__SW_CLUSTER_H_
