//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/pkg/mnf/model/sw_package/ucm/lib/pkg/mnf/model/sw_package.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__SW_PACKAGE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__SW_PACKAGE_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/pkg/mnf/model/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Models SwPackage manifest table
class SwPackage final : protected virtual mock::Sequence
{
public:
    using Action           = UPDFlatBuffer::SoftwarePackageActionTypeEnum;
    using ActivationAction = UPDFlatBuffer::SoftwarePackageActivationActionEnum;

    explicit SwPackage() noexcept {}
    explicit SwPackage(const UPDFlatBuffer::SWPackage&) noexcept {}

    SwPackage(SwPackage&&)      = default;
    SwPackage(const SwPackage&) = delete;

    SwPackage& operator=(SwPackage&&)      = delete;
    SwPackage& operator=(const SwPackage&) = delete;

    ~SwPackage() = default;

    lib::err::Error parse() const noexcept { return pop<lib::err::Error>(); }

    Action action_type() const noexcept { return pop<Action>(); }

    ActivationAction activation_action() const noexcept
    {
        return pop<ActivationAction>();
    }

    std::size_t compressed_software_package_size() const noexcept
    {
        return pop<std::size_t>();
    }

    std::size_t uncompressed_software_cluster_size() const noexcept
    {
        return pop<std::size_t>();
    }

    uint32_t estimated_duration_of_operation() const noexcept
    {
        return pop<uint32_t>();
    }

    fun::string_view minimum_supported_version() const noexcept
    {
        return pop<fun::string_view>();
    }

    fun::string_view delta_package_applicable_version() const noexcept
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

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__SW_PACKAGE_H_
