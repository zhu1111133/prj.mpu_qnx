/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "utils/environment.h"

#include <ara/core/abort.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <stdlib.h>

#include <algorithm>

using ::testing::ExitedWithCode;
using ::testing::KilledBySignal;
using ::testing::Mock;

using ara::core::Span;
using ara::core::StringView;

using utils::Environment;

/// @brief Test suite fixture for core functionality.
class Environment_UT : public ::testing::Test
{ };

namespace environment_ut
{

/// @brief Unit tests for a utility tool for reading environmental variables
///
/// @page EnvironmentUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Enviornment_UT
///      :id: TS_UT_ENVIRONMENT
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal:**
///
///  The environment utilities functions are tested.
///
/// @endverbatim
/// @}

/// @brief Unset environment variable returns nullopt.
TEST_F(Environment_UT, Get_EnvVarNotSet)
{
    utils::pmr::String key = "UNSET";

    ASSERT_EQ(0, ::unsetenv(key.c_str()));
    ASSERT_EQ(nullptr, ::getenv(key.c_str()));
    ASSERT_EQ(ara::core::nullopt, Environment::get(key, Span<char> {}));
}

/// @brief Environment variable is too long, returns nullopt.
TEST_F(Environment_UT, Get_EnvVarExceedsSizeLimit)
{
    utils::pmr::String key = "TOO LARGE";
    utils::pmr::String value = "some value larger than buffer";
    char buf[2];

    ASSERT_EQ(0, ::setenv(key.c_str(), value.c_str(), 1));
    ASSERT_EQ(value, ::getenv(key.c_str()));
    ASSERT_EQ(ara::core::nullopt, Environment::get(key, Span<char> { buf, sizeof(buf) }));
}

/// @brief Environment variable written correctly.
TEST_F(Environment_UT, Get_Success)
{
    utils::pmr::String key = "SUCCESS";
    utils::pmr::String value = "VALUE";
    char buf[128];

    std::fill(std::begin(buf), std::end(buf), 'a');
    ASSERT_EQ(0, ::setenv(key.c_str(), value.c_str(), 1));
    ASSERT_EQ(value, ::getenv(key.c_str()));

    auto optRes = Environment::get(key, Span<char> { buf, sizeof(buf) });
    ASSERT_TRUE(optRes.has_value());
    ASSERT_EQ(optRes->data(), buf);
    ASSERT_EQ(optRes->size(), value.size());
    ASSERT_EQ(optRes->data()[value.size() + 1U], 'a');  // ensure no null terminator is written
}

/// @brief Environment variable not cached.
TEST_F(Environment_UT, Get_NotCached)
{
    utils::pmr::String key = "NOCACHE";
    utils::pmr::String value = "V1";
    char buf[10];

    ASSERT_EQ(0, ::setenv(key.c_str(), value.c_str(), 1));
    ASSERT_EQ(value, ::getenv(key.c_str()));
    auto optRes = Environment::get(key, Span<char> { buf, sizeof(buf) });
    ASSERT_TRUE(optRes.has_value());
    ASSERT_EQ(*optRes, value);

    value = "V2";
    ASSERT_EQ(0, ::setenv(key.c_str(), value.c_str(), 1));
    ASSERT_EQ(value, ::getenv(key.c_str()));
    optRes = Environment::get(key, Span<char> { buf, sizeof(buf) });
    ASSERT_TRUE(optRes.has_value());
    ASSERT_EQ(*optRes, value);
}

/// @brief Utility class to hold the key and corresponding caching getter
/// function for an environment variable.
struct KeyGetterPair
{
    utils::pmr::String key;
    StringView (*getter)();
};

/// @brief Parameterized test suite fixture for environment variables.
class EnvironmentVariables_UT : public ::testing::TestWithParam<KeyGetterPair>
{ };

/// @brief Environment variable is not set, causes abort.
TEST_P(EnvironmentVariables_UT, Cache_EnvVarNotSetAbort)
{
    auto fn = [=]() {
        // setup environment
        ASSERT_EQ(0, ::unsetenv(GetParam().key.c_str()));
        ASSERT_EQ(nullptr, ::getenv(GetParam().key.c_str()));

        // call Environment::{cachedVariable}()
        static_cast<void>(GetParam().getter());
    };
    utils::pmr::String output = ".*" + GetParam().key + ".*";
    EXPECT_EXIT(fn(), KilledBySignal(SIGABRT), output.c_str());
}

/// @brief Environment variable is too long, causes abort.
TEST_P(EnvironmentVariables_UT, Cache_EnvVarTooLongAbort)
{
    auto fn = [=]() {
        // setup locals
        utils::pmr::String value;
        value.resize(4100);
        static_cast<void>(std::fill(value.begin(), value.end(), 'a'));

        // setup environment
        ASSERT_EQ(0, ::setenv(GetParam().key.c_str(), value.c_str(), 1));
        const char* val = ::getenv(GetParam().key.c_str());
        ASSERT_NE(nullptr, val);
        ASSERT_STREQ(value.c_str(), val);

        // call Environment::{cachedVariable}()
        static_cast<void>(GetParam().getter());
    };
    utils::pmr::String output = ".*" + GetParam().key + ".*";
    EXPECT_EXIT(fn(), KilledBySignal(SIGABRT), output.c_str());
}

/// @brief Environment variable obtained correctly.
TEST_P(EnvironmentVariables_UT, Cache_Success)
{
    auto fn = [=]() {
        // setup locals
        utils::pmr::String value = "example";

        // setup environment
        ASSERT_EQ(0, ::setenv(GetParam().key.c_str(), value.c_str(), 1));
        const char* val = ::getenv(GetParam().key.c_str());
        ASSERT_NE(nullptr, val);
        ASSERT_STREQ(value.c_str(), val);

        // call Environment::{cachedVariable}()
        ASSERT_EQ(value, GetParam().getter());

        // die (but nicely)
        ::exit(0);
    };
    utils::pmr::String output = "";
    EXPECT_EXIT(fn(), ExitedWithCode(0), output.c_str());
}

/// @brief Environment variable cached.
TEST_P(EnvironmentVariables_UT, Cache_IsCached)
{
    auto fn = [=]() {
        // setup locals
        utils::pmr::String value1 = "example";
        utils::pmr::String value2 = "other";

        // setup environment
        ASSERT_EQ(0, ::setenv(GetParam().key.c_str(), value1.c_str(), 1));
        const char* val = ::getenv(GetParam().key.c_str());
        ASSERT_NE(nullptr, val);
        ASSERT_STREQ(value1.c_str(), val);

        // call Environment::{cachedVariable}()
        ASSERT_EQ(value1, GetParam().getter());

        // modify environment
        ASSERT_EQ(0, ::setenv(GetParam().key.c_str(), value2.c_str(), 1));
        val = ::getenv(GetParam().key.c_str());
        ASSERT_NE(nullptr, val);
        ASSERT_STREQ(value2.c_str(), val);

        // call Environment::{cachedVariable}()
        ASSERT_NE(value2, GetParam().getter());
        ASSERT_EQ(value1, GetParam().getter());

        // die (but nicely)
        ::exit(0);
    };
    utils::pmr::String output = "";
    EXPECT_EXIT(fn(), ExitedWithCode(0), output.c_str());
}

/// @brief Instantiate EnvironmentVariables_UT test suite with all our
/// environment variable getters.

#ifndef DOXYGEN_SHOULD_SKIP_THIS
INSTANTIATE_TEST_SUITE_P(EnvironmentTesting,
                         EnvironmentVariables_UT,
                         testing::Values(KeyGetterPair { "PROCESSIDENTIFIER", Environment::processIdentifier },
                                         KeyGetterPair { "EXECUTABLE_VERSION", Environment::executableVersion }));

#endif
}  // namespace environment_ut

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
