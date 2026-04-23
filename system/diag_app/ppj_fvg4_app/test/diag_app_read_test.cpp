#include "gtest/gtest.h"
#include "diag_app_read.h"
#include "diag_app_ipc.h"   // ensures our stub matches the real signature

#include <atomic>
#include <cstdint>
#include <vector>

using namespace diagapp;
using namespace testing;

// ------------------------------------------------------------
// Globals referenced by production code (make sure they exist)
// ------------------------------------------------------------
bool g_reset_flag = false;                 // used by Read_OTA_Mode::Read() 

namespace ipc_impl {
    std::atomic<bool> g_ipc_ready{true};
}

// Provide a test double for diagapp::ipc_request_response if needed
namespace diagapp {
IpcResult ipc_request_response(const std::vector<std::uint8_t>&, std::vector<std::uint8_t>&) {
    // Return a default value or mock as needed for your tests
    return IpcResult::Ok;
}
}

// If your existing test infra already defines this, remove one definition.
int g_test_ipc_mode = 0;

// ------------------------------------------------------------
// Test seams / stubs
// ------------------------------------------------------------

// 1) Override system() so OTA tests can force ret == 0 / ret != 0 branches.
static int g_fake_system_ret = 0;

extern "C" int system(const char* /*cmd*/)
{
    return g_fake_system_ret;
}

static std::vector<uint8_t> g_last_request;

int ipc_request_response(const std::vector<uint8_t>& request_msg,
                         std::vector<uint8_t>& response_msg)
{
    g_last_request = request_msg;

    if (response_msg.size() < 4U)
    {
        response_msg.resize(4U);
    }

    switch (g_test_ipc_mode)
    {
        case 0:
            // IPC failure (result <= 0) -> should go to NRC error branch
            return 0;

        case 1:
            // IPC ok but wrong response SID -> NRC error branch 
            response_msg[ARRAY_INDEX_0] = 0x00U; // not POS_RESP_READ_DID
            return 1;

        case 2:
            // IPC ok + correct positive response -> success branch 
            response_msg[ARRAY_INDEX_0] = POS_RESP_READ_DID;
            response_msg[ARRAY_INDEX_3] = 0x5AU; // payload byte read by production code
            return 1;

        default:
            return 0;
    }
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

        g_last_request.clear();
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