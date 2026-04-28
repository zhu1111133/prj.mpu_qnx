
#include <gtest/gtest.h>
#include <cstring>
#include <vector>

#include "security_app_rpmb_keyinjection.hpp"
#include "hb_st_key_manager.h"
#include "hb_st_key_manager_stub.h"
#include "hb_ipcf_hal_stub.h"

using namespace security_app;
using RetVal = KeyInjectHandle::E_rpmb_keyinject_ret_value;

// -----------------------------------------------------------------------
// Helper: build a key payload buffer.
//   byte[0]   = keyid
//   byte[1-2] = key_len big-endian
//   byte[3..] = key data (filled with 0xA5)
// -----------------------------------------------------------------------
static std::vector<uint8_t> MakePayload(uint8_t id, uint16_t len)
{
    std::vector<uint8_t> p(static_cast<size_t>(3 + len), 0xA5u);
    p[0] = id;
    p[1] = static_cast<uint8_t>(len >> 8);
    p[2] = static_cast<uint8_t>(len & 0xFFu);
    return p;
}

// -----------------------------------------------------------------------
// Test fixture – resets all stubs and SUT globals before every test.
// -----------------------------------------------------------------------
class KeyInjectHandleTest : public ::testing::Test
{
protected:
    KeyInjectHandle handle{};

    void SetUp() override
    {
        // Stub return-value controls
        g_hb_st_key_init_ret    = HBST_OK;
        g_hb_st_key_import_ret  = 1;    // positive value = valid key_ser
        g_hb_st_skey_read_ret   = 64;   // positive value = encrypted len
        g_hb_st_key_store_ret   = HBST_OK;

        // Stub call-count trackers
        g_hb_st_key_init_call_count  = 0;
        g_hb_st_key_store_call_count = 0;
        g_hb_ipcfhal_send_fail_count = 0;
        g_hb_ipcfhal_send_call_count = 0;

        // Reset SUT object member state
        handle.keyid      = 0;
        handle.key_len    = 0;
        handle.g_respRPMB = 0;
    }
};

// =====================================================================
// InjectKeyResult – error-code → enum mapping
// =====================================================================

// Verifies that InjectKeyResult maps HBST_OK to E_RESP_OK.
TEST_F(KeyInjectHandleTest, InjectKeyResult_HBST_OK_Returns_E_RESP_OK)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_OK), RetVal::E_RESP_OK);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_GENERIC to E_RPMB_ERR_GENERIC.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrGeneric_Returns_E_RPMB_ERR_GENERIC)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_GENERIC),
              RetVal::E_RPMB_ERR_GENERIC);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_PARAM to E_RPMB_PARAM_ERROR.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrParam_Returns_E_RPMB_PARAM_ERROR)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_PARAM),
              RetVal::E_RPMB_PARAM_ERROR);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_KEYPATH to E_RPMB_KEYPATH_ERROR.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrKeyPath_Returns_E_RPMB_KEYPATH_ERROR)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_KEYPATH),
              RetVal::E_RPMB_KEYPATH_ERROR);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_MALLOC to E_RPMB_ERR_MALLOC.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrMalloc_Returns_E_RPMB_ERR_MALLOC)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_MALLOC),
              RetVal::E_RPMB_ERR_MALLOC);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_FILEOPEN to E_RPMB_ERR_FILEOPEN.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrFileOpen_Returns_E_RPMB_ERR_FILEOPEN)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_FILEOPEN),
              RetVal::E_RPMB_ERR_FILEOPEN);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_DELFILE to E_RPMB_ERR_DELFILE.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrDelFile_Returns_E_RPMB_ERR_DELFILE)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_DELFILE),
              RetVal::E_RPMB_ERR_DELFILE);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_FILEWR to E_RPMB_ERR_FILEWR.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrFileWr_Returns_E_RPMB_ERR_FILEWR)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_FILEWR),
              RetVal::E_RPMB_ERR_FILEWR);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_FILERD to E_RPMB_ERR_FILERD.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrFileRd_Returns_E_RPMB_ERR_FILERD)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_FILERD),
              RetVal::E_RPMB_ERR_FILERD);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_FILENULL to E_RPMB_ERR_FILENULL.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrFileNull_Returns_E_RPMB_ERR_FILENULL)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_FILENULL),
              RetVal::E_RPMB_ERR_FILENULL);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_OLDFILE to E_RPMB_ERR_OLDFILE.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrOldFile_Returns_E_RPMB_ERR_OLDFILE)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_OLDFILE),
              RetVal::E_RPMB_ERR_OLDFILE);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_BADFILE to E_RPMB_ERR_BADFILE.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrBadFile_Returns_E_RPMB_ERR_BADFILE)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_BADFILE),
              RetVal::E_RPMB_ERR_BADFILE);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_VERIFY to E_RPMB_ERR_VERIFY.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrVerify_Returns_E_RPMB_ERR_VERIFY)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_VERIFY),
              RetVal::E_RPMB_ERR_VERIFY);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_ENCRYPT to E_RPMB_ERR_ENCRYPT.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrEncrypt_Returns_E_RPMB_ERR_ENCRYPT)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_ENCRYPT),
              RetVal::E_RPMB_ERR_ENCRYPT);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_CIPHER to E_RPMB_ERR_CIPHER.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrCipher_Returns_E_RPMB_ERR_CIPHER)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_CIPHER),
              RetVal::E_RPMB_ERR_CIPHER);
}

