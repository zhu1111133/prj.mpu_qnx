// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/mnf/model/function_group/ucm/lib/pkg/mnf/model/function_group.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__FUNCTION_GROUP_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__FUNCTION_GROUP_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/pkg/mnf/model/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

class FunctionGroup : protected virtual mock::Sequence
{
public:
    explicit FunctionGroup(const UPDFlatBuffer::FunctionGroup&) noexcept {}

    FunctionGroup(FunctionGroup&&)      = default;
    FunctionGroup(const FunctionGroup&) = delete;

    FunctionGroup& operator=(FunctionGroup&&)      = delete;
    FunctionGroup& operator=(const FunctionGroup&) = delete;

    ~FunctionGroup() = default;

    fun::string_view short_name() const noexcept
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

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__FUNCTION_GROUP_H_
