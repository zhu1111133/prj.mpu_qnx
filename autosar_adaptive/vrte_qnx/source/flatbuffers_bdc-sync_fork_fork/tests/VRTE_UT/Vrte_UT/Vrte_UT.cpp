/// @copyright 2024 Robert Bosch GmbH. All rights reserved.
#include <flatbuffers/vrte.h>

#include <gtest/gtest.h>

/// @brief Test suite fixture.
class UtVrte : public ::testing::Test
{
public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    { }

    /// @brief Run once after last test in suite.
    static void
    TearDownTestSuite()
    { }

protected:
    /// @brief Run once after every test in suite.
    void
    TearDown() override
    { }
};

/// @brief Derived FC type
struct FcUt : public flatbuffers::vrte::FcBase<FcUt>
{
    static constexpr std::int32_t g_versionMajor = 12345;
    static constexpr std::int32_t g_versionMinor = 54321;
    static constexpr const char* g_name = "name";

    static constexpr std::int32_t
    _versionMajor() noexcept
    {
        return g_versionMajor;
    }

    static constexpr std::int32_t
    _versionMinor() noexcept
    {
        return g_versionMinor;
    }

    static constexpr const char*
    _name() noexcept
    {
        return g_name;
    }
};

// definitions of static variables so linker doesn't complain (not needed in
// C++17)
constexpr std::int32_t FcUt::g_versionMajor;
constexpr std::int32_t FcUt::g_versionMinor;
constexpr const char* FcUt::g_name;

namespace vrte_ut
{
/// @brief Tests checking test setup
///
/// @page FlatbuffersVRTEUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FbVRTEUT
///      :id: TS_UT_FB_VRTE_UT
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal**
///
///  The following implementations are tested:
///
///  * FcUt::g_versionMinor
///  * FcUt::g_versionMinor
///  * FcUt::g_name
///
/// @endverbatim
/// @}

/// @brief Check that versionMajor returns our value.
TEST_F(UtVrte, VersionMajor)
{
    ASSERT_EQ(FcUt::g_versionMajor, FcUt::versionMajor());
}

/// @brief Check that versionMinor returns our value.
TEST_F(UtVrte, VersionMinor)
{
    ASSERT_EQ(FcUt::g_versionMinor, FcUt::versionMinor());
}

/// @brief Check that name returns our value.
TEST_F(UtVrte, Name)
{
    ASSERT_EQ(FcUt::g_name, FcUt::name());
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
}  // namespace vrte_ut
