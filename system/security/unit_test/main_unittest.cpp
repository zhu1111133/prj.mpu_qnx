
// Exclude the real main() entry point from this translation unit. 
#define SECURITY_APP_UNIT_TEST

#include <gtest/gtest.h>
#include <cstring>
#include <vector>

// Stub headers – included before main.cpp so their include guards fire first 
#include "hb_st_key_manager.h"
#include "hb_st_key_manager_stub.h"
#include "hb_ipcf_hal_stub.h"
#include "ipcf_hal_errno.h"

// Pull in the SUT.  All anonymous-namespace symbols become visible here. 
#include "../keyinjection/app/main.cpp"

using namespace security_app;
using RetVal = KeyInjectHandle::E_rpmb_keyinject_ret_value;

// -----------------------------------------------------------------------
 // Helper: build an IPC frame for a key-injection request.
 //   frame[0]   = 0x01 (messageID from MCU)
 //  frame[1]   = subfunc
 //  frame[2-3] = raw key_len little-endian (NOT including the 3 metadata bytes)
 //    frame[4]   = keyid
 //   frame[5]   = key_len MSB  (echoed inside payload)
 //    frame[6]   = key_len LSB
 //    frame[7..] = key data (filled with 0xA5)
 //  --------------------------------------------------------------------- 
static void BuildKeyFrame(uint8_t subfunc, uint8_t keyid, uint16_t key_len)
{
    memset(g_ipc_rx_frame, 0, sizeof(g_ipc_rx_frame));
    g_ipc_rx_frame[0] = 0x01u;
    g_ipc_rx_frame[1] = subfunc;
    g_ipc_rx_frame[2] = static_cast<uint8_t>(key_len & 0xFFu);
    g_ipc_rx_frame[3] = static_cast<uint8_t>(key_len >> 8u);
    g_ipc_rx_frame[4] = keyid;
    g_ipc_rx_frame[5] = static_cast<uint8_t>(key_len >> 8u);
    g_ipc_rx_frame[6] = static_cast<uint8_t>(key_len & 0xFFu);
    if (key_len > 0u && (7u + key_len) < sizeof(g_ipc_rx_frame)) {
        memset(&g_ipc_rx_frame[7], 0xA5u, key_len);
    }
}

// -----------------------------------------------------------------------
// Test fixture – resets all stubs and anonymous-namespace globals.
// --------------------------------------------------------------------- 
class MainAppTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        // Key-manager stub controls 
        g_hb_st_key_init_ret    = HBST_OK;
        g_hb_st_key_import_ret  = 1;    /* positive = valid key_ser   */
        g_hb_st_skey_read_ret   = 64;   /* positive = encrypted len   */
        g_hb_st_key_store_ret   = HBST_OK;
        g_hb_st_key_init_call_count  = 0;
        g_hb_st_key_store_call_count = 0;

        // IPC-HAL stub controls 
        g_hb_ipcfhal_send_fail_count = 0;
        g_hb_ipcfhal_send_call_count = 0;
        g_hb_ipcfhal_recv_ret        = -static_cast<int32_t>(IPCF_HAL_E_TIMEOUT);
        g_hb_ipcfhal_getchan_ret     = 0;
        g_hb_ipcfhal_init_ret        = 0;
        g_hb_ipcfhal_config_ret      = 0;
        g_hb_ipcfhal_deinit_call_count = 0;

        // Anonymous-namespace globals in main.cpp 
        flag_initialized    = false;
        flag_initialized_tx = false;
        g_ipc_is_ready_sec  = false;
        g_endflag           = false;
        g_ipc_recv_len      = 0U;
        memset(g_ipc_rx_frame, 0, sizeof(g_ipc_rx_frame));
        memset(&g_sec_rpmb_Msg, 0, sizeof(g_sec_rpmb_Msg));
    }
};

/* =====================================================================
 * ipc_recv_keyinject
 * =================================================================== */

TEST_F(MainAppTest, IpcRecvKeyinject_Success_ReturnsPositiveCount)
{
    g_hb_ipcfhal_recv_ret = 8;
    uint8_t frame[SMP_4KB_LEN] = {0};
    EXPECT_EQ(ipc_recv_keyinject(frame), 8);
}

TEST_F(MainAppTest, IpcRecvKeyinject_Timeout_ReturnsTimeoutCode)
{
    g_hb_ipcfhal_recv_ret = -static_cast<int32_t>(IPCF_HAL_E_TIMEOUT);
    uint8_t frame[SMP_4KB_LEN] = {0};
    EXPECT_EQ(ipc_recv_keyinject(frame),
              -static_cast<int32_t>(IPCF_HAL_E_TIMEOUT));
}

