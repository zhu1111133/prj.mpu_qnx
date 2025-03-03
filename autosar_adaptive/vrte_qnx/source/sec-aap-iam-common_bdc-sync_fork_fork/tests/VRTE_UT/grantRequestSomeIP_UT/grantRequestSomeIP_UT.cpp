// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#define private public
#include "grantRequestSomeIP.hpp" // Include the header file for the grantRequestSomeIP class
#undef private

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace testing
{
    ///
    /// @defgroup grantRequestSomeIP_UnitTests
    /// @verbatim embed:rst:leading-slashes
    /// .. test_spec:: CgrantRequestSomeIP_Fixture
    ///     :id: TS_UT_grantRequestSomeIP
    ///     :status: accepted
    ///     :tests: SC_IAM_GRANT_REQUEST
    ///     :tags:
    ///         test_boundary,
    ///         test_equi_class
    ///
    ///      **Test Scope**
    ///
    ///          This unit test case is to verify functional behavior of grantRequestSomeIP class.
    ///
    ///      **Test Design**
    ///
    ///          Google test with dependencies for grantRequestSomeIP class.
    ///     .. doxygengroup:: grantRequestSomeIP_UnitTests_Test_Cases
    ///         :project: sec-aap-iam-common
    /// @endverbatim
    namespace grantRequestSomeIP_UT
    {
        // Test fixture for grantRequestSomeIP class
        class CgrantRequestSomeIP_Fixture : public ::testing::Test
        {
        public:
            // Using directly grant store object since, unit under test is dependent on non virtual method of a template class grantstore.
            std::shared_ptr<ara::iam::grantstore::GrantStore<ara::iam::grant::GrantSomeIP>> pGrantStore;

        protected:
            CgrantRequestSomeIP_Fixture()
            {
            }
            void SetUp() override
            {
                // Set up any necessary objects or variables for the tests
                pGrantStore = std::make_shared<ara::iam::grantstore::GrantStore<ara::iam::grant::GrantSomeIP>>();
            }

            void TearDown() override
            {
                // Clean up any objects or variables after the tests
            }
            ~CgrantRequestSomeIP_Fixture() = default;

            // Define any helper functions or member variables for the tests
        };
   /// @addtogroupgrantRequestSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Copy constructor
    /// Check if the ara::iam::grantstore::GrantStore, ara::iam::grant::GrantSomeIP and m_isAccessEnabled are copied proeprly
    ///
    /// **Expected Result:**
    /// ara::iam::grantstore::GrantStore ,ara::iam::grant::GrantSomeIP and m_isAccessEnabled are initialised proeprly
    /// @endverbatim

    TEST_F(CgrantRequestSomeIP_Fixture, CheckCopyConsturctor)
    {
      ara::iam::grantrequest::GrantRequestSomeIP objGrantRequestSomeIP(pGrantStore, false); // Create an instance of the GrantRequestSomeIP class

      // Check that the shared pointer is not null
      ASSERT_NE(objGrantRequestSomeIP.m_store, nullptr);
      ASSERT_FALSE(objGrantRequestSomeIP.m_isAccessEnabled);
      objGrantRequestSomeIP.m_isAccessEnabled = true;

      ara::iam::grantrequest::GrantRequestSomeIP objGrantRequestSomeIPCopy(objGrantRequestSomeIP); // Create an copy instance of the grantRequestSomeIP class
      ASSERT_NE(objGrantRequestSomeIPCopy.m_store, nullptr);
      ASSERT_TRUE(objGrantRequestSomeIPCopy.m_isAccessEnabled);
    }

    /// @addtogroupgrantRequestSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Move Copy constructor
    /// Check if the ara::iam::grantstore::GrantStore, ara::iam::grant::GrantSomeIP and m_isAccessEnabled are copied proeprly
    ///
    /// **Expected Result:**
    /// Check if the ara::iam::grantstore::GrantStore, ara::iam::grant::GrantSomeIP and m_isAccessEnabled are initialised proeprly
    /// @endverbatim

    TEST_F(CgrantRequestSomeIP_Fixture, CheckMoveCopyConsturctor)
    {
      ara::iam::grantrequest::GrantRequestSomeIP objGrantRequestSomeIP(pGrantStore, false); // Create an instance of the GrantRequestSomeIP class

      // Check that the shared pointer is not null
      ASSERT_NE(objGrantRequestSomeIP.m_store, nullptr);
      ASSERT_FALSE(objGrantRequestSomeIP.m_isAccessEnabled);
      objGrantRequestSomeIP.m_isAccessEnabled = true;

      ara::iam::grantrequest::GrantRequestSomeIP objGrantRequestSomeIPMove(std::move(objGrantRequestSomeIP)); // Create an copy instance of the GrantRequestSomeIP class
      ASSERT_NE(objGrantRequestSomeIPMove.m_store, nullptr);
      ASSERT_TRUE(objGrantRequestSomeIPMove.m_isAccessEnabled);
    }

    /// @addtogroupgrantRequestSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Assigmnet constructor
    /// Check if the ara::iam::grantstore::GrantStore, ara::iam::grant::GrantSomeIP and m_isAccessEnabled are assigned proeprly
    ///
    /// **Expected Result:**
    /// ara::iam::grantstore::GrantStore, ara::iam::grant::GrantSomeIP and m_isAccessEnabled are assigned proeprly
    /// @endverbatim

    TEST_F(CgrantRequestSomeIP_Fixture, CheckAssignmnetOperator)
    {
      ara::iam::grantrequest::GrantRequestSomeIP objGrantRequestSomeIP(pGrantStore, false); // Create an instance of the grantRequestSomeIP class

      // Check that the shared pointer is not null
      ASSERT_NE(objGrantRequestSomeIP.m_store, nullptr);
      ASSERT_FALSE(objGrantRequestSomeIP.m_isAccessEnabled);
      objGrantRequestSomeIP.m_isAccessEnabled = true;

      ara::iam::grantrequest::GrantRequestSomeIP objGrantRequestSomeIPCopy(nullptr, false); // Create an copy instance of the grantRequestSomeIP class
      objGrantRequestSomeIPCopy = objGrantRequestSomeIP;                                    // Create an copy instance of the grantRequestSomeIP class
      ASSERT_NE(objGrantRequestSomeIPCopy.m_store, nullptr);
    }

    /// @addtogroupgrantRequestSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Assigmnet constructor for same object reference
    /// Check if the ara::iam::grantstore::GrantStore, ara::iam::grant::GrantSomeIP and m_isAccessEnabled are assigned proeprly
    ///
    /// **Expected Result:**
    /// ara::iam::grantstore::GrantStore, ara::iam::grant::GrantSomeIP and m_isAccessEnabled are assigned proeprly
    /// @endverbatim

    TEST_F(CgrantRequestSomeIP_Fixture, CheckAssignmnetOperatorSameObject)
    {
      ara::iam::grantrequest::GrantRequestSomeIP objGrantRequestSomeIP(pGrantStore, false); // Create an instance of the grantRequestSomeIP class

      // Check that the shared pointer is not null
      ASSERT_NE(objGrantRequestSomeIP.m_store, nullptr);
      ASSERT_FALSE(objGrantRequestSomeIP.m_isAccessEnabled);
      objGrantRequestSomeIP.m_isAccessEnabled = true;

      objGrantRequestSomeIP = objGrantRequestSomeIP; // Same instance of the grantRequestSomeIP class is assigned
      ASSERT_NE(objGrantRequestSomeIP.m_store, nullptr);
    }

    /// @addtogroupgrantRequestSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for move Assigmnet constructor
    /// Check if the SomeIPStore ,SomeIPStore and ConfigReader are moved proeprly
    ///
    /// **Expected Result:**
    /// IPCStore, SomeIPStore and ConfigReader are moved proeprly
    /// @endverbatim

    TEST_F(CgrantRequestSomeIP_Fixture, CheckMoveAssignmnetOperator)
    {
      ara::iam::grantrequest::GrantRequestSomeIP objGrantRequestSomeIP(pGrantStore, false); // Create an instance of the grantRequestSomeIP class

      // Check that the shared pointer is not null
      ASSERT_NE(objGrantRequestSomeIP.m_store, nullptr);
      ASSERT_FALSE(objGrantRequestSomeIP.m_isAccessEnabled);
      objGrantRequestSomeIP.m_isAccessEnabled = true;

      ara::iam::grantrequest::GrantRequestSomeIP objGrantRequestSomeIPMove(nullptr, false);
      objGrantRequestSomeIPMove = std::move(objGrantRequestSomeIP); // Create an copy instance of the GrantRequestSomeIP class
      ASSERT_NE(objGrantRequestSomeIPMove.m_store, nullptr);
    }

    /// @addtogroupgrantRequestSomeIP_UnitTests_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for move Assigmnet constructor for same object reference
    /// Check if the SomeIPStore ,SomeIPStore and ConfigReader are moved proeprly
    ///
    /// **Expected Result:**
    /// IPCStore, SomeIPStore and ConfigReader are moved proeprly
    /// @endverbatim

    TEST_F(CgrantRequestSomeIP_Fixture, CheckMoveAssignmnetOperatorSameObject)
    {
      ara::iam::grantrequest::GrantRequestSomeIP objGrantRequestSomeIP(pGrantStore, false); // Create an instance of the grantRequestSomeIP class

      // Check that the shared pointer is not null
      ASSERT_NE(objGrantRequestSomeIP.m_store, nullptr);

      ASSERT_FALSE(objGrantRequestSomeIP.m_isAccessEnabled);
      objGrantRequestSomeIP.m_isAccessEnabled = true;

      objGrantRequestSomeIP = std::move(objGrantRequestSomeIP); // Create an copy instance of the same GrantRequestSomeIP class
      ASSERT_NE(objGrantRequestSomeIP.m_store, nullptr);
    }
        /// @addtogroup grantRequestSomeIP_UnitTests_Test_Cases
        /// @verbatim embed:rst:leading-slashes
        ///
        /// **Test Case:**
        /// Test case for below interfaces of grantRequestSomeIP class
        /// 1.IsGrantExist
        /// Check if grant exists true when remote Access Control is Disabled.
        ///
        /// **Expected Result:**
        /// 1.IsGrantExists returns true when isAccessEnabled is false
        /// @endverbatim
        TEST_F(CgrantRequestSomeIP_Fixture, IsGrantedOfferService_AccessControlDisabled)
        {
            std::unique_ptr<ara::iam::grantrequest::GrantRequestSomeIP> objGrantRequestSomeIP = std::make_unique<ara::iam::grantrequest::GrantRequestSomeIP>(pGrantStore, false); // Create an instance of the GrantRequestSomeIP class
            ASSERT_TRUE(objGrantRequestSomeIP->IsGrantedOfferService(static_cast<std::string>("127.1.0.0"), static_cast<uint64_t>(101), static_cast<uint64_t>(201)));             // Check if IsGrantExist returns true when remote Access Control is disabled.
        }

        /// @addtogroup grantRequestSomeIP_UnitTests_Test_Cases
        /// @verbatim embed:rst:leading-slashes
        ///
        /// **Test Case:**
        /// Test case for below interfaces of grantRequestSomeIP class
        /// 1.IsGrantExist
        /// Check if grant exists false when remote Access Control is Enabled and Grant does not exists.
        ///
        /// **Expected Result:**
        /// 1.IsGrantExists returns false when isAccessEnabled is true and Grant does not exists
        /// @endverbatim
        TEST_F(CgrantRequestSomeIP_Fixture, IsGrantedOfferService_isAccessEnabledFalse_GrantDoesnotExist)
        {
            std::unique_ptr<ara::iam::grantrequest::GrantRequestSomeIP> objGrantRequestSomeIP = std::make_unique<ara::iam::grantrequest::GrantRequestSomeIP>(pGrantStore, true); // Create an instance of the GrantRequestSomeIP class
            ASSERT_FALSE(objGrantRequestSomeIP->IsGrantedOfferService(static_cast<std::string>("127.1.0.0"), static_cast<uint64_t>(101), static_cast<uint64_t>(201)));           // Check if IsGrantExist returns false when remote Access Control is True and grant does not exists.
        }

        /// @addtogroup grantRequestSomeIP_UnitTests_Test_Cases
        /// @verbatim embed:rst:leading-slashes
        ///
        /// **Test Case:**
        /// Test case for below interfaces of grantRequestSomeIP class
        /// 1.IsGrantExist
        /// Check if OfferServicegrant exists true when remote Access Control is Enabled and Grant exists.
        ///
        /// **Expected Result:**
        /// 1.IsGrantExists returns true when isAccessEnabled is true and Grant exists
        /// @endverbatim
        TEST_F(CgrantRequestSomeIP_Fixture, IsGrantedOfferService_isAccessEnabledFalse_GrantExists)
        {
            // Create a grant
            ara::iam::grant::GrantSomeIP grant("127.1.0.0", 101, 201, 0x01, ara::iam::grant::Operations::offerService);
            // Inject the grant into the store
            pGrantStore->InjectGrant(grant);
            std::unique_ptr<ara::iam::grantrequest::GrantRequestSomeIP> objGrantRequestSomeIP = std::make_unique<ara::iam::grantrequest::GrantRequestSomeIP>(pGrantStore, true); // Create an instance of the GrantRequestSomeIP class
            ASSERT_TRUE(objGrantRequestSomeIP->IsGrantedOfferService(static_cast<std::string>("127.1.0.0"), static_cast<uint64_t>(101), static_cast<uint64_t>(201)));            // Check if IsGrantExist returns true when remote Access Control is True and grant exists.
        }

        /// @addtogroup grantRequestSomeIP_UnitTests_Test_Cases
        /// @verbatim embed:rst:leading-slashes
        ///
        /// **Test Case:**
        /// Test case for below interfaces of grantRequestSomeIP class
        /// 1.IsGrantExist
        /// Check if FindService grant exists true when remote Access Control is Enabled and Grant exists.
        ///
        /// **Expected Result:**
        /// 1.IsGrantExists returns true when isAccessEnabled is true and Grant exists
        /// @endverbatim
        TEST_F(CgrantRequestSomeIP_Fixture, IsGrantedFindService_isAccessEnabledFalse_GrantExists)
        {
            // Create a grant
            ara::iam::grant::GrantSomeIP grant("127.1.0.0", 101, 201, 0x02, ara::iam::grant::Operations::findService);
            // Inject the grant into the store
            pGrantStore->InjectGrant(grant);
            std::unique_ptr<ara::iam::grantrequest::GrantRequestSomeIP> objGrantRequestSomeIP = std::make_unique<ara::iam::grantrequest::GrantRequestSomeIP>(pGrantStore, true); // Create an instance of the GrantRequestSomeIP class
            ASSERT_TRUE(objGrantRequestSomeIP->IsGrantedFindService(static_cast<std::string>("127.1.0.0"), static_cast<uint64_t>(101), static_cast<uint64_t>(201)));             // Check if IsGrantExist returns true when remote Access Control is True and grant exists.
        }

        /// @addtogroup grantRequestSomeIP_UnitTests_Test_Cases
        /// @verbatim embed:rst:leading-slashes
        ///
        /// **Test Case:**
        /// Test case for below interfaces of grantRequestSomeIP class
        /// 1.IsGrantExist
        /// Check if  Method/Event/Field grant exists true when remote Access Control is Enabled and Grant exists.
        ///
        /// **Expected Result:**
        /// 1.IsGrantExists returns true when isAccessEnabled is true and Grant exists
        /// @endverbatim
        TEST_F(CgrantRequestSomeIP_Fixture, IsGrantedRequiredComponent_isAccessEnabled_GrantExists)
        {
            // Create a grant
            ara::iam::grant::GrantSomeIP grant("127.1.0.0", 101, 201, 0x03, ara::iam::grant::Operations::MethodEventField);
            // Inject the grant into the store
            pGrantStore->InjectGrant(grant);
            std::unique_ptr<ara::iam::grantrequest::GrantRequestSomeIP> objGrantRequestSomeIP = std::make_unique<ara::iam::grantrequest::GrantRequestSomeIP>(pGrantStore, true);                     // Create an instance of the GrantRequestSomeIP class
            ASSERT_TRUE(objGrantRequestSomeIP->IsGrantedRequiredComponent(static_cast<std::string>("127.1.0.0"), static_cast<uint64_t>(101), static_cast<uint64_t>(201), static_cast<uint64_t>(3))); // Check if IsGrantExist returns true when remote Access Control is True and grant exists.
        }

        // Run the tests
        int main(int argc, char **argv)
        {
            ::testing::InitGoogleTest(&argc, argv);
            return RUN_ALL_TESTS();
        }

    } // namespace grantRequestSomeIP_UT

} // namespace testing
