/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>

#define private public  // Make everything public to get access to it
#include "persistency/VersionChecker.h"
#include "tests/mocks/persistency/mock_VersionNumber.h"

#include "tests/mocks/mock_logging.h"
#undef private

using persistency::IVersionChecker;
using persistency::make_sharedVersionChecker;
using persistency::make_sharedVersionNumber;
using persistency::VersionChecker;

using ::testing::_;
using ::testing::InSequence;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

class VersionCheckerTest : public ::testing::Test
{
public:
    static void
    SetUpTestSuite()
    {
        mockVersionNumberPtr = std::make_shared<MockVersionNumber>();
    }

    static void
    TearDownTestSuite()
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

namespace vers_check_ut
{

/// @brief Unit Tests of the Version Checker class implementation
///
/// @page VersChckUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: VersChck_UT
///      :id: TS_UT_VERSCHCK
///      :status: accepted
///      :tags: test_interface, test_equi_class, test_boundary
///
///  **Test Goal:**
///
///  Version Checker Framework implementation together with its Functions are
///  tested.
///
///  **Test Overview:**
///  Tests the version checker by trying to create the object.
///  Also checks comparing with a version that is older, newer, the same and
///  invalid.
///
/// @endverbatim
/// @}

TEST_F(VersionCheckerTest, make_sharedVersionChecker)
{
    auto versionChecker = make_sharedVersionChecker();
    ASSERT_TRUE(versionChecker);
}

TEST_F(VersionCheckerTest, compareVersions_newer)
{
    const ara::core::StringView currentVersionDisk = "1.2.3.4";

    const ara::core::StringView currentVersionGiven = "4.3.2.1";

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
    const ara::core::StringView currentVersionDisk = "4.3.2.1";

    const ara::core::StringView currentVersionGiven = "1.2.3.4";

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
    const ara::core::StringView currentVersionDisk = "1.2.3.4";

    const ara::core::StringView currentVersionGiven = "1.2.3.4";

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
    const ara::core::StringView currentVersionDisk = "1.2.3.4";

    const ara::core::StringView currentVersionGiven = "1.2.3.4";

    {
        InSequence dummy;

        EXPECT_CALL(*(mockVersionNumberPtr), mock_make_shared(_)).Times(2);

        EXPECT_CALL(*(mockVersionNumberPtr), mock_isValid()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));
    }

    VersionChecker testVCheck;

    EXPECT_EQ(VersionChecker::EComparisonResult::invalid,
              testVCheck.compareVersions(currentVersionGiven, currentVersionDisk));
}

}  //namespace vers_check_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
