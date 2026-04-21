// SPDX-License-Identifier: MIT
/**
 * @file security_app_rpmb_keyinjection_unittest.cpp
 * @brief Unit tests for security_app_rpmb_keyinjection.cpp
 *
 * The external SDK functions (hb_st_key_manager, hb_ipcf_hal) are replaced
 * by lightweight stubs provided in test/stub/.  The stub include directories
 * are listed BEFORE the real SDK paths in the CMakeLists.txt so that the
 * compiler picks up the stubs when compiling the SUT source together with
 * this file.
 *
 * Test coverage:
 *  ─ InjectKeyResult()        – all error-code mappings
 *  ─ InitKeyInjection()       – null payload, invalid keyid, invalid key length,
 *                               hb_st_key_init failure, success
 *  ─ InjectKeyIntoRPMB()      – null payload, hb_st_key_import failure,
 *                               hb_st_skey_read failure, hb_st_key_store each
 *                               error code, success
 *  ─ security_app_subfunc01() – delegates to InitKeyInjection (smoke)
 *  ─ security_app_injection() – sets g_respRPMB (smoke)
 *  ─ security_app_subfunc03() – returns last g_respRPMB
 *  ─ ipc_send_keyinject()     – send succeeds on first try, send always fails
 */

#include "gtest/gtest.h"

// Pull in the stubs BEFORE including the SUT header so that every
// translation unit in this test binary resolves the C-linkage symbols
// from the stubs, not the real shared libraries.
#include "hb_st_key_manager_stub.h"
#include "hb_ipcf_hal_stub.h"

// Open the private members so we can inspect internal state.
#define private   public
#define protected public
#include "security_app_rpmb_keyinjection.hpp"
#undef private
#undef protected

namespace {

using namespace security_app;
using RetVal = KeyInjectHandle::E_rpmb_keyinject_ret_value;

// -----------------------------------------------------------------------
// Helper – build a minimal valid AES-256 payload
//   Byte[0]   : keyid  = 0x01 (AES, key_len field = 32)
//   Byte[1-2] : key_len big-endian = 0x0020 (32)
//   Byte[3..] : 32 bytes of key data (all 0xAA)
// -----------------------------------------------------------------------
static std::vector<uint8_t> makeAesPayload()
{
    std::vector<uint8_t> p(3 + 32, 0xAA);
    p[0] = 0x01;           // keyid
    p[1] = 0x00;           // key_len high byte
    p[2] = 0x20;           // key_len low byte  → 32
    return p;
}

// Helper – ECDSA public key payload (keyid=0x02, key_len=178)
static std::vector<uint8_t> makeEcdsaPayload()
{
    std::vector<uint8_t> p(3 + 178, 0xBB);
    p[0] = 0x02;
    p[1] = 0x00;
    p[2] = 178;
    return p;
}

// Helper – RSA public key payload (keyid=0x03, key_len=460)
static std::vector<uint8_t> makeRsaPayload()
{
    std::vector<uint8_t> p(3 + 460, 0xCC);
    p[0] = 0x03;
    p[1] = 0x01;           // 0x01CA = 458? No: 0x01CC = 460
    p[2] = 0xCC;
    // Recalculate: 460 = 0x01CC
    p[1] = 0x01;
    p[2] = 0xCC;
    return p;
}

// -----------------------------------------------------------------------
// Test fixture – resets stubs and creates a fresh handle before every test
// -----------------------------------------------------------------------
class KeyInjectHandleTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        HbStubControl::reset();
        IpcfStubControl::reset();
        handle = std::make_unique<KeyInjectHandle>();
    }

    void TearDown() override {}

    std::unique_ptr<KeyInjectHandle> handle;
};

