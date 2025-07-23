// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#define private public
#include "grantRequestPIPC.hpp" // Include the header file for the grantRequestPIPC class
#undef private

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace testing
{
  ///
  /// @defgroup grantRequestPIPC_UnitTests
  /// @verbatim embed:rst:leading-slashes
  /// .. test_spec:: CgrantRequestPIPC_Fixture
  ///     :id: TS_UT_grantRequestPIPC
  ///     :status: accepted
  ///     :tests: SC_IAM_GRANT_REQUEST
  ///     :tags:
  ///         test_boundary,
  ///         test_equi_class
  ///
  ///      **Test Scope**
  ///
  ///          This unit test case is to verify functional behavior of grantRequestPIPC class.
  ///
  ///      **Test Design**
  ///
  ///          Google test with dependencies for grantRequestPIPC class.
  ///     .. doxygengroup:: grantRequestPIPC_UnitTests_Test_Cases
  ///         :project: sec-aap-iam-common
  /// @endverbatim
  namespace grantRequestPIPC_UT
  {
    // Test fixture for grantRequestPIPC class
    class CgrantRequestPIPC_Fixture : public ::testing::Test
    {
    public:
      // Using directly grant store object since, unit under test is dependent on non virtual method of a template class grantstore.
      std::shared_ptr<ara::iam::grantstore::GrantStore<ara::iam::grant::GrantPIPC>> pGrantStore;

    protected:
      CgrantRequestPIPC_Fixture()
      {
      }
      void SetUp() override
      {
        // Set up any necessary objects or variables for the tests
        pGrantStore = std::make_shared<ara::iam::grantstore::GrantStore<ara::iam::grant::GrantPIPC>>();
      }

      void TearDown() override
      {
        // Clean up any objects or variables after the tests
      }
      ~CgrantRequestPIPC_Fixture() = default;

      // Define any helper functions or member variables for the tests
    };

    /// @addtogroup grantRequestPIPC_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Copy constructor
    /// Check if the ara::iam::grantstore::GrantStore, ara::iam::grant::GrantPIPC and m_isAccessEnabled are copied proeprly
    ///
    /// **Expected Result:**
    /// ara::iam::grantstore::GrantStore ,ara::iam::grant::GrantPIPC and m_isAccessEnabled are initialised proeprly
    /// @endverbatim

    TEST_F(CgrantRequestPIPC_Fixture, CheckCopyConsturctor)
    {
      ara::iam::grantrequest::GrantRequestPIPC objGrantRequestPIPC(pGrantStore, false); // Create an instance of the GrantRequestPIPC class

      // Check that the shared pointer is not null
      ASSERT_NE(objGrantRequestPIPC.m_store, nullptr);
      ASSERT_FALSE(objGrantRequestPIPC.m_isAccessEnabled);
      objGrantRequestPIPC.m_isAccessEnabled = true;

      ara::iam::grantrequest::GrantRequestPIPC objGrantRequestPIPCCopy(objGrantRequestPIPC); // Create an copy instance of the grantRequestPIPC class
      ASSERT_NE(objGrantRequestPIPCCopy.m_store, nullptr);
      ASSERT_TRUE(objGrantRequestPIPCCopy.m_isAccessEnabled);
    }

    /// @addtogroup grantRequestPIPC_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Move Copy constructor
    /// Check if the ara::iam::grantstore::GrantStore, ara::iam::grant::GrantPIPC and m_isAccessEnabled are copied proeprly
    ///
    /// **Expected Result:**
    /// Check if the ara::iam::grantstore::GrantStore, ara::iam::grant::GrantPIPC and m_isAccessEnabled are initialised proeprly
    /// @endverbatim

    TEST_F(CgrantRequestPIPC_Fixture, CheckMoveCopyConsturctor)
    {
      ara::iam::grantrequest::GrantRequestPIPC objGrantRequestPIPC(pGrantStore, false); // Create an instance of the GrantRequestPIPC class

      // Check that the shared pointer is not null
      ASSERT_NE(objGrantRequestPIPC.m_store, nullptr);
      ASSERT_FALSE(objGrantRequestPIPC.m_isAccessEnabled);
      objGrantRequestPIPC.m_isAccessEnabled = true;

      ara::iam::grantrequest::GrantRequestPIPC objGrantRequestPIPCMove(std::move(objGrantRequestPIPC)); // Create an copy instance of the GrantRequestPIPC class
      ASSERT_NE(objGrantRequestPIPCMove.m_store, nullptr);
      ASSERT_TRUE(objGrantRequestPIPCMove.m_isAccessEnabled);
    }

    /// @addtogroup grantRequestPIPC_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Assigmnet constructor
    /// Check if the ara::iam::grantstore::GrantStore, ara::iam::grant::GrantPIPC and m_isAccessEnabled are assigned proeprly
    ///
    /// **Expected Result:**
    /// ara::iam::grantstore::GrantStore, ara::iam::grant::GrantPIPC and m_isAccessEnabled are assigned proeprly
    /// @endverbatim

    TEST_F(CgrantRequestPIPC_Fixture, CheckAssignmnetOperator)
    {
      ara::iam::grantrequest::GrantRequestPIPC objGrantRequestPIPC(pGrantStore, false); // Create an instance of the grantRequestPIPC class

      // Check that the shared pointer is not null
      ASSERT_NE(objGrantRequestPIPC.m_store, nullptr);
      ASSERT_FALSE(objGrantRequestPIPC.m_isAccessEnabled);
      objGrantRequestPIPC.m_isAccessEnabled = true;

      ara::iam::grantrequest::GrantRequestPIPC objGrantRequestPIPCCopy(nullptr, false); // Create an copy instance of the grantRequestPIPC class
      objGrantRequestPIPCCopy = objGrantRequestPIPC;                                    // Create an copy instance of the grantRequestPIPC class
      ASSERT_NE(objGrantRequestPIPCCopy.m_store, nullptr);
    }

    /// @addtogroup grantRequestPIPC_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Assigmnet constructor for same object reference
    /// Check if the ara::iam::grantstore::GrantStore, ara::iam::grant::GrantPIPC and m_isAccessEnabled are assigned proeprly
    ///
    /// **Expected Result:**
    /// ara::iam::grantstore::GrantStore, ara::iam::grant::GrantPIPC and m_isAccessEnabled are assigned proeprly
    /// @endverbatim

    TEST_F(CgrantRequestPIPC_Fixture, CheckAssignmnetOperatorSameObject)
    {
      ara::iam::grantrequest::GrantRequestPIPC objGrantRequestPIPC(pGrantStore, false); // Create an instance of the grantRequestPIPC class

      // Check that the shared pointer is not null
      ASSERT_NE(objGrantRequestPIPC.m_store, nullptr);
      ASSERT_FALSE(objGrantRequestPIPC.m_isAccessEnabled);
      objGrantRequestPIPC.m_isAccessEnabled = true;

      objGrantRequestPIPC = objGrantRequestPIPC; // Same instance of the grantRequestPIPC class is assigned
      ASSERT_NE(objGrantRequestPIPC.m_store, nullptr);
    }

    /// @addtogroup grantRequestPIPC_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for move Assigmnet constructor
    /// Check if the PIPCStore ,SomeIPStore and ConfigReader are moved proeprly
    ///
    /// **Expected Result:**
    /// IPCStore, SomeIPStore and ConfigReader are moved proeprly
    /// @endverbatim

    TEST_F(CgrantRequestPIPC_Fixture, CheckMoveAssignmnetOperator)
    {
      ara::iam::grantrequest::GrantRequestPIPC objGrantRequestPIPC(pGrantStore, false); // Create an instance of the grantRequestPIPC class

      // Check that the shared pointer is not null
      ASSERT_NE(objGrantRequestPIPC.m_store, nullptr);
      ASSERT_FALSE(objGrantRequestPIPC.m_isAccessEnabled);
      objGrantRequestPIPC.m_isAccessEnabled = true;

      ara::iam::grantrequest::GrantRequestPIPC objGrantRequestPIPCMove(nullptr, false);
      objGrantRequestPIPCMove = std::move(objGrantRequestPIPC); // Create an copy instance of the GrantRequestPIPC class
      ASSERT_NE(objGrantRequestPIPCMove.m_store, nullptr);
    }

    /// @addtogroup grantRequestPIPC_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for move Assigmnet constructor for same object reference
    /// Check if the PIPCStore ,SomeIPStore and ConfigReader are moved proeprly
    ///
    /// **Expected Result:**
    /// IPCStore, SomeIPStore and ConfigReader are moved proeprly
    /// @endverbatim

    TEST_F(CgrantRequestPIPC_Fixture, CheckMoveAssignmnetOperatorSameObject)
    {
      ara::iam::grantrequest::GrantRequestPIPC objGrantRequestPIPC(pGrantStore, false); // Create an instance of the grantRequestPIPC class

      // Check that the shared pointer is not null
      ASSERT_NE(objGrantRequestPIPC.m_store, nullptr);

      ASSERT_FALSE(objGrantRequestPIPC.m_isAccessEnabled);
      objGrantRequestPIPC.m_isAccessEnabled = true;

      objGrantRequestPIPC = std::move(objGrantRequestPIPC); // Create an copy instance of the same GrantRequestPIPC class
      ASSERT_NE(objGrantRequestPIPC.m_store, nullptr);
    }

    /// @addtogroup grantRequestPIPC_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for below interfaces of grantRequestPIPC class
    /// 1.IsGrantExist
    /// Check if grant exists true when local Access Control is Disabled.
    ///
    /// **Expected Result:**
    /// 1.IsGrantExists returns true when isAccessEnabled is false
    /// @endverbatim
    TEST_F(CgrantRequestPIPC_Fixture, IsGrantedOfferService_AccessControlDisabled)
    {
      std::unique_ptr<ara::iam::grantrequest::GrantRequestPIPC> objGrantRequestPIPC = std::make_unique<ara::iam::grantrequest::GrantRequestPIPC>(pGrantStore, false); // Create an instance of the GrantRequestPIPC class
      ASSERT_TRUE(objGrantRequestPIPC->IsGrantedOfferService(static_cast<uint64_t>(122), static_cast<uint64_t>(101), static_cast<uint64_t>(201)));                    // Check if IsGrantExist returns true when local Access Control is Disabled.
    }

    /// @addtogroup grantRequestPIPC_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for below interfaces of grantRequestPIPC class
    /// 1.IsGrantExist
    /// Check if grant exists true when local Access Control is Disabled.
    ///
    /// **Expected Result:**
    /// 1.IsGrantExists returns true when isAccessEnabled is false
    /// @endverbatim
    TEST_F(CgrantRequestPIPC_Fixture, IsGrantedOfferService_AccessControlEnabled_GrantDoesnotExists)
    {
      std::unique_ptr<ara::iam::grantrequest::GrantRequestPIPC> objGrantRequestPIPC = std::make_unique<ara::iam::grantrequest::GrantRequestPIPC>(pGrantStore, true); // Create an instance of the GrantRequestPIPC class
      ASSERT_FALSE(objGrantRequestPIPC->IsGrantedOfferService(static_cast<uint64_t>(122), static_cast<uint64_t>(101), static_cast<uint64_t>(201)));                  // Check if IsGrantExist returns true when local Access Control is Disabled.
    }

    /// @addtogroup grantRequestPIPC_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for below interfaces of grantRequestPIPC class
    /// 1.IsGrantExist
    /// Check if OfferSrevice grant exists true when local Access Control is Enabled and Grant exists.
    ///
    /// **Expected Result:**
    /// 1.IsGrantExists returns true when isAccessEnabled is true and Grant exists
    /// @endverbatim
    TEST_F(CgrantRequestPIPC_Fixture, IsGrantedOfferService_isAccessEnabled_GrantExists)
    {
      // Create a grant
      ara::iam::grant::GrantPIPC grant(122, 101, 201, 0x01, ara::iam::grant::Operations::offerService);
      // Inject the grant into the store
      pGrantStore->InjectGrant(grant);
      std::unique_ptr<ara::iam::grantrequest::GrantRequestPIPC> objGrantRequestPIPC = std::make_unique<ara::iam::grantrequest::GrantRequestPIPC>(pGrantStore, true); // Create an instance of the GrantRequestPIPC class
      ASSERT_TRUE(objGrantRequestPIPC->IsGrantedOfferService(static_cast<uint64_t>(122), static_cast<uint64_t>(101), static_cast<uint64_t>(201)));                   // Check if IsGrantExist returns true when local Access Control is True and grant exists.
    }

    /// @addtogroup grantRequestPIPC_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for below interfaces of grantRequestPIPC class
    /// 1.IsGrantExist
    /// Check if Find Service grant exists true when local Access Control is Enabled and Grant exists.
    ///
    /// **Expected Result:**
    /// 1.IsGrantExists returns true when isAccessEnabled is true and Grant exists
    /// @endverbatim
    TEST_F(CgrantRequestPIPC_Fixture, IsGrantedFindService_isAccessEnabled_GrantExists)
    {
      // Create a grant
      ara::iam::grant::GrantPIPC grant(122, 101, 201, 0x02, ara::iam::grant::Operations::findService);
      // Inject the grant into the store
      pGrantStore->InjectGrant(grant);
      std::unique_ptr<ara::iam::grantrequest::GrantRequestPIPC> objGrantRequestPIPC = std::make_unique<ara::iam::grantrequest::GrantRequestPIPC>(pGrantStore, true); // Create an instance of the GrantRequestPIPC class
      ASSERT_TRUE(objGrantRequestPIPC->IsGrantedFindService(static_cast<uint64_t>(122), static_cast<uint64_t>(101), static_cast<uint64_t>(201)));                    // Check if IsGrantExist returns true when local Access Control is True and grant exists.
    }

    /// @addtogroup grantRequestPIPC_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for below interfaces of grantRequestPIPC class
    /// 1.IsGrantExist
    /// Check if Method/Event/Field grant exists true when local Access Control is Enabled and Grant exists.
    ///
    /// **Expected Result:**
    /// 1.IsGrantExists returns true when isAccessEnabled is true and Grant exists
    /// @endverbatim
    TEST_F(CgrantRequestPIPC_Fixture, IsGrantedRequiredComponent_isAccessEnabled_GrantExists)
    {
      // Create a grant
      ara::iam::grant::GrantPIPC grant(122, 101, 201, 0x04, ara::iam::grant::Operations::MethodEventField);
      // Inject the grant into the store
      pGrantStore->InjectGrant(grant);
      // Create an instance of the GrantRequestPIPC class
      std::unique_ptr<ara::iam::grantrequest::GrantRequestPIPC> objGrantRequestPIPC = std::make_unique<ara::iam::grantrequest::GrantRequestPIPC>(pGrantStore, true);
      // Check if IsGrantExist returns true when local Access Control is True and grant exists.
      ASSERT_TRUE(objGrantRequestPIPC->IsGrantedRequiredComponent(static_cast<uint64_t>(122), static_cast<uint64_t>(101), static_cast<uint64_t>(201), static_cast<uint64_t>(4)));
    }
    // Run the tests
    int main(int argc, char **argv)
    {
      ::testing::InitGoogleTest(&argc, argv);
      return RUN_ALL_TESTS();
    }

  } // namespace grantRequestPIPC_UT

} // namespace testing
