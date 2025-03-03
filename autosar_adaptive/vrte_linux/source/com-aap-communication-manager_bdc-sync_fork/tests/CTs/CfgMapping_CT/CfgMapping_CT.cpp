#include "com/testing/ct/cfg_mapping/iappct_common.h"
#include "com/testing/ct/cfg_mapping/iappct_mapping.h"
#include "com/testing/ct/cfg_mapping/iappcts2s_common.h"
#include "com/testing/ct/cfg_mapping/iappcts2s_mapping.h"

#include "gtest/gtest.h"

/// @defgroup CT_CfgMapping_tests Cfg Mapping Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CfgMapping_CT
///     :id: TS_CfgMapping
///     :status: accepted
///     :tests: SWS_CM_10240
///
///         **Test Design**
///             Testing the Configuration Mapping is working correctly.
///
///         .. doxygengroup:: CT_CfgMapping_Test_Cases
///             :project: VRTE
/// @endverbatim

namespace com
{
namespace templates
{
namespace testing
{
using namespace com::testing::ct::cfg_mapping;

/// @addtogroup CT_CfgMapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SessionHandling behavior when enabled in events.**
///
/// **Test Steps**
///     1. Configure events' sessionHandeling in IAppCT to sessionHandlingActive.
///     2. Loop through them verifying their session handling flag is enabled.
///
/// **Expected Result:**
///     1. Every event that was gathered in IAppCT has its sessionHandling flag set to true.
/// @endverbatim
//@ID{[SWS_CM_10240]}
TEST(CfgMapping_CT, SessionHandlingActiveEvents)
{
    uint32_t configSize = sizeof(IAppCT_EventConfigs) / sizeof(::com::config::someip::Event);
    for (uint32_t i = 0; i < configSize; i++)
    {
        EXPECT_TRUE(IAppCT_EventConfigs[i].sessionHandling);
    }
}

/// @addtogroup CT_CfgMapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SessionHandling behavior when enabled in fields.**
///
/// **Test Steps**
///     1. Configure fields' sessionHandeling in IAppCT to sessionHandlingActive.
///     2. Verify its session handling flag is enabled.
///
/// **Expected Result:**
///     1. The field that was gathered in IAppCT has its sessionHandling flag set to true.
/// @endverbatim
//@ID{[SWS_CM_10240]}
TEST(CfgMapping_CT, SessionHandlingActiveFields)
{
    uint32_t amountOfChecks = 0;
    uint32_t l_configSize   = sizeof(IAppCT_FieldConfigs) / sizeof(::com::config::someip::Field);
    for (uint32_t i = 0; i < l_configSize; i++)
    {
        if (strcmp(IAppCT_FieldConfigs[i].fieldName, "FieldCT") == 0)
        {
            EXPECT_TRUE(IAppCT_FieldConfigs[i].notifier.sessionHandling);
            amountOfChecks++;
        }
    }
    EXPECT_EQ(amountOfChecks, 1U);
}

/// @addtogroup CT_CfgMapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SessionHandling behavior when disabled in events.**
///
/// **Test Steps**
///     1. Configure events' sessionHandeling in IAppCTS2S to sessionHandlingInactive.
///     2. Loop through them verifying their session handling flag is disabled.
///
/// **Expected Result:**
///     1. Every event that was gathered in IAppCTS2S has its sessionHandling flag set to false.
/// @endverbatim
//@ID{[SWS_CM_10240]}
TEST(CfgMapping_CT, SessionHandlingInActiveEvents)
{
    uint32_t configSize = sizeof(IAppCTS2S_EventConfigs) / sizeof(::com::config::someip::Event);
    for (uint32_t i = 0; i < configSize; i++)
    {
        EXPECT_FALSE(IAppCTS2S_EventConfigs[i].sessionHandling);
    }
}

/// @addtogroup CT_CfgMapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SessionHandling behavior when disabled in fields.**
///
/// **Test Steps**
///     1. Configure fields' sessionHandeling in IAppCTS2S to sessionHandlingInactive.
///     2. Verify its session handling flag is disabled.
///
/// **Expected Result:**
///     1. The field that was gathered in IAppCTS2S has its sessionHandling flag set to false.
/// @endverbatim
//@ID{[SWS_CM_10240]}
TEST(CfgMapping_CT, SessionHandlingInActiveFields)
{
    uint32_t amountOfChecks = 0;
    uint32_t l_configSize   = sizeof(IAppCTS2S_FieldConfigs) / sizeof(::com::config::someip::Field);
    for (uint32_t i = 0; i < l_configSize; i++)
    {
        if (strcmp(IAppCTS2S_FieldConfigs[i].fieldName, "S2SField1") == 0)
        {
            EXPECT_FALSE(IAppCTS2S_FieldConfigs[i].notifier.sessionHandling);
            amountOfChecks++;
        }
    }
    EXPECT_EQ(amountOfChecks, 1U);
}

/**
 * @brief Test size annotation of members.
 */
/// @addtogroup CT_CfgMapping_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test size annotation of members.**
///
/// **Test Steps**
///     1. Gather the events, methods and fields in the configuration.
///     2. Verify their serialization size to match the expected value.
///
/// **Expected Result:**
///     1. The serialization size for all elements match the expected value.
/// @endverbatim
TEST(CfgMapping_CT, CustomSizeOfMembers)
{
    uint32_t amountOfChecks = 0;
    uint32_t configSize     = sizeof(IAppCT_EventConfigs) / sizeof(::com::config::someip::Event);
    for (uint32_t i = 0; i < configSize; i++)
    {
        if (strcmp(IAppCT_EventConfigs[i].eventName, "customSizeEvent") == 0)
        {
            EXPECT_EQ(IAppCT_EventConfigs[i].maxSerializationSize, 112233U);
            amountOfChecks++;
        }
        else if (strcmp(IAppCT_EventConfigs[i].eventName, "simpleStructCT") == 0)
        {
            EXPECT_EQ(IAppCT_EventConfigs[i].maxSerializationSize, 10240U);
            amountOfChecks++;
        }
    }

    configSize = sizeof(IAppCT_MethodConfigs) / sizeof(::com::config::someip::Method);
    for (uint32_t i = 0; i < configSize; i++)
    {
        if (strcmp(IAppCT_MethodConfigs[i].methodName, "customSizeMethod1") == 0)
        {
            EXPECT_EQ(IAppCT_MethodConfigs[i].requestMaxSerializationSize, 123456U);
            EXPECT_EQ(IAppCT_MethodConfigs[i].responseMaxSerializationSize, 123456U);
            amountOfChecks++;
        }
        else if (strcmp(IAppCT_MethodConfigs[i].methodName, "customSizeMethod2") == 0)
        {
            EXPECT_EQ(IAppCT_MethodConfigs[i].requestMaxSerializationSize, 100000U);
            EXPECT_EQ(IAppCT_MethodConfigs[i].responseMaxSerializationSize, 100000U);
            amountOfChecks++;
        }
        else if (strcmp(IAppCT_MethodConfigs[i].methodName, "customSizeMethod3") == 0)
        {
            EXPECT_EQ(IAppCT_MethodConfigs[i].requestMaxSerializationSize, 130000000U);
            EXPECT_EQ(IAppCT_MethodConfigs[i].responseMaxSerializationSize, 130000000U);
            amountOfChecks++;
        }
        else if (strcmp(IAppCT_MethodConfigs[i].methodName, "MethodCT") == 0)
        {
            EXPECT_EQ(IAppCT_MethodConfigs[i].requestMaxSerializationSize, 10240U);
            EXPECT_EQ(IAppCT_MethodConfigs[i].responseMaxSerializationSize, 10240U);
            amountOfChecks++;
        }
    }

    configSize = sizeof(IAppCT_FieldConfigs) / sizeof(::com::config::someip::Field);
    for (uint32_t i = 0; i < configSize; i++)
    {
        if (strcmp(IAppCT_FieldConfigs[i].fieldName, "customSizeField") == 0)
        {
            EXPECT_EQ(IAppCT_FieldConfigs[i].notifier.maxSerializationSize, 999999U);
            EXPECT_EQ(IAppCT_FieldConfigs[i].setter.requestMaxSerializationSize, 999999U);
            EXPECT_EQ(IAppCT_FieldConfigs[i].setter.responseMaxSerializationSize, 999999U);
            EXPECT_EQ(IAppCT_FieldConfigs[i].getter.requestMaxSerializationSize, 999999U);
            EXPECT_EQ(IAppCT_FieldConfigs[i].getter.responseMaxSerializationSize, 999999U);
            amountOfChecks++;
        }
    }
    EXPECT_EQ(amountOfChecks, 7U);
}

} // namespace testing
} // namespace templates
} // namespace com
