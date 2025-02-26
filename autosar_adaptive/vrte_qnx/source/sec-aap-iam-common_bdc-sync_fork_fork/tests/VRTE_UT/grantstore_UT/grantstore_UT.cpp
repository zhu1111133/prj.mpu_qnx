// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include <gtest/gtest.h>
#include "grantstore.hpp"
#include "grantRequestPIPC.hpp"
namespace testing
{

  ///
  /// @defgroup grantstore_UnitTests
  /// @verbatim embed:rst:leading-slashes
  /// .. test_spec:: CGrantStore_Fixture
  ///     :id: TS_UT_GRANTSTORE
  ///     :status: accepted
  ///     :tests: SC_IAM_GRANT_STORE
  ///     :tags:
  ///         test_boundary,
  ///         test_equi_class
  ///
  ///      **Test Scope**
  ///
  ///          This unit test case is to verify functional behavior of grantstore class.
  ///
  ///      **Test Design**
  ///
  ///          Google test with mocked and stubbed  depdencies for grantstore class.
  ///     .. doxygengroup:: grantstore_UnitTests_Test_Cases
  ///         :project: sec-aap-iam-common
  /// @endverbatim
  namespace grantstore_UT
  {

    // Test fixture for the GrantStore class

    class CGrantStore_Fixture : public ::testing::Test
    {
    protected:
      void SetUp() override
      {
        // Set up any necessary objects or variables for the tests
      }

      void TearDown() override
      {
        // Clean up any objects or variables after the tests
      }

      // Define any helper functions or member variables for the tests
    };

    /// @addtogroup grantstore_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for below interfaces of grantstore class
    /// 1.InjectGrant
    /// 2.ClearStore
    /// 3.IsEmpty
    /// 4.IsGrantExists
    ///
    /// **Expected Result:**
    /// 1.InjectGrant successful
    /// 2.ClearStore  successful
    /// 3.IsEmpty retruns true initiailly and false after Inject of Grant
    /// 4.IsGrantExists returns true
    /// @endverbatim
    // Test case for the InjectGrant() and IsGrantExists() functions
    TEST_F(CGrantStore_Fixture, InjectGrantAndIsGrantExists_SuccessTest)
    {
      ara::iam::grantstore::GrantStore<ara::iam::grant::GrantPIPC> grantStoreObj;

      // Create a grant
      ara::iam::grant::GrantPIPC grant(122, 101, 201, 0, ara::iam::grant::Operations::offerService);

      // Check if the store is empty
      ASSERT_TRUE(grantStoreObj.IsEmpty());

      // Inject the grant into the store
      grantStoreObj.InjectGrant(grant);

      // Check if the store is empty
      ASSERT_FALSE(grantStoreObj.IsEmpty());

      // Check if the grant exists in the store
      ASSERT_TRUE(grantStoreObj.IsGrantExists(grant));

      // Clear the store
      grantStoreObj.ClearStore();

      // Check if the store is empty
      ASSERT_TRUE(grantStoreObj.IsEmpty());
    }

    /// @addtogroup grantstore_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for checking with invalid Grant
    ///
    /// **Expected Result:**
    /// IsGrantExists returns false
    /// @endverbatim
    // Test case for the InjectGrant() and IsGrantExists() functions
    TEST_F(CGrantStore_Fixture, IsGrantExists_FailedTest)
    {
      ara::iam::grantstore::GrantStore<ara::iam::grant::GrantPIPC> grantStoreObj;

      // Create a grant
      ara::iam::grant::GrantPIPC grant(122, 101, 201, 0, ara::iam::grant::Operations::offerService);

      // Create a grant to check existance
      ara::iam::grant::GrantPIPC grantCheck(123, 101, 202, 0, ara::iam::grant::Operations::offerService);

      // Check if the store is empty
      ASSERT_TRUE(grantStoreObj.IsEmpty());

      // Inject the grant into the store
      grantStoreObj.InjectGrant(grant);

      // Check if the grant exists in the store
      ASSERT_FALSE(grantStoreObj.IsGrantExists(grantCheck));
    }

