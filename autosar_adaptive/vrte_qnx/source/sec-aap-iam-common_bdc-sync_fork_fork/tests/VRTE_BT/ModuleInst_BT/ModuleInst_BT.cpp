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
namespace ModuleInst {
/// @defgroup ModuleInst_QT
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CModuleInst_QtFixture
///     :id: TS_BT_MODULEINST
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
///         This test suite is a Qualification test to verify ModuleInst
///
///         **Test Goal**
///             The goal of the test is to check if ModuleInst works for
///             Events,Methods, Field,OfferService,FindService
///
///         **Test Approach**
///             ModuleInst is enabled and check if access is provided
///             for Events,Methods, Field,OfferService,FindService only if Grant
///             exists
///         **Verification Method**
///            Enable ModuleInst and check if check if access is
///            provided for Events,Methods, Field,OfferService,FindService
///
/// **Test preparation**
///        bt_run.py
///
///     .. doxygengroup:: ModuleInst_QT_Test_Cases
///         :project: sec-aap-iam-common
/// @endverbatim

class CModuleInst_QtFixture : public ::testing::Test {
public:
protected:
  CModuleInst_QtFixture() {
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

  ~CModuleInst_QtFixture() {
    // De-init all basic and common inputs done in constructor. Or DoNothing.
    // This constructor is optional, if pointer class Obj creation and deletion
    // is involved.
  }
};

/// @addtogroup ModuleInst_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if ModuleInst Enabled
///
/// **Expected Result **
///  No IamModuleInstantiation is configured and any request shall be granted
///
/// @endverbatim

TEST_F(CModuleInst_QtFixture,
       NoIamModuleInstantiation) { /* The functionlaity below mimics a IAM PEP
                                (Policy Enforcement Point)*/

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  /* Check if the grants are available*/
  status = grant_1->IsGrantedOfferService(125, 101, 201);
  ASSERT_TRUE(status);
}
} // namespace ModuleInst
} // namespace testing
