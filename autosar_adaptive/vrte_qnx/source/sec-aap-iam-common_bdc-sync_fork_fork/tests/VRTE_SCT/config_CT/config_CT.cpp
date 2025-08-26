// @copyright (c) 2024 ETAS GmbH . All rights reserved.
#include <gtest/gtest.h>
#define private public
#include "IamFlatcfgReader.hpp"
#undef private
#include "MockGrantStorePIPC.hpp"
#include "MockGrantStoreSomeIP.hpp"
#include "Mockflatcfg.hpp"
#include "ara/core/core_error_domain.h"

IAMFlatBufferMock *IAMFlatBufferMock::IAMFlatBufferMockPtr = nullptr;

namespace testing
{
  /// @defgroup Configuration_CT
  /// @verbatim embed:rst:leading-slashes
  /// .. test_spec:: CConfigCT_Fixture
  ///     :id: TS_COMPONENT_Config
  ///     :status: accepted
  ///     :tests: SC_IAM_CONFIG
  ///     :tags:
  ///         test_boundary,
  ///         test_equi_class
  ///
  ///      **Test Scope**
  ///
  ///          This component test case is to verify functional behavior of Config Software componenet
  ///
  ///      **Test Design**
  ///
  ///          Google test with mocked and stubbed  depdencies for fltacfg class
  ///     .. doxygengroup:: Configuration_CT_Test_Cases
  ///         :project: sec-aap-iam-common
  /// @endverbatim

  namespace Config_CT
  {

    // Test fixture for the IamFlatcfgReader class
    class CConfigCT_Fixture : public ::testing::Test
    {
    public:
      ara::core::Vector<ara::core::String> m_list;
      std::shared_ptr<int> m_ptr;
      IAMFlatBuffer::IAMEcuCfg m_iamEcuCfg;
      IAMFlatBufferMock *m_pflatBuffferMock;

      IAMFlatBuffer::EIamModuleInstantiation m_iamModuleInstantiation[2];
      flatbuffers::Vector<IAMFlatBuffer::EIamModuleInstantiation> m_vectorModuleInstantiation;

    protected:
      CConfigCT_Fixture()
      {
      }
      void SetUp() override
      {
        mockFlatCfgPtr = new MockFlatCfg();
        m_pflatBuffferMock = new IAMFlatBufferMock();

        // Initalize
        m_list.clear();
        m_list.push_back("000");
        m_ptr = std::make_shared<int>(100);

        m_vectorModuleInstantiation.clear();
        m_vectorModuleInstantiation.push_back(&m_iamModuleInstantiation[0]);
        m_vectorModuleInstantiation.push_back(&m_iamModuleInstantiation[1]);

        ON_CALL(*mockFlatCfgPtr, getSwClusterList())
            .WillByDefault(
                Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(m_list)));
        ON_CALL(*mockFlatCfgPtr, load(_))
            .WillByDefault(
                Return(ara::core::Result<std::shared_ptr<void>>::FromValue(move(m_ptr))));
        ON_CALL(*m_pflatBuffferMock, GetIAMEcuCfg(_)).WillByDefault(Return(&m_iamEcuCfg));
        ON_CALL(*m_pflatBuffferMock, IAMModuleInstantiation())
            .WillByDefault(Return(&m_vectorModuleInstantiation));
      }

      void TearDown() override
      {
        // Clean up any objects or variables after the tests
      }
      ~CConfigCT_Fixture()
      {
        delete mockFlatCfgPtr;
        delete m_pflatBuffferMock;
      }
    };

    /// @addtogroup Configuration_CT_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for ReadEcuCfgConfig
    /// Check if the reading of values from configuration is success
    ///
    /// **Expected Result:**
    /// Returns true
    /// @endverbatim

    TEST_F(CConfigCT_Fixture, ReadEcuCfgConfig_Success)
    {
      auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
      auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();
      ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(PIPC_store, SomeIP_store);
      IAMFlatBuffer::EProcess process1[1];
      flatbuffers::Vector<IAMFlatBuffer::EProcess> processvector;
      processvector.clear();
      processvector.push_back(&process1[0]);

      IAMFlatBuffer::ECustomNodeForGrantedUserDefinedCom customNodeForGrantedUserDefinedCom[1];
      flatbuffers::Vector<IAMFlatBuffer::ECustomNodeForGrantedUserDefinedCom> customNodeForGrantedUserDefinedComvector;
      customNodeForGrantedUserDefinedComvector.clear();
      customNodeForGrantedUserDefinedComvector.push_back(&customNodeForGrantedUserDefinedCom[0]);

      EXPECT_CALL(*m_pflatBuffferMock, process()).WillRepeatedly(Return(&processvector));
      EXPECT_CALL(*m_pflatBuffferMock, comUserDefinedGrantCont()).WillRepeatedly(Return(&customNodeForGrantedUserDefinedComvector));
      EXPECT_CALL(*m_pflatBuffferMock, uid()).WillRepeatedly(Return(10));
      EXPECT_CALL(*m_pflatBuffferMock, serviceID()).WillRepeatedly(Return(5));
      EXPECT_CALL(*m_pflatBuffferMock, instanceID()).WillRepeatedly(Return(6));
      EXPECT_CALL(*m_pflatBuffferMock, comOperationID()).WillRepeatedly(Return(20));
      flatbuffers::String operationType("Offer");
      EXPECT_CALL(*m_pflatBuffferMock, comOperationType()).WillRepeatedly(Return(&operationType));
      // Create an instance of the ConfigReader class
      ASSERT_TRUE(iamFlatcfgReaderobj.ReadEcuCfgConfig());
    }

    /// @addtogroup Configuration_CT_Test_Cases
    /// @verbatim embed:rst:leading-slashes
    ///
    /// **Test Case:**
    /// Test case for Local Access control enabled
    ///
    /// **Expected Result:**
    /// Local Access control is disabled on initilisation and later enabled
    /// @endverbatim

    TEST_F(CConfigCT_Fixture, CheckLocalAccessCtrlEnabled)
    {
      auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
      auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();

      ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class
      ASSERT_FALSE(iamFlatcfgReaderobj.IslocalComAccessControlEnabled());
      ASSERT_FALSE(iamFlatcfgReaderobj.IsRemoteComAccessControlEnabled());

      iamFlatcfgReaderobj.m_isLocalAccessControlEnabled = true;
      iamFlatcfgReaderobj.m_isRemoteAccessControlEnabled = true;

      ASSERT_TRUE(iamFlatcfgReaderobj.IslocalComAccessControlEnabled());
      ASSERT_TRUE(iamFlatcfgReaderobj.IsRemoteComAccessControlEnabled());
    }

    // Run the tests
    int main(int argc, char **argv)
    {
      ::testing::InitGoogleTest(&argc, argv);
      return RUN_ALL_TESTS();
    }
  }
}