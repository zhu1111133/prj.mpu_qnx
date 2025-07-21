//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/pkg/mnf/model/sw_cluster.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__SW_CLUSTER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__SW_CLUSTER_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/pkg/mnf/model/types.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf__SwCluster
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Models SwCluster main table
class SwCluster final
{
public:
    using UpdateType       = UPDFlatBuffer::UpdateTypeEnum;
    using PassFGsToSTMEnum = UPDFlatBuffer::PassFGsToSTMEnum;

    explicit SwCluster(const UPDFlatBuffer::SWCluster& swc) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    SwCluster(SwCluster&&)      = default;
    SwCluster(const SwCluster&) = delete;

    SwCluster& operator=(SwCluster&&)      = delete;
    SwCluster& operator=(const SwCluster&) = delete;

    ~SwCluster() = default;

    /// @brief Verifies consistency of SwCluster manifest table
    /// @return Error in case of failure
    lib::err::Error parse() const noexcept;

    /// @brief Sw Cluster name
    /// @return name string
    fun::string_view name() const noexcept;

    /// @brief Sw Cluster category
    /// @return category string
    fun::string_view category() const noexcept;

    /// @brief Sw Cluster version
    /// @return version string
    fun::string_view version() const noexcept;

    /// @brief Sw Cluster Type Approval
    /// @return Type Approval string
    fun::string_view type_approval() const noexcept;

    /// @brief Sw Cluster license file
    /// @return license path
    fun::string_view license() const noexcept;

    /// @brief Sw Cluster release notes file
    /// @return release notes path
    fun::string_view release_notes() const noexcept;

    /// @brief Sw Cluster data type (App, Dev, Img, ...)
    /// @return UpdateType enum
    UpdateType update_type() const noexcept;
    //TODO: entry_dependency_formula();

    /// @brief Sw Cluster pass FGs to STM
    /// @return pass fgs to stm enum
    PassFGsToSTMEnum pass_fgs_to_stm() const noexcept;

    bool delete_prior_to_update() const noexcept;

private:
    const UPDFlatBuffer::SWCluster& swc_;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF_FBS__SW_CLUSTER_H_