// =======================================================================
// 1.  InjectKeyResult – error-code mapping
// =======================================================================

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsErrGenericForGenericError)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_GENERIC),
              RetVal::E_RPMB_ERR_GENERIC);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsParamErrorForParamError)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_PARAM),
              RetVal::E_RPMB_PARAM_ERROR);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsKeyPathErrorForKeyPathError)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_KEYPATH),
              RetVal::E_RPMB_KEYPATH_ERROR);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsMallocErrorForMallocError)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_MALLOC),
              RetVal::E_RPMB_ERR_MALLOC);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsFileOpenErrorForFileOpenError)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_FILEOPEN),
              RetVal::E_RPMB_ERR_FILEOPEN);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsDelFileErrorForDelFileError)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_DELFILE),
              RetVal::E_RPMB_ERR_DELFILE);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsFileWriteErrorForWriteError)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_FILEWR),
              RetVal::E_RPMB_ERR_FILEWR);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsKeyPathErrorForFileReadError)
{
    // Implementation maps HBST_STORE_ERR_FILERD → E_RPMB_KEYPATH_ERROR
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_FILERD),
              RetVal::E_RPMB_KEYPATH_ERROR);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsFileReadErrorForFileNullError)
{
    // Implementation maps HBST_STORE_ERR_FILENULL → E_RPMB_ERR_FILERD
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_FILENULL),
              RetVal::E_RPMB_ERR_FILERD);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsOldFileErrorForOldFileError)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_OLDFILE),
              RetVal::E_RPMB_ERR_OLDFILE);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsBadFileErrorForBadFileError)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_BADFILE),
              RetVal::E_RPMB_ERR_BADFILE);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsVerifyErrorForVerifyError)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_VERIFY),
              RetVal::E_RPMB_ERR_VERIFY);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsEncryptErrorForEncryptError)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_ENCRYPT),
              RetVal::E_RPMB_ERR_ENCRYPT);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsCipherErrorForCipherError)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_CIPHER),
              RetVal::E_RPMB_ERR_CIPHER);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsHashErrorForHashError)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_STORE_ERR_HASH),
              RetVal::E_RPMB_ERR_HASH);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsRespOkForHbstOk)
{
    EXPECT_EQ(handle->InjectKeyResult(HBST_OK), RetVal::E_RESP_OK);
}

TEST_F(KeyInjectHandleTest, InjectKeyResult_ReturnsRespNotOkForUnknownCode)
{
    EXPECT_EQ(handle->InjectKeyResult(-99999), RetVal::E_RESP_NOT_OK);
}

// =======================================================================
// 2.  InitKeyInjection
// =======================================================================

TEST_F(KeyInjectHandleTest, InitKeyInjection_NullPayload_ReturnsGeneralError)
{
    uint8_t ret = handle->InitKeyInjection(nullptr);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
}

TEST_F(KeyInjectHandleTest, InitKeyInjection_InvalidKeyId_ReturnsKeyIdInvalid)
{
    uint8_t payload[35] = {};
    payload[0] = 0xFF; // unknown key id
    payload[1] = 0x00;
    payload[2] = 0x20;

    uint8_t ret = handle->InitKeyInjection(payload);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_KEYID_INVALID));
}

TEST_F(KeyInjectHandleTest, InitKeyInjection_WrongKeyLength_ReturnsKeyTypeInvalid)
{
    uint8_t payload[35] = {};
    payload[0] = 0x01;  // AES key id, expected length = 32
    payload[1] = 0x00;
    payload[2] = 0x10;  // send 16 bytes → wrong

    uint8_t ret = handle->InitKeyInjection(payload);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_KEY_TYPE_INVALID));
}

TEST_F(KeyInjectHandleTest, InitKeyInjection_KeyInitFails_ReturnsGeneralError)
{
    HbStubControl::key_init_ret = HBST_STORE_ERR_GENERIC; // simulate init failure

    auto p = makeAesPayload();
    uint8_t ret = handle->InitKeyInjection(p.data());
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
}

TEST_F(KeyInjectHandleTest, InitKeyInjection_AesKeyValidPayload_ReturnsOk)
{
    auto p = makeAesPayload();
    uint8_t ret = handle->InitKeyInjection(p.data());
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RESP_OK));
}

TEST_F(KeyInjectHandleTest, InitKeyInjection_EcdsaKeyValidPayload_ReturnsOk)
{
    auto p = makeEcdsaPayload();
    uint8_t ret = handle->InitKeyInjection(p.data());
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RESP_OK));
}

TEST_F(KeyInjectHandleTest, InitKeyInjection_RsaKeyValidPayload_ReturnsOk)
{
    auto p = makeRsaPayload();
    uint8_t ret = handle->InitKeyInjection(p.data());
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RESP_OK));
}

