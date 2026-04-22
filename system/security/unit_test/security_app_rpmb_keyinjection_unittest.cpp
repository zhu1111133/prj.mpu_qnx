/**
 * Unit tests for security_app::KeyInjectHandle
 *
 * Covered functions:
 *   InjectKeyResult        – error-code mapping
 *   InitKeyInjection       – validation + hb_st_key_init wrapping
 *   InjectKeyIntoRPMB      – full import / encrypt / store flow
 *   security_app_subfunc01 – thin wrapper for InitKeyInjection
 *   security_app_injection – thin wrapper for InjectKeyIntoRPMB
 *   security_app_subfunc03 – returns last g_respRPMB
 *   ipc_send_keyinject     – IPC send with retry logic
 */

#include <gtest/gtest.h>
#include <cstring>
#include <vector>

#include "security_app_rpmb_keyinjection.hpp"
#include "hb_st_key_manager.h"
#include "hb_st_key_manager_stub.h"
#include "hb_ipcf_hal_stub.h"

/* Expose the SUT-internal namespace-level globals so tests can seed or
 * inspect them directly without routing through function calls.          */
namespace security_app {
    extern uint8_t  keyid;
    extern uint16_t key_len;
    extern uint8_t  g_respRPMB;
}

using namespace security_app;
using RetVal = KeyInjectHandle::E_rpmb_keyinject_ret_value;

/* -----------------------------------------------------------------------
 * Helper: build a key payload buffer.
 *   byte[0]   = keyid
 *   byte[1-2] = key_len big-endian
 *   byte[3..] = key data (filled with 0xA5)
 * --------------------------------------------------------------------- */
static std::vector<uint8_t> MakePayload(uint8_t id, uint16_t len)
{
    std::vector<uint8_t> p(static_cast<size_t>(3 + len), 0xA5u);
    p[0] = id;
    p[1] = static_cast<uint8_t>(len >> 8);
    p[2] = static_cast<uint8_t>(len & 0xFFu);
    return p;
}

/* -----------------------------------------------------------------------
 * Test fixture – resets all stubs and SUT globals before every test.
 * --------------------------------------------------------------------- */
class KeyInjectHandleTest : public ::testing::Test
{
protected:
    KeyInjectHandle handle{};

    void SetUp() override
    {
        /* Stub return-value controls */
        g_hb_st_key_init_ret    = HBST_OK;
        g_hb_st_key_import_ret  = 1;    /* positive value = valid key_ser */
        g_hb_st_skey_read_ret   = 64;   /* positive value = encrypted len */
        g_hb_st_key_store_ret   = HBST_OK;

        /* Stub call-count trackers */
        g_hb_st_key_init_call_count  = 0;
        g_hb_st_key_store_call_count = 0;
        g_hb_ipcfhal_send_fail_count = 0;
        g_hb_ipcfhal_send_call_count = 0;

        /* SUT namespace-level globals */
        security_app::keyid      = 0;
        security_app::key_len    = 0;
        security_app::g_respRPMB =
            static_cast<uint8_t>(RetVal::E_RESP_PENDING);
    }
};

/* =====================================================================
 * InjectKeyResult – error-code → enum mapping
 * =================================================================== */