TEST_F(MainAppTest, IpcRecvKeyinject_Error_ReturnsNegativeCode)
{
    g_hb_ipcfhal_recv_ret = -1;
    uint8_t frame[SMP_4KB_LEN] = {0};
    EXPECT_EQ(ipc_recv_keyinject(frame), -1);
}

/* =====================================================================
 * KeyinjectIPCCmd
 * =================================================================== */

TEST_F(MainAppTest, KeyinjectIPCCmd_UnknownMessageID_SendsGeneralError)
{
    g_ipc_rx_frame[0] = 0x99u; /* unknown message ID */
    KeyInjectHandle handle{};
    KeyinjectIPCCmd(handle);

    EXPECT_EQ(g_sec_rpmb_Msg.messageID, 0x02u);
    EXPECT_EQ(g_sec_rpmb_Msg.subfunc,   0xFFu);
    EXPECT_EQ(g_sec_rpmb_Msg.data,      0x03u);
    EXPECT_EQ(g_hb_ipcfhal_send_call_count, 1);
}

TEST_F(MainAppTest, KeyinjectIPCCmd_Subfunc01_ValidKey_SendsOKAndTriggersInjection)
{
    /* keyid=0x01, key_len=32, all stubs succeed */
    BuildKeyFrame(0x01u, 0x01u, 32u);

    KeyInjectHandle handle{};
    KeyinjectIPCCmd(handle);

    EXPECT_EQ(g_sec_rpmb_Msg.messageID, 0x02u);
    EXPECT_EQ(g_sec_rpmb_Msg.subfunc,   0x01u);
    EXPECT_EQ(g_sec_rpmb_Msg.data,      static_cast<uint8_t>(RetVal::E_RESP_OK));
    EXPECT_EQ(g_hb_ipcfhal_send_call_count, 1);
    /* injection path was taken: hb_st_key_store must have been called once */
    EXPECT_EQ(g_hb_st_key_store_call_count, 1);
}

TEST_F(MainAppTest, KeyinjectIPCCmd_Subfunc01_InvalidKeyId_SendsErrorNoInjection)
{
    BuildKeyFrame(0x01u, 0xFFu, 32u); /* invalid keyid */

    KeyInjectHandle handle{};
    KeyinjectIPCCmd(handle);

    EXPECT_EQ(g_sec_rpmb_Msg.data,
              static_cast<uint8_t>(RetVal::E_KEYID_INVALID));
    EXPECT_EQ(g_hb_st_key_store_call_count, 0); /* injection NOT triggered */
}

