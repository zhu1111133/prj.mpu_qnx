// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/mnf/model/dependency/ucm/lib/pkg/mnf/model/dependency.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__DEPENDENCY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__DEPENDENCY_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/pkg/mnf/model/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

class Dependency : protected virtual mock::Sequence
{
public:
    explicit Dependency(const UPDFlatBuffer::Dependency&) noexcept {}

    Dependency(Dependency&&)      = default;
    Dependency(const Dependency&) = delete;

    Dependency& operator=(Dependency&&)      = delete;
    Dependency& operator=(const Dependency&) = delete;

    ~Dependency() = default;

    fun::string_view name() const noexcept { return pop<fun::string_view>(); };

    fun::string_view version() const noexcept
    {
        return pop<fun::string_view>();
    };

    lib::err::Error parse() const noexcept { return pop<lib::err::Error>(); }

};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__DEPENDENCY_H_