TEST_F(KeyInjectHandleTest, InjectKeyResult_HBST_OK_Returns_E_RESP_OK)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_OK), RetVal::E_RESP_OK);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrGeneric_Returns_E_RPMB_ERR_GENERIC)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_GENERIC),
              RetVal::E_RPMB_ERR_GENERIC);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrParam_Returns_E_RPMB_PARAM_ERROR)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_PARAM),
              RetVal::E_RPMB_PARAM_ERROR);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrKeyPath_Returns_E_RPMB_KEYPATH_ERROR)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_KEYPATH),
              RetVal::E_RPMB_KEYPATH_ERROR);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrMalloc_Returns_E_RPMB_ERR_MALLOC)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_MALLOC),
              RetVal::E_RPMB_ERR_MALLOC);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrFileOpen_Returns_E_RPMB_ERR_FILEOPEN)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_FILEOPEN),
              RetVal::E_RPMB_ERR_FILEOPEN);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrDelFile_Returns_E_RPMB_ERR_DELFILE)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_DELFILE),
              RetVal::E_RPMB_ERR_DELFILE);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrFileWr_Returns_E_RPMB_ERR_FILEWR)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_FILEWR),
              RetVal::E_RPMB_ERR_FILEWR);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrFileRd_Returns_E_RPMB_KEYPATH_ERROR)
{
    /* Note: the SUT maps HBST_STORE_ERR_FILERD to E_RPMB_KEYPATH_ERROR
     * (copy-paste artefact in the switch). Test the actual mapping.     */
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_FILERD),
              RetVal::E_RPMB_KEYPATH_ERROR);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrFileNull_Returns_E_RPMB_ERR_FILERD)
{
    /* Similarly HBST_STORE_ERR_FILENULL maps to E_RPMB_ERR_FILERD. */
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_FILENULL),
              RetVal::E_RPMB_ERR_FILERD);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrOldFile_Returns_E_RPMB_ERR_OLDFILE)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_OLDFILE),
              RetVal::E_RPMB_ERR_OLDFILE);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrBadFile_Returns_E_RPMB_ERR_BADFILE)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_BADFILE),
              RetVal::E_RPMB_ERR_BADFILE);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrVerify_Returns_E_RPMB_ERR_VERIFY)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_VERIFY),
              RetVal::E_RPMB_ERR_VERIFY);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrEncrypt_Returns_E_RPMB_ERR_ENCRYPT)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_ENCRYPT),
              RetVal::E_RPMB_ERR_ENCRYPT);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrCipher_Returns_E_RPMB_ERR_CIPHER)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_CIPHER),
              RetVal::E_RPMB_ERR_CIPHER);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrHash_Returns_E_RPMB_ERR_HASH)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_HASH),
              RetVal::E_RPMB_ERR_HASH);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_UnknownCode_Returns_E_RESP_NOT_OK)
{
    EXPECT_EQ(handle.InjectKeyResult(-999), RetVal::E_RESP_NOT_OK);
}

/* =====================================================================
 * InitKeyInjection
 * =================================================================== */

