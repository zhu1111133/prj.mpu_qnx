#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "security_stub/security_otacontainer_decrypt.hpp"
#include "gtest/gtest.h"

extern int64_t     g_stub_key_init_ret;
extern int64_t     g_stub_key_store_ret;
extern int64_t     g_stub_key_import_ret;
extern TEEC_Result g_stub_skcipher_init_ret;
extern TEEC_Result g_stub_skcipher_update_ret;
extern TEEC_Result g_stub_skcipher_final_ret;
extern bool        g_stub_evp_ctx_new_ok;
extern int         g_stub_evp_digest_init_ret;
extern int         g_stub_evp_digest_update_ret;
extern int         g_stub_evp_digest_final_ret;
extern unsigned int g_stub_evp_digest_final_hashlen;

namespace {

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class SecurityDecryptTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);

        g_stub_key_init_ret        = 0;
        g_stub_key_store_ret       = 0;
        g_stub_key_import_ret      = 1;
        g_stub_skcipher_init_ret   = TEEC_SUCCESS;
        g_stub_skcipher_update_ret = TEEC_SUCCESS;
        g_stub_skcipher_final_ret  = TEEC_SUCCESS;
        g_stub_evp_ctx_new_ok      = true;
        g_stub_evp_digest_init_ret = 1;
        g_stub_evp_digest_update_ret = 1;
        g_stub_evp_digest_final_ret  = 1;
        g_stub_evp_digest_final_hashlen = 32;
    }

    void TearDown() override {
        if (!tmp_enc_.empty()) { std::remove(tmp_enc_.c_str()); }
        if (!tmp_dec_.empty()) { std::remove(tmp_dec_.c_str()); }
    }

    void createTempFile(const std::string& path, const std::string& content) {
        std::ofstream f(path, std::ios::binary);
        f.write(content.data(), content.size());
        f.close();
    }

    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;

    std::string tmp_enc_ = "/tmp/ut_decrypt_enc.bin";
    std::string tmp_dec_ = "/tmp/ut_decrypt_dec.bin";

    const uint8_t iv_[16]   = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
                               0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10};
    const uint8_t hash_[32] = {0xAB, 0xAB, 0xAB, 0xAB, 0xAB, 0xAB, 0xAB, 0xAB,
                               0xAB, 0xAB, 0xAB, 0xAB, 0xAB, 0xAB, 0xAB, 0xAB,
                               0xAB, 0xAB, 0xAB, 0xAB, 0xAB, 0xAB, 0xAB, 0xAB,
                               0xAB, 0xAB, 0xAB, 0xAB, 0xAB, 0xAB, 0xAB, 0xAB};
};

// ── validateInputs tests ────────────────────────────────────────────────

TEST_F(SecurityDecryptTest, ValidateInputs_EmptyEncryptedPath) {
    auto r = validateInputs(*paraRef, "", "out.bin", iv_, hash_);
    EXPECT_EQ(r, AesDecryptResult::E_INVALID_PARAMETERS);
}

TEST_F(SecurityDecryptTest, ValidateInputs_EmptyDecryptedPath) {
    auto r = validateInputs(*paraRef, "in.bin", "", iv_, hash_);
    EXPECT_EQ(r, AesDecryptResult::E_INVALID_PARAMETERS);
}

TEST_F(SecurityDecryptTest, ValidateInputs_NullIV) {
    auto r = validateInputs(*paraRef, "in.bin", "out.bin", nullptr, hash_);
    EXPECT_EQ(r, AesDecryptResult::E_INVALID_PARAMETERS);
}

TEST_F(SecurityDecryptTest, ValidateInputs_NullHash) {
    auto r = validateInputs(*paraRef, "in.bin", "out.bin", iv_, nullptr);
    EXPECT_EQ(r, AesDecryptResult::E_INVALID_PARAMETERS);
}

TEST_F(SecurityDecryptTest, ValidateInputs_FileNotReadable) {
    auto r = validateInputs(*paraRef, "/tmp/nonexistent_file_xyz.bin", "out.bin", iv_, hash_);
    EXPECT_EQ(r, AesDecryptResult::E_INVALID_PARAMETERS);
}

TEST_F(SecurityDecryptTest, ValidateInputs_ValidInputs) {
    createTempFile(tmp_enc_, "test data");
    auto r = validateInputs(*paraRef, tmp_enc_, tmp_dec_, iv_, hash_);
    EXPECT_EQ(r, AesDecryptResult::E_SUCCESS);
}

