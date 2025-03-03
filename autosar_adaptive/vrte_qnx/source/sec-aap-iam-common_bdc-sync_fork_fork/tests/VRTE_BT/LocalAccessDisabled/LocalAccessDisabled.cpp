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
namespace LocalAccessDisabled {
/// @defgroup LocalAccessDisabled_QT
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CLocalAccessDisabled_QtFixture
///     :id: TS_BT_LOCALACCESSDISABLED
///     :status: accepted
///     :tests: SB_LIB_ARA_IAM, SWS_CM_10493, PUB_IAM_INSTANCE, PUB_IAM_INIT, PUB_COMPIPC_LOCAL_GENERATE_GRANT_REQUEST, PUB_COMPIPC_LOCAL_GRANT_OFFERSERVICE_CHECK
///
///     :tags:
///     [test_boundary, test_req_based]
///
/// **Test Environment**
///        https://dev.azure.com/bosch-denso-common/VRTE-Security/_git/sec-aap-iam-common?path=/tests/TestFramework/test_BT.py
///
/// **Test Design**
///         This test suite is a Qualification test to verify
///         Local Access Disabling
///
///         **Test Goal**
///             The goal of the test is to check if LocalAccessDisabled works
///             for Events,Methods, Field,OfferService,FindService
///
///         **Test Approach**
///             LocalAccessDisabled is diabled and check if access is granted or
///             not
///
///         **Verification Method**
///            Disable LocalAccessDisabled and check if check if access is
///            granted or not.
///
/// **Test preparation**
///        bt_run.py
///
///     .. doxygengroup:: LocalAccessDisabled_QT_Test_Cases
///         :project: sec-aap-iam-common
/// @endverbatim

class CLocalAccessDisabled_QtFixture : public ::testing::Test {
public:
protected:
  CLocalAccessDisabled_QtFixture() {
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

  ~CLocalAccessDisabled_QtFixture() {
    // De-init all basic and common inputs done in constructor. Or DoNothing.
    // This constructor is optional, if pointer class Obj creation and deletion
    // is involved.
  }
};

/// @addtogroup LocalAccessDisabled_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if Local Access is disabled
///
/// **Expected Result **
///  Local Access is disabled and any request shall be
///  granted
///
/// @endverbatim

TEST_F(CLocalAccessDisabled_QtFixture,
       LocalAccessDisabled) { /* The functionlaity below mimics a IAM PEP
                                (Policy Enforcement Point)*/

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  /* Check if the grants are available*/
  status = grant_1->IsGrantedOfferService(126, 101, 201);
  ASSERT_TRUE(status);
}
} // namespace LocalAccessDisabled
} // namespace testing