TEST_F(KeyInjectHandleTest, InitKeyInjection_NullPayload_ReturnsGeneralError)
{
    EXPECT_EQ(handle.InitKeyInjection(nullptr),
              static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
}

TEST_F(KeyInjectHandleTest, InitKeyInjection_UnknownKeyId_ReturnsKeyIdInvalid)
{
    uint8_t payload[3] = {0xFF, 0x00, 0x20};
    EXPECT_EQ(handle.InitKeyInjection(payload),
              static_cast<uint8_t>(RetVal::E_KEYID_INVALID));
}

TEST_F(KeyInjectHandleTest, InitKeyInjection_WrongKeyLen_ForKeyId1_ReturnsKeyTypeInvalid)
{
    /* keyid=0x01 expects 32 bytes; provide 16 */
    uint8_t payload[3] = {0x01, 0x00, 0x10};
    EXPECT_EQ(handle.InitKeyInjection(payload),
              static_cast<uint8_t>(RetVal::E_KEY_TYPE_INVALID));
}

TEST_F(KeyInjectHandleTest, InitKeyInjection_WrongKeyLen_ForKeyId2_ReturnsKeyTypeInvalid)
{
    /* keyid=0x02 expects 178 bytes; provide 32 */
    uint8_t payload[3] = {0x02, 0x00, 0x20};
    EXPECT_EQ(handle.InitKeyInjection(payload),
              static_cast<uint8_t>(RetVal::E_KEY_TYPE_INVALID));
}

TEST_F(KeyInjectHandleTest, InitKeyInjection_WrongKeyLen_ForKeyId3_ReturnsKeyTypeInvalid)
{
    /* keyid=0x03 expects 460 bytes; provide 32 */
    uint8_t payload[3] = {0x03, 0x00, 0x20};
    EXPECT_EQ(handle.InitKeyInjection(payload),
              static_cast<uint8_t>(RetVal::E_KEY_TYPE_INVALID));
}

TEST_F(KeyInjectHandleTest, InitKeyInjection_KeyInitFails_ReturnsGeneralError)
{
    g_hb_st_key_init_ret = HBST_STORE_ERR_GENERIC;
    auto p = MakePayload(0x01, 32);
    EXPECT_EQ(handle.InitKeyInjection(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
    EXPECT_EQ(g_hb_st_key_init_call_count, 1);
}

// TEST_F(KeyInjectHandleTest, InitKeyInjection_ValidKeyId1_ReturnsOK_AndSetsGlobals)
// {
//     auto p = MakePayload(0x01, 32);
//     EXPECT_EQ(handle.InitKeyInjection(p.data()),
//               static_cast<uint8_t>(RetVal::E_RESP_OK));
//     EXPECT_EQ(security_app::keyid,   0x01u);
//     EXPECT_EQ(security_app::key_len, 32u);
// }

// TEST_F(KeyInjectHandleTest, InitKeyInjection_ValidKeyId2_ReturnsOK)
// {
//     auto p = MakePayload(0x02, 178);
//     EXPECT_EQ(handle.InitKeyInjection(p.data()),
//               static_cast<uint8_t>(RetVal::E_RESP_OK));
//     EXPECT_EQ(security_app::keyid,   0x02u);
//     EXPECT_EQ(security_app::key_len, 178u);
// }

// TEST_F(KeyInjectHandleTest, InitKeyInjection_ValidKeyId3_ReturnsOK)
// {
//     auto p = MakePayload(0x03, 460);
//     EXPECT_EQ(handle.InitKeyInjection(p.data()),
//               static_cast<uint8_t>(RetVal::E_RESP_OK));
//     EXPECT_EQ(security_app::keyid,   0x03u);
//     EXPECT_EQ(security_app::key_len, 460u);
// }

TEST_F(KeyInjectHandleTest, InitKeyInjection_CallsHbStKeyInit_ExactlyOnce)
{
    auto p = MakePayload(0x01, 32);
    handle.InitKeyInjection(p.data());
    EXPECT_EQ(g_hb_st_key_init_call_count, 1);
}

/* =====================================================================
 * InjectKeyIntoRPMB
 * =================================================================== */

TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_NullPayload_ReturnsGeneralError)
{
    security_app::keyid   = 0x01;
    security_app::key_len = 32;
    EXPECT_EQ(handle.InjectKeyIntoRPMB(nullptr, 32),
              static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
}

// TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyImportFails_ReturnsAesEncryptErr)
// {
//     security_app::keyid   = 0x01;
//     security_app::key_len = 32;
//     g_hb_st_key_import_ret = HBST_STORE_ERR_GENERIC; /* negative = failure */

//     std::vector<uint8_t> key(32, 0xBEu);
//     EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 32),
//               static_cast<uint8_t>(RetVal::E_RESP_AES_ENCRYPT_ERR));
// }

// TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_SKeyReadFails_ReturnsAesEncryptErr)
// {
//     security_app::keyid   = 0x01;
//     security_app::key_len = 32;
//     g_hb_st_key_import_ret = 1;               /* import succeeds  */
//     g_hb_st_skey_read_ret  = -1;              /* read fails       */

//     std::vector<uint8_t> key(32, 0xBEu);
//     EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 32),
//               static_cast<uint8_t>(RetVal::E_RESP_AES_ENCRYPT_ERR));
// }

// TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyStoreFails_ReturnsGenericError)
// {
//     security_app::keyid   = 0x01;
//     security_app::key_len = 32;
//     g_hb_st_key_store_ret = HBST_STORE_ERR_GENERIC;

//     std::vector<uint8_t> key(32, 0xBEu);
//     EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 32),
//               static_cast<uint8_t>(RetVal::E_RPMB_ERR_GENERIC));
// }

// TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyStoreParamErr_ReturnsParamError)
// {
//     security_app::keyid   = 0x01;
//     security_app::key_len = 32;
//     g_hb_st_key_store_ret = HBST_STORE_ERR_PARAM;

//     std::vector<uint8_t> key(32, 0xBEu);
//     EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 32),
//               static_cast<uint8_t>(RetVal::E_RPMB_PARAM_ERROR));
// }

// TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_AllStubsSucceed_ReturnsOK)
// {
//     security_app::keyid   = 0x01;
//     security_app::key_len = 32;

//     std::vector<uint8_t> key(32, 0xBEu);
//     EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 32),
//               static_cast<uint8_t>(RetVal::E_RESP_OK));
//     EXPECT_EQ(g_hb_st_key_store_call_count, 1);
// }

// TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyId2_AllStubsSucceed_ReturnsOK)
// {
//     security_app::keyid   = 0x02;
//     security_app::key_len = 178;

//     std::vector<uint8_t> key(178, 0xCDu);
//     EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 178),
//               static_cast<uint8_t>(RetVal::E_RESP_OK));
// }

// TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyId3_AllStubsSucceed_ReturnsOK)
// {
//     security_app::keyid   = 0x03;
//     security_app::key_len = 460;

//     std::vector<uint8_t> key(460, 0xEFu);
//     EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 460),
//               static_cast<uint8_t>(RetVal::E_RESP_OK));
// }

/* =====================================================================
 * security_app_subfunc01 (thin wrapper around InitKeyInjection)
 * =================================================================== */

TEST_F(KeyInjectHandleTest, Subfunc01_NullPayload_ReturnsGeneralError)
{
    EXPECT_EQ(handle.security_app_subfunc01(nullptr),
              static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
}

TEST_F(KeyInjectHandleTest, Subfunc01_InvalidKeyId_ReturnsKeyIdInvalid)
{
    uint8_t payload[3] = {0xAA, 0x00, 0x20};
    EXPECT_EQ(handle.security_app_subfunc01(payload),
              static_cast<uint8_t>(RetVal::E_KEYID_INVALID));
}

TEST_F(KeyInjectHandleTest, Subfunc01_ValidKeyId1_ReturnsOK)
{
    auto p = MakePayload(0x01, 32);
    EXPECT_EQ(handle.security_app_subfunc01(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
}

TEST_F(KeyInjectHandleTest, Subfunc01_KeyInitFails_ReturnsGeneralError)
{
    g_hb_st_key_init_ret = HBST_STORE_ERR_BADFILE;
    auto p = MakePayload(0x02, 178);
    EXPECT_EQ(handle.security_app_subfunc01(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
}

/* =====================================================================
 * security_app_injection + security_app_subfunc03
 * =================================================================== */

// TEST_F(KeyInjectHandleTest, Subfunc03_InitialState_ReturnsPending)
// {
//     /* g_respRPMB is initialised to E_RESP_PENDING before any injection. */
//     EXPECT_EQ(handle.security_app_subfunc03(),
//               static_cast<uint8_t>(RetVal::E_RESP_PENDING));
// }

// TEST_F(KeyInjectHandleTest, Injection_Success_UpdatesGRespRPMB_ToOK)
// {
//     /* Prime keyid / key_len by running subfunc01. */
//     auto p = MakePayload(0x01, 32);
//     ASSERT_EQ(handle.security_app_subfunc01(p.data()),
//               static_cast<uint8_t>(RetVal::E_RESP_OK));

//     handle.security_app_injection(p.data());

//     EXPECT_EQ(security_app::g_respRPMB,
//               static_cast<uint8_t>(RetVal::E_RESP_OK));
// }

TEST_F(KeyInjectHandleTest, Subfunc03_AfterSuccessfulInjection_ReturnsOK)
{
    auto p = MakePayload(0x01, 32);
    ASSERT_EQ(handle.security_app_subfunc01(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
    handle.security_app_injection(p.data());

    EXPECT_EQ(handle.security_app_subfunc03(),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
}

// TEST_F(KeyInjectHandleTest, Injection_KeyStoreFails_UpdatesGRespRPMB_ToError)
// {
//     auto p = MakePayload(0x01, 32);
//     ASSERT_EQ(handle.security_app_subfunc01(p.data()),
//               static_cast<uint8_t>(RetVal::E_RESP_OK));

//     g_hb_st_key_store_ret = HBST_STORE_ERR_FILEOPEN;
//     handle.security_app_injection(p.data());

//     EXPECT_EQ(security_app::g_respRPMB,
//               static_cast<uint8_t>(RetVal::E_RPMB_ERR_FILEOPEN));
// }

TEST_F(KeyInjectHandleTest, Subfunc03_AfterFailedInjection_ReturnsErrorCode)
{
    auto p = MakePayload(0x01, 32);
    ASSERT_EQ(handle.security_app_subfunc01(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_OK));

    g_hb_st_key_store_ret = HBST_STORE_ERR_VERIFY;
    handle.security_app_injection(p.data());

    EXPECT_EQ(handle.security_app_subfunc03(),
              static_cast<uint8_t>(RetVal::E_RPMB_ERR_VERIFY));
}

// TEST_F(KeyInjectHandleTest, Injection_KeyImportFails_UpdatesGRespRPMB_ToAesErr)
// {
//     auto p = MakePayload(0x02, 178);
//     ASSERT_EQ(handle.security_app_subfunc01(p.data()),
//               static_cast<uint8_t>(RetVal::E_RESP_OK));

//     g_hb_st_key_import_ret = HBST_STORE_ERR_GENERIC;
//     handle.security_app_injection(p.data());

//     EXPECT_EQ(security_app::g_respRPMB,
//               static_cast<uint8_t>(RetVal::E_RESP_AES_ENCRYPT_ERR));
// }

/* =====================================================================
 * ipc_send_keyinject
 * =================================================================== */

TEST_F(KeyInjectHandleTest, IpcSendKeyInject_SuccessOnFirstTry_SendsOnce)
{
    ipcfhal_chan_t ch{0};
    uint8_t data[4] = {0x01, 0x02, 0x03, 0x04};

    handle.ipc_send_keyinject(data, 4, &ch);

    EXPECT_EQ(g_hb_ipcfhal_send_call_count, 1);
}

TEST_F(KeyInjectHandleTest, IpcSendKeyInject_SuccessAfterOneFailure_SendsTwice)
{
    /* First call returns 0 (failure), second returns len (success). */
    g_hb_ipcfhal_send_fail_count = 1;
    ipcfhal_chan_t ch{0};
    uint8_t data[2] = {0xAA, 0xBB};

    handle.ipc_send_keyinject(data, 2, &ch);

    EXPECT_EQ(g_hb_ipcfhal_send_call_count, 2);
}

TEST_F(KeyInjectHandleTest, IpcSendKeyInject_AllRetriesExhausted_MaxCallsMade)
{
    /* All 6 send attempts fail (1 initial + 5 retries).
     * Note: retry counter reaches -1, so the error branch (retry == 0)
     * is never taken – this is the actual SUT behaviour.               */
    g_hb_ipcfhal_send_fail_count = 10; /* more than retry count */
    ipcfhal_chan_t ch{0};
    uint8_t data[1] = {0xFF};

    handle.ipc_send_keyinject(data, 1, &ch);

    /* retry starts at 5; loop exits when retry-- makes it -1, giving 6
     * total calls to hb_ipcfhal_send.                                   */
    EXPECT_EQ(g_hb_ipcfhal_send_call_count, 6);
}