// Verifies that InjectKeyResult maps HBST_STORE_ERR_HASH to E_RPMB_ERR_HASH.
TEST_F(KeyInjectHandleTest, InjectKeyResult_ErrHash_Returns_E_RPMB_ERR_HASH)
{
    EXPECT_EQ(handle.InjectKeyResult(HBST_STORE_ERR_HASH),
              RetVal::E_RPMB_ERR_HASH);
}

// Verifies that InjectKeyResult returns E_RESP_NOT_OK for an unrecognised error code.
TEST_F(KeyInjectHandleTest, InjectKeyResult_UnknownCode_Returns_E_RESP_NOT_OK)
{
    EXPECT_EQ(handle.InjectKeyResult(-999), RetVal::E_RESP_NOT_OK);
}

// =====================================================================
// InitKeyInjection
// =====================================================================
// Verifies that InitKeyInjection returns E_RESP_GENERAL_ERROR when passed a null payload pointer.
TEST_F(KeyInjectHandleTest, InitKeyInjection_NullPayload_ReturnsGeneralError)
{
    EXPECT_EQ(handle.InitKeyInjection(nullptr),
              static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
}

// Verifies that InitKeyInjection returns E_KEYID_INVALID when the key ID in the payload is not recognised.
TEST_F(KeyInjectHandleTest, InitKeyInjection_UnknownKeyId_ReturnsKeyIdInvalid)
{
    uint8_t payload[3] = {0xFF, 0x00, 0x20};
    EXPECT_EQ(handle.InitKeyInjection(payload),
              static_cast<uint8_t>(RetVal::E_KEYID_INVALID));
}

// Verifies that InitKeyInjection returns E_KEY_TYPE_INVALID when the key length does not match key ID 0x01.
TEST_F(KeyInjectHandleTest, InitKeyInjection_WrongKeyLen_ForKeyId1_ReturnsKeyTypeInvalid)
{
    // keyid=0x01 expects 32 bytes; provide 16
    uint8_t payload[3] = {0x01, 0x00, 0x10};
    EXPECT_EQ(handle.InitKeyInjection(payload),
              static_cast<uint8_t>(RetVal::E_KEY_TYPE_INVALID));
}
// Verifies that InitKeyInjection returns E_KEY_TYPE_INVALID when the key length does not match key ID 0x02.
TEST_F(KeyInjectHandleTest, InitKeyInjection_WrongKeyLen_ForKeyId2_ReturnsKeyTypeInvalid)
{
    // keyid=0x02 expects 178 bytes; provide 32
    uint8_t payload[3] = {0x02, 0x00, 0x20};
    EXPECT_EQ(handle.InitKeyInjection(payload),
              static_cast<uint8_t>(RetVal::E_KEY_TYPE_INVALID));
}
// Verifies that InitKeyInjection returns E_KEY_TYPE_INVALID when the key length does not match key ID 0x03.
TEST_F(KeyInjectHandleTest, InitKeyInjection_WrongKeyLen_ForKeyId3_ReturnsKeyTypeInvalid)
{
    // keyid=0x03 expects 460 bytes; provide 32
    uint8_t payload[3] = {0x03, 0x00, 0x20};
    EXPECT_EQ(handle.InitKeyInjection(payload),
              static_cast<uint8_t>(RetVal::E_KEY_TYPE_INVALID));
}
// Verifies that InitKeyInjection returns E_RESP_GENERAL_ERROR when hb_st_key_init fails.
TEST_F(KeyInjectHandleTest, InitKeyInjection_KeyInitFails_ReturnsGeneralError)
{
    g_hb_st_key_init_ret = HBST_STORE_ERR_GENERIC;
    auto p = MakePayload(0x01, 32);
    EXPECT_EQ(handle.InitKeyInjection(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
    EXPECT_EQ(g_hb_st_key_init_call_count, 1);
}

// Verifies that InitKeyInjection returns E_RESP_OK for key ID 0x01 and correctly sets keyid and key_len members.
TEST_F(KeyInjectHandleTest, InitKeyInjection_ValidKeyId1_ReturnsOK_AndSetsMembers)
{
    auto p = MakePayload(0x01, 32);
    EXPECT_EQ(handle.InitKeyInjection(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
    EXPECT_EQ(handle.keyid,   static_cast<uint8_t>(0x01u));
    EXPECT_EQ(handle.key_len, static_cast<uint16_t>(32u));
}

// Verifies that InitKeyInjection returns E_RESP_OK for key ID 0x02 and sets members accordingly.
TEST_F(KeyInjectHandleTest, InitKeyInjection_ValidKeyId2_ReturnsOK)
{
    auto p = MakePayload(0x02, 182);
    EXPECT_EQ(handle.InitKeyInjection(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
    EXPECT_EQ(handle.keyid,   static_cast<uint8_t>(0x02u));
    EXPECT_EQ(handle.key_len, static_cast<uint16_t>(182u));
}

// Verifies that InitKeyInjection returns E_RESP_OK for key ID 0x03 and sets members accordingly.
TEST_F(KeyInjectHandleTest, InitKeyInjection_ValidKeyId3_ReturnsOK)
{
    auto p = MakePayload(0x03, 460);
    EXPECT_EQ(handle.InitKeyInjection(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
    EXPECT_EQ(handle.keyid,   static_cast<uint8_t>(0x03u));
    EXPECT_EQ(handle.key_len, static_cast<uint16_t>(460u));
}

// Verifies that InitKeyInjection calls hb_st_key_init exactly once for a valid payload.
TEST_F(KeyInjectHandleTest, InitKeyInjection_CallsHbStKeyInit_ExactlyOnce)
{
    auto p = MakePayload(0x01, 32);
    handle.InitKeyInjection(p.data());
    EXPECT_EQ(g_hb_st_key_init_call_count, 1);
}

// =====================================================================
// InjectKeyIntoRPMB
// =====================================================================
// Verifies that InjectKeyIntoRPMB returns E_RESP_GENERAL_ERROR when the key data pointer is null.
TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_NullPayload_ReturnsGeneralError)
{
    handle.keyid   = 0x01;
    handle.key_len = 32;
    EXPECT_EQ(handle.InjectKeyIntoRPMB(nullptr, 32),
              static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
}

// Verifies that InjectKeyIntoRPMB returns E_RESP_GENERAL_ERROR when the size parameter is zero.
TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_ZeroSize_ReturnsGeneralError)
{
    handle.keyid   = 0x01;
    handle.key_len = 32;
    std::vector<uint8_t> key(32, 0xBEu);
    EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 0),
              static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
}

// Verifies that InjectKeyIntoRPMB returns E_RESP_AES_ENCRYPT_ERR when hb_st_key_import fails.
TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyImportFails_ReturnsAesEncryptErr)
{
    handle.keyid   = 0x01;
    handle.key_len = 32;
    g_hb_st_key_import_ret = HBST_STORE_ERR_GENERIC; // negative = failure

    std::vector<uint8_t> key(32, 0xBEu);
    EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 32),
              static_cast<uint8_t>(RetVal::E_RESP_AES_ENCRYPT_ERR));
}
// Verifies that InjectKeyIntoRPMB returns E_RESP_AES_ENCRYPT_ERR when hb_st_skey_read fails.
TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_SKeyReadFails_ReturnsAesEncryptErr)
{
    handle.keyid   = 0x01;
    handle.key_len = 32;
    g_hb_st_key_import_ret = 1;    // import succeeds
    g_hb_st_skey_read_ret  = -1;   // read fails

    std::vector<uint8_t> key(32, 0xBEu);
    EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 32),
              static_cast<uint8_t>(RetVal::E_RESP_AES_ENCRYPT_ERR));
}
// Verifies that InjectKeyIntoRPMB maps a generic key-store failure to E_RPMB_ERR_GENERIC.
TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyStoreFails_ReturnsGenericError)
{
    handle.keyid   = 0x01;
    handle.key_len = 32;
    g_hb_st_key_store_ret = HBST_STORE_ERR_GENERIC;

    std::vector<uint8_t> key(32, 0xBEu);
    EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 32),
              static_cast<uint8_t>(RetVal::E_RPMB_ERR_GENERIC));
}

