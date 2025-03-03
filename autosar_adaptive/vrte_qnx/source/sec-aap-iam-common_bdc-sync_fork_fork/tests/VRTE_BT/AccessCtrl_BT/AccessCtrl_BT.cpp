// @copyright (c) 2023 ETAS GmbH . All rights reserved.
#include "IamFactory.hpp"
#include "IamLogger.hpp"
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iomanip>
#include <iostream>

using namespace std;
using namespace ara::iam::grantrequest;
using namespace ara::iam;

namespace testing {
namespace LocalAccessControl {

/// @defgroup LocalAccessControl_QT
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CLocalAccessCtrlQtFixture
///     :id: TS_BT_LOCALACCESSCONTROL
///     :status: accepted
///     :tests: SB_LIB_ARA_IAM, SWS_CM_10605, SWS_CM_10606, SWS_CM_10607, PUB_IAM_INSTANCE, PUB_IAM_INIT, PUB_COMPIPC_LOCAL_GENERATE_GRANT_REQUEST, PUB_COMPIPC_LOCAL_GRANT_OFFERSERVICE_CHECK, PUB_COMPIPC_LOCAL_GRANT_FINDSERVICE_CHECK, PUB_COMPIPC_LOCAL_GRANT_REQUIREDCOMPONENT_CHECK
///     :tags:
///         test_boundary,
///         test_equi_class
///
///      **Test Scope**
///
///          This test suite is a Qualification test to verify LocalAccessControl
///          The goal of the test is to check if LocalAccessControl works for
///          Events,Methods, Field,OfferService,FindService
///
///      **Test Design**
///
///          Enable LocalAccesscontrol and check if check if access is
///          provided for Events,Methods, Field,OfferService,FindService
///     .. doxygengroup:: LocalAccessControl_QT_Test_Cases
///         :project: sec-aap-iam-common
/// @endverbatim

class CLocalAccessCtrlQtFixture : public ::testing::Test {
public:
protected:
  CLocalAccessCtrlQtFixture() {
    // init
  }

  void SetUp() {
    // SetUp and TearDown Methods will be called before the execution of the
    // test body for each and ever test case. If there dynamic memory
    // allocation, pointer Object creation, they must be initialised and deleted
    // in SetUp and TearDown methods only.
  }

  void TearDown() {
    // SetUp and TearDown Methods will be called before the execution of the
    // test body for each and ever test case. If there dynamic memory
    // allocation, pointer Object creation, they must be initialised and deleted
    // in SetUp and TearDown methods only.
  }

