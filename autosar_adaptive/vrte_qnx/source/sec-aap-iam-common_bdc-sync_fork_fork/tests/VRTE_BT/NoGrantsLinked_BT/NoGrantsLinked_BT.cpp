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
namespace NoGrantsLinked {
/// @defgroup NoGrantsLinked_QT
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CNoGrantsLinked_QtFixture
///     :id: TS_BT_NOGRANTSLINKED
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
///         This test suite is a Qualification test to verify that Grants requests are ignored when no Grants are linked to Module Instatiation, eventhough grants are configured
///
///         **Test Goal**
///             The goal of the test is to check if Grant requests are ignored
///             when no Grants are linked to Module Instatiation
///
///         **Test Approach**
///             Module Instatiation is configured, LocalAccessDisabled is enabled and check if access is not provided
///             for Events,Methods, Field,OfferService,FindService for Grants which are not linked to
///             Module Instatiation
///         **Verification Method**
///            Module Instatiation configured and LocalAccessDisabled enabled and check if access is not
///            provided for Events,Methods, Field,OfferService,FindService for Grants which are not linked to
///            Module Instatiation
///
/// **Test preparation**
///        bt_run.py
///
///     .. doxygengroup:: NoGrantsLinked_QT_Test_Cases
///         :project: sec-aap-iam-common
/// @endverbatim

class CNoGrantsLinked_QtFixture : public ::testing::Test {
public:
protected:
  CNoGrantsLinked_QtFixture() {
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

  ~CNoGrantsLinked_QtFixture() {
    // De-init all basic and common inputs done in constructor. Or DoNothing.
    // This constructor is optional, if pointer class Obj creation and deletion
    // is involved.
  }
};

/// @addtogroup NoGrantsLinked_QT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case 1**
/// Check that if Module Instatiation is configured, LocalAccessDisabled is enabled
/// and no grants are linked to Module Instatiation, access is not provided
///
/// **Expected Result **
///  Any request shall not be granted
///
/// @endverbatim

TEST_F(CNoGrantsLinked_QtFixture,
       NoGrantsLinked) { /* The functionlaity below mimics a IAM PEP
                                (Policy Enforcement Point)*/

  ara::iam::Iam &IamObj = GetIamInstance();
  IamObj.Init();
  bool status = false;

  auto grant_1 = IamObj.GenerateGrantRequestPIPC();

  /* Check if the grants are not available*/
  status = grant_1->IsGrantedOfferService(122, 101, 201);
  ASSERT_FALSE(status);
}
} // namespace NoGrantsLinked
} // namespace testing
