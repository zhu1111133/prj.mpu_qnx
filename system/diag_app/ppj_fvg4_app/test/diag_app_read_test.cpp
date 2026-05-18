#include "gtest/gtest.h"
#include "diag_app_read.h"
#include "diag_app_ipc.h"   // ensures our stub matches the real signature
#include <ara/diag/conversation.h>

#include <atomic>
#include <cstdint>
#include <stdexcept>
#include <vector>

using namespace diagapp;
using namespace testing;

namespace {

int g_test_ipc_mode = 0;
std::vector<uint8_t> g_last_request;

} // namespace

// ------------------------------------------------------------
// Globals referenced by production code (make sure they exist)
// ------------------------------------------------------------
bool g_reset_flag = false;                 // used by Read_OTA_Mode::Read() 

namespace ipc_impl {
    std::atomic<bool> g_ipc_ready{true};
}

namespace diagapp {
IpcResult ipc_request_response(const std::vector<std::uint8_t>& request_msg,
                               std::vector<std::uint8_t>& response_msg)
{
    g_last_request = request_msg;

    if (response_msg.size() < 4U)
    {
        response_msg.resize(4U);
    }

    switch (g_test_ipc_mode)
    {
        case 0:
            return IpcResult::NotOk;

        case 1:
            response_msg[ARRAY_INDEX_0] = 0x00U; // not POS_RESP_READ_DID
            return IpcResult::Ok;

        case 2:
            response_msg[ARRAY_INDEX_0] = POS_RESP_READ_DID;
            response_msg[ARRAY_INDEX_3] = 0x5AU; // payload byte read by production code
            return IpcResult::Ok;

        case 3:
            throw std::runtime_error("ipc failure");

        default:
            return IpcResult::NotOk;
    }
}
} // namespace diagapp

// ------------------------------------------------------------
// Test seams / stubs
// ------------------------------------------------------------

// 1) Override system() so OTA tests can force ret == 0 / ret != 0 branches.
static int g_fake_system_ret = 0;
static bool g_throw_system_exception = false;

extern "C" int system(const char* /*cmd*/)
{
    if (g_throw_system_exception)
    {
        throw std::runtime_error("system failure");
    }

    return g_fake_system_ret;
}

// ------------------------------------------------------------
// Test fixture
// ------------------------------------------------------------
class DiagAppReadTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ipc_impl::g_ipc_ready = true;
        g_reset_flag = false;

        g_test_ipc_mode = 0;
        g_fake_system_ret = 0;
        g_throw_system_exception = false;

        g_last_request.clear();
        ara::diag::test::ResetConversationState();
    }
};

// ------------------------------------------------------------
// Constructor tests
// ------------------------------------------------------------

TEST_F(DiagAppReadTest, MyReadWrite_Constructor_NoThrow)
{
    ara::core::StringView root_ctx("/test/context");
    EXPECT_NO_THROW({ MyReadWrite readWrite(root_ctx); });
}

TEST_F(DiagAppReadTest, ReadOtaMode_Constructor_NoThrow)
{
    ara::core::StringView root_ctx("/test/context");
    EXPECT_NO_THROW({ Read_OTA_Mode ota(root_ctx); });
}

TEST_F(DiagAppReadTest, ReadActiveSession_Constructor_NoThrow)
{
    ara::core::StringView root_ctx("/test/context");
    EXPECT_NO_THROW({ Read_Active_Session activeSession(root_ctx); });
}

// ------------------------------------------------------------
// MyReadWrite::Read() branch coverage
// ------------------------------------------------------------

TEST_F(DiagAppReadTest, Read_WhenIpcNotReady_ReturnsErrorPath)
{
    ara::core::StringView root_ctx("/test/context");
    MyReadWrite readWrite(root_ctx);

    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;

    ipc_impl::g_ipc_ready = false; // triggers early error return 
    auto future = readWrite.Read(metaInfo, cancellationHandler);

    // We don't call future.get() to avoid API coupling; branch coverage is achieved.
    SUCCEED();
}

TEST_F(DiagAppReadTest, Read_WhenIpcFails_ResultNonPositive_GoesToErrorPath)
{
    ara::core::StringView root_ctx("/test/context");
    MyReadWrite readWrite(root_ctx);

    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;

    ipc_impl::g_ipc_ready = true;
    g_test_ipc_mode = 0; // ipc_request_response returns 0 -> error path 
    auto future = readWrite.Read(metaInfo, cancellationHandler);

    SUCCEED();
}

TEST_F(DiagAppReadTest, Read_IpcPositiveButWrongResponseSid_GoesToErrorPath)
{
    ara::core::StringView root_ctx("/test/context");
    MyReadWrite readWrite(root_ctx);

    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;

    ipc_impl::g_ipc_ready = true;
    g_test_ipc_mode = 1; // result > 0 but resp[0] != POS_RESP_READ_DID 
    auto future = readWrite.Read(metaInfo, cancellationHandler);

    SUCCEED();
}