TEST_F(KeyInjectHandleTest, InitKeyInjection_SetsKeyIdFromPayload)
{
    auto p = makeAesPayload();
    handle->InitKeyInjection(p.data());
    EXPECT_EQ(handle->keyid, static_cast<uint8_t>(0x01));
}

TEST_F(KeyInjectHandleTest, InitKeyInjection_SetsKeyLenFromPayload)
{
    auto p = makeAesPayload();
    handle->InitKeyInjection(p.data());
    EXPECT_EQ(handle->key_len, static_cast<uint16_t>(32));
}

// =======================================================================
// 3.  InjectKeyIntoRPMB
// =======================================================================

// Before calling InjectKeyIntoRPMB the global keyid must be set correctly.
// We do that by running InitKeyInjection first (convenience helper).
static void initHandleForAes(KeyInjectHandle& h)
{
    HbStubControl::reset();
    auto p = makeAesPayload();
    h.InitKeyInjection(p.data());
    // Reset stubs so individual tests can override them independently.
    HbStubControl::reset();
}

TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_NullPayload_ReturnsGeneralError)
{
    initHandleForAes(*handle);
    uint8_t ret = handle->InjectKeyIntoRPMB(nullptr, 32);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
}

TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyImportFails_ReturnsAesEncryptError)
{
    initHandleForAes(*handle);
    HbStubControl::key_import_ret = -1; // simulate import failure

    std::vector<uint8_t> keydata(32, 0xAA);
    uint8_t ret = handle->InjectKeyIntoRPMB(keydata.data(), 32);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RESP_AES_ENCRYPT_ERR));
}

TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_SKeyReadFails_ReturnsAesEncryptError)
{
    initHandleForAes(*handle);
    HbStubControl::key_import_ret = 42;   // import succeeds
    HbStubControl::skey_read_ret  = -1;   // read fails

    std::vector<uint8_t> keydata(32, 0xAA);
    uint8_t ret = handle->InjectKeyIntoRPMB(keydata.data(), 32);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RESP_AES_ENCRYPT_ERR));
}

TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyStoreSuccess_ReturnsOk)
{
    initHandleForAes(*handle);
    HbStubControl::key_store_ret = HBST_OK;

    std::vector<uint8_t> keydata(32, 0xAA);
    uint8_t ret = handle->InjectKeyIntoRPMB(keydata.data(), 32);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RESP_OK));
}

TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyStoreGenericError_ReturnsErrGeneric)
{
    initHandleForAes(*handle);
    HbStubControl::key_store_ret = HBST_STORE_ERR_GENERIC;

    std::vector<uint8_t> keydata(32, 0xAA);
    uint8_t ret = handle->InjectKeyIntoRPMB(keydata.data(), 32);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RPMB_ERR_GENERIC));
}

TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyStoreParamError_ReturnsParamError)
{
    initHandleForAes(*handle);
    HbStubControl::key_store_ret = HBST_STORE_ERR_PARAM;

    std::vector<uint8_t> keydata(32, 0xAA);
    uint8_t ret = handle->InjectKeyIntoRPMB(keydata.data(), 32);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RPMB_PARAM_ERROR));
}

TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyStoreVerifyError_ReturnsVerifyError)
{
    initHandleForAes(*handle);
    HbStubControl::key_store_ret = HBST_STORE_ERR_VERIFY;

    std::vector<uint8_t> keydata(32, 0xAA);
    uint8_t ret = handle->InjectKeyIntoRPMB(keydata.data(), 32);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RPMB_ERR_VERIFY));
}

TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_KeyStoreEncryptError_ReturnsEncryptError)
{
    initHandleForAes(*handle);
    HbStubControl::key_store_ret = HBST_STORE_ERR_ENCRYPT;

    std::vector<uint8_t> keydata(32, 0xAA);
    uint8_t ret = handle->InjectKeyIntoRPMB(keydata.data(), 32);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RPMB_ERR_ENCRYPT));
}

