// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include <gtest/gtest.h>
#define private public
#include "IamFlatcfgReader.hpp" // Include the header file for the IamFlatcfgReader class
#undef private

#include "MockGrantParserPIPC.hpp"
#include "MockGrantParserSomeIP.hpp"
#include "MockGrantStorePIPC.hpp"
#include "MockGrantStoreSomeIP.hpp"
#include "Mockflatcfg.hpp"
// #include "MockIAMEcuCfg.hpp"
// #include "iam_flatcfg_generated.h"
#include "ara/core/core_error_domain.h"

IAMFlatBufferMock *IAMFlatBufferMock::IAMFlatBufferMockPtr = nullptr;

namespace testing {
///
/// @defgroup IamFlatcfgReader_UnitTests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CIamFlatcfgReader_Fixture
///     :id: TS_UT_IamFlatcfgReader
///     :status: accepted
///     :tests:
///     :tags:
///         test_boundary,
///         test_equi_class
///
///      **Test Scope**
///
///          This unit test case is to verify functional behavior of
///          IamFlatcfgReader class.
///
///      **Test Design**
///
///          Google test with mocked and stubbed  depdencies for iam class.
///     .. doxygengroup:: IamFlatcfgReader_UT_Test_Cases
///         :project: sec-aap-iam-common
/// @endverbatim

namespace IamFlatcfgReader_UT {

// Test fixture for the IamFlatcfgReader class
class CIamFlatcfgReader_Fixture : public ::testing::Test {
public:
  ara::core::Vector<ara::core::String> m_list;
  std::shared_ptr<int> m_ptr;
  IAMFlatBuffer::IAMEcuCfg m_iamEcuCfg;
  IAMFlatBufferMock *m_pflatBuffferMock;
  MockGrantParserPIPC *m_grantParserPIPCMock;
  MockGrantParserSomeIP *m_grantParserSomeIPMock;
  bool m_bool;

  IAMFlatBuffer::EIamModuleInstantiation m_iamModuleInstantiation[2];
  flatbuffers::Vector<IAMFlatBuffer::EIamModuleInstantiation>
      m_vectorModuleInstantiation;
  const std::string envVar {"ECUCFG_ENV_VAR_ROOTFOLDER"};
  const std::string envPath {"/opt/vrte/etc/config/flatcfg"};

protected:
  CIamFlatcfgReader_Fixture() {}
  void SetUp() override {
    mockFlatCfgPtr = new MockFlatCfg();
    m_pflatBuffferMock = new IAMFlatBufferMock();
    m_grantParserPIPCMock = new MockGrantParserPIPC();
    m_grantParserSomeIPMock = new MockGrantParserSomeIP();
    // Set up any necessary objects or variables for the tests

    // Initalize
    m_list.clear();
    m_list.push_back("000");
    m_ptr = std::make_shared<int>(100);

    m_vectorModuleInstantiation.clear();
    m_vectorModuleInstantiation.push_back(&m_iamModuleInstantiation[0]);
    m_vectorModuleInstantiation.push_back(&m_iamModuleInstantiation[1]);

    ON_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillByDefault(Return(
            ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(
                m_list)));
    ON_CALL(*mockFlatCfgPtr, load(_))
        .WillByDefault(Return(
            ara::core::Result<std::shared_ptr<void>>::FromValue(move(m_ptr))));
    ON_CALL(*m_pflatBuffferMock, GetIAMEcuCfg(_))
        .WillByDefault(Return(&m_iamEcuCfg));
    ON_CALL(*m_pflatBuffferMock, IAMModuleInstantiation())
        .WillByDefault(Return(&m_vectorModuleInstantiation));

    ON_CALL(*m_grantParserPIPCMock, parse(_)).WillByDefault(Return(true));
    ON_CALL(*m_grantParserSomeIPMock, parse(_)).WillByDefault(Return(true));

    ON_CALL(*m_pflatBuffferMock, localComAccessControlEnabled())
        .WillByDefault(Return(&m_bool));
    ON_CALL(*m_pflatBuffferMock, remoteAccessControlEnabled())
        .WillByDefault(Return(&m_bool));

    setenv(envVar.c_str(), envPath.c_str(), 1);
  }

