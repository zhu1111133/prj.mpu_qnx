/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/_detail/validation.h"

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gtest/gtest.h>


/// @brief Test suite fixture.
class ConfigValidation_UT : public ::testing::Test
{ };

/// @brief Uri string contains a scheme which is not file://, uri string is invalid
TEST_F(ConfigValidation_UT, ValidateUri_SchemeNotFileUriInvalid)
{
    // setup
    std::string badUri = "testscheme:///path";

    // test
    bool retVal = config::_detail::Validation::isUriStringValid(badUri);
    EXPECT_EQ(retVal, false);
}

/// @brief Uri string contains a scheme which is file://, doesn't contain a path, uri string is invalid
TEST_F(ConfigValidation_UT, ValidateUri_PathEmptyUriInvalid)
{
    // setup
    std::string badUri = "file://";

    // test
    bool retVal = config::_detail::Validation::isUriStringValid(badUri);
    EXPECT_EQ(retVal, false);
}

/// @brief Uri string doesn't contain a scheme, the path doesn't start with '/', uri string is invalid
TEST_F(ConfigValidation_UT, ValidateUri_PathStartInvalidUriInvalid)
{
    // setup
    std::string badUri = "path";

    // test
    bool retVal = config::_detail::Validation::isUriStringValid(badUri);
    EXPECT_EQ(retVal, false);
}

/// @brief Uri string contains a scheme which is file://, the path contains invalid substring, uri string is invalid
TEST_F(ConfigValidation_UT, ValidateUri_InvalidSubstringInPathUriInvalid)
{
    // setup
    std::string badUri = "file:///pa;th";

    // test
    bool retVal = config::_detail::Validation::isUriStringValid(badUri);
    EXPECT_EQ(retVal, false);
}

/// @brief Uri string contains a scheme which is file://, the path is valid, uri string is valid
TEST_F(ConfigValidation_UT, ValidateUri_UriValid)
{
    // setup
    std::string goodUri = "file:///path";

    // test
    bool retVal = config::_detail::Validation::isUriStringValid(goodUri);
    EXPECT_EQ(retVal, true);
}


/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