// ── initAndImportKey tests ──────────────────────────────────────────────

TEST_F(SecurityDecryptTest, InitAndImportKey_KeyInitFail) {
    g_stub_key_init_ret = -1;
    hb_key_meta_data* meta = nullptr;
    int64_t key_id = -1;
    char path[] = "/test/path";
    char name[] = "test_name";
    auto r = initAndImportKey(*paraRef, 32, path, name, meta, key_id);
    EXPECT_EQ(r, AesDecryptResult::E_KEY_INIT_FAIL);
}

TEST_F(SecurityDecryptTest, InitAndImportKey_ZeroKeylen) {
    hb_key_meta_data* meta = nullptr;
    int64_t key_id = -1;
    char path[] = "/test/path";
    char name[] = "test_name";
    auto r = initAndImportKey(*paraRef, 0, path, name, meta, key_id);
    EXPECT_EQ(r, AesDecryptResult::E_KEY_INIT_FAIL);
}

TEST_F(SecurityDecryptTest, InitAndImportKey_KeyStoreFail) {
    g_stub_key_store_ret = -1;
    hb_key_meta_data* meta = nullptr;
    int64_t key_id = -1;
    char path[] = "/test/path";
    char name[] = "test_name";
    auto r = initAndImportKey(*paraRef, 32, path, name, meta, key_id);
    EXPECT_EQ(r, AesDecryptResult::E_KEY_STORE_FAIL);
}

TEST_F(SecurityDecryptTest, InitAndImportKey_KeyImportFail) {
    g_stub_key_import_ret = -1;
    hb_key_meta_data* meta = nullptr;
    int64_t key_id = -1;
    char path[] = "/test/path";
    char name[] = "test_name";
    auto r = initAndImportKey(*paraRef, 32, path, name, meta, key_id);
    EXPECT_EQ(r, AesDecryptResult::E_KEY_IMPORT_FAIL);
}

TEST_F(SecurityDecryptTest, InitAndImportKey_Success) {
    hb_key_meta_data* meta = nullptr;
    int64_t key_id = -1;
    char path[] = "/test/path";
    char name[] = "test_name";
    auto r = initAndImportKey(*paraRef, 32, path, name, meta, key_id);
    EXPECT_EQ(r, AesDecryptResult::E_SUCCESS);
    EXPECT_GE(key_id, 0);
    if (meta) { free(meta); }
}

// ── initCipher tests ────────────────────────────────────────────────────

TEST_F(SecurityDecryptTest, InitCipher_NullKeyMetaData) {
    int64_t key_id = 1;
    struct hb_crypto_st context{};
    hb_skcipher_config cfg{};
    auto r = initCipher(*paraRef, iv_, 16, key_id, 32, nullptr, nullptr, context, cfg);
    EXPECT_EQ(r, AesDecryptResult::E_INVALID_PARAMETERS);
}

TEST_F(SecurityDecryptTest, InitCipher_SkcipherInitFail) {
    g_stub_skcipher_init_ret = TEEC_ERROR_BUSY;
    hb_key_meta_data* meta = static_cast<hb_key_meta_data*>(malloc(sizeof(hb_key_meta_data) + 32));
    memset(meta, 0, sizeof(hb_key_meta_data) + 32);
    int64_t key_id = 1;
    struct hb_crypto_st context{};
    hb_skcipher_config cfg{};
    char path[] = "/test/path";
    auto r = initCipher(*paraRef, iv_, 16, key_id, 32, path, meta, context, cfg);
    EXPECT_EQ(r, AesDecryptResult::E_SKCIPHER_INIT_FAIL);
}

TEST_F(SecurityDecryptTest, InitCipher_Success) {
    hb_key_meta_data* meta = static_cast<hb_key_meta_data*>(malloc(sizeof(hb_key_meta_data) + 32));
    memset(meta, 0, sizeof(hb_key_meta_data) + 32);
    int64_t key_id = 1;
    struct hb_crypto_st context{};
    hb_skcipher_config cfg{};
    char path[] = "/test/path";
    auto r = initCipher(*paraRef, iv_, 16, key_id, 32, path, meta, context, cfg);
    EXPECT_EQ(r, AesDecryptResult::E_SUCCESS);
    free(meta);
}

// ── initHashContext tests ───────────────────────────────────────────────

