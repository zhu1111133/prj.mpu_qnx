//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/mnf/model/manifest/ucm/lib/pkg/mnf/model/manifest.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__MANIFEST_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__MANIFEST_H_

#include "ucm/lib/err/error.h"
#include "ucm/lib/pkg/mnf/model/types.h"
#include "ucm/lib/pkg/mnf/model/sw_cluster.h"
#include "ucm/lib/pkg/mnf/model/sw_package.h"
#include "ucm/lib/pkg/mnf/model/artefact_list.h"
#include "ucm/lib/pkg/mnf/model/process_list.h"
#include "ucm/lib/pkg/mnf/model/function_group_list.h"
#include "ucm/lib/pkg/mnf/model/dependency_list.h"

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

class Manifest final : protected virtual mock::Sequence
{

public:
    explicit Manifest() {}
    explicit Manifest(FBuffType&&) {}

    Manifest(Manifest&&)      = default;
    Manifest(const Manifest&) = delete;

    Manifest& operator=(Manifest&&)      = default;
    Manifest& operator=(const Manifest&) = delete;

    virtual ~Manifest() = default;

    lib::fun::string_view function_cluster() const noexcept
    {
        return pop<lib::fun::string_view>();
    }

    uint8_t version_major() const noexcept { return pop<uint8_t>(); }

    uint8_t version_minor() const noexcept { return pop<uint8_t>(); }

    SwCluster sw_cluster() const noexcept { return pop<SwCluster>(); }

    SwPackage sw_package() const noexcept { return pop<SwPackage>(); }

    ArtefactList artefacts() const noexcept { return pop<ArtefactList>(); }

    FunctionGroupList function_group() const noexcept
    {
        return pop<FunctionGroupList>();
    }

    DependencyList dependency() const noexcept { return pop<DependencyList>(); }

    lib::err::Error parse() noexcept { return pop<lib::err::Error>(); }

    bool valid() const noexcept { return pop<bool>(); }

    fun::string update_type() const noexcept { return pop<fun::string>(); }

    fun::vector<fun::string> process_short_name_list() const noexcept
    {
        return pop<fun::vector<fun::string>>();
    }

    ProcessList process() const noexcept { return pop<ProcessList>(); }
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__MANIFEST_H_
