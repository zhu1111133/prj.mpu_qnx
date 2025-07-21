// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023-2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/app/pkg/mnf/factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023-2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_mnf

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__FACTORY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/factory.h"

/// @addtogroup bosch_vrte_ucm_app_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace mnf {

/// @class Factory
/// @ingroup bosch_vrte_ucm_app_pkg_mnf
/// @brief Implementation of manifest processing factory.
/// The class implements lib::pkg::mnf::Factory API providing default manifest
/// Parser and Schema.

class Factory : public lib::pkg::mnf::Factory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_app_pkg_mnf__Factory, CTor);
    FRIEND_TEST(Test_ucm_app_pkg_mnf__Factory, is_parser_supported);
    FRIEND_TEST(Test_ucm_app_pkg_mnf__Factory, parser);
#endif

public:
    explicit Factory() = default;

    Factory(Factory&&)      = default;
    Factory(const Factory&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    Factory& operator=(Factory&&)      = default;
    Factory& operator=(const Factory&) = default;

    virtual ~Factory() = default;

    /// @brief Return a parser for the specified manifest version.
    /// @param[in] maxv Manifest's major version
    /// @param[in] minv Manifest's minor version
    /// @return A unique pointer to a parser that implements Parser API.
    /// @throws std::runtime_error if no parser can be created.
    std::unique_ptr<lib::pkg::mnf::Parser>
    parser(uint32_t maxv, uint32_t minv) override;

    /// @brief Check the factory if it can create parser.
    /// @param[in] maxv Manifest's major version
    /// @param[in] minv Manifest's minor version
    /// @retun true if the manifest version is supported, false otherwise
    bool is_parser_supported(uint32_t maxv, uint32_t minv) noexcept override;

    /// @brief Create a validator for the update manifest.
    /// @param[in] is_db_init Indicates if the database is initialized.
    /// @param[in] cfg_service Reference to the configuration service.
    /// @param[in] sdb_service Reference to the SWC database service.
    /// @return A unique pointer to a validator that implements UpdateManifestValidator API.
    std::unique_ptr<lib::pkg::mnf::UpdateManifestValidator>
    create_update_manifest_validator(
        bool is_db_init, lib::cfg::Service& cfg_service,
        lib::swc::db::Service& sdb_service) noexcept override;

    /// @brief Check if the factory can create a validator for the update manifest.
    /// @return true if the update manifest validator is supported, false otherwise
    bool is_update_manifest_validator_supported() noexcept override;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_MNF__FACTORY_H_
