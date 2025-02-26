#include <gtest/gtest.h>
#define private public
#include "grantParserSomeIP.hpp"
#undef private
#include "MockGrantStoreSomeIP.hpp"

namespace testing
{
  /// @defgroup GrantParserSomeIP_UnitTests
  /// @verbatim embed:rst:leading-slashes
  /// .. test_spec:: CGrantParserSomeIP_Fixture
  ///     :id: TS_UT_GrantParserSomeIP
  ///     :status: accepted
  ///     :tests:
  ///     :tags:
  ///         test_boundary,
  ///         test_equi_class
  ///
  ///      **Test Scope**
  ///
  ///          This unit test case is to verify functional behavior of iam class.
  ///
  ///      **Test Design**
  ///
  ///          Google test with mocked and stubbed  depdencies for iam class.
  ///     .. doxygengroup:: GrantParserSomeIP_UnitTests_Test_Cases
  ///         :project: sec-aap-iam-common
  /// @endverbatim

  namespace grantParserSomeIP_UT
  {
    // Test fixture for the GrantParserSomeIP class
    class CGrantParserSomeIP_Fixture : public ::testing::Test
    {
    public:
    protected:
      CGrantParserSomeIP_Fixture()
      {
      }
      void SetUp() override {}

      // Set up any necessary objects or variables for the tests

      void TearDown() override
      {
      }

      // Clean up any objects or variables after the tests

      ~CGrantParserSomeIP_Fixture()
      {
      }
    };

    /// @addtogroup GrantParserSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Testing the Parse function
    /// Parse function defaulted to return true as the implemnetation for SomeIp is not completed
    ///
    /// **Expected Result:**
    ///  Return true
    ///
    /// @endverbatim
    ///
    TEST(CGrantParserSomeIP_Fixture, ParseFunction_Success)
    {

      // Create a mock GrantStore object for testing
      auto mockStore = std::make_shared<MockGrantStoreSomeIP>();

      // Create an instance of the GrantParserSomeIP class
      ara::iam::config::GrantParserSomeIP parser(mockStore);
      IAMFlatBuffer::IAMEcuCfg buffer;
      // Call the parse function and check the return value
      bool result = parser.parse(&buffer);
      EXPECT_TRUE(result);

      IAMFlatBuffer::IAMEcuCfg *nullbuffer = nullptr;
      // Call the parse function and check the return value
      result = parser.parse(nullbuffer);
      EXPECT_TRUE(result);
    }

    /// @addtogroup GrantParserSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for CopyConsturctor
    ///
    /// **Expected Result:**
    /// New object created successfully by copying from another object
    /// @endverbatim
    ///
    TEST(CGrantParserSomeIP_Fixture, CheckCopyConsturctor)
    {
      auto mockStore = std::make_shared<MockGrantStoreSomeIP>();
      ara::iam::config::GrantParserSomeIP parser(mockStore); // Create an instance of the GrantParserSomeIP class

      ara::iam::config::GrantParserSomeIP parserCopy(parser);
      ASSERT_NE(parserCopy.m_SomeIPStore, nullptr); // Create an copy instance of the GrantParserSomeIP class
    }

    /// @addtogroup GrantParserSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for MoveCopyConsturctor
    ///
    /// **Expected Result:**
    /// New object created successfully by moving from another object
    /// @endverbatim
    ///
    TEST(CGrantParserSomeIP_Fixture, CheckMoveCopyConsturctor)
    {
      auto mockStore = std::make_shared<MockGrantStoreSomeIP>();
      ara::iam::config::GrantParserSomeIP parser(mockStore); // Create an instance of the GrantParserSomeIP class

      ara::iam::config::GrantParserSomeIP parserCopy(std::move(parser)); // Create an copy instance of the GrantParserSomeIP class
      ASSERT_NE(parserCopy.m_SomeIPStore, nullptr);
    }

    /// @addtogroup GrantParserSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for AssignmentOperator
    ///
    /// **Expected Result:**
    /// New object created assigned new value successfully from another object
    /// @endverbatim
    ///
    TEST(CGrantParserSomeIP_Fixture, CheckAssignmentOperator)
    {
      auto mockStore = std::make_shared<MockGrantStoreSomeIP>();
      ara::iam::config::GrantParserSomeIP parser(mockStore); // Create an instance of the GrantParserSomeIP class

      ara::iam::config::GrantParserSomeIP parserCopy;
      parserCopy = parser; // Create an copy instance of the GrantParserSomeIP class
      ASSERT_NE(parserCopy.m_SomeIPStore, nullptr);
    }

    /// @addtogroup GrantParserSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for MoveAssignmentOperator
    ///
    /// **Expected Result:**
    /// New object created assigned new value successfully by moving value from another object
    /// @endverbatim
    ///
    TEST(CGrantParserSomeIP_Fixture, CheckMoveAssignmentOperator)
    {
      auto mockStore = std::make_shared<MockGrantStoreSomeIP>();
      ara::iam::config::GrantParserSomeIP parser(mockStore); // Create an instance of the GrantParserSomeIP class

      ara::iam::config::GrantParserSomeIP parserCopy;
      parserCopy = (std::move(parser)); // Create an copy instance of the GrantParserSomeIP class
      ASSERT_NE(parserCopy.m_SomeIPStore, nullptr);
    }
  }
}