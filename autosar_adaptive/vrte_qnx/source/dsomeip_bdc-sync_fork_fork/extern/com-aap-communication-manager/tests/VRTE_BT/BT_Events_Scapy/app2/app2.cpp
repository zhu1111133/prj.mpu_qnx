//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by DENSO CORPORATION and ETAS GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "client_sock_utils.h"
#include "com/testing/bt/events_scapy/iappeventprofilecheckstatus_skeleton.h"

#include "gtest/gtest.h"

static constexpr const char* APP_NAME = "/app2"; // unique identifier

using namespace com::testing::bt::events_scapy::skeleton;

namespace tests
{
namespace binarytests
{
namespace bt_events_scapy
{
namespace
{
const ara::com::InstanceIdentifier profileCheckStatusInstance("SOMEIP:2004");

const string stringData{"ABCD"};

enum RequestType : uint8_t
{
    OFFER_INSTANCE            = 1,
    SEND_EACH_PROFILES_EVENTS = 2,
    CHECK_PROFILE04_OK        = 3,
    CHECK_PROFILE05_OK        = 4,
    CHECK_PROFILE06_OK        = 5,
    CHECK_PROFILE07_OK        = 6,
    CHECK_PROFILE11_OK        = 7,
    CHECK_FAIL                = 8,
};

std::unique_ptr<sock_utils::ClientSock> controlSocket;

} // namespace
namespace fixture
{
class BT_Events_Scapy : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);
        controlSocket.reset(new sock_utils::ClientSock("192.168.111.10", 5200));
        controlSocket->set_timeout(100);
    }
};
} // namespace fixture
using fixture::BT_Events_Scapy;

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Each profile events set packet data correctly**
///
/// **Test Steps**
///     1. Send OfferService to Scapy.
///     2. Send profile4 packet data.
///     3. Send profile5 packet data.
///     4. Send profile6 packet data.
///     5. Send profile7 packet data.
///     6. Send profile11 packet data.
///
/// **Expected Result:**
///     1. Check the result of whether the packet data for Profile4 is correct or not.
///     2. Check the result of whether the packet data for Profile5 is correct or not.
///     3. Check the result of whether the packet data for Profile6 is correct or not.
///     4. Check the result of whether the packet data for Profile7 is correct or not.
///     5. Check the result of whether the packet data for Profile11 is correct or not.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90404_1, PRS_E2E_EXT_00318_00001]}
/// @}
TEST_F(BT_Events_Scapy, TestEachProfileEvents)
{
    RequestType request;
    IAppEventProfileCheckStatusSkeleton profileCheckStatusSkeleton(profileCheckStatusInstance);

    ASSERT_EQ(controlSocket->get_message(request), 1);
    ASSERT_EQ(request, OFFER_INSTANCE);

    profileCheckStatusSkeleton.OfferService();
    ASSERT_EQ(controlSocket->get_message(request), 1);
    ASSERT_EQ(request, SEND_EACH_PROFILES_EVENTS);

    // Send Profile4 data.
    profileCheckStatusSkeleton.DataApp_Profile04.Send(stringData);
    ASSERT_EQ(controlSocket->get_message(request), 1);
    ASSERT_EQ(request, CHECK_PROFILE04_OK);

    // Send Profile5 data.
    profileCheckStatusSkeleton.DataApp_Profile05.Send(stringData);
    ASSERT_EQ(controlSocket->get_message(request), 1);
    ASSERT_EQ(request, CHECK_PROFILE05_OK);

    // Send Profile6 data.
    profileCheckStatusSkeleton.DataApp_Profile06.Send(stringData);
    ASSERT_EQ(controlSocket->get_message(request), 1);
    ASSERT_EQ(request, CHECK_PROFILE06_OK);

    // Send Profile7 data.
    profileCheckStatusSkeleton.DataApp_Profile07.Send(stringData);
    ASSERT_EQ(controlSocket->get_message(request), 1);
    ASSERT_EQ(request, CHECK_PROFILE07_OK);

    // Send Profile11 data.
    profileCheckStatusSkeleton.DataApp_Profile11.Send(stringData);
    ASSERT_EQ(controlSocket->get_message(request), 1);
    ASSERT_EQ(request, CHECK_PROFILE11_OK);
}

} // namespace bt_events_scapy
} // namespace binarytests
} // namespace tests
