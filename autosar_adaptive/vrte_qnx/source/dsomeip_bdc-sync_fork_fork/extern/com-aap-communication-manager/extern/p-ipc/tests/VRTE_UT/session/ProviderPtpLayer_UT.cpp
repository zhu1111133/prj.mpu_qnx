//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define private public
#include "pipc/session/ProviderPtpLayer.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace session;
using namespace ::testing;

/// @defgroup ProviderPtpLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProviderPtpLayer_UT
///     :id: TS_UT_ProviderPtpLayer
///     :status: accepted
///     :tests: SC_PIPC_SESSION
///     :tags: test_interface
///
///     **Test Design**
///         The main scope of this test is to check the Session ProviderPtpLayer class public methods
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is not applicable, please see extended test techniques rationale.
///         - **boundary testing** is not applicable, no superior nor inferior limits are involved.
///         - **requirement based testing** is not applicable, requirements are not present, but they are tested in COM.
///         - **interface testing** is applicable, all public functions of session ProviderPtpLayer class are tested.
///
///     **Extended test techniques rationale**
///
///         - void pipc::session::ProviderPtpLayer::init(SessionId sessionId)
///             - equivalence classes testing: not applicable, only valid values used
///             - interface testing: applicable, this is a public function of the Session ProviderPtpLayer class and it is tested
///
///         - void pipc::session::ProviderPtpLayer::prepare(Header& header)
///             - equivalence classes testing: not applicable, only valid values used
///             - interface testing: applicable, this is a public function of the Session ProviderPtpLayer class and it is tested
///
///         - bool pipc::session::ProviderPtpLayer::Header::operator==(Header other)
///             - equivalence classes testing: not applicable, only valid values used
///             - interface testing: applicable, this is a public function of the Session ProviderPtpLayer::Header struct and it is tested
///
///     .. doxygengroup:: ProviderPtpLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class ProviderPtpLayer_UT : public ::testing::Test
{
public:
    ProviderPtpLayer_UT()
    {
    }

    ProviderPtpLayer testLayer;
};

/// @addtogroup ProviderPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call of ProviderPtpLayer::init()**
///
/// **Test Steps**
///     #. Check that the default constructor works by expecting the testLayer.sessionId\_ is equal to *NO_SESSION_ID* (255U, the default value).
///     #. Call testLayer.init(20), setting the sessionId to 20.
///     #. Check that the sessionId was set correctly by comparing the stored sessionId with the given input to init(), expect that the
///        values are equal.
///
/// **Expected Result**
///     #. ProviderPtpLayer::init() works as intended and the sessionId was set correctly.
///
/// @endverbatim
TEST_F(ProviderPtpLayer_UT, Init)
{
    EXPECT_EQ(testLayer.sessionId_, NO_SESSION_ID);

    testLayer.init(20);

    EXPECT_EQ(testLayer.sessionId_, 20);
}

/// @addtogroup ProviderPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check prepare method and header equality operator**
///
/// **Test Steps**
///     #. Call testLayer.init(20), setting the sessionId to 20.
///     #. Declare ProviderPtpLayer::Header ptpHeader.
///     #. Call testLayer.prepare(ptpHeader) setting the value of ptpHeader.sessionId to 20.
///     #. Check that the value was set correctly by using the equality operator of ProviderPtpLayer::Header
///        and comparing the current ptpHeader with ProviderPtpLayer::Header{20}, expect that the result of the
///        comparison is true.
///
/// **Expected Result**
///     #. ProviderPtpLayer::init() works as intended and the sessionId was set correctly.
///     #. ProviderPtpLayer::prepare() works as intended and the header sessionId was set correctly.
///     #. ProviderPtpLayer::Header::operator==() works as intended.
///
/// @endverbatim
TEST_F(ProviderPtpLayer_UT, Prepare)
{
    testLayer.init(20);

    ProviderPtpLayer::Header ptpHeader;
    testLayer.prepare(ptpHeader);

    EXPECT_TRUE(ptpHeader == ProviderPtpLayer::Header{20});
}
