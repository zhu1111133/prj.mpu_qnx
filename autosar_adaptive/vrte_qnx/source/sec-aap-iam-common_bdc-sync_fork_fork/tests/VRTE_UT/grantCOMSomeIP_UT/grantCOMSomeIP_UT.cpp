// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#define private public
#include "grantCOMPSomeIP.hpp" // Include the header file for the grantCOMSomeIP class
#undef private

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace testing
{
  ///
  /// @defgroup grantCOMSomeIP_UnitTests
  /// @verbatim embed:rst:leading-slashes
  /// .. test_spec:: CgrantCOMSomeIP_Fixture
  ///     :id: TS_UT_grantCOMSomeIP
  ///     :status: accepted
  ///     :tests: SC_IAM_GRANT_REQUEST
  ///     :tags:
  ///         test_boundary,
  ///         test_equi_class
  ///
  ///      **Test Scope**
  ///
  ///          This unit test case is to verify functional behavior of grantCOMSomeIP class.
  ///
  ///      **Test Design**
  ///
  ///          Google test with dependencies for grantCOMSomeIP class.
  ///     .. doxygengroup:: grantCOMSomeIP_UnitTests_Test_Cases
  ///         :project: sec-aap-iam-common
  /// @endverbatim
  namespace grantCOMSomeIP_UT
  {
    // Test fixture for grantCOMSomeIP class
    class CgrantCOMSomeIP_Fixture : public ::testing::Test
    {
    public:
    protected:
      CgrantCOMSomeIP_Fixture()
      {
      }
      void SetUp() override
      {
      }

      void TearDown() override
      {
        // Clean up any objects or variables after the tests
      }
      ~CgrantCOMSomeIP_Fixture() = default;

      // Define any helper functions or member variables for the tests
    };

    /// @addtogroup grantCOMSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for below interfaces of grantCOMSomeIP class
    /// 1.getGrant
    /// Check if the getGrant() returns the Grant Object
    ///
    /// **Expected Result:**
    /// getGrant().getSubject() and getGrant().getObject() shall return valid subject and object
    /// @endverbatim

    TEST_F(CgrantCOMSomeIP_Fixture, getGrant)
    {
      std::string subject{"127.0.0.1"};
      ara::iam::grant::GrantReqCOMObject<uint64_t, uint64_t, uint64_t> object{101, 201, 0, ara::iam::grant::Operations::offerService};
      ara::iam::grant::GrantSomeIP objGrantSomeIP("127.0.0.1", 101, 201, 0, ara::iam::grant::Operations::offerService); // Create an instance of the grantCOMSomeIP class

      // Check that the getGrant() returns valid subject and object
      ASSERT_EQ(objGrantSomeIP.getGrant().getSubject(), subject);
      ASSERT_EQ(objGrantSomeIP.getGrant().getObject(), object);
    }

    /// @addtogroup grantCOMSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Copy constructor
    /// Check if the m_grantSomeIP is copied properly
    ///
    /// **Expected Result:**
    /// m_grantSomeIP is initialised properly
    /// @endverbatim

    TEST_F(CgrantCOMSomeIP_Fixture, CheckCopyConsturctor)
    {
      std::string subject{"127.0.0.1"};
      ara::iam::grant::GrantReqCOMObject<uint64_t, uint64_t, uint64_t> object{101, 201, 0, ara::iam::grant::Operations::offerService};
      ara::iam::grant::GrantSomeIP objGrantSomeIP("127.0.0.1", 101, 201, 0, ara::iam::grant::Operations::offerService); // Create an instance of the grantCOMSomeIP class

      // Check that the getGrant() returns valid subject and object
      ASSERT_EQ(objGrantSomeIP.getGrant().getSubject(), subject);
      ASSERT_EQ(objGrantSomeIP.getGrant().getObject(), object);

      ara::iam::grant::GrantSomeIP objGrantSomeIPCopy(objGrantSomeIP); // Create an copy instance of the grantCOMSomeIP class
      // Check that the getGrant() returns valid subject and object
      ASSERT_EQ(objGrantSomeIPCopy.getGrant().getSubject(), subject);
      ASSERT_EQ(objGrantSomeIPCopy.getGrant().getObject(), object);
    }

    /// @addtogroup grantCOMSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Move Copy constructor
    /// Check if the m_grantSomeIP is copied properly
    ///
    /// **Expected Result:**
    /// Check if the m_grantSomeIP are initialised properly
    /// @endverbatim

    TEST_F(CgrantCOMSomeIP_Fixture, CheckMoveCopyConsturctor)
    {
      std::string subject{"127.0.0.1"};
      ara::iam::grant::GrantReqCOMObject<uint64_t, uint64_t, uint64_t> object{101, 201, 0, ara::iam::grant::Operations::offerService};
      ara::iam::grant::GrantSomeIP objGrantSomeIP("127.0.0.1", 101, 201, 0, ara::iam::grant::Operations::offerService); // Create an instance of the grantCOMSomeIP class

      // Check that the getGrant() returns valid subject and object
      ASSERT_EQ(objGrantSomeIP.getGrant().getSubject(), subject);
      ASSERT_EQ(objGrantSomeIP.getGrant().getObject(), object);

      ara::iam::grant::GrantSomeIP objGrantSomeIPMove(std::move(objGrantSomeIP)); // Create an copy instance of the grantCOMSomeIP class
      // Check that the getGrant() returns valid subject and object
      ASSERT_EQ(objGrantSomeIPMove.getGrant().getSubject(), subject);
      ASSERT_EQ(objGrantSomeIPMove.getGrant().getObject(), object);
    }

    /// @addtogroup grantCOMSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Comparison Operator
    /// Check if the two m_grantSomeIP are same or not
    ///
    /// **Expected Result:**
    /// Returns true if m_grantSomeIP comparison is succesfull else false
    /// @endverbatim

    TEST_F(CgrantCOMSomeIP_Fixture, CheckComparisonOperator)
    {
      std::string subject{"127.0.0.1"};
      ara::iam::grant::GrantReqCOMObject<uint64_t, uint64_t, uint64_t> object{101, 201, 0, ara::iam::grant::Operations::offerService};
      ara::iam::grant::GrantSomeIP objGrantSomeIP("127.0.0.1", 101, 201, 0, ara::iam::grant::Operations::offerService); // Create an instance of the grantCOMSomeIP class

      // Check that the getGrant() returns valid subject and object
      ASSERT_EQ(objGrantSomeIP.getGrant().getSubject(), subject);
      ASSERT_EQ(objGrantSomeIP.getGrant().getObject(), object);

      ara::iam::grant::GrantSomeIP objGrantSomeIPComparison("", 0, 0, 0, ara::iam::grant::Operations::offerService); // Create an another instance of the grantCOMSomeIP class
      ASSERT_FALSE(objGrantSomeIPComparison == objGrantSomeIP);
      ara::iam::grant::GrantSomeIP objGrantSomeIPCopy(objGrantSomeIP); // Create an copy instance of the grantCOMSomeIP class
      ASSERT_TRUE(objGrantSomeIPCopy == objGrantSomeIP);
    }

    // Run the tests
    int main(int argc, char **argv)
    {
      ::testing::InitGoogleTest(&argc, argv);
      return RUN_ALL_TESTS();
    }

  } // namespace grantCOMSomeIP_UT

} // namespace testing