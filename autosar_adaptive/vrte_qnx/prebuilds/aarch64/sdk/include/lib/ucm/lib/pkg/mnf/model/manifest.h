//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/pkg/mnf/model/manifest.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__MANIFEST_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__MANIFEST_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/pkg/mnf/model/types.h"
#include "ucm/lib/pkg/mnf/model/sw_cluster.h"
#include "ucm/lib/pkg/mnf/model/sw_package.h"
#include "ucm/lib/pkg/mnf/model/artefact_list.h"
#include "ucm/lib/pkg/mnf/model/process_list.h"
#include "ucm/lib/pkg/mnf/model/function_group_list.h"
#include "ucm/lib/pkg/mnf/model/dependency_list.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf__Manifest
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Models manifest main table
class Manifest
{
public:
    explicit Manifest();
    explicit Manifest(FBuffType&& buff);
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Manifest(Manifest&&)      = default;
    Manifest(const Manifest&) = delete;

    Manifest& operator=(Manifest&&)      = default;
    Manifest& operator=(const Manifest&) = delete;

    virtual ~Manifest() = default;

    /// @brief Manifest function cluster
    /// @return function cluster string
    lib::fun::string_view function_cluster() const noexcept;

    /// @brief Manifest schema version major
    /// @return major version number
    uint8_t version_major() const noexcept;

    /// @brief Manifest schema version minor
    /// @return minor version number
    uint8_t version_minor() const noexcept;

    /// @brief SwCluster table model
    /// @return SwCluster object
    SwCluster sw_cluster() const noexcept;

    /// @brief SwPackage table model
    /// @return SwPackage object
    SwPackage sw_package() const noexcept;

    /// @brief List of Artefact table model
    /// @return Artefact iterable list
    ArtefactList artefacts() const noexcept;

    /// @brief List of Process table model
    /// @return Process iterable list
    ProcessList process() const noexcept;

    /// @brief List of FunctionGroup table model
    /// @return FunctionGroup iterable list
    FunctionGroupList function_group() const noexcept;

    /// @brief List of Dependenci table model
    /// @return Dependency iterable list
    DependencyList dependency() const noexcept;

    /// @brief Verifies consistency of Manifest table
    /// @return Error in case of failure
    lib::err::Error parse() noexcept;

    /// @brief Get Manifest validity status
    /// @return validity
    bool valid() const noexcept;

    /// @brief Transforms updateType enum to string
    /// @return updateType string
    //TODO: to be removed after Transaction refactoring
    fun::string update_type() const noexcept;

    fun::vector<fun::string> process_short_name_list() const noexcept;

private:
    FBuffType fb_mnf_;
    bool valid_{false};
};

inline bool Manifest::valid() const noexcept
{
    return valid_;
}

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}
#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__MANIFEST_H_
