/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "schema/enabled_generated.h"
#include "schema/disabled_generated.h"

#include "defined_helper.hpp"

#include <gtest/gtest.h>

#include <type_traits>

// normally you can do #if MACRO, and if MACRO is not defined, it's evaluated as 0
// we need it to be defined for assertions
#ifndef FLATBUFFERS_VRTE_ENABLED
    static constexpr bool g_definedEnabled = false;
    #define FLATBUFFERS_VRTE_ENABLED 0
#else
    static constexpr bool g_definedEnabled = true;
#endif
#ifndef FLATBUFFERS_VRTE_DISABLED
    static constexpr bool g_definedDisabled = false;
    #define FLATBUFFERS_VRTE_DISABLED 0
#else
    static constexpr bool g_definedDisabled = true;
#endif

// setup so our DEFINED checks function correctly
DEFINED_GLOBAL_SETUP_CLASS(ENABLED, flatbuffers, vrte);
DEFINED_GLOBAL_SETUP_CLASS(DISABLED, flatbuffers, vrte);

/// @brief Test suite fixture.
class BtExtFcInfo : public ::testing::Test
{ };

/// @brief Only schema compiled with VRTE extensions enabled defines VRTE extension macro.
TEST_F(BtExtFcInfo, S1_ExtensionMacroDefined)
{
    EXPECT_TRUE(g_definedEnabled);
    EXPECT_EQ(1, FLATBUFFERS_VRTE_ENABLED);

    EXPECT_FALSE(g_definedDisabled);
    EXPECT_EQ(0, FLATBUFFERS_VRTE_DISABLED);
}

/// @brief Extension class holding FcInfo only available from schema compiled with VRTE extensions enabled.
TEST_F(BtExtFcInfo, S2_FcInfoAvailable)
{
    using namespace flatbuffers::vrte;

    EXPECT_DEFINED_CLASS(ENABLED);
    EXPECT_UNDEFINED_CLASS(DISABLED);
}

/// @brief FcInfo class (a.k.a. T) publicly derives from FcBase<T>.
TEST_F(BtExtFcInfo, S3_FcInfoInheritsFcBase)
{
    using namespace flatbuffers::vrte;

    // this doesn't tell us if inheritance is public/protected/private
    EXPECT_TRUE((std::is_base_of<FcBase<ENABLED>, ENABLED>::value));
    // so we need to check if types are convertible too
    EXPECT_TRUE((std::is_convertible<ENABLED, FcBase<ENABLED>>::value));
}

/// @brief FcInfo values match values from schema.
TEST_F(BtExtFcInfo, S4_FcInfoValuesMatchSchemaValues)
{
    using namespace flatbuffers::vrte;

    EXPECT_EQ(4, ENABLED::versionMajor());
    EXPECT_EQ(5, ENABLED::versionMinor());
    EXPECT_STREQ("ENABLED", ENABLED::name());
}

/// @brief FcInfo type is nothrow default constructible.
TEST_F(BtExtFcInfo, S5_FcInfoDefaultConstructible)
{
    using namespace flatbuffers::vrte;

    EXPECT_TRUE(std::is_nothrow_default_constructible<ENABLED>::value);
}


/// @brief Generic main for tests, returns 0 if all tests run successfully.
int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