TEST_F(MainAppTest, KeyinjectIPCCmd_Subfunc01_KeyInitFails_SendsErrorNoInjection)
{
    g_hb_st_key_init_ret = HBST_STORE_ERR_GENERIC;
    BuildKeyFrame(0x01u, 0x01u, 32u);

    KeyInjectHandle handle{};
    KeyinjectIPCCmd(handle);

    EXPECT_EQ(g_sec_rpmb_Msg.data,
              static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
    EXPECT_EQ(g_hb_st_key_store_call_count, 0);
}

TEST_F(MainAppTest, KeyinjectIPCCmd_Subfunc03_ReturnsCurrentStatus)
{
    g_ipc_rx_frame[0] = 0x01u;
    g_ipc_rx_frame[1] = 0x03u;

    KeyInjectHandle handle{};
    handle.g_respRPMB = static_cast<uint8_t>(RetVal::E_RESP_PENDING);
    KeyinjectIPCCmd(handle);

    EXPECT_EQ(g_sec_rpmb_Msg.messageID, 0x02u);
    EXPECT_EQ(g_sec_rpmb_Msg.subfunc,   0x03u);
    EXPECT_EQ(g_sec_rpmb_Msg.data,
              static_cast<uint8_t>(RetVal::E_RESP_PENDING));
    EXPECT_EQ(g_hb_ipcfhal_send_call_count, 1);
}

TEST_F(MainAppTest, KeyinjectIPCCmd_Subfunc03_AfterSuccessfulInjection_ReturnsOK)
{
    /* First run subfunc01 to inject, then subfunc03 to query status */
    BuildKeyFrame(0x01u, 0x01u, 32u);
    KeyInjectHandle handle{};
    KeyinjectIPCCmd(handle); /* subfunc01 – injection happens */

    /* Reset frame/counters for the subfunc03 query */
    g_hb_ipcfhal_send_call_count = 0;
    memset(g_ipc_rx_frame, 0, sizeof(g_ipc_rx_frame));
    g_ipc_rx_frame[0] = 0x01u;
    g_ipc_rx_frame[1] = 0x03u;

    KeyinjectIPCCmd(handle); /* subfunc03 */

    EXPECT_EQ(g_sec_rpmb_Msg.subfunc, 0x03u);
    EXPECT_EQ(g_sec_rpmb_Msg.data,
              static_cast<uint8_t>(RetVal::E_RESP_OK));
}

TEST_F(MainAppTest, KeyinjectIPCCmd_UnknownSubfunc_SendsGeneralError)
{
    g_ipc_rx_frame[0] = 0x01u;
    g_ipc_rx_frame[1] = 0x99u; /* unknown subfunc */

    KeyInjectHandle handle{};
    KeyinjectIPCCmd(handle);

    EXPECT_EQ(g_sec_rpmb_Msg.subfunc, 0xFFu);
    EXPECT_EQ(g_sec_rpmb_Msg.data,    0x03u);
    EXPECT_EQ(g_hb_ipcfhal_send_call_count, 1);
}

/* =====================================================================
 * initialize_ipc_sec
 * =================================================================== */

TEST_F(MainAppTest, InitializeIpcSec_AllSucceed_ReturnsTrueAndSetsBothFlags)
{
    EXPECT_TRUE(initialize_ipc_sec());
    EXPECT_TRUE(flag_initialized);
    EXPECT_TRUE(flag_initialized_tx);
}

TEST_F(MainAppTest, InitializeIpcSec_RxGetchanFails_ReturnsFalse)
{
    g_hb_ipcfhal_getchan_ret = -1;
    EXPECT_FALSE(initialize_ipc_sec());
    EXPECT_FALSE(flag_initialized);
}

TEST_F(MainAppTest, InitializeIpcSec_RxInitFails_ReturnsFalse)
{
    g_hb_ipcfhal_init_ret = -1;
    EXPECT_FALSE(initialize_ipc_sec());
    EXPECT_FALSE(flag_initialized);
}

TEST_F(MainAppTest, InitializeIpcSec_RxConfigFails_ReturnsFalse)
{
    g_hb_ipcfhal_config_ret = -1;
    EXPECT_FALSE(initialize_ipc_sec());
    EXPECT_FALSE(flag_initialized);
    EXPECT_FALSE(flag_initialized_tx);
}

TEST_F(MainAppTest, InitializeIpcSec_TxGetchanFails_ReturnsFalse)
{
    /* Bypass RX block by pretending it is already done */
    flag_initialized        = true;
    g_hb_ipcfhal_getchan_ret = -1;
    EXPECT_FALSE(initialize_ipc_sec());
    EXPECT_FALSE(flag_initialized_tx);
}

TEST_F(MainAppTest, InitializeIpcSec_TxInitFails_ReturnsFalse)
{
    flag_initialized      = true;
    g_hb_ipcfhal_init_ret = -1;
    EXPECT_FALSE(initialize_ipc_sec());
    EXPECT_FALSE(flag_initialized_tx);
}

TEST_F(MainAppTest, InitializeIpcSec_TxConfigFails_ReturnsFalse)
{
    flag_initialized        = true;
    g_hb_ipcfhal_config_ret = -1;
    EXPECT_FALSE(initialize_ipc_sec());
    EXPECT_FALSE(flag_initialized_tx);
}

TEST_F(MainAppTest, InitializeIpcSec_AlreadyInitialized_ReturnsTrueWithoutCallingIpc)
{
    flag_initialized    = true;
    flag_initialized_tx = true;
    /* Even with failing stubs no IPC call is made */
    g_hb_ipcfhal_getchan_ret = -1;
    EXPECT_TRUE(initialize_ipc_sec());
}

/* =====================================================================
 * cleanup_ipc
 * =================================================================== */

TEST_F(MainAppTest, CleanupIpc_BothInitialized_CallsDeinitTwice)
{
    flag_initialized    = true;
    flag_initialized_tx = true;
    cleanup_ipc();
    EXPECT_EQ(g_hb_ipcfhal_deinit_call_count, 2);
}

TEST_F(MainAppTest, CleanupIpc_NeitherInitialized_DoesNotCallDeinit)
{
    cleanup_ipc();
    EXPECT_EQ(g_hb_ipcfhal_deinit_call_count, 0);
}

TEST_F(MainAppTest, CleanupIpc_OnlyRxInitialized_CallsDeinitOnce)
{
    flag_initialized = true;
    cleanup_ipc();
    EXPECT_EQ(g_hb_ipcfhal_deinit_call_count, 1);
}

TEST_F(MainAppTest, CleanupIpc_OnlyTxInitialized_CallsDeinitOnce)
{
    flag_initialized_tx = true;
    cleanup_ipc();
    EXPECT_EQ(g_hb_ipcfhal_deinit_call_count, 1);
}

/* =====================================================================
 * KeyInjectionApp public interface
 * =================================================================== */

TEST_F(MainAppTest, KeyInjectionApp_Init_DoesNotThrow)
{
    Executable::KeyInjectionApp app;
    EXPECT_NO_THROW(app.Init());
}

TEST_F(MainAppTest, KeyInjectionApp_Run_DoesNotThrow)
{
    Executable::KeyInjectionApp app;
    EXPECT_NO_THROW(app.Run());
}

TEST_F(MainAppTest, KeyInjectionApp_StartStopIPCPollThread_JoinsCleanly)
{
    /* hb_ipcfhal_recv returns immediately (stub), so the thread exits
     * quickly once g_endflag is set by StopIPCPollThread().
     * Note: the thread has a 1-second startup delay before entering its
     * poll loop, so this test takes approximately 1 second to complete. */
    g_hb_ipcfhal_recv_ret = -static_cast<int32_t>(IPCF_HAL_E_TIMEOUT);

    Executable::KeyInjectionApp app;
    app.StartIPCPollThread();
    app.StopIPCPollThread();

    /* If we reach here the thread started and joined without deadlock. */
    SUCCEED();
}

TEST_F(MainAppTest, StopIPCPollThread_ThreadNotStarted_SkipsJoinWithoutCrash)
{
    /* g_ipcPollThread is default-constructed (not joinable) because
     * StartIPCPollThread() was never called.  StopIPCPollThread() must
     * silently skip the join body when joinable() returns false. */
    Executable::KeyInjectionApp app;

    /* Must not crash, throw, or block. */
    EXPECT_NO_THROW(app.StopIPCPollThread());

    /* g_endflag should still be set to true by StopIPCPollThread(). */
    EXPECT_TRUE(g_endflag.load());
}

/* =====================================================================
 * ReadIPCdataPerEachcycle_sec – while-loop coverage
 *
 * All three tests wait 1500 ms (> IPC_STARTUP_DELAY_MS = 1000 ms) so
 * that g_endflag is still false when the thread first evaluates the
 * while condition, guaranteeing the loop body is reached.
 * =================================================================== */

TEST_F(MainAppTest, ReadIPCPoll_EntersWhileLoop_WhenEndflagFalse)
{
    /* Stub returns timeout immediately so the thread never blocks.
     * g_endflag is false at start, so the thread enters the while loop.
     * We wait past the 1-second startup delay, then stop. */
    g_hb_ipcfhal_recv_ret = -static_cast<int32_t>(IPCF_HAL_E_TIMEOUT);

    Executable::KeyInjectionApp app;
    app.StartIPCPollThread();

    /* Wait past IPC_STARTUP_DELAY_MS so the thread enters the loop */
    std::this_thread::sleep_for(std::chrono::milliseconds(1500));

    app.StopIPCPollThread();

    /* Clean join confirms while-condition was evaluated and loop exited. */
    SUCCEED();
}

TEST_F(MainAppTest, ReadIPCPoll_RecvRetPositive_ProcessesFrameAndClearsBuffer)
{
    /* Stub returns a positive byte count -> recv_ret > 0 branch is taken.
     * The frame is all zeros (messageID=0) so the "unknown message ID"
     * path fires and issues exactly one IPC send per iteration.
     * After processing, the SUT resets g_ipc_recv_len to 0. */
    g_hb_ipcfhal_recv_ret = 8; /* positive -> inner if taken */

    Executable::KeyInjectionApp app;
    app.StartIPCPollThread();

    /* Wait past startup delay + at least one full recv + process cycle */
    std::this_thread::sleep_for(std::chrono::milliseconds(1500));

    app.StopIPCPollThread();

    /* At least one frame was dispatched to KeyinjectIPCCmd */
    EXPECT_GE(g_hb_ipcfhal_send_call_count, 1);

    /* recv_len is reset to 0U after each successful processing */
    EXPECT_EQ(g_ipc_recv_len, 0U);
}

TEST_F(MainAppTest, ReadIPCPoll_RecvRetTimeout_SkipsProcessingNoSendCalled)
{
    /* Stub returns timeout -> recv_ret > 0 is false -> inner if skipped,
     * no KeyinjectIPCCmd call, no IPC send, recv_len stays 0. */
    g_hb_ipcfhal_recv_ret = -static_cast<int32_t>(IPCF_HAL_E_TIMEOUT);

    Executable::KeyInjectionApp app;
    app.StartIPCPollThread();

    /* Wait past startup delay to ensure at least one recv cycle runs */
    std::this_thread::sleep_for(std::chrono::milliseconds(1500));

    app.StopIPCPollThread();

    /* Inner if was never taken: no IPC send and recv_len still zero */
    EXPECT_EQ(g_hb_ipcfhal_send_call_count, 0);
    EXPECT_EQ(g_ipc_recv_len, 0U);
}