TEST_F(SecurityDecryptTest, InitHashContext_NullKeyMetaData) {
    int64_t key_id = 1;
    struct hb_crypto_st context{};
    EVP_MD_CTX* hash_ctx = nullptr;
    auto r = initHashContext(*paraRef, key_id, 32, nullptr, nullptr, context, hash_ctx);
    EXPECT_EQ(r, AesDecryptResult::E_INVALID_PARAMETERS);
}

TEST_F(SecurityDecryptTest, InitHashContext_EvpCtxNewFail) {
    g_stub_evp_ctx_new_ok = false;
    hb_key_meta_data* meta = static_cast<hb_key_meta_data*>(malloc(sizeof(hb_key_meta_data) + 32));
    memset(meta, 0, sizeof(hb_key_meta_data) + 32);
    int64_t key_id = 1;
    struct hb_crypto_st context{};
    EVP_MD_CTX* hash_ctx = nullptr;
    char path[] = "/test/path";
    auto r = initHashContext(*paraRef, key_id, 32, path, meta, context, hash_ctx);
    EXPECT_EQ(r, AesDecryptResult::E_HASH_INIT_FAIL);
}

TEST_F(SecurityDecryptTest, InitHashContext_DigestInitFail) {
    g_stub_evp_digest_init_ret = 0;
    hb_key_meta_data* meta = static_cast<hb_key_meta_data*>(malloc(sizeof(hb_key_meta_data) + 32));
    memset(meta, 0, sizeof(hb_key_meta_data) + 32);
    int64_t key_id = 1;
    struct hb_crypto_st context{};
    EVP_MD_CTX* hash_ctx = nullptr;
    char path[] = "/test/path";
    auto r = initHashContext(*paraRef, key_id, 32, path, meta, context, hash_ctx);
    EXPECT_EQ(r, AesDecryptResult::E_HASH_INIT_FAIL);
}

TEST_F(SecurityDecryptTest, InitHashContext_Success) {
    hb_key_meta_data* meta = static_cast<hb_key_meta_data*>(malloc(sizeof(hb_key_meta_data) + 32));
    memset(meta, 0, sizeof(hb_key_meta_data) + 32);
    int64_t key_id = 1;
    struct hb_crypto_st context{};
    EVP_MD_CTX* hash_ctx = nullptr;
    char path[] = "/test/path";
    auto r = initHashContext(*paraRef, key_id, 32, path, meta, context, hash_ctx);
    EXPECT_EQ(r, AesDecryptResult::E_SUCCESS);
    EXPECT_NE(hash_ctx, nullptr);
    free(meta);
}

// ── finalizeAndVerifyHash tests ─────────────────────────────────────────

TEST_F(SecurityDecryptTest, FinalizeAndVerifyHash_DigestFinalFail) {
    g_stub_evp_digest_final_ret = 0;
    EVP_MD_CTX* hash_ctx = EVP_MD_CTX_new();
    auto r = finalizeAndVerifyHash(*paraRef, hash_ctx, hash_);
    EXPECT_EQ(r, AesDecryptResult::E_HASH_FINAL_FAIL);
}

TEST_F(SecurityDecryptTest, FinalizeAndVerifyHash_HashMismatch) {
    uint8_t wrong_hash[32];
    memset(wrong_hash, 0x00, sizeof(wrong_hash));
    EVP_MD_CTX* hash_ctx = EVP_MD_CTX_new();
    auto r = finalizeAndVerifyHash(*paraRef, hash_ctx, wrong_hash);
    EXPECT_EQ(r, AesDecryptResult::E_HASH_MISMATCH);
}

TEST_F(SecurityDecryptTest, FinalizeAndVerifyHash_HashLenNot32) {
    g_stub_evp_digest_final_hashlen = 16;
    EVP_MD_CTX* hash_ctx = EVP_MD_CTX_new();
    auto r = finalizeAndVerifyHash(*paraRef, hash_ctx, hash_);
    EXPECT_EQ(r, AesDecryptResult::E_HASH_MISMATCH);
}

TEST_F(SecurityDecryptTest, FinalizeAndVerifyHash_Success) {
    EVP_MD_CTX* hash_ctx = EVP_MD_CTX_new();
    auto r = finalizeAndVerifyHash(*paraRef, hash_ctx, hash_);
    EXPECT_EQ(r, AesDecryptResult::E_SUCCESS);
}

// ── processFileChunks tests ─────────────────────────────────────────────

TEST_F(SecurityDecryptTest, ProcessFileChunks_SkcipherUpdateFail) {
    g_stub_skcipher_update_ret = TEEC_ERROR_BUSY;
    createTempFile(tmp_enc_, "test data for chunk processing");
    std::ifstream input(tmp_enc_, std::ios::binary);
    std::ofstream output(tmp_dec_, std::ios::binary);
    struct hb_crypto_st context{};
    EVP_MD_CTX* hash_ctx = EVP_MD_CTX_new();
    auto r = processFileChunks(*paraRef, context, hash_ctx, input, output);
    EXPECT_EQ(r, AesDecryptResult::E_SKCIPHER_UPDATE_FAIL);
}

TEST_F(SecurityDecryptTest, ProcessFileChunks_DigestUpdateFail) {
    g_stub_evp_digest_update_ret = 0;
    createTempFile(tmp_enc_, "test data for chunk processing");
    std::ifstream input(tmp_enc_, std::ios::binary);
    std::ofstream output(tmp_dec_, std::ios::binary);
    struct hb_crypto_st context{};
    EVP_MD_CTX* hash_ctx = EVP_MD_CTX_new();
    auto r = processFileChunks(*paraRef, context, hash_ctx, input, output);
    EXPECT_EQ(r, AesDecryptResult::E_HASH_UPDATE_FAIL);
}

TEST_F(SecurityDecryptTest, ProcessFileChunks_SkcipherFinalFail) {
    g_stub_skcipher_final_ret = TEEC_ERROR_BUSY;
    createTempFile(tmp_enc_, "test data");
    std::ifstream input(tmp_enc_, std::ios::binary);
    std::ofstream output(tmp_dec_, std::ios::binary);
    struct hb_crypto_st context{};
    EVP_MD_CTX* hash_ctx = EVP_MD_CTX_new();
    auto r = processFileChunks(*paraRef, context, hash_ctx, input, output);
    EXPECT_EQ(r, AesDecryptResult::E_SKCIPHER_FINAL_FAIL);
}

TEST_F(SecurityDecryptTest, ProcessFileChunks_Success) {
    createTempFile(tmp_enc_, "test data for successful processing");
    std::ifstream input(tmp_enc_, std::ios::binary);
    std::ofstream output(tmp_dec_, std::ios::binary);
    struct hb_crypto_st context{};
    EVP_MD_CTX* hash_ctx = EVP_MD_CTX_new();
    auto r = processFileChunks(*paraRef, context, hash_ctx, input, output);
    EXPECT_EQ(r, AesDecryptResult::E_SUCCESS);
}

// ── Otacontainer_Decrypt (integration) tests ────────────────────────────

TEST_F(SecurityDecryptTest, Decrypt_EmptyPaths) {
    auto r = Otacontainer_Decrypt(*paraRef, "", "", iv_, hash_);
    EXPECT_EQ(r, AesDecryptResult::E_INVALID_PARAMETERS);
}

TEST_F(SecurityDecryptTest, Decrypt_KeyInitFail) {
    g_stub_key_init_ret = -1;
    createTempFile(tmp_enc_, "encrypted content");
    auto r = Otacontainer_Decrypt(*paraRef, tmp_enc_, tmp_dec_, iv_, hash_);
    EXPECT_EQ(r, AesDecryptResult::E_KEY_INIT_FAIL);
}

TEST_F(SecurityDecryptTest, Decrypt_SkcipherInitFail) {
    g_stub_skcipher_init_ret = TEEC_ERROR_BUSY;
    createTempFile(tmp_enc_, "encrypted content");
    auto r = Otacontainer_Decrypt(*paraRef, tmp_enc_, tmp_dec_, iv_, hash_);
    EXPECT_EQ(r, AesDecryptResult::E_SKCIPHER_INIT_FAIL);
}

TEST_F(SecurityDecryptTest, Decrypt_EvpCtxNewFail) {
    g_stub_evp_ctx_new_ok = false;
    createTempFile(tmp_enc_, "encrypted content");
    auto r = Otacontainer_Decrypt(*paraRef, tmp_enc_, tmp_dec_, iv_, hash_);
    EXPECT_EQ(r, AesDecryptResult::E_HASH_INIT_FAIL);
}

TEST_F(SecurityDecryptTest, Decrypt_FullSuccess) {
    createTempFile(tmp_enc_, "encrypted content");
    auto r = Otacontainer_Decrypt(*paraRef, tmp_enc_, tmp_dec_, iv_, hash_);
    EXPECT_EQ(r, AesDecryptResult::E_SUCCESS);
}

}  // namespace