// Verifies that InjectKeyIntoRPMB maps a parameter key-store error to E_RPMB_PARAM_ERROR.
TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyStoreParamErr_ReturnsParamError)
{
    handle.keyid   = 0x01;
    handle.key_len = 32;
    g_hb_st_key_store_ret = HBST_STORE_ERR_PARAM;

    std::vector<uint8_t> key(32, 0xBEu);
    EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 32),
              static_cast<uint8_t>(RetVal::E_RPMB_PARAM_ERROR));
}

// Verifies that InjectKeyIntoRPMB returns E_RESP_OK and calls key store once when all stubs succeed for key ID 0x01.
TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_AllStubsSucceed_ReturnsOK)
{
    handle.keyid   = 0x01;
    handle.key_len = 32;

    std::vector<uint8_t> key(32, 0xBEu);
    EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 32),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
    EXPECT_EQ(g_hb_st_key_store_call_count, 1);
}

// Verifies that InjectKeyIntoRPMB returns E_RESP_OK for key ID 0x02 when all stubs succeed.
TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyId2_AllStubsSucceed_ReturnsOK)
{
    handle.keyid   = 0x02;
    handle.key_len = 182;

    std::vector<uint8_t> key(182, 0xCDu);
    EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 182),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
}

// Verifies that InjectKeyIntoRPMB returns E_RESP_OK for key ID 0x03 when all stubs succeed.
TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyId3_AllStubsSucceed_ReturnsOK)
{
    handle.keyid   = 0x03;
    handle.key_len = 460;

    std::vector<uint8_t> key(460, 0xEFu);
    EXPECT_EQ(handle.InjectKeyIntoRPMB(key.data(), 460),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
}

// =====================================================================
// security_app_subfunc01 (thin wrapper around InitKeyInjection)
// =====================================================================
// Verifies that security_app_subfunc01 returns E_RESP_GENERAL_ERROR when passed a null pointer.
TEST_F(KeyInjectHandleTest, Subfunc01_NullPayload_ReturnsGeneralError)
{
    EXPECT_EQ(handle.security_app_subfunc01(nullptr),
              static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
}

// Verifies that security_app_subfunc01 returns E_KEYID_INVALID for an unrecognised key ID.
TEST_F(KeyInjectHandleTest, Subfunc01_InvalidKeyId_ReturnsKeyIdInvalid)
{
    uint8_t payload[3] = {0xAA, 0x00, 0x20};
    EXPECT_EQ(handle.security_app_subfunc01(payload),
              static_cast<uint8_t>(RetVal::E_KEYID_INVALID));
}

// Verifies that security_app_subfunc01 returns E_RESP_OK for a valid key ID 0x01 payload.
TEST_F(KeyInjectHandleTest, Subfunc01_ValidKeyId1_ReturnsOK)
{
    auto p = MakePayload(0x01, 32);
    EXPECT_EQ(handle.security_app_subfunc01(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
}

// Verifies that security_app_subfunc01 returns E_RESP_OK for a valid key ID 0x02 payload.
TEST_F(KeyInjectHandleTest, Subfunc01_ValidKeyId2_ReturnsOK)
{
    auto p = MakePayload(0x02, 182);
    EXPECT_EQ(handle.security_app_subfunc01(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
}

// Verifies that security_app_subfunc01 returns E_RESP_OK for a valid key ID 0x03 payload.
TEST_F(KeyInjectHandleTest, Subfunc01_ValidKeyId3_ReturnsOK)
{
    auto p = MakePayload(0x03, 460);
    EXPECT_EQ(handle.security_app_subfunc01(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
}

// Verifies that security_app_subfunc01 returns E_RESP_GENERAL_ERROR when hb_st_key_init fails.
TEST_F(KeyInjectHandleTest, Subfunc01_KeyInitFails_ReturnsGeneralError)
{
    g_hb_st_key_init_ret = HBST_STORE_ERR_BADFILE;
    auto p = MakePayload(0x02, 182); // use correct length so key_init is actually reached
    EXPECT_EQ(handle.security_app_subfunc01(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
}

// =====================================================================
// security_app_injection + security_app_subfunc03
// =====================================================================
// Verifies that security_app_subfunc03 returns E_RESP_OK in the initial state (g_respRPMB == 0).
TEST_F(KeyInjectHandleTest, Subfunc03_InitialState_ReturnsOK)
{
    // handle.g_respRPMB is value-initialised to 0 (E_RESP_OK).
    EXPECT_EQ(handle.security_app_subfunc03(),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
}
// Verifies that security_app_injection sets g_respRPMB to E_RESP_OK after a successful injection.
TEST_F(KeyInjectHandleTest, Injection_Success_SetsGRespRPMB_ToOK)
{
    auto p = MakePayload(0x01, 32);
    ASSERT_EQ(handle.security_app_subfunc01(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_OK));

    handle.security_app_injection(p.data());

    EXPECT_EQ(handle.g_respRPMB,
              static_cast<uint8_t>(RetVal::E_RESP_OK));
}

// Verifies that security_app_subfunc03 returns E_RESP_OK after a successful injection sequence.
TEST_F(KeyInjectHandleTest, Subfunc03_AfterSuccessfulInjection_ReturnsOK)
{
    auto p = MakePayload(0x01, 32);
    ASSERT_EQ(handle.security_app_subfunc01(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
    handle.security_app_injection(p.data());

    EXPECT_EQ(handle.security_app_subfunc03(),
              static_cast<uint8_t>(RetVal::E_RESP_OK));
}

// Verifies that security_app_injection sets g_respRPMB to the file-open error code when key store fails.
TEST_F(KeyInjectHandleTest, Injection_KeyStoreFails_SetsGRespRPMB_ToError)
{
    auto p = MakePayload(0x01, 32);
    ASSERT_EQ(handle.security_app_subfunc01(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_OK));

    g_hb_st_key_store_ret = HBST_STORE_ERR_FILEOPEN;
    handle.security_app_injection(p.data());

    EXPECT_EQ(handle.g_respRPMB,
              static_cast<uint8_t>(RetVal::E_RPMB_ERR_FILEOPEN));
}

// Verifies that security_app_subfunc03 returns the verify error code after a failed injection.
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

// Verifies that security_app_injection sets g_respRPMB to E_RESP_AES_ENCRYPT_ERR when key import fails.
TEST_F(KeyInjectHandleTest, Injection_KeyImportFails_SetsGRespRPMB_ToAesErr)
{
    auto p = MakePayload(0x02, 182);
    ASSERT_EQ(handle.security_app_subfunc01(p.data()),
              static_cast<uint8_t>(RetVal::E_RESP_OK));

    g_hb_st_key_import_ret = HBST_STORE_ERR_GENERIC;
    handle.security_app_injection(p.data());

    EXPECT_EQ(handle.g_respRPMB,
              static_cast<uint8_t>(RetVal::E_RESP_AES_ENCRYPT_ERR));
}

// =====================================================================
// ipc_send_keyinject
// =====================================================================
// Verifies that ipc_send_keyinject makes exactly one HAL send call when the first attempt succeeds.
TEST_F(KeyInjectHandleTest, IpcSendKeyInject_SuccessOnFirstTry_SendsOnce)
{
    ipcfhal_chan_t ch{0};
    uint8_t data[4] = {0x01, 0x02, 0x03, 0x04};

    handle.ipc_send_keyinject(data, 4, &ch);

    EXPECT_EQ(g_hb_ipcfhal_send_call_count, 1);
}

// Verifies that ipc_send_keyinject retries once after a single failure and makes two HAL send calls total.
TEST_F(KeyInjectHandleTest, IpcSendKeyInject_SuccessAfterOneFailure_SendsTwice)
{
    // First call returns 0 (failure), second returns len (success).
    g_hb_ipcfhal_send_fail_count = 1;
    ipcfhal_chan_t ch{0};
    uint8_t data[2] = {0xAA, 0xBB};

    handle.ipc_send_keyinject(data, 2, &ch);

    EXPECT_EQ(g_hb_ipcfhal_send_call_count, 2);
}
// Verifies that ipc_send_keyinject exhausts all retries (6 total calls) when every send attempt fails.
TEST_F(KeyInjectHandleTest, IpcSendKeyInject_AllRetriesExhausted_MaxCallsMade)
{
    // All 6 send attempts fail (1 initial + 5 retries).
    // Note: retry counter reaches -1, so the error branch (retry == 0)
    // is never taken – this is the actual SUT behaviour.
    g_hb_ipcfhal_send_fail_count = 10; // more than retry count
    ipcfhal_chan_t ch{0};
    uint8_t data[1] = {0xFF};

    handle.ipc_send_keyinject(data, 1, &ch);

    // retry starts at 5; loop exits when retry-- makes it -1, giving 6
    // total calls to hb_ipcfhal_send.
    EXPECT_EQ(g_hb_ipcfhal_send_call_count, 6);
}
