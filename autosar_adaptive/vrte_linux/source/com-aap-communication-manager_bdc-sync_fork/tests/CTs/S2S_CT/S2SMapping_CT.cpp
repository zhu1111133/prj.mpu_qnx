#include "com/testing/ct/s2s/iappcts2s_s2smapping.h"

#include "gtest/gtest.h"

///
/// @defgroup CT_S2SMapping_tests S2S Mapping Templates tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: S2SMapping_CT
///     :id: TS_CT_S2SMapping
///     :status: accepted
///     :tests:
///
///         **Test Design**
///             Testing that the S2S information is mapped correctly.
///
///         .. doxygengroup:: CT_S2SMapping_Test_Cases
///             :project: VRTE
/// @endverbatim

namespace com
{
namespace templates
{
namespace testing
{
using namespace com::testing::ct::s2s;

class S2SMapping_CT : public ::testing::Test
{
public:
    void SetUp() override
    {
    }
    uint16_t testidentifier{19};
};

TEST_F(S2SMapping_CT, TestValidConfig)
{
    ::com::s2s::S2SEventConfig config = getS2SEventConfig_IAppCTS2S(testidentifier, 1);
    EXPECT_TRUE(config.isConfigurationValid);
}

TEST_F(S2SMapping_CT, TestInvalidConfig)
{
    // Set invalid EventID to make getAndValidateEventConfig() function return an error.
    ::com::s2s::S2SEventConfig config = getS2SEventConfig_IAppCTS2S(testidentifier, 10);
    EXPECT_FALSE(config.isConfigurationValid);
}

/// @addtogroup CT_S2SMapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call the getS2SE2EProtectorConfigs**
///
/// **Test Steps**
///     1. Call getS2SE2EProtectorConfigs
///
/// **Expected Result:**
///     1. Get information on S2SE2EProtectorConfig.
/// @endverbatim
TEST_F(S2SMapping_CT, TestgetS2SE2EProtectorConfigs)
{
    std::vector<com::s2s::S2SE2EProtectorConfig> protectors = getS2SE2EProtectorConfigs_IAppCTS2S(testidentifier, 101);

    ASSERT_FALSE(protectors.empty());
    EXPECT_EQ(protectors[0].length, 13);
    EXPECT_EQ(protectors[0].startPosition, 0);
    EXPECT_NE(protectors[0].protector, nullptr);
}

/// @addtogroup CT_S2SMapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call the getS2SE2EProtectorConfigs with the wrong number of Signal for E2E header**
///
/// **Test Steps**
///     1. Call getS2SE2EProtectorConfigs(the wrong number of Signal for E2E header)
///
/// **Expected Result:**
///     1. S2SE2EProtectorConfigs is empty.
/// @endverbatim
TEST_F(S2SMapping_CT, TestgetS2SE2EProtectorConfigsWrongSignalForE2EHeader)
{
    // The number of Signal for E2E Header is wrong, so the return value of getPdu() is nullptr.
    std::vector<com::s2s::S2SE2EProtectorConfig> protectors = getS2SE2EProtectorConfigs_IAppCTS2S(testidentifier, 103);

    EXPECT_TRUE(protectors.empty());
}

/// @addtogroup CT_S2SMapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call the getS2SE2ECheckerConfigs**
///
/// **Test Steps**
///     1. Call getS2SE2ECheckerConfigs
///
/// **Expected Result:**
///     1. Get information on S2SE2ECheckerConfig.
/// @endverbatim
TEST_F(S2SMapping_CT, TestgetS2SE2ECheckerConfigs)
{
    std::vector<com::s2s::S2SE2ECheckerConfig> checkers = getS2SE2ECheckerConfigs_IAppCTS2S(testidentifier, 101);

    ASSERT_FALSE(checkers.empty());
    EXPECT_EQ(checkers[0].length, 13);
    EXPECT_EQ(checkers[0].startPosition, 0);
    EXPECT_NE(checkers[0].checker, nullptr);
}

/// @addtogroup CT_S2SMapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call the getS2SE2ECheckerConfigs with the wrong number of Signal for E2E header**
///
/// **Test Steps**
///     1. Call getS2SE2ECheckerConfigs(The wrong number of Signal for E2E header)
///
/// **Expected Result:**
///     1. S2SE2ECheckerConfigs is empty.
/// @endverbatim
TEST_F(S2SMapping_CT, TestS2SE2ECheckerConfigsWrongSignalForE2EHeader)
{
    // The number of Signal for E2E Header is wrong, so the return value of getPdu() is nullptr.
    std::vector<com::s2s::S2SE2ECheckerConfig> checkers = getS2SE2ECheckerConfigs_IAppCTS2S(testidentifier, 103);

    EXPECT_TRUE(checkers.empty());
}

} // namespace testing
} // namespace templates
} // namespace com
