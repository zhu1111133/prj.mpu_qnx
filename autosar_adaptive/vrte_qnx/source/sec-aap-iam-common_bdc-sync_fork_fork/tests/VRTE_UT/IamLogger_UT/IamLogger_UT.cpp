// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include "IamLogger.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace testing
{
    ///
    /// @defgroup IamLogger_UnitTests
    /// @verbatim embed:rst:leading-slashes
    /// .. test_spec:: CIamLogger_Fixture
    ///     :id: TS_UT_IamLogger
    ///     :status: accepted
    ///     :tests: SC_IAM_GRANT
    ///     :tags:
    ///         test_boundary,
    ///         test_equi_class
    ///
    ///      **Test Scope**
    ///
    ///          This unit test case is to verify functional behavior of IamLogger methods.
    ///
    ///      **Test Design**
    ///
    ///          Google test with dependencies for IamLogger methods.
    ///     .. doxygengroup:: IamLogger_UnitTests_Test_Cases
    ///         :project: sec-aap-iam-common
    /// @endverbatim
    namespace IamLogger_UT
    {
        // Test fixture for IamLogger
        class CIamLogger_Fixture : public ::testing::Test
        {
        public:
        protected:
            CIamLogger_Fixture()
            {
            }
            void SetUp() override
            {
            }

            void TearDown() override
            {
                // Clean up any objects or variables after the tests
            }
            ~CIamLogger_Fixture() = default;

            // Define any helper functions or member variables for the tests
        };

        /// @addtogroup IamLogger_UnitTests_Test_Cases
        /// @verbatim embed:rst:leading-slashes
        ///
        /// **Test Case:**
        /// Test case for function Filename
        /// Check if Filename functions returns valid filename when filepath is passed.
        ///
        /// **Expected Result:**
        /// 1.Filename returns valid ptr
        /// @endverbatim
        TEST_F(CIamLogger_Fixture, Filename)
        {
            std::string filepath{"/foo/bar/baz"};
            const char *filename;
            filename = api::utils::Filename(filepath);
            ASSERT_EQ((std::string)filename, "bar/baz"); // Check if Filename returns valid ptr.
            filepath.assign("foo/");
            filename = api::utils::Filename(filepath);
            ASSERT_EQ((std::string)filename, ""); // Check if Filename returns valid ptr.
            filepath.assign("foo");
            filename = api::utils::Filename(filepath);
            ASSERT_EQ((std::string)filename, "foo"); // Check if Filename returns valid ptr.
        }

        /// @addtogroup IamLogger_UnitTests_Test_Cases
        /// @verbatim embed:rst:leading-slashes
        ///
        /// **Test Case:**
        /// Test case for function GetLogger
        /// Check if GetLogger functions returns valid static Logger object.
        ///
        /// **Expected Result:**
        /// 1.GetLogger returns valid static Logger object
        /// @endverbatim
        TEST_F(CIamLogger_Fixture, GetLogger)
        {
            ara::log::Logger &logptr = ara::iam::GetLogger();
            ASSERT_NE(&logptr, nullptr); // Check if GetLogger returns valid ptr.
        }

        // Run the tests
        int main(int argc, char **argv)
        {
            ::testing::InitGoogleTest(&argc, argv);
            return RUN_ALL_TESTS();
        }

    } // namespace IamLogger_UT

} // namespace testing
