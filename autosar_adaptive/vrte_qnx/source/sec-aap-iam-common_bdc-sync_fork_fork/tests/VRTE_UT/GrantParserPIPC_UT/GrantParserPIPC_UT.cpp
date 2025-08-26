// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include "iam_flatcfg_generated.h"
#include <gtest/gtest.h>
#define private public
#include "grantParserPIPC.hpp"
#undef private
#include "MockGrantStorePIPC.hpp"

IAMFlatBufferMock *IAMFlatBufferMock::IAMFlatBufferMockPtr = nullptr;

namespace testing {
/// @defgroup GrantParserPIPC_UnitTests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CGrantParserPIPC_Fixture
///     :id: TS_UT_GrantParserPIPC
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
///     .. doxygengroup:: GrantParserPIPC_UnitTests_Test_Cases
///         :project: sec-aap-iam-common
/// @endverbatim

namespace grantParserPIPC_UT {
// Test fixture for the GrantParserPIPC class
class CGrantParserPIPC_Fixture : public ::testing::Test {
public:
protected:
  CGrantParserPIPC_Fixture() {}
  void SetUp() override {}

  // Set up any necessary objects or variables for the tests

  void TearDown() override {}

  // Clean up any objects or variables after the tests

  ~CGrantParserPIPC_Fixture() {}
};

/// @addtogroup GrantParserPIPC_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for Testing the Parse function
/// Parse function takes nullptr as input
///
/// **Expected Result:**
///  Return false
///
/// @endverbatim
///
TEST(CGrantParserPIPC_Fixture, ParseFunction_Failed_Nullptr) {

  // Set up the mock buffer with test data or behaviors
  // Create a mock GrantStore object for testing
  auto mockStore = std::make_shared<MockGrantStorePIPC>();
  // Set up the mock store with expected behaviors or assertions
  // Create an instance of the GrantParserPIPC class
  ara::iam::config::GrantParserPIPC parser(mockStore);
  // Call the parse function and check the return value
  bool result = parser.parse(nullptr);
  EXPECT_FALSE(result);
  // Perform additional assertions to verify the behavior of the parse function
  // For example, you can use the mockStore's methods or internal state to check
  // if the expected grants were injected.
}

/// @addtogroup GrantParserPIPC_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for Testing the Parse function
/// Parse function takes proper flatbuffer as input
///
/// **Expected Result:**
///  Return true
///
/// @endverbatim
///
TEST(CGrantParserPIPC_Fixture, ParseFunction_No_Processes_To_Parse) {

  // Set up the mock buffer with test data or behaviors
  // Create a mock GrantStore object for testing
  auto mockStore = std::make_shared<MockGrantStorePIPC>();
  IAMFlatBufferMock *mockPtr = new IAMFlatBufferMock();
  IAMFlatBuffer::IAMEcuCfg buffer;

  // Set up the mock store with expected behaviors or assertions
  // Create an instance of the GrantParserPIPC class
  ara::iam::config::GrantParserPIPC parser(mockStore);

  // flatbuffers::Vector<flatbuffers::Offset<IAMFlatBuffer::EProcess>> process;
  IAMFlatBuffer::EProcess process1[1];
  flatbuffers::Vector<IAMFlatBuffer::EProcess> processvector;
  processvector.clear();
  // processvector.push_back(&process1[0]);

  IAMFlatBuffer::ECustomNodeForGrantedUserDefinedCom
      customNodeForGrantedUserDefinedCom[1];
  flatbuffers::Vector<IAMFlatBuffer::ECustomNodeForGrantedUserDefinedCom>
      customNodeForGrantedUserDefinedComvector;
  customNodeForGrantedUserDefinedComvector.clear();
  customNodeForGrantedUserDefinedComvector.push_back(
      &customNodeForGrantedUserDefinedCom[0]);

  EXPECT_CALL(*mockPtr, process()).WillRepeatedly(Return(&processvector));

  flatbuffers::String operationType("Offer");
  // Call the parse function and check the return value
  bool result = parser.parse(&buffer);
  EXPECT_TRUE(result);
  delete mockPtr;
}

/// @addtogroup GrantParserPIPC_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for Testing the Parse function with configuration with no process
/// Parse function takes proper flatbuffer as input
///
/// **Expected Result:**
///  Return true
///
/// @endverbatim
///
TEST(CGrantParserPIPC_Fixture, ParseFunction_No_Process_To_Parse) {

  // Set up the mock buffer with test data or behaviors
  // Create a mock GrantStore object for testing
  auto mockStore = std::make_shared<MockGrantStorePIPC>();
  IAMFlatBufferMock *mockPtr = new IAMFlatBufferMock();
  IAMFlatBuffer::IAMEcuCfg buffer;

  // Set up the mock store with expected behaviors or assertions
  // Create an instance of the GrantParserPIPC class
  ara::iam::config::GrantParserPIPC parser(mockStore);

  EXPECT_CALL(*mockPtr, process()).WillRepeatedly(Return(nullptr));
  // Call the parse function and check the return value
  bool result = parser.parse(&buffer);
  EXPECT_TRUE(result);
  delete mockPtr;
}

/// @addtogroup GrantParserPIPC_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for Testing the Parse function
/// Parse function takes proper flatbuffer as input
///
/// **Expected Result:**
///  Return true
///
/// @endverbatim
///
TEST(CGrantParserPIPC_Fixture, ParseFunction_No_Grants_To_Parse) {

  // Set up the mock buffer with test data or behaviors
  // Create a mock GrantStore object for testing
  auto mockStore = std::make_shared<MockGrantStorePIPC>();
  IAMFlatBufferMock *mockPtr = new IAMFlatBufferMock();
  IAMFlatBuffer::IAMEcuCfg buffer;

  // Set up the mock store with expected behaviors or assertions
  // Create an instance of the GrantParserPIPC class
  ara::iam::config::GrantParserPIPC parser(mockStore);

  // flatbuffers::Vector<flatbuffers::Offset<IAMFlatBuffer::EProcess>> process;
  IAMFlatBuffer::EProcess process1[1];
  flatbuffers::Vector<IAMFlatBuffer::EProcess> processvector;
  processvector.clear();
  processvector.push_back(&process1[0]);

  IAMFlatBuffer::ECustomNodeForGrantedUserDefinedCom
      customNodeForGrantedUserDefinedCom[1];
  flatbuffers::Vector<IAMFlatBuffer::ECustomNodeForGrantedUserDefinedCom>
      customNodeForGrantedUserDefinedComvector;
  customNodeForGrantedUserDefinedComvector.clear();

  EXPECT_CALL(*mockPtr, process()).WillRepeatedly(Return(&processvector));
  EXPECT_CALL(*mockPtr, comUserDefinedGrantCont())
      .WillRepeatedly(Return(nullptr));
  EXPECT_CALL(*mockPtr, uid()).WillRepeatedly(Return(0));

  flatbuffers::String operationType("Offer");
  // Call the parse function and check the return value
  bool result = parser.parse(&buffer);
  EXPECT_TRUE(result);
  delete mockPtr;
}

/// @addtogroup GrantParserPIPC_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for Testing the Parse function
/// Parse function takes proper flatbuffer as input
///
/// **Expected Result:**
///  Return true
///
/// @endverbatim
///
TEST(CGrantParserPIPC_Fixture, ParseFunction_Success) {

  // Set up the mock buffer with test data or behaviors
  // Create a mock GrantStore object for testing
  auto mockStore = std::make_shared<MockGrantStorePIPC>();
  IAMFlatBufferMock *mockPtr = new IAMFlatBufferMock();
  IAMFlatBuffer::IAMEcuCfg buffer;

  // Set up the mock store with expected behaviors or assertions
  // Create an instance of the GrantParserPIPC class
  ara::iam::config::GrantParserPIPC parser(mockStore);

  // flatbuffers::Vector<flatbuffers::Offset<IAMFlatBuffer::EProcess>> process;
  IAMFlatBuffer::EProcess process1[1];
  flatbuffers::Vector<IAMFlatBuffer::EProcess> processvector;
  processvector.clear();
  processvector.push_back(&process1[0]);

  IAMFlatBuffer::ECustomNodeForGrantedUserDefinedCom
      customNodeForGrantedUserDefinedCom[1];
  flatbuffers::Vector<IAMFlatBuffer::ECustomNodeForGrantedUserDefinedCom>
      customNodeForGrantedUserDefinedComvector;
  customNodeForGrantedUserDefinedComvector.clear();
  customNodeForGrantedUserDefinedComvector.push_back(
      &customNodeForGrantedUserDefinedCom[0]);

  EXPECT_CALL(*mockPtr, process()).WillRepeatedly(Return(&processvector));
  EXPECT_CALL(*mockPtr, comUserDefinedGrantCont())
      .WillRepeatedly(Return(&customNodeForGrantedUserDefinedComvector));
  EXPECT_CALL(*mockPtr, uid()).WillRepeatedly(Return(10));
  EXPECT_CALL(*mockPtr, serviceID()).WillRepeatedly(Return(5));
  EXPECT_CALL(*mockPtr, instanceID()).WillRepeatedly(Return(6));
  EXPECT_CALL(*mockPtr, comOperationID()).WillRepeatedly(Return(20));

  flatbuffers::String operationType("Offer");
  EXPECT_CALL(*mockPtr, comOperationType())
      .WillRepeatedly(Return(&operationType));

  // Call the parse function and check the return value
  bool result = parser.parse(&buffer);
  EXPECT_TRUE(result);
  delete mockPtr;
}

/// @addtogroup GrantParserPIPC_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for Testing the Parse function
/// Parse function takes flatbuffer with unsupported Opertaion type
///
/// **Expected Result:**
///  Return false
///
/// @endverbatim
///
TEST(CGrantParserPIPC_Fixture, ParseFunction_unsupportedOperationType) {

  // Set up the mock buffer with test data or behaviors
  // Create a mock GrantStore object for testing
  auto mockStore = std::make_shared<MockGrantStorePIPC>();
  IAMFlatBufferMock *mockPtr = new IAMFlatBufferMock();
  IAMFlatBuffer::IAMEcuCfg buffer;

  // Set up the mock store with expected behaviors or assertions
  // Create an instance of the GrantParserPIPC class
  ara::iam::config::GrantParserPIPC parser(mockStore);

  // flatbuffers::Vector<flatbuffers::Offset<IAMFlatBuffer::EProcess>> process;
  IAMFlatBuffer::EProcess process[1];
  flatbuffers::Vector<IAMFlatBuffer::EProcess> processvector;
  processvector.clear();
  processvector.push_back(&process[0]);

  IAMFlatBuffer::ECustomNodeForGrantedUserDefinedCom
      customNodeForGrantedUserDefinedCom[1];
  flatbuffers::Vector<IAMFlatBuffer::ECustomNodeForGrantedUserDefinedCom>
      customNodeForGrantedUserDefinedComvector;
  customNodeForGrantedUserDefinedComvector.clear();
  customNodeForGrantedUserDefinedComvector.push_back(
      &customNodeForGrantedUserDefinedCom[0]);

  EXPECT_CALL(*mockPtr, process()).WillRepeatedly(Return(&processvector));
  EXPECT_CALL(*mockPtr, comUserDefinedGrantCont())
      .WillRepeatedly(Return(&customNodeForGrantedUserDefinedComvector));
  EXPECT_CALL(*mockPtr, uid()).WillRepeatedly(Return(10));
  EXPECT_CALL(*mockPtr, serviceID()).WillRepeatedly(Return(5));
  EXPECT_CALL(*mockPtr, instanceID()).WillRepeatedly(Return(6));
  EXPECT_CALL(*mockPtr, comOperationID()).WillRepeatedly(Return(20));

  flatbuffers::String operationType("Service");
  EXPECT_CALL(*mockPtr, comOperationType())
      .WillRepeatedly(Return(&operationType));

  // Call the parse function and check the return value
  bool result = parser.parse(&buffer);
  EXPECT_FALSE(result);
  delete mockPtr;
}

/// @addtogroup GrantParserPIPC_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for CopyConsturctor
///
/// **Expected Result:**
/// New object created successfully by copying from another object
/// @endverbatim
///
TEST(CGrantParserPIPC_Fixture, CheckCopyConsturctor)
    {
      auto mockStore = std::make_shared<MockGrantStorePIPC>();
      ara::iam::config::GrantParserPIPC parser(mockStore); // Create an instance of the GrantParserPIPC class

      ara::iam::config::GrantParserPIPC parserCopy(parser); // Create an copy instance of the GrantParserPIPC class
      ASSERT_NE(parserCopy.m_PIPCStore, nullptr);
      parserCopy = parserCopy; // Create an copy instance of the GrantParserPIPC class
      ASSERT_EQ(parserCopy.m_PIPCStore, parserCopy.m_PIPCStore);
    }


/// @addtogroup GrantParserPIPC_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for MoveCopyConsturctor
///
/// **Expected Result:**
/// New object created successfully by moving from another object
/// @endverbatim
///
TEST(CGrantParserPIPC_Fixture, CheckMoveCopyConsturctor)
    {
      auto mockStore = std::make_shared<MockGrantStorePIPC>();
      ara::iam::config::GrantParserPIPC parser(mockStore); // Create an instance of the GrantParserPIPC class

      ara::iam::config::GrantParserPIPC parserCopy(std::move(parser)); // Create an copy instance of the GrantParserPIPC class
      ASSERT_NE(parserCopy.m_PIPCStore, nullptr);
      parserCopy = std::move(parserCopy); // Create an copy instance of the GrantParserPIPC class
      ASSERT_EQ(parserCopy.m_PIPCStore, parserCopy.m_PIPCStore);
    }


/// @addtogroup GrantParserPIPC_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for AssignmentOperator
///
/// **Expected Result:**
/// New object created assigned new value successfully from another object
/// @endverbatim
///
TEST(CGrantParserPIPC_Fixture, CheckAssignmentOperator) {
  auto mockStore = std::make_shared<MockGrantStorePIPC>();
  ara::iam::config::GrantParserPIPC parser(
      mockStore); // Create an instance of the GrantParserPIPC class

  ara::iam::config::GrantParserPIPC parserCopy;
  parserCopy = parser; // Create an copy instance of the GrantParserPIPC class
  ASSERT_NE(parserCopy.m_PIPCStore, nullptr);
}

/// @addtogroup GrantParserPIPC_UnitTests_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:**
/// Test case for MoveAssignmentOperator
///
/// **Expected Result:**
/// New object created assigned new value successfully by moving value from
/// another object
/// @endverbatim
///
TEST(CGrantParserPIPC_Fixture, CheckMoveAssignmentOperator) {
  auto mockStore = std::make_shared<MockGrantStorePIPC>();
  ara::iam::config::GrantParserPIPC parser(
      mockStore); // Create an instance of the GrantParserPIPC class

  ara::iam::config::GrantParserPIPC parserCopy;
  parserCopy = (std::move(
      parser)); // Create an copy instance of the GrantParserPIPC class
  ASSERT_NE(parserCopy.m_PIPCStore, nullptr);
}
} // namespace grantParserPIPC_UT
} // namespace testing