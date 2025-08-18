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

/// @file         ucm/app/pkg/mnf/parser.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_mnf

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_MNF_VRTE__PARSER_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_MNF_VRTE__PARSER_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/pkg/mnf/parser.h"

/// @addtogroup bosch_vrte_ucm_app_pkg_mnf
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace mnf {

/// @class Parser
/// @ingroup bosch_vrte_ucm_app_pkg_mnf
/// @brief Implementation of the manifest parser format.

class Parser : public lib::pkg::mnf::Parser
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_app_pkg_mnf_vrte__Parser, CTor);
    FRIEND_TEST(Test_ucm_app_pkg_mnf_vrte__Parser, parse_file_impl);
    FRIEND_TEST(Test_ucm_app_pkg_mnf_vrte__Parser, parse_buff_impl);
#endif

public:
    explicit Parser() = default;

    Parser(Parser&&)      = default;
    Parser(const Parser&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    Parser& operator=(Parser&&)      = default;
    Parser& operator=(const Parser&) = default;

    virtual ~Parser() = default;

protected:
    /// @brief Parse a manifest buffer and return result from the parsing.
    /// @param[in] butt A buffer containing the manifest
    /// @returns Result(Manifest) on success
    /// @returns Result(Error) on failure
    lib::pkg::mnf::Result
    parse_buff_impl(lib::pkg::mnf::ByteVecType&& buff) noexcept override;

    /// @brief Parse a manifest file and return result from the parsing.
    /// @param[in] file A file containing the manifest
    /// @returns Result(Manifest) on success
    /// @returns Result(Error) on failure
    lib::pkg::mnf::Result
    parse_file_impl(const ucm::lib::fun::string& file) noexcept override;
};

}  // namespace mnf
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_MNF_VRTE__PARSER_H_
