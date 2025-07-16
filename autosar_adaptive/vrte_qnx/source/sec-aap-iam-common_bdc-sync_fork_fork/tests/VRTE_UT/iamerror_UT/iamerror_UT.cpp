// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include <gtest/gtest.h>
#include "iam_error.h" // Include the header file for the Iam class

namespace testing
{
  ///
  /// @defgroup IamError_UnitTests
  /// @verbatim embed:rst:leading-slashes
  /// .. test_spec:: CIamError_Fixture
  ///     :id: TS_UT_IAMerror
  ///     :status: accepted
  ///     :tags:
  ///         test_boundary,
  ///         test_equi_class
  ///
  ///      **Test Scope**
  ///
  ///          This unit test case is to verify functional behavior of IamError class.
  ///
  ///      **Test Design**
  ///
  ///          Google test with mocked and stubbed  depdencies for iam class.
  ///     .. doxygengroup:: IamError_UnitTests_Test_Cases
  ///         :project: sec-aap-iam-common
  /// @endverbatim

  namespace iamError_UT
  {

    // Test fixture for the Iam class
    class CIamError_Fixture : public ::testing::Test
    {
    public:
    protected:
      ara::iam::IamErrorDomain errorDomain;
      CIamError_Fixture()
      {
      }
      void SetUp() override
      {
        // Set up any necessary objects or variables for the tests
      }

      void TearDown() override
      {
        // Clean up any objects or variables after the tests
      }
      ~CIamError_Fixture()
      {
      }

      // Define any helper functions or member variables for the tests
    };

    /// @addtogroup IamError_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    ///  Test that the domain name is correct
    ///
    /// **Expected Result:**
    /// Iam Domain is returned
    /// @endverbatim

    TEST_F(CIamError_Fixture, DomainNameIsCorrect)
    {
      EXPECT_STREQ("Iam", errorDomain.Name());
    }

    /// @addtogroup IamError_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    ///  Test that messages are correct for each error code
    ///
    /// **Expected Result:**
    /// Iam Domain is returned
    /// @endverbatim

    TEST_F(CIamError_Fixture, MessagesAreCorrect)
    {
      EXPECT_STREQ("No error!", errorDomain.Message(static_cast<ara::core::ErrorDomain::CodeType>(ara::iam::IamErrc::kNoError)));
      EXPECT_STREQ("Iam Initializaion failed during parsing", errorDomain.Message(static_cast<ara::core::ErrorDomain::CodeType>(ara::iam::IamErrc::KParsingFailure)));
    }

    /// @addtogroup IamError_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test that unknown error codes return a default message
    ///
    /// **Expected Result:**
    /// Iam Domain is returned
    /// @endverbatim

    TEST_F(CIamError_Fixture, UnknownErrorCodeReturnsDefaultMessage)
    {
      EXPECT_STREQ("Unknown error!", errorDomain.Message(static_cast<ara::core::ErrorDomain::CodeType>(999))); // Assuming 999 is not a valid error code
    }

    /// @addtogroup IamError_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test that the exception throwing works as expected
    ///
    /// **Expected Result:**
    /// Iam Domain is returned
    /// @endverbatim
    TEST_F(CIamError_Fixture, ThrowAsExceptionThrowsCorrectException)
    {
      std::cout << "ThrowAsException before" << std::endl;
      ara::core::ErrorCode errorCode(static_cast<ara::core::ErrorDomain::CodeType>(ara::iam::IamErrc::kNoError), errorDomain);
      std::cout << "ThrowAsException after" << std::endl;
      EXPECT_THROW(errorDomain.ThrowAsException(errorCode), ara::iam::IamException);
    }

    // Run the tests
    int main(int argc, char **argv)
    {
      ::testing::InitGoogleTest(&argc, argv);
      return RUN_ALL_TESTS();
    }
  }
}