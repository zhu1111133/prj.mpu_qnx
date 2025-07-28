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

/// @file         ucm/app/cfg/vrte/parser.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_cfg_vrte

#ifndef UCM_AAP_LIBRARY__UCM_APP_CFG_VRTE__PARSER_H_
#define UCM_AAP_LIBRARY__UCM_APP_CFG_VRTE__PARSER_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/cfg/parser.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace cfg {
namespace vrte {

/// @addtogroup bosch_vrte_ucm_app_cfg_vrte
/// @{

/// @class Parser parser.h ucm/app/cfg/vrte/parser.h
/// @ingroup bosch_vrte_ucm_app_cfg_vrte
/// @brief Implementation of the configuration file parser API
class Parser final : public lib::cfg::Parser
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_cfg_vrte__Parser, CTor);
    FRIEND_TEST(Test__ucm_app_cfg_vrte__Parser, parse_file);
#endif

public:
    explicit Parser() = default;

    Parser(Parser&&)      = default;
    Parser(const Parser&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    Parser& operator=(Parser&&)      = default;
    Parser& operator=(const Parser&) = default;

    ~Parser() = default;

    /// @brief Override of the @ref lib::cfg::Parser::parse_file method.
    ///
    /// Parse the configuration file from the method argument.
    /// Return the parsed configuration DOM in the @ref lib::cfg::Result
    /// or an error.
    ///
    /// @param[in] file Path to the configuration file.
    /// @return Result from the parsing, which is either the configuration DOM
    /// or an error.
    lib::cfg::Result parse_file() noexcept override;
};

/// @}

}  // namespace vrte
}  // namespace cfg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_APP_CFG_VRTE__PARSER_H_
