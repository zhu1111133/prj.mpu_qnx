// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include <gtest/gtest.h>
#define private public
#include "iam.hpp" // Include the header file for the Iam class
#undef private

#include "IamFactory.hpp"
#include "IamFlatcfgReader_mock.hpp"
#include "grantRequest.hpp"

namespace testing {
///
/// @defgroup iam_UnitTests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CIam_Fixture
///     :id: TS_UT_IAM
///     :status: accepted
///     :tests: SC_IAM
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
///     .. doxygengroup:: Iam_UnitTests_Test_Cases
///         :project: sec-aap-iam-common
/// @endverbatim

namespace Iam_UT {

// Test fixture for the Iam class
class CIam_Fixture : public ::testing::Test {
public:
  IamFlatcfgReaderMock *pIamFlatcfgReaderMock;

protected:
  CIam_Fixture() { pIamFlatcfgReaderMock = new IamFlatcfgReaderMock(); }
  void SetUp() override {
    // Set up any necessary objects or variables for the tests
  }

  void TearDown() override {
    // Clean up any objects or variables after the tests
  }
  ~CIam_Fixture() { delete pIamFlatcfgReaderMock; }

  // Define any helper functions or member variables for the tests
};

/// @addtogroup Iam_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for constructor
/// Check if the PIPCStore ,SomeIPStore and ConfigReader are initialised
/// proeprly
///
/// **Expected Result:**
/// IPCStore, SomeIPStore and ConfigReader are initialised proeprly
/// @endverbatim

TEST_F(CIam_Fixture, CheckConsturctor) {
  ara::iam::Iam iam; // Create an instance of the Iam class

  // Check that the shared pointer is not null
  ASSERT_NE(iam.m_PIPCStore, nullptr);
  ASSERT_NE(iam.m_SomeIPStore, nullptr);

  // Check that the ConfigReader object is not null
  ASSERT_NE(&(iam.m_ConfigReader), nullptr);
}

/// @addtogroup Iam_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for the Init() function of the Iam class
/// Check if the PIPCStore and SomeIPStore are empty after calling Init()
///
/// **Expected Result:**
/// Iam Init is successfull with config reading return true and PIPCStore and
/// SomeIPStore empty LocalAccessControlEnabled is true
/// RemoteAccessControlEnabled is false
/// @endverbatim
TEST_F(CIam_Fixture, InitTestSuccess_Boundary1) {
  ara::iam::Iam iam; // Create an instance of the Iam class
  ara::core::Result<bool> initRet = false;

  EXPECT_CALL(*pIamFlatcfgReaderMock, ReadEcuCfgConfig).WillOnce(Return(true));
  EXPECT_CALL(*pIamFlatcfgReaderMock, IslocalComAccessControlEnabled)
      .WillOnce(Return(true));
  EXPECT_CALL(*pIamFlatcfgReaderMock, IsRemoteComAccessControlEnabled)
      .WillOnce(Return(false));
  // Call the Init() function
  initRet = iam.Init();

  // Perform assertions to check the expected behavior
  // Example: Check if the PIPCStore and SomeIPStore are empty after calling
  // Init()
  ASSERT_TRUE(iam.m_PIPCStore->IsEmpty());
  ASSERT_TRUE(iam.m_SomeIPStore->IsEmpty());
  ASSERT_TRUE(initRet);
  ASSERT_TRUE(iam.m_isLocalAccessControlEnabled);
  ASSERT_FALSE(iam.m_isRemoteAccessControlEnabled);
}

/// @addtogroup Iam_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for the Init() function of the Iam class
/// Check if the PIPCStore and SomeIPStore are empty after calling Init()
///
/// **Expected Result:**
/// Iam Init is successfull with config reading return true and PIPCStore and
/// SomeIPStore empty LocalAccessControlEnabled is false
/// RemoteAccessControlEnabled is true
/// @endverbatim
TEST_F(CIam_Fixture, InitTestSuccess_Boundary2) {
  ara::iam::Iam iam; // Create an instance of the Iam class
  ara::core::Result<bool> initRet = false;

  EXPECT_CALL(*pIamFlatcfgReaderMock, ReadEcuCfgConfig).WillOnce(Return(true));
  EXPECT_CALL(*pIamFlatcfgReaderMock, IslocalComAccessControlEnabled)
      .WillOnce(Return(false));
  EXPECT_CALL(*pIamFlatcfgReaderMock, IsRemoteComAccessControlEnabled)
      .WillOnce(Return(true));
  // Call the Init() function
  initRet = iam.Init();

  // Perform assertions to check the expected behavior
  // Example: Check if the PIPCStore and SomeIPStore are empty after calling
  // Init()
  ASSERT_TRUE(iam.m_PIPCStore->IsEmpty());
  ASSERT_TRUE(iam.m_SomeIPStore->IsEmpty());
  ASSERT_TRUE(initRet);
  ASSERT_FALSE(iam.m_isLocalAccessControlEnabled);
  ASSERT_TRUE(iam.m_isRemoteAccessControlEnabled);
}
/// @addtogroup Iam_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for the Init() function of the Iam class
/// Check if the PIPCStore and SomeIPStore are empty after calling Init()
///
/// **Expected Result:**
/// Iam Init is failed
/// @endverbatim
TEST_F(CIam_Fixture, InitTestFailed) {
  ara::iam::Iam iam; // Create an instance of the Iam class
  ara::core::Result<bool> initRet = true;
  EXPECT_CALL(*pIamFlatcfgReaderMock, ReadEcuCfgConfig).WillOnce(Return(false));

  // Call the Init() function
  initRet = iam.Init();

  // Perform assertions to check the expected behavior
  // Example: Check if the PIPCStore and SomeIPStore are empty after calling
  // Init()
  ASSERT_TRUE(iam.m_PIPCStore->IsEmpty());
  ASSERT_TRUE(iam.m_SomeIPStore->IsEmpty());
  ASSERT_FALSE(initRet);
}
/// @addtogroup Iam_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for the GenerateGrantRequestPIPC() function of the Iam class
///
/// **Expected Result:**
/// Valid pointer of GrantRequestPIPC is returned
/// @endverbatim
///
TEST_F(CIam_Fixture, GenerateGrantRequestPIPCTest) {
  ara::iam::Iam iam; // Create an instance of the Iam class

  // Call the GenerateGrantRequestPIPC() function
  // auto grantRequest = iam.GenerateGrantRequestPIPC(123, 456, 789, 0,
  // ara::iam::grant::Operations::findService);
  auto grantRequest = iam.GenerateGrantRequestPIPC();

  // Perform assertions to check the expected behavior
  // Example: Check if the grantRequest is not nullptr
  ASSERT_NE(grantRequest, nullptr);
}

/// @addtogroup Iam_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for the GenerateGrantRequestSomeIP() function of the Iam class
///
/// **Expected Result:**
/// Valid pointer of GrantRequestSomeIP is returned
/// @endverbatim
TEST_F(CIam_Fixture, GenerateGrantRequestSomeIPTest) {
  ara::iam::Iam &iam =
      ara::iam::GetIamInstance(); // Create an instance of the Iam class

  // Call the GenerateGrantRequestSomeIP() function
  // auto grantRequest = iam.GenerateGrantRequestSomeIP("192.168.0.1", 123, 456,
  // 789, ara::iam::grant::Operations::GetterField);
  auto grantRequest = iam.GenerateGrantRequestSomeIP();

  // Perform assertions to check the expected behavior
  // Example: Check if the grantRequest is not nullptr
  ASSERT_NE(grantRequest, nullptr);
}

// Run the tests
int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}

} // namespace Iam_UT
} // namespace testing