// @copyright (c) 2024 ETAS GmbH . All rights reserved.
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
namespace NoLocalAccessControl {
/// @defgroup NoLocalAccessControl_QT
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CNoLocalAccessControl_QtFixture
///     :id: TS_BT_NOLOCALACCESSCONTROL
///     :status: accepted
///     :tests: SB_LIB_ARA_IAM, SWS_CM_10492, PUB_IAM_INSTANCE, PUB_IAM_INIT, PUB_COMPIPC_LOCAL_GENERATE_GRANT_REQUEST, PUB_COMPIPC_LOCAL_GRANT_OFFERSERVICE_CHECK
///
///     :tags:
///     [test_boundary, test_req_based]
///
/// **Test Environment**
///        https://dev.azure.com/bosch-denso-common/VRTE-Security/_git/sec-aap-iam-common?path=/tests/TestFramework/test_BT.py
///
/// **Test Design**
///         This test suite is a Qualification test to verify that Grant request is not granted when Module Instatiation is defined and 
///         no LocalAccessControl is defined and respective Grant is not linked to Module Instatiation eventhough respective grant is configured
///         and to verify that Grant request is granted when Module Instatiation is defined and 
///         no LocalAccessControl is defined and respective Grant is linked to Module Instatiation when respective grant is configured
///
///         **Test Goal**
///             The goal of the test is to check if Grant request is not granted
///             when Module Instatiation is defined and 
///             no LocalAccessControl is defined and respective Grant is not linked to Module Instatiation
///             To check if Grant request is granted
///             when Module Instatiation is defined and 
///             no LocalAccessControl is defined and respective Grant is linked to Module Instatiation
///
///         **Test Approach**
///             Module Instatiation is configured, LocalAccessControl is not defined and check if access is not provided
///             for Events,Methods, Field,OfferService,FindService for Grants which are not linked to
///             Module Instatiation
///             Module Instatiation is configured, LocalAccessControl is not defined and check if access is provided
///             for Events,Methods, Field,OfferService,FindService for Grants which are linked to
///             Module Instatiation
///         **Verification Method**
///            Module Instatiation configured and LocalAccessControl not defined and check if access is
///            not provided for Events,Methods, Field,OfferService,FindService for Grants which are not linked to
///            Module Instatiation
///            Module Instatiation configured and LocalAccessControl not defined and check if access is
///            provided for Events,Methods, Field,OfferService,FindService for Grants which are linked to
///            Module Instatiation
///
/// **Test preparation**
///        bt_run.py
///
///     .. doxygengroup:: NoLocalAccessControl_QT_Test_Cases
///         :project: sec-aap-iam-common
/// @endverbatim

class CNoLocalAccessControl_QtFixture : public ::testing::Test {
public:
protected:
  CNoLocalAccessControl_QtFixture() {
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

  ~CNoLocalAccessControl_QtFixture() {
    // De-init all basic and common inputs done in constructor. Or DoNothing.
    // This constructor is optional, if pointer class Obj creation and deletion
    // is involved.
  }
};

/// @addtogroup NoLocalAccessControl_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if Module Instatiation is configured, LocalAccessDisabled is not defined
/// access is not provided for grant request for respective grant not linked to Module Instatiation
///
/// **Expected Result **
///  Any request shall not be granted
///
/// @endverbatim

TEST_F(CNoLocalAccessControl_QtFixture,
       NoLocalAccessControlGrantNotLinked) { /* The functionlaity below mimics a IAM PEP
                                (Policy Enforcement Point)*/

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  /* Check if the grants are not available*/
  status = grant_1->IsGrantedRequiredComponent(122, 101, 201, 2);
  ASSERT_FALSE(status);
}

/// @addtogroup NoLocalAccessControl_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if Module Instatiation is configured, LocalAccessDisabled is not defined
/// access is provided for grant request for respective grant linked to Module Instatiation
///
/// **Expected Result **
///  Any request shall be granted
///
/// @endverbatim

TEST_F(CNoLocalAccessControl_QtFixture,
       ModuleInstatiationNoLocalAccessControl) { /* The functionlaity below mimics a IAM PEP
                                (Policy Enforcement Point)*/

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  /* Check if the grants are available*/
  status = grant_1->IsGrantedRequiredComponent(123, 101, 201, 1);
  ASSERT_TRUE(status);
}
} // namespace NoLocalAccessControl
} // namespace testing
