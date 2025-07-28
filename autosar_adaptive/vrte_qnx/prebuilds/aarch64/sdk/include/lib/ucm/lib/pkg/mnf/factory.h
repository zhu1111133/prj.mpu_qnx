// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/pkg/mnf/factory.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__FACTORY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__FACTORY_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/types.h"
#include "ucm/lib/pkg/mnf/parser.h"
#include "ucm/lib/pkg/mnf/update_manifest_validator.h"
#include "ucm/lib/cfg/service.h"
#include "ucm/lib/swc/db/service.h"

/// @defgroup bosch_vrte_ucm_lib_pkg_mnf__Factory
/// @ingroup bosch_vrte_ucm_lib_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace mnf {

/// @brief Abstract class for manifest processing factory.
/// Any module that wants to provide a manifest parser and/or schema validator
/// must implement this API and register it with the manifest Service.
class Factory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_pkg_mnf_factory, CTor);
    FRIEND_TEST(Test_ucm_lib_pkg_mnf_factory, Parser);
    FRIEND_TEST(Test_ucm_lib_pkg_mnf_factory, IsParserSupported);
#endif

public:
    virtual ~Factory() = default;

    /// @brief Return a parser for the specified manifest version.
    /// When creating a Parser the factory may chose to ignore or not the
    /// passed parameters.
    /// @param[in] maxv Manifest's major version
    /// @param[in] minv Manifest's minor version
    /// @return A unique pointer to a parser that implements Parser API.
    /// @throws std::runtime_error if no parser can be created.
    virtual std::unique_ptr<Parser> parser(uint32_t maxv, uint32_t minv) = 0;

    /// @brief Check the factory if it can create parser.
    /// The implemented Factory should override this method in order to provide
    /// information if it is able to create a parser for the specified manifest
    /// major and minor versions.
    /// @param[in] maxv Manifest's major version
    /// @param[in] minv Manifest's minor version
    /// @retun true if the manifest version is supported, false otherwise
    virtual bool is_parser_supported(uint32_t maxv, uint32_t minv) noexcept = 0;

    virtual std::unique_ptr<UpdateManifestValidator>
    create_update_manifest_validator(
        bool is_db_init, lib::cfg::Service& cfg_service,
        lib::swc::db::Service& sdb_service) noexcept = 0;

    virtual bool is_update_manifest_validator_supported() noexcept = 0;

protected:
    explicit Factory() = default;

    Factory(Factory&&)      = default;
    Factory(const Factory&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    Factory& operator=(Factory&&)      = default;
    Factory& operator=(const Factory&) = default;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_MNF__FACTORY_H_