  void TearDown() override {
    // Clean up any objects or variables after the tests
  }
  ~CIamFlatcfgReader_Fixture() {
    delete mockFlatCfgPtr;
    delete m_pflatBuffferMock;
    delete m_grantParserPIPCMock;
    delete m_grantParserSomeIPMock;
  }

  // Define any helper functions or member variables for the tests
};

/// @addtogroup IamFlatcfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for constructor
/// Check if the PIPCStore ,SomeIPStore and ConfigReader are initialised
/// properly
///
/// **Expected Result:**
/// IPCStore, SomeIPStore and ConfigReader are initialised properly
/// @endverbatim

TEST_F(CIamFlatcfgReader_Fixture, CheckConsturctor) {
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();

  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(PIPC_store,
                                                         SomeIP_store);
  ASSERT_NE(iamFlatcfgReaderobj.m_grantPIPCParser.m_PIPCStore, nullptr);
  ASSERT_NE(iamFlatcfgReaderobj.m_grantSomeIPParser.m_SomeIPStore,
            nullptr); // Create an instance of the ConfigReader class
}

TEST_F(CIamFlatcfgReader_Fixture, CheckLocalAccessCtrlEnabled) {
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();

  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(
      PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class
  ASSERT_FALSE(iamFlatcfgReaderobj.IslocalComAccessControlEnabled());
  ASSERT_FALSE(iamFlatcfgReaderobj.IsRemoteComAccessControlEnabled());

  iamFlatcfgReaderobj.m_isLocalAccessControlEnabled = true;
  iamFlatcfgReaderobj.m_isRemoteAccessControlEnabled = true;

  ASSERT_TRUE(iamFlatcfgReaderobj.IslocalComAccessControlEnabled());
  ASSERT_TRUE(iamFlatcfgReaderobj.IsRemoteComAccessControlEnabled());
}

/// @addtogroup IamFlatcfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for ReadEcuCfgConfig when environment variable is not set
/// Check if the reading of values from configuration is failure
///
/// **Expected Result:**
/// Returns false
/// @endverbatim

TEST_F(CIamFlatcfgReader_Fixture, ReadEcuCfgConfig_NullEnvironmentVariable) {
  unsetenv("ECUCFG_ENV_VAR_ROOTFOLDER"); // ensure the environment variable is not set
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();
  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(
      PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class
  EXPECT_CALL(*m_pflatBuffferMock, localComAccessControlEnabled())
      .WillRepeatedly(Return(true));
  EXPECT_CALL(*m_pflatBuffferMock, remoteAccessControlEnabled())
      .WillRepeatedly(Return(true));
  ASSERT_FALSE(iamFlatcfgReaderobj.ReadEcuCfgConfig());
  setenv(envVar.c_str(), envPath.c_str(), 1);//ensure the environment variable is again set
}

/// @addtogroup IamFlatcfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for ReadEcuCfgConfig
/// Check if the reading of values from configuration is success
///
/// **Expected Result:**
/// Returns true
/// @endverbatim

TEST_F(CIamFlatcfgReader_Fixture, ReadEcuCfgConfig_Success) {
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();
  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(
      PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class
  EXPECT_CALL(*m_pflatBuffferMock, localComAccessControlEnabled())
      .WillRepeatedly(Return(true));
  EXPECT_CALL(*m_pflatBuffferMock, remoteAccessControlEnabled())
      .WillRepeatedly(Return(true));
  ASSERT_TRUE(iamFlatcfgReaderobj.ReadEcuCfgConfig());
}

/// @addtogroup IamFlatcfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for ReadEcuCfgConfig if getSwClusterList is error
/// Check if the reading of values from configuration fails if getSwClusterList
/// returns InvalidArgument
///
/// **Expected Result:**
/// Returns false
/// @endverbatim

TEST_F(CIamFlatcfgReader_Fixture, ReadEcuCfgConfiglistSwClustersNull) {
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();
  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(
      PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class
  // !listSwClusters
  EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList).WillOnce([]() {
    return ara::core::Result<ara::core::Vector<ara::core::String>>::FromError(
        ara::core::CoreErrc::kInvalidArgument);
  });
  ASSERT_FALSE(iamFlatcfgReaderobj.ReadEcuCfgConfig());
}

/// @addtogroup IamFlatcfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for ReadEcuCfgConfig if getSwClusterList is empty
/// Check if the reading of values from configuration fails if getSwClusterList
/// is empty
///
/// **Expected Result:**
/// Returns false
/// @endverbatim

TEST_F(CIamFlatcfgReader_Fixture, ReadEcuCfgConfiglistSwClustersValueEmpty) {
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();
  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(
      PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class
  // listSwClusters.Value().empty()
  std::cout << "listSwClusters.Value().empty()" << std::endl;
  EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList).WillOnce([]() {
    ara::core::Vector<ara::core::String> f_list;
    return ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(
        f_list);
  });
  ASSERT_FALSE(iamFlatcfgReaderobj.ReadEcuCfgConfig());
}

/// @addtogroup IamFlatcfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for ReadEcuCfgConfig if ConfigResult value is empty
/// Check if the reading of values from configuration fails if ConfigResult
/// value is empty
///
/// **Expected Result:**
/// Returns false
/// @endverbatim
TEST_F(CIamFlatcfgReader_Fixture, ConfigResultEmpty) {
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();
  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(
      PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class

  //! configResult.Value()
  EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
      .WillOnce(Return(
          ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(
              m_list)));

  EXPECT_CALL(*mockFlatCfgPtr, load).WillOnce([]() {
    std::shared_ptr<void> f_ptr = nullptr;
    return ara::core::Result<std::shared_ptr<void>>::FromValue(f_ptr);
  });
  ASSERT_FALSE(iamFlatcfgReaderobj.ReadEcuCfgConfig());
}

/// @addtogroup IamFlatcfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for ReadEcuCfgConfig if ConfigResult is null
/// Check if the reading of values from configuration fails if ConfigResult is
/// null
///
/// **Expected Result:**
/// Returns false
/// @endverbatim
TEST_F(CIamFlatcfgReader_Fixture, ReadEcuCfgConfigConfigResultNull) {
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();
  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(
      PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class

  //! configResult
  EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
      .WillOnce(Return(
          ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(
              m_list)));
  EXPECT_CALL(*mockFlatCfgPtr, load)
      .WillOnce(
          Return(ara::core::Result<std::shared_ptr<void>>::FromValue(nullptr)));
  ASSERT_FALSE(iamFlatcfgReaderobj.ReadEcuCfgConfig());
}

/// @addtogroup IamFlatcfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for ReadEcuCfgConfig if GetIAMEcuCfg is null
/// Check if the reading of values from configuration fails if GetIAMEcuCfg is
/// null
///
/// **Expected Result:**
/// Returns false
/// @endverbatim

TEST_F(CIamFlatcfgReader_Fixture, ReadEcuCfgConfigGetIAMEcuCfgNullptr) {
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();
  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(
      PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class

  EXPECT_CALL(*m_pflatBuffferMock, GetIAMEcuCfg(_)).WillOnce(Return(nullptr));
  ASSERT_FALSE(iamFlatcfgReaderobj.ReadEcuCfgConfig());
}

/// @addtogroup IamFlatcfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for ReadEcuCfgConfig when Local Access control is disabled, Remote
/// Access control is disabled Check if the reading of values from configuration
/// is success
///
/// **Expected Result:**
/// Returns true
/// @endverbatim

TEST_F(CIamFlatcfgReader_Fixture,
       ReadEcuCfgConfig_LocalRemoteAccessCtrlDisabled_Success) {
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();
  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(
      PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class
  EXPECT_CALL(*m_pflatBuffferMock, localComAccessControlEnabled())
      .WillRepeatedly(Return(false));
  EXPECT_CALL(*m_pflatBuffferMock, remoteAccessControlEnabled())
      .WillRepeatedly(Return(false));
  ASSERT_TRUE(iamFlatcfgReaderobj.ReadEcuCfgConfig());
}

/// @addtogroup IamFlatcfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for ReadEcuCfgConfig if ModuleInstantiationElement is null
/// Check if the reading of values from configuration fails if
/// ModuleInstantiationElement is null
///
/// **Expected Result:**
/// Returns false
/// @endverbatim
TEST_F(CIamFlatcfgReader_Fixture,
       ReadEcuCfgConfigModuleInstantiationElementNullptr) {
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();
  flatbuffers::Vector<IAMFlatBuffer::EIamModuleInstantiation>
      f_vectorModuleInstantiation;

  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(
      PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class
  f_vectorModuleInstantiation.push_back(nullptr);
  EXPECT_CALL(*m_pflatBuffferMock, IAMModuleInstantiation())
      .WillRepeatedly(Return(&f_vectorModuleInstantiation));
  ASSERT_TRUE(iamFlatcfgReaderobj.ReadEcuCfgConfig());
}
/// @addtogroup IamFlatcfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for ReadEcuCfgConfig if IAMModuleInstantiation is null
///
/// **Expected Result:**
/// Returns true
/// @endverbatim

TEST_F(CIamFlatcfgReader_Fixture,
       ReadEcuCfgConfigIAMModuleInstantiationNullptr) {
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();
  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(
      PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class

  EXPECT_CALL(*m_pflatBuffferMock, IAMModuleInstantiation())
      .WillOnce(Return(nullptr));
  ASSERT_TRUE(iamFlatcfgReaderobj.ReadEcuCfgConfig());
}

/// @addtogroup IamFlatcfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for ReadEcuCfgConfig if PIPCParser fails
/// Check if the reading of values from configuration fails if PIPCParser
/// returns false
///
/// **Expected Result:**
/// Returns false
/// @endverbatim
TEST_F(CIamFlatcfgReader_Fixture, ReadEcuCfgConfigPIPCParserFalse) {
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();
  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(
      PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class
  EXPECT_CALL(*m_pflatBuffferMock, localComAccessControlEnabled())
      .WillRepeatedly(Return(true));
  EXPECT_CALL(*m_grantParserPIPCMock, parse(_)).WillOnce(Return(false));

  ASSERT_FALSE(iamFlatcfgReaderobj.ReadEcuCfgConfig());
}

/// @addtogroup IamFlatcfgReader_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for ReadEcuCfgConfig if SomeIPParser fails
/// Check if the reading of values from configuration fails if SomeIPParser
/// returns false
///
/// **Expected Result:**
/// Returns false
/// @endverbatim
TEST_F(CIamFlatcfgReader_Fixture, ReadEcuCfgConfigSomeIPParserFalse) {
  auto PIPC_store = std::make_shared<MockGrantStorePIPC>();
  auto SomeIP_store = std::make_shared<MockGrantStoreSomeIP>();
  ara::iam::config::IamFlatcfgReader iamFlatcfgReaderobj(
      PIPC_store, SomeIP_store); // Create an instance of the ConfigReader class
  iamFlatcfgReaderobj.m_isRemoteAccessControlEnabled = true;
  EXPECT_CALL(*m_pflatBuffferMock, remoteAccessControlEnabled())
      .WillRepeatedly(Return(true));
  EXPECT_CALL(*m_grantParserPIPCMock, parse(_)).WillOnce(Return(true));
  EXPECT_CALL(*m_grantParserSomeIPMock, parse(_)).WillOnce(Return(false));

  ASSERT_FALSE(iamFlatcfgReaderobj.ReadEcuCfgConfig());
}


// Run the tests
int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
} // namespace IamFlatcfgReader_UT
} // namespace testing
