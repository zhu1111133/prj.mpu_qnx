/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>

#define private public  // Make everything public to get access to it
#include "update_and_install/VersionChecker.h"

#include "tests/mocks/mock_VersionNumber.h"
#include "tests/mocks/mock_logging.h"
#undef private

// File to use to read/write the version number
const ara::core::String testVersionFile = "/tmp/testVersionFile";

const ara::core::String currentExecutableVersion = "1.2.3.4";
const ara::core::String currentSwcVersion = "5.6.7.8";

const ara::core::String storedExecutableVersion = "1.2.3.4";
const ara::core::String storedSwcVersion = "5.6.7.8";

using update_and_install::IVersionChecker;
using update_and_install::make_sharedVersionChecker;
using update_and_install::make_sharedVersionNumber;
using update_and_install::VersionChecker;

using ::testing::_;
using ::testing::InSequence;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

class VersionCheckerTest : public ::testing::Test
{
public:
    static void
    SetUpTestCase()
    {
        mockVersionNumberPtr = std::make_shared<MockVersionNumber>();
        // mock_version_file_handler_ptr = std::make_shared<MockVersionFileHandler>();
    }

    static void
    TearDownTestCase()
    {
        mockVersionNumberPtr.reset();
        // mock_version_file_handler_ptr.reset();
    }

protected:
    void
    TearDown() override
    {
        Mock::VerifyAndClearExpectations((void*)(mockVersionNumberPtr.get()));
        // Mock::VerifyAndClearExpectations((void*)(mock_version_file_handler_ptr.get()));
    }
};

TEST_F(VersionCheckerTest, make_sharedVersionChecker)
{
    auto versionChecker = make_sharedVersionChecker();
    ASSERT_TRUE(versionChecker);
}

TEST_F(VersionCheckerTest, compareVersions_newer)
{
    const ara::core::String currentVersionDisk = "1.2.3.4";

    const ara::core::String currentVersionGiven = "4.3.2.1";

    {
        InSequence dummy;

        EXPECT_CALL(*(mockVersionNumberPtr), mock_make_shared(_)).Times(2);

        EXPECT_CALL(*(mockVersionNumberPtr), mock_isValid()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));

        EXPECT_CALL(*(mockVersionNumberPtr), mock_isLowerThan())  // disk < current -> newer
            .WillOnce(Return(true));
    }

    VersionChecker testVCheck;

    EXPECT_EQ(
        VersionChecker::EComparisonResult::newer, testVCheck.compareVersions(currentVersionGiven, currentVersionDisk));
}

TEST_F(VersionCheckerTest, compareVersions_older)
{
    const ara::core::String currentVersionDisk = "4.3.2.1";

    const ara::core::String currentVersionGiven = "1.2.3.4";

    {
        InSequence dummy;

        EXPECT_CALL(*(mockVersionNumberPtr), mock_make_shared(_)).Times(2);

        EXPECT_CALL(*(mockVersionNumberPtr), mock_isValid()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));

        EXPECT_CALL(*(mockVersionNumberPtr), mock_isLowerThan())  // disk > current -> older
            .WillOnce(Return(false));

        EXPECT_CALL(*(mockVersionNumberPtr), mock_isLowerThan())  // disk > current -> older
            .WillOnce(Return(true));
    }

    VersionChecker testVCheck;

    EXPECT_EQ(
        VersionChecker::EComparisonResult::older, testVCheck.compareVersions(currentVersionGiven, currentVersionDisk));
}

TEST_F(VersionCheckerTest, compareVersions_equal)
{
    const ara::core::String currentVersionDisk = "1.2.3.4";

    const ara::core::String currentVersionGiven = "1.2.3.4";

    {
        InSequence dummy;

        EXPECT_CALL(*(mockVersionNumberPtr), mock_make_shared(_)).Times(2);

        EXPECT_CALL(*(mockVersionNumberPtr), mock_isValid()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));

        EXPECT_CALL(*(mockVersionNumberPtr), mock_isLowerThan())  // disk > current -> older
            .WillOnce(Return(false));

        EXPECT_CALL(*(mockVersionNumberPtr), mock_isLowerThan())  // disk > current -> older
            .WillOnce(Return(false));
    }

    VersionChecker testVCheck;

    EXPECT_EQ(
        VersionChecker::EComparisonResult::equal, testVCheck.compareVersions(currentVersionGiven, currentVersionDisk));
}

TEST_F(VersionCheckerTest, compareVersions_invalid)
{
    const ara::core::String currentVersionDisk = "1.2.3.4";

    const ara::core::String currentVersionGiven = "1.2.3.4";

    {
        InSequence dummy;

        EXPECT_CALL(*(mockVersionNumberPtr), mock_make_shared(_)).Times(2);

        EXPECT_CALL(*(mockVersionNumberPtr), mock_isValid()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));
    }

    VersionChecker testVCheck;

    EXPECT_EQ(VersionChecker::EComparisonResult::invalid,
              testVCheck.compareVersions(currentVersionGiven, currentVersionDisk));
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
