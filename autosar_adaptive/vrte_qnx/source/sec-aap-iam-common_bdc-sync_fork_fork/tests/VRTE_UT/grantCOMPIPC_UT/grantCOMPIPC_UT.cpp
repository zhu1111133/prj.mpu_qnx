// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#define private public
#include "grantCOMPIPC.hpp" // Include the header file for the grantCOMPIPC class
#undef private

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace testing
{
  ///
  /// @defgroup grantCOMPIPC_UnitTests
  /// @verbatim embed:rst:leading-slashes
  /// .. test_spec:: CgrantCOMPIPC_Fixture
  ///     :id: TS_UT_grantCOMPIPC
  ///     :status: accepted
  ///     :tests: SC_IAM_GRANT_REQUEST
  ///     :tags:
  ///         test_boundary,
  ///         test_equi_class
  ///
  ///      **Test Scope**
  ///
  ///          This unit test case is to verify functional behavior of grantCOMPIPC class.
  ///
  ///      **Test Design**
  ///
  ///          Google test with dependencies for grantCOMPIPC class.
  ///     .. doxygengroup:: grantCOMPIPC_UnitTests_Test_Cases
  ///         :project: sec-aap-iam-common
  /// @endverbatim
  namespace grantCOMPIPC_UT
  {
    // Test fixture for grantCOMPIPC class
    class CgrantCOMPIPC_Fixture : public ::testing::Test
    {
    public:
    protected:
      CgrantCOMPIPC_Fixture()
      {
      }
      void SetUp() override
      {
      }

      void TearDown() override
      {
        // Clean up any objects or variables after the tests
      }
      ~CgrantCOMPIPC_Fixture() = default;

      // Define any helper functions or member variables for the tests
    };

    /// @addtogroup grantCOMPIPC_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Comparison Operator
    /// Check if the two m_grantPIPC are same or not
    ///
    /// **Expected Result:**
    /// Returns true if m_grantPIPC comparison is succesfull else false
    /// @endverbatim

    TEST_F(CgrantCOMPIPC_Fixture, CheckComparisonOperator)
    {
      ara::iam::grant::GrantPIPC objGrantPIPC(122, 101, 201, 0, ara::iam::grant::Operations::offerService); // Create an instance of the grantCOMPIPC class

      // Check that the  pointer is not null
      ASSERT_NE(&objGrantPIPC.getGrant(), nullptr);

      ara::iam::grant::GrantPIPC objGrantPIPCComparison(0, 0, 0, 0, ara::iam::grant::Operations::offerService); // Create an another instance of the grantCOMPIPC class
      ASSERT_FALSE(objGrantPIPCComparison == objGrantPIPC);                                                     // Check both grants are different
      ASSERT_FALSE(objGrantPIPCComparison.m_grantPIPC.getObject() == objGrantPIPC.m_grantPIPC.getObject());     // Check both objects are different
      ara::iam::grant::GrantPIPC objGrantPIPCCopy(objGrantPIPC);                                                // Create an copy instance of the grantCOMPIPC class
      ASSERT_TRUE(objGrantPIPCCopy == objGrantPIPC);                                                            // Check both grants are same
      ASSERT_TRUE(objGrantPIPCCopy.m_grantPIPC.getObject() == objGrantPIPC.m_grantPIPC.getObject());            // Check both objects are same
    }

    /// @addtogroup grantCOMPIPC_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Move Copy constructor
    /// Check if the m_grantPIPC is copied properly
    ///
    /// **Expected Result:**
    /// Check if the m_grantPIPC are initialised properly
    /// @endverbatim

    TEST_F(CgrantCOMPIPC_Fixture, CheckMoveCopyConsturctor)
    {
      ara::iam::grant::GrantReqCOMObject<uint64_t, uint64_t, uint64_t> object{101, 201, 0, ara::iam::grant::Operations::offerService};
      ara::iam::grant::GrantPIPC objGrantPIPC(122, 101, 201, 0, ara::iam::grant::Operations::offerService); // Create an instance of the grantCOMPIPC class

      // Check that the getGrant() returns valid subject and object
      ASSERT_EQ(objGrantPIPC.getGrant().getSubject(), 122);
      ASSERT_EQ(objGrantPIPC.getGrant().getObject(), object);

      ara::iam::grant::GrantPIPC objGrantPIPCMove(std::move(objGrantPIPC)); // Create an copy instance of the grantCOMSomeIP class
      // Check that the getGrant() returns valid subject and object
      ASSERT_EQ(objGrantPIPCMove.getGrant().getSubject(), 122);
      ASSERT_EQ(objGrantPIPCMove.getGrant().getObject(), object);
    }

    // Run the tests
    int main(int argc, char **argv)
    {
      ::testing::InitGoogleTest(&argc, argv);
      return RUN_ALL_TESTS();
    }

  } // namespace grantCOMPIPC_UT

} // namespace testing