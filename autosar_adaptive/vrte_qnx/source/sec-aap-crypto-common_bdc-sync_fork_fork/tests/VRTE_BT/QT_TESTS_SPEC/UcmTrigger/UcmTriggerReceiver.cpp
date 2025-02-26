#if USE_UCM
#include "sec/ucm/ipc/sec_client.h"
#include "gtest/gtest.h"

using namespace testing;
using namespace bosch::vrte::sec::ucm::ipc;

namespace ara
{
namespace crypto
{
namespace qt
{
namespace svc
{
auto kC1_uuid = UCM_MQIPC_CLIENT_UUID_DEFAULT;
std::string kC2_swc = "ucm-swc";
SEC_Message::Action kC3_kActionInstall = SEC_Message::Action::kInstall;
SEC_Message::Action kC4_kActionFailure = SEC_Message::Action::kFailure;
SEC_Message::Result kC5_kResultFailure = SEC_Message::Result::kFailure;
SEC_Message::Result kC6_kResultSuccess = SEC_Message::Result::kSuccess;

TEST(UcmTriggerReceiver_BT, QT_1_SecClient_Request)
{
    SEC_Client client(kC1_uuid);

    auto reqAction = kC3_kActionInstall;
    client.request(reqAction, kC2_swc);

    auto respAction = kC4_kActionFailure;
    auto respResult = kC5_kResultFailure;
    std::string respSwc{};
    client.response(respAction, respResult, respSwc);

    ASSERT_EQ(respAction, kC3_kActionInstall);
    ASSERT_EQ(respResult, kC6_kResultSuccess);
    ASSERT_EQ(respSwc, kC2_swc);
}

} // namespace svc
} // namespace qt
} // namespace crypto
} // namespace ara
#endif
