/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include <tests/common/defined_helper.hpp>

#include <flatbuffers/vrte.h>

#include <gtest/gtest.h>

#include <type_traits>


/// @brief Helper struct to test template FcBase type.
struct Example
{
    static constexpr std::int32_t _versionMajor() noexcept {
        return 5;
    }
    static constexpr std::int32_t _versionMinor() noexcept {
        return 8;
    }
    static constexpr const char * _name() noexcept {
        return "Some Name";
    }
};

using FcExample = flatbuffers::vrte::FcBase<Example>;


// setup so our DEFINED checks function correctly
DEFINED_GLOBAL_SETUP_STATIC_MEMBER_FN(versionMajor);
DEFINED_GLOBAL_SETUP_STATIC_MEMBER_FN(versionMinor);
DEFINED_GLOBAL_SETUP_STATIC_MEMBER_FN(name);


/// @brief Test suite fixture.
class BtExtFcBase : public ::testing::Test
{ };


/// @brief Check that FcBase<T> exposes the required API.
TEST_F(BtExtFcBase, S1_FunctionsExist)
{
    EXPECT_DEFINED_STATIC_MEMBER_FN(FcExample, versionMajor, std::int32_t());
    EXPECT_DEFINED_STATIC_MEMBER_FN(FcExample, versionMajor, std::int32_t());
    EXPECT_DEFINED_STATIC_MEMBER_FN(FcExample, name, const char *());
}

/// @brief Check that FcBase<T>'s exposed API is noexcept.
TEST_F(BtExtFcBase, S2_FunctionsAreNoexcept)
{
    EXPECT_TRUE(noexcept(FcExample::versionMajor()));
    EXPECT_TRUE(noexcept(FcExample::versionMinor()));
    EXPECT_TRUE(noexcept(FcExample::name()));
}

/// @brief Check that FcBase<T>'s exposed API is constexpr.
TEST_F(BtExtFcBase, S3_FunctionsAreConstexpr)
{
    EXPECT_TRUE((std::integral_constant<std::int32_t, FcExample::versionMajor()>::value));
    EXPECT_TRUE((std::integral_constant<std::int32_t, FcExample::versionMinor()>::value));
    EXPECT_TRUE((std::integral_constant<bool, nullptr != FcExample::name()>::value));
}

/// @brief Check that FcBase<T> defers to T for its return values.
TEST_F(BtExtFcBase, S4_BaseDefersToTemplateForValues)
{
    EXPECT_EQ(FcExample::versionMajor(), Example::_versionMajor());
    EXPECT_EQ(FcExample::versionMinor(), Example::_versionMinor());
    EXPECT_EQ(FcExample::name(), Example::_name());
    EXPECT_STREQ(FcExample::name(), Example::_name());
}


/// @brief Generic main for tests, returns 0 if all tests run successfully.
int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