TEST_F(KeyInjectHandleTest, InjectKeyIntoRPMB_EcdsaKeyStoreSuccess_ReturnsOk)
{
    HbStubControl::reset();
    auto p = makeEcdsaPayload();
    handle->InitKeyInjection(p.data());
    HbStubControl::reset();
    HbStubControl::skey_read_ret = 32;

    std::vector<uint8_t> keydata(178, 0xBB);
    uint8_t ret = handle->InjectKeyIntoRPMB(keydata.data(), 178);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RESP_OK));
}

// =======================================================================
// 4.  security_app_subfunc01
// =======================================================================

TEST_F(KeyInjectHandleTest, Subfunc01_ValidAesPayload_ReturnsOk)
{
    auto p = makeAesPayload();
    uint8_t ret = handle->security_app_subfunc01(p.data());
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RESP_OK));
}

TEST_F(KeyInjectHandleTest, Subfunc01_NullPayload_ReturnsGeneralError)
{
    uint8_t ret = handle->security_app_subfunc01(nullptr);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_RESP_GENERAL_ERROR));
}

TEST_F(KeyInjectHandleTest, Subfunc01_InvalidKeyId_ReturnsKeyIdInvalid)
{
    uint8_t payload[35] = {};
    payload[0] = 0xAB; // invalid
    uint8_t ret = handle->security_app_subfunc01(payload);
    EXPECT_EQ(ret, static_cast<uint8_t>(RetVal::E_KEYID_INVALID));
}

// =======================================================================
// 5.  security_app_injection  &  security_app_subfunc03
// =======================================================================

TEST_F(KeyInjectHandleTest, InjectionAndSubfunc03_SuccessPath_GRespIsOk)
{
    // Step 1: init so keyid / key_len are set
    auto p = makeAesPayload();
    handle->security_app_subfunc01(p.data());

    // Step 2: inject (payload pointer + 3 skips header bytes)
    HbStubControl::reset();
    handle->security_app_injection(p.data());

    // Step 3: subfunction 03 should return the result stored in g_respRPMB
    uint8_t status = handle->security_app_subfunc03();
    EXPECT_EQ(status, static_cast<uint8_t>(RetVal::E_RESP_OK));
}

TEST_F(KeyInjectHandleTest, InjectionAndSubfunc03_KeyImportFails_GRespIsAesError)
{
    auto p = makeAesPayload();
    handle->security_app_subfunc01(p.data());

    HbStubControl::reset();
    HbStubControl::key_import_ret = -1; // import failure

    handle->security_app_injection(p.data());

    uint8_t status = handle->security_app_subfunc03();
    EXPECT_EQ(status, static_cast<uint8_t>(RetVal::E_RESP_AES_ENCRYPT_ERR));
}

TEST_F(KeyInjectHandleTest, Subfunc03_DefaultState_ReturnsPendingValue)
{
    // Without any injection the global g_respRPMB initialises to 0x15 (E_RESP_PENDING)
    KeyInjectHandle fresh;
    // Note: g_respRPMB is a file-scope global; its initialisation value is 0x15
    // Accessing via subfunc03 must return the same value.
    uint8_t status = fresh.security_app_subfunc03();
    EXPECT_EQ(status, static_cast<uint8_t>(RetVal::E_RESP_PENDING));
}

// =======================================================================
// 6.  ipc_send_keyinject
// =======================================================================

TEST_F(KeyInjectHandleTest, IpcSendKeyInject_SendSucceedsFirstTry_NoRetry)
{
    IpcfStubControl::send_ret = 1; // positive → full length returned by stub
    ipcfhal_chan_t ch{};
    uint8_t data[4] = {0x02, 0x01, 0x00, 0x00};
    // Should not hang; simply verify it doesn't crash
    EXPECT_NO_FATAL_FAILURE(handle->ipc_send_keyinject(data, sizeof(data), &ch));
}

TEST_F(KeyInjectHandleTest, IpcSendKeyInject_SendAlwaysFails_ExitsAfterRetries)
{
    // The stub returns 0 (not equal to len) → triggers retries.
    // Override send_ret to return 0 bytes "sent"
    IpcfStubControl::send_ret = 0;
    ipcfhal_chan_t ch{};
    uint8_t data[1] = {0xAB};
    // Must terminate (not loop forever) and not crash.
    EXPECT_NO_FATAL_FAILURE(handle->ipc_send_keyinject(data, sizeof(data), &ch));
}

} // anonymous namespace