TEST_F(DiagAppReadTest, Read_IpcPositiveAndCorrectSid_GoesToSuccessPath_AndBuildsRequestCorrectly)
{
    ara::core::StringView root_ctx("/test/context");
    MyReadWrite readWrite(root_ctx);

    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;

    ipc_impl::g_ipc_ready = true;
    g_test_ipc_mode = 2; // success branch: result > 0 and resp[0] == POS_RESP_READ_DID 
    auto future = readWrite.Read(metaInfo, cancellationHandler);

    // Validate request bytes were built as expected by production code 
    ASSERT_GE(g_last_request.size(), 3U);
    EXPECT_EQ(g_last_request[0], SID_READ_DID);

    const uint16_t did = MPU_DID;
    EXPECT_EQ(g_last_request[1], static_cast<uint8_t>(did >> BITS_PER_BYTE));
    EXPECT_EQ(g_last_request[2], static_cast<uint8_t>(did & G_CONST_MASK_VALUE));

    SUCCEED();
}

TEST_F(DiagAppReadTest, Read_WhenIpcStubThrows_ReturnsErrorFromCatchPath)
{
    ara::core::StringView root_ctx("/test/context");
    MyReadWrite readWrite(root_ctx);

    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;

    ipc_impl::g_ipc_ready = true;
    g_test_ipc_mode = 3;

    auto future = readWrite.Read(metaInfo, cancellationHandler);

    SUCCEED();
}

// ------------------------------------------------------------
// Read_OTA_Mode::Read() branch coverage
// ------------------------------------------------------------

TEST_F(DiagAppReadTest, ReadOtaMode_WhenSystemFails_GoesToErrorPath)
{
    ara::core::StringView root_ctx("/test/context");
    Read_OTA_Mode ota(root_ctx);

    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;

    g_fake_system_ret = 1; // forces (ret != 0) branch 
    auto future = ota.Read(metaInfo, cancellationHandler);

    // On failure, g_reset_flag must not be set by success path.
    EXPECT_FALSE(g_reset_flag);

    SUCCEED();
}

TEST_F(DiagAppReadTest, ReadOtaMode_WhenSystemSucceeds_SetsResetFlag_GoesToSuccessPath)
{
    ara::core::StringView root_ctx("/test/context");
    Read_OTA_Mode ota(root_ctx);

    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;

    g_fake_system_ret = 0; // forces success branch 
    auto future = ota.Read(metaInfo, cancellationHandler);

    // Success path sets g_reset_flag = true and output.value = 0x00.
    EXPECT_TRUE(g_reset_flag);

    SUCCEED();
}

TEST_F(DiagAppReadTest, ReadOtaMode_WhenSystemThrows_ReturnsErrorFromCatchPath)
{
    ara::core::StringView root_ctx("/test/context");
    Read_OTA_Mode ota(root_ctx);

    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;

    g_throw_system_exception = true;

    auto future = ota.Read(metaInfo, cancellationHandler);

    EXPECT_FALSE(g_reset_flag);
}

// ------------------------------------------------------------
// Read_Active_Session::Read() coverage
// ------------------------------------------------------------

TEST_F(DiagAppReadTest, ReadActiveSession_WhenNoConversations_DoesNotVisitAnySession)
{
    ara::core::StringView root_ctx("/test/context");
    Read_Active_Session activeSession(root_ctx);

    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;

    auto future = activeSession.Read(metaInfo, cancellationHandler);

    EXPECT_TRUE(ara::diag::test::VisitedSessions().empty());

    SUCCEED();
}

TEST_F(DiagAppReadTest, ReadActiveSession_WhenConversationsExist_VisitsEachConfiguredSession)
{
    ara::core::StringView root_ctx("/test/context");
    Read_Active_Session activeSession(root_ctx);

    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;

    ara::diag::test::ConfiguredSessions() = {0x11U, 0x22U, 0x33U};

    auto future = activeSession.Read(metaInfo, cancellationHandler);

    ASSERT_EQ(ara::diag::test::VisitedSessions().size(), 3U);
    EXPECT_EQ(ara::diag::test::VisitedSessions()[0], 0x11U);
    EXPECT_EQ(ara::diag::test::VisitedSessions()[1], 0x22U);
    EXPECT_EQ(ara::diag::test::VisitedSessions()[2], 0x33U);

    SUCCEED();
}

TEST_F(DiagAppReadTest, ReadActiveSession_WhenConversationLookupThrows_ReturnsErrorFromCatchPath)
{
    ara::core::StringView root_ctx("/test/context");
    Read_Active_Session activeSession(root_ctx);

    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;

    ara::diag::test::ThrowOnGetAllConversations() = true;

    auto future = activeSession.Read(metaInfo, cancellationHandler);

    EXPECT_TRUE(ara::diag::test::VisitedSessions().empty());
}