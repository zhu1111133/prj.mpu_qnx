/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/span.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"
#include "tests/common/memory_helper.h"

#include <gtest/gtest.h>

#include <sys/stat.h>
#include <sys/types.h>

#include <atomic>
#include <chrono>
#include <map>
#include <thread>

/// @brief Test suite fixture.
class BtInitializeDeinitialize : public ::testing::Test
{
public:
    // data members
    static const std::string name;

protected:
    /// @brief Run once before first test case in suite.
    static void
    SetUpTestCase() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData(name);

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters(name);
    }

    /// @brief Run once after last test case in suite.
    static void
    TearDownTestCase() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData(name);
    }
};

// define data member
const std::string BtInitializeDeinitialize::name = "BtInitializeDeinitialize";

/// @brief Initialize(...) will read manifest
TEST_F(BtInitializeDeinitialize, S1_InitializeReadsManifest)
{
    using namespace std::chrono_literals;
    using tests::MemoryHelper;
    using tests::MemoryMapping;

    constexpr auto rootFolderEnvName = "ECUCFG_ENV_VAR_ROOTFOLDER";
    constexpr auto manifestBinaryName = "str_btinitializedeinitialize__SWCL_1_flatcfg.bin";

    // Skip test on Linux only
#if defined(__linux__)
    GTEST_SKIP() << "Test is disabled on Linux due to Problem WI #41142 "
                    "(Last file access time does not appear to be modified even though file should be accessed)";
#endif

    // Read environment variable containing manifest directory
    std::string manifestPath;
    {
        const char* manifestDir = getenv(rootFolderEnvName);
        ASSERT_NE(nullptr, manifestDir);
        manifestPath = manifestDir;
        ASSERT_FALSE(manifestPath.empty());
    }

    // Append manifest file name to path
    if (manifestPath.back() != '/')
    {
        manifestPath += '/';
    }
    manifestPath += manifestBinaryName;

    // Get file's last access time
    time_t atime;
    {
        struct stat st;
        ASSERT_EQ(0, stat(manifestPath.c_str(), &st));
        atime = st.st_atime;
    }

    // sleep 1s between each file access to ensure st_atime has been incremented
    std::this_thread::sleep_for(1s);

    // Read manifest file contents
    ASSERT_TRUE(Filesystem::PathExists(manifestPath));
    std::string contents = Filesystem::ReadFromFile(manifestPath);
    ara::core::Span<const char> contents_span { contents.c_str(), contents.size() };
    ASSERT_FALSE(contents.empty());

    // pre-initialize scope
    {
        SCOPED_TRACE("After reading file, before calling ara::core::Initialize()");

        // Check file's last access time has progressed
        struct stat st;
        ASSERT_EQ(0, stat(manifestPath.c_str(), &st));
        EXPECT_GT(st.st_atime, atime);
        atime = st.st_atime;

        // Check file contents exists in memory only once
        std::multimap<MemoryMapping, ara::core::Span<const char>> mm;
        ASSERT_TRUE(MemoryHelper::UnsafeSearchMemory(contents_span, mm));
        EXPECT_EQ(1U, mm.size());
    }

    // sleep 1s between each file access to ensure st_atime has been incremented
    std::this_thread::sleep_for(1s);

    // Call Initialize() (which should read the manifest file)
    std::atomic_signal_fence(std::memory_order_acq_rel);  // prevent reordering
    ASSERT_RESULT_SUCCESS(ara::core::Initialize());

    // post-initialize scope
    {
        SCOPED_TRACE("After calling ara::core::Initialize()");

        // Check file's last access time has progressed
        struct stat st;
        ASSERT_EQ(0, stat(manifestPath.c_str(), &st));
        EXPECT_GT(st.st_atime, atime);
        atime = st.st_atime;

        // Check file contents now exists in memory twice
        std::multimap<MemoryMapping, ara::core::Span<const char>> mm;
        ASSERT_TRUE(MemoryHelper::UnsafeSearchMemory(contents_span, mm));
        EXPECT_EQ(2U, mm.size());
    }

    // De-Initialize persistency
    ASSERT_RESULT_SUCCESS(ara::core::Deinitialize());
}

/// @brief Generic main for tests, returns 0 if all tests run successfully.
int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}