    /// @addtogroup grantstore_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for checking with multiple valid Grant
    ///
    /// **Expected Result:**
    /// IsGrantExists returns true
    /// @endverbatim
    // Test case for the InjectGrant() and IsGrantExists() functions
    TEST_F(CGrantStore_Fixture, IsGrantExists_MultipleGrantExists)
    {
      ara::iam::grantstore::GrantStore<ara::iam::grant::GrantPIPC> grantStoreObj;

      // Create a grant
      ara::iam::grant::GrantPIPC grant1(122, 101, 201, 0, ara::iam::grant::Operations::offerService);

      // Create a grant to check existance
      ara::iam::grant::GrantPIPC grant2(122, 103, 202, 0, ara::iam::grant::Operations::offerService);

      // Create a grant to check existance
      ara::iam::grant::GrantPIPC grant3(122, 103, 202, 1, ara::iam::grant::Operations::offerService);

      // Check if the store is empty
      ASSERT_TRUE(grantStoreObj.IsEmpty());

      // Inject the grant into the store
      grantStoreObj.InjectGrant(grant1);
      grantStoreObj.InjectGrant(grant2);

      // Check if the grant exists in the store
      ASSERT_TRUE(grantStoreObj.IsGrantExists(grant1));
      ASSERT_FALSE(grantStoreObj.IsGrantExists(grant3));
    }

    /// @addtogroup grantstore_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for below interfaces of grantstore class
    /// 1.InjectGrant
    /// 2.IsGrantExists with instance ID ANY
    ///
    /// **Expected Result:**
    /// 1.InjectGrant successful
    /// 2.ClearStore  successful
    /// 3.IsGrantExists returns true
    /// @endverbatim
    // Test case for the InjectGrant() and IsGrantExists() functions

    TEST_F(CGrantStore_Fixture, InjectGrantAndIsGrantExists_FindServiceInstanceANY)
    {
      ara::iam::grantstore::GrantStore<ara::iam::grant::GrantPIPC> grantStoreObj;

      // Create a grant
      ara::iam::grant::GrantPIPC grant(122, 101, 201, 2, ara::iam::grant::Operations::findService);

      // Create a grant with instance ID ANY
      ara::iam::grant::GrantPIPC grant1(122, 101, 0XFF, 2, ara::iam::grant::Operations::findService);

      // Inject the grant into the store
      grantStoreObj.InjectGrant(grant);

      // Check if the grant exists in the store
      ASSERT_TRUE(grantStoreObj.IsGrantExists(grant1));
    }

    /// @addtogroup grantstore_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for below interfaces of grantstore class
    /// 1.InjectGrant
    /// 2.IsGrantExists with instance ID ANY and wrong operation ID
    ///
    /// **Expected Result:**
    /// 1.InjectGrant successful
    /// 2.ClearStore  successful
    /// 3.IsGrantExists returns false
    /// @endverbatim
    // Test case for the InjectGrant() and IsGrantExists() functions

    TEST_F(CGrantStore_Fixture, InjectGrantAndIsGrantExists_FindServiceInstanceANYNotMatchingOperationID)
    {
      ara::iam::grantstore::GrantStore<ara::iam::grant::GrantPIPC> grantStoreObj;

      // Create a grant
      ara::iam::grant::GrantPIPC grant(122, 101, 201, 2, ara::iam::grant::Operations::findService);

      // Create a grant with instance ID ANY
      ara::iam::grant::GrantPIPC grant1(122, 101, 0XFF, 1, ara::iam::grant::Operations::findService);

      // Inject the grant into the store
      grantStoreObj.InjectGrant(grant);

      // Check if the grant exists in the store
      ASSERT_FALSE(grantStoreObj.IsGrantExists(grant1));
    }

    /// @addtogroup grantstore_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for below interfaces of grantstore class
    /// 1.InjectGrant
    /// 2.IsGrantExists with instance ID ANY and wrong service ID
    ///
    /// **Expected Result:**
    /// 1.InjectGrant successful
    /// 2.ClearStore  successful
    /// 3.IsGrantExists returns false
    /// @endverbatim
    // Test case for the InjectGrant() and IsGrantExists() functions

    TEST_F(CGrantStore_Fixture, InjectGrantAndIsGrantExists_FindInstanceANYNotMatchingServiceID)
    {
      ara::iam::grantstore::GrantStore<ara::iam::grant::GrantPIPC> grantStoreObj;

      // Create a grant
      ara::iam::grant::GrantPIPC grant(122, 101, 201, 2, ara::iam::grant::Operations::findService);

      // Create a grant with instance ID ANY
      ara::iam::grant::GrantPIPC grant1(122, 102, 0XFF, 2, ara::iam::grant::Operations::findService);

      // Inject the grant into the store
      grantStoreObj.InjectGrant(grant);

      // Check if the grant exists in the store
      ASSERT_FALSE(grantStoreObj.IsGrantExists(grant1));
    }

    // Run the tests
    int main(int argc, char **argv)
    {
      ::testing::InitGoogleTest(&argc, argv);
      return RUN_ALL_TESTS();
    }
  }
}