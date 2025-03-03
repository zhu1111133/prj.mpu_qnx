//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "pipc/logger/Logger.hpp"

#include "gtest/gtest.h"
#include <fstream>

/// @defgroup BT_Keyword_check_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Keyword_Check
///     :id: TS_BT_Keyword_Check
///     :status: accepted
///     :tests: SB_LIB_PIPC, SWS_PIPC_SA_00009
///     :tags: test_equi_class
///
///     The test verifies that the source code does not contain any forbidden keywords.
///     The analysis was already conducted and the test is merely checking the analysis results file.
///     Equivalence classes:
///         - Valid: [No forbidden keywords (results file is emtpy)]
///         - Invalid: [Forbidden keywords found (results file is not empty)]
///
///     .. doxygengroup:: BT_Keyword_Check
///         :project: PIPC
///
/// @endverbatim

/// @addtogroup BT_Keyword_Check
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that no forbidden keywords are used in pipc source code**
///
/// **Test Steps**
///     #. Load the results file of the forbidden keywords check
///     #. Verify that this file is empty, i.e. no forbidden keywords were found
///
/// **Expected Result:**
///     #. File is empty, no forbidden keywords in pipc source code
///
/// @endverbatim
TEST(BT_Keyword_Check, CheckForForbiddenKeywords)
{
    std::ifstream file("etc/keyword_violations.txt");
    ASSERT_TRUE(file.is_open()) << "Could not open keyword_violations.txt file";

    if (file.peek() != std::ifstream::traits_type::eof())
    {
        std::string line;
        while (std::getline(file, line))
        {
            PIPC_LOG_DEBUG() << "Forbidden keyword: " << line;
        }

        FAIL() << "Forbidden keywords found, keyword_violations.txt is not empty.";
    }
    else
    {
        SUCCEED() << "No forbidden keywords found, keyword_violations.txt is empty.";
    }
}