  ~CLocalAccessCtrlQtFixture() {
    // De-init all basic and common inputs done in constructor. Or DoNothing.
    // This constructor is optional, if pointer class Obj creation and deletion
    // is involved.
  }
};

/// @addtogroup LocalAccessControl_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if LocalAccessControl Enabled and Check for Valid Grant exists
/// for Offerservice
///
/// **Expected Result **
///  IAM interface IsGrantExists returns true
///
/// @endverbatim

TEST_F(CLocalAccessCtrlQtFixture,
       ChecksOfferService) { /* The functionlaity below mimics a IAM PEP (Policy
                                Enforcement Point)*/

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  /* Check if the grants are available*/
  status = grant_1->IsGrantedOfferService(122, 101, 201);
  ASSERT_TRUE(status);
}

/// @addtogroup LocalAccessControl_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if LocalAccessControl Enabled and Check for Valid Grant doesnt
/// exists for Offerservice
///
/// **Expected Result **
///  IAM interface IsGrantExists returns false
///
/// @endverbatim

TEST_F(CLocalAccessCtrlQtFixture,
       ChecksOfferServicefailed) { /* The functionlaity below mimics a IAM PEP
                                      (Policy Enforcement Point)*/

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  /* Check if the grants are available*/
  status = grant_1->IsGrantedOfferService(122, 101, 2);
  ASSERT_FALSE(status);
}
/// @addtogroup LocalAccessControl_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if LocalAccessControl Enabled and Check for Valid Grant exists
/// for Event
///
/// **Expected Result **
///  IAM interface IsGrantExists returns true
///
/// @endverbatim

TEST_F(CLocalAccessCtrlQtFixture, ChecksEvent) {
  // The functionlaity below mimics a IAM PEP (Policy Enforcement Point)

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  // Check if the grants are available
  status = grant_1->IsGrantedRequiredComponent(123, 101, 201, 1);
  ASSERT_TRUE(status);
}

/// @addtogroup LocalAccessControl_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if LocalAccessControl Enabled and Check for Valid Grant doesnot
/// exists for Event
///
/// **Expected Result **
///  IAM interface IsGrantExists returns false
///
/// @endverbatim

TEST_F(CLocalAccessCtrlQtFixture, ChecksEventFails) {
  // The functionlaity below mimics a IAM PEP (Policy Enforcement Point)

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  // Check if the grants are available
  status = grant_1->IsGrantedRequiredComponent(123, 1, 201, 1);
  ASSERT_FALSE(status);
}

/// @addtogroup LocalAccessControl_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if LocalAccessControl Enabled and Check for Valid Grant doesnot
/// exists for Field with role attribute set as SETTER
///
/// **Expected Result **
///  IAM interface IsGrantExists returns false
///
/// @endverbatim

TEST_F(CLocalAccessCtrlQtFixture, ChecksFieldSetterFail) {
  // The functionlaity below mimics a IAM PEP (Policy Enforcement Point)

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  // Check if the grants are available
  status = grant_1->IsGrantedRequiredComponent(123, 1, 201, 4);
  ASSERT_FALSE(status);
}

/// @addtogroup LocalAccessControl_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if LocalAccessControl Enabled and Check for Valid Grant exists
/// for Field with role attribute set as SETTER
///
/// **Expected Result **
///  IAM interface IsGrantExists returns true
///
/// @endverbatim

TEST_F(CLocalAccessCtrlQtFixture, ChecksFieldSetter) {
  // The functionlaity below mimics a IAM PEP (Policy Enforcement Point)

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  // Check if the grants are available
  status = grant_1->IsGrantedRequiredComponent(123, 101, 201, 4);
  ASSERT_TRUE(status);
}

/// @addtogroup LocalAccessControl_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if LocalAccessControl Enabled and Check for Valid Grant  exists
/// for Field with role attribute set as GETTER
///
/// **Expected Result **
///  IAM interface IsGrantExists returns true
///
/// @endverbatim

TEST_F(CLocalAccessCtrlQtFixture, ChecksFieldGetter) {
  // The functionlaity below mimics a IAM PEP(Policy Enforcement Point)

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  // Check if the grants are available
  status = grant_1->IsGrantedRequiredComponent(123, 101, 201, 3);
  ASSERT_TRUE(status);
}
/// @addtogroup LocalAccessControl_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if LocalAccessControl Enabled and Check for Valid Grant doesnot
/// exists for Field with role attribute set as GETTER
///
/// **Expected Result **
///  IAM interface IsGrantExists returns false
///
/// @endverbatim

TEST_F(CLocalAccessCtrlQtFixture, ChecksFieldGetterFail) {
  // The functionlaity below mimics a IAM PEP (Policy Enforcement Point)

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  // Check if the grants are available
  status = grant_1->IsGrantedRequiredComponent(123, 11, 201, 3);
  ASSERT_FALSE(status);
}

/// @addtogroup LocalAccessControl_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if LocalAccessControl Enabled and Check for Valid Grant exists
/// for Findservice
///
/// **Expected Result **
///  IAM interface IsGrantExists returns true
///
/// @endverbatim

TEST_F(CLocalAccessCtrlQtFixture,
       ChecksFindService) { /* The functionlaity below mimics a IAM PEP (Policy
                               Enforcement Point)*/

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  /* Check if the grants are available*/
  status = grant_1->IsGrantedFindService(123, 101, 201);
  ASSERT_TRUE(status);
}
/// @addtogroup LocalAccessControl_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if LocalAccessControl Enabled and Check for Valid Grant exists
/// for Findservice with InstanceID as ANY
///
/// **Expected Result **
///  IAM interface IsGrantedFindService returns true
///
/// @endverbatim

TEST_F(CLocalAccessCtrlQtFixture,
       ChecksFindServiceWithANY) { /* The functionlaity below mimics a IAM PEP
                                      (Policy Enforcement Point)*/

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  /* Check if the grants are available*/
  status = grant_1->IsGrantedFindService(123, 101, 0xFF);
  ASSERT_TRUE(status);
}
} // namespace LocalAccessControl
} // namespace testing
