#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "security_stub/security_otacontainer_signatureverify.hpp"
#include "gtest/gtest.h"

extern int64_t     g_stub_key_init_ret;
extern int64_t     g_stub_key_store_ret;
extern int64_t     g_stub_key_import_ret;
extern TEEC_Result g_stub_akcipher_init_ret;
extern TEEC_Result g_stub_akcipher_verify_ret;
extern bool        g_stub_evp_ctx_new_ok;
extern int         g_stub_evp_digest_init_ret;
extern int         g_stub_evp_digest_update_ret;
extern int         g_stub_evp_digest_final_ret;
extern unsigned int g_stub_evp_digest_final_hashlen;
extern bool        g_stub_ossl_param_bld_ok;
extern bool        g_stub_ossl_param_bld_push_ok;
extern bool        g_stub_ossl_param_to_param_ok;
extern bool        g_stub_pkey_ctx_new_ok;
extern int         g_stub_pkey_fromdata_init_ret;
extern int         g_stub_pkey_fromdata_ret;
extern bool        g_stub_pkey_check_ctx_ok;
extern int         g_stub_pkey_public_check_ret;
extern bool        g_stub_bio_new_ok;
extern int         g_stub_pem_write_bio_ret;
extern long        g_stub_bio_mem_len;
extern int64_t     g_stub_root_key_id_ret;

namespace {

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class SecurityVerifyTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);

        g_stub_key_init_ret          = 0;
        g_stub_key_store_ret         = 0;
        g_stub_key_import_ret        = 1;
        g_stub_akcipher_init_ret     = TEEC_SUCCESS;
        g_stub_akcipher_verify_ret   = TEEC_SUCCESS;
        g_stub_evp_ctx_new_ok        = true;
        g_stub_evp_digest_init_ret   = 1;
        g_stub_evp_digest_update_ret = 1;
        g_stub_evp_digest_final_ret  = 1;
        g_stub_evp_digest_final_hashlen = 32;
        g_stub_ossl_param_bld_ok     = true;
        g_stub_ossl_param_bld_push_ok = true;
        g_stub_ossl_param_to_param_ok = true;
        g_stub_pkey_ctx_new_ok       = true;
        g_stub_pkey_fromdata_init_ret = 1;
        g_stub_pkey_fromdata_ret     = 1;
        g_stub_pkey_check_ctx_ok     = true;
        g_stub_pkey_public_check_ret = 1;
        g_stub_bio_new_ok            = true;
        g_stub_pem_write_bio_ret     = 1;
        g_stub_bio_mem_len           = 10;
        g_stub_root_key_id_ret       = 1;
    }

    void TearDown() override {
        for (auto& f : tmp_files_) { std::remove(f.c_str()); }
    }

    void createTempFile(const std::string& path, const std::vector<uint8_t>& data) {
        std::ofstream f(path, std::ios::binary);
        f.write(reinterpret_cast<const char*>(data.data()), data.size());
        f.close();
        tmp_files_.push_back(path);
    }

    void createTempFile(const std::string& path, const std::string& content) {
        std::ofstream f(path, std::ios::binary);
        f.write(content.data(), content.size());
        f.close();
        tmp_files_.push_back(path);
    }

    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::vector<std::string> tmp_files_;
};

// ── read_file_data tests ────────────────────────────────────────────────

TEST_F(SecurityVerifyTest, ReadFileData_NonExistentFile) {
    auto data = read_file_data(*paraRef, "/tmp/nonexistent_read_test_xyz.bin");
    EXPECT_TRUE(data.empty());
}

TEST_F(SecurityVerifyTest, ReadFileData_EmptyFile) {
    std::string path = "/tmp/ut_verify_empty.bin";
    createTempFile(path, "");
    auto data = read_file_data(*paraRef, path);
    EXPECT_TRUE(data.empty());
}

TEST_F(SecurityVerifyTest, ReadFileData_ValidFile) {
    std::string path = "/tmp/ut_verify_valid.bin";
    std::vector<uint8_t> content = {0x01, 0x02, 0x03, 0x04, 0x05};
    createTempFile(path, content);
    auto data = read_file_data(*paraRef, path);
    EXPECT_EQ(data.size(), 5u);
    EXPECT_EQ(data[0], 0x01);
    EXPECT_EQ(data[4], 0x05);
}

// ── convert_raw_ecdsa_to_pem tests ──────────────────────────────────────

TEST_F(SecurityVerifyTest, ConvertRawEcdsaToPem_WrongSize) {
    std::vector<uint8_t> raw_key(30, 0x04);
    auto pem = convert_raw_ecdsa_to_pem(*paraRef, raw_key);
    EXPECT_TRUE(pem.empty());
}

TEST_F(SecurityVerifyTest, ConvertRawEcdsaToPem_WrongFormatByte) {
    std::vector<uint8_t> raw_key(65, 0x00);
    raw_key[0] = 0x02;
    auto pem = convert_raw_ecdsa_to_pem(*paraRef, raw_key);
    EXPECT_TRUE(pem.empty());
}

TEST_F(SecurityVerifyTest, ConvertRawEcdsaToPem_ParamBldNewFail) {
    g_stub_ossl_param_bld_ok = false;
    std::vector<uint8_t> raw_key(65, 0x00);
    raw_key[0] = 0x04;
    auto pem = convert_raw_ecdsa_to_pem(*paraRef, raw_key);
    EXPECT_TRUE(pem.empty());
}

TEST_F(SecurityVerifyTest, ConvertRawEcdsaToPem_ParamBldPushFail) {
    g_stub_ossl_param_bld_push_ok = false;
    std::vector<uint8_t> raw_key(65, 0x00);
    raw_key[0] = 0x04;
    auto pem = convert_raw_ecdsa_to_pem(*paraRef, raw_key);
    EXPECT_TRUE(pem.empty());
}

TEST_F(SecurityVerifyTest, ConvertRawEcdsaToPem_ToParamFail) {
    g_stub_ossl_param_to_param_ok = false;
    std::vector<uint8_t> raw_key(65, 0x00);
    raw_key[0] = 0x04;
    auto pem = convert_raw_ecdsa_to_pem(*paraRef, raw_key);
    EXPECT_TRUE(pem.empty());
}

TEST_F(SecurityVerifyTest, ConvertRawEcdsaToPem_PkeyCtxNewFail) {
    g_stub_pkey_ctx_new_ok = false;
    std::vector<uint8_t> raw_key(65, 0x00);
    raw_key[0] = 0x04;
    auto pem = convert_raw_ecdsa_to_pem(*paraRef, raw_key);
    EXPECT_TRUE(pem.empty());
}

TEST_F(SecurityVerifyTest, ConvertRawEcdsaToPem_FromdataInitFail) {
    g_stub_pkey_fromdata_init_ret = 0;
    std::vector<uint8_t> raw_key(65, 0x00);
    raw_key[0] = 0x04;
    auto pem = convert_raw_ecdsa_to_pem(*paraRef, raw_key);
    EXPECT_TRUE(pem.empty());
}

TEST_F(SecurityVerifyTest, ConvertRawEcdsaToPem_FromdataFail) {
    g_stub_pkey_fromdata_ret = 0;
    std::vector<uint8_t> raw_key(65, 0x00);
    raw_key[0] = 0x04;
    auto pem = convert_raw_ecdsa_to_pem(*paraRef, raw_key);
    EXPECT_TRUE(pem.empty());
}

TEST_F(SecurityVerifyTest, ConvertRawEcdsaToPem_PublicCheckFail) {
    g_stub_pkey_public_check_ret = 0;
    std::vector<uint8_t> raw_key(65, 0x00);
    raw_key[0] = 0x04;
    auto pem = convert_raw_ecdsa_to_pem(*paraRef, raw_key);
    EXPECT_TRUE(pem.empty());
}

TEST_F(SecurityVerifyTest, ConvertRawEcdsaToPem_BioNewFail) {
    g_stub_bio_new_ok = false;
    std::vector<uint8_t> raw_key(65, 0x00);
    raw_key[0] = 0x04;
    auto pem = convert_raw_ecdsa_to_pem(*paraRef, raw_key);
    EXPECT_TRUE(pem.empty());
}

TEST_F(SecurityVerifyTest, ConvertRawEcdsaToPem_PemWriteFail) {
    g_stub_pem_write_bio_ret = 0;
    std::vector<uint8_t> raw_key(65, 0x00);
    raw_key[0] = 0x04;
    auto pem = convert_raw_ecdsa_to_pem(*paraRef, raw_key);
    EXPECT_TRUE(pem.empty());
}

TEST_F(SecurityVerifyTest, ConvertRawEcdsaToPem_BioGetMemDataFail) {
    g_stub_bio_mem_len = 0;
    std::vector<uint8_t> raw_key(65, 0x00);
    raw_key[0] = 0x04;
    auto pem = convert_raw_ecdsa_to_pem(*paraRef, raw_key);
    EXPECT_TRUE(pem.empty());
}

TEST_F(SecurityVerifyTest, ConvertRawEcdsaToPem_Success) {
    std::vector<uint8_t> raw_key(65, 0x00);
    raw_key[0] = 0x04;
    auto pem = convert_raw_ecdsa_to_pem(*paraRef, raw_key);
    EXPECT_FALSE(pem.empty());
}

// ── import_ecdsa_key tests ──────────────────────────────────────────────

TEST_F(SecurityVerifyTest, ImportEcdsaKey_KeyInitFail) {
    g_stub_key_init_ret = -1;
    int64_t key_id = -1;
    hb_key_meta_data* meta = nullptr;
    uint8_t key[4] = {0};
    auto r = import_ecdsa_key(*paraRef, key, 4, key_id, meta);
    EXPECT_EQ(r, EcdsaVerifyResult::E_KEY_INIT_FAIL);
}

TEST_F(SecurityVerifyTest, ImportEcdsaKey_KeyImportFail) {
    g_stub_key_import_ret = -1;
    int64_t key_id = -1;
    hb_key_meta_data* meta = nullptr;
    uint8_t key[4] = {0};
    auto r = import_ecdsa_key(*paraRef, key, 4, key_id, meta);
    EXPECT_EQ(r, EcdsaVerifyResult::E_KEY_IMPORT_FAIL);
}

TEST_F(SecurityVerifyTest, ImportEcdsaKey_Success) {
    int64_t key_id = -1;
    hb_key_meta_data* meta = nullptr;
    uint8_t key[4] = {0};
    auto r = import_ecdsa_key(*paraRef, key, 4, key_id, meta);
    EXPECT_EQ(r, EcdsaVerifyResult::E_SUCCESS);
    EXPECT_GE(key_id, 0);
}

// ── hsm_akcipher_ecdsa_verify tests ─────────────────────────────────────

TEST_F(SecurityVerifyTest, AkcipherEcdsaVerify_AkcipherInitFail) {
    g_stub_akcipher_init_ret = TEEC_ERROR_BUSY;
    uint8_t sig[4] = {0};
    uint8_t tbs[4] = {0};
    auto r = hsm_akcipher_ecdsa_verify(*paraRef, sig, 4, tbs, 4, 1);
    EXPECT_EQ(r, EcdsaVerifyResult::E_AKCIPHER_INIT_FAIL);
}

TEST_F(SecurityVerifyTest, AkcipherEcdsaVerify_VerifyFail) {
    g_stub_akcipher_verify_ret = TEEC_ERROR_BUSY;
    uint8_t sig[4] = {0};
    uint8_t tbs[4] = {0};
    auto r = hsm_akcipher_ecdsa_verify(*paraRef, sig, 4, tbs, 4, 1);
    EXPECT_EQ(r, EcdsaVerifyResult::E_VERIFY_FAIL);
}

TEST_F(SecurityVerifyTest, AkcipherEcdsaVerify_Success) {
    uint8_t sig[4] = {0};
    uint8_t tbs[4] = {0};
    auto r = hsm_akcipher_ecdsa_verify(*paraRef, sig, 4, tbs, 4, 1);
    EXPECT_EQ(r, EcdsaVerifyResult::E_SUCCESS);
}

// ── Otacontainer_Signature_Verify tests ─────────────────────────────────

TEST_F(SecurityVerifyTest, SignatureVerify_EmptyPackagePath) {
    auto r = Otacontainer_Signature_Verify(*paraRef, "", "ecdsa.bin");
    EXPECT_EQ(r, SignatureVerifyResult::E_INVALID_FILE_PATHS);
}

TEST_F(SecurityVerifyTest, SignatureVerify_EmptyEcdsaPath) {
    auto r = Otacontainer_Signature_Verify(*paraRef, "package.bin", "");
    EXPECT_EQ(r, SignatureVerifyResult::E_INVALID_FILE_PATHS);
}

TEST_F(SecurityVerifyTest, SignatureVerify_EcdsaFileNotFound) {
    auto r = Otacontainer_Signature_Verify(*paraRef, "package.bin", "/tmp/nonexistent_ecdsa_xyz.bin");
    EXPECT_EQ(r, SignatureVerifyResult::E_ECDSA_FILE_READ_FAIL);
}

TEST_F(SecurityVerifyTest, SignatureVerify_EcdsaDataSizeMismatch) {
    std::string ecdsa_path = "/tmp/ut_verify_ecdsa_wrong_size.bin";
    std::vector<uint8_t> ecdsa_data(100, 0x00);
    createTempFile(ecdsa_path, ecdsa_data);
    auto r = Otacontainer_Signature_Verify(*paraRef, "package.bin", ecdsa_path);
    EXPECT_EQ(r, SignatureVerifyResult::E_ECDSA_DATA_MISMATCH);
}

TEST_F(SecurityVerifyTest, SignatureVerify_UserCertHashFail) {
    g_stub_evp_digest_final_ret = 0;
    std::string ecdsa_path = "/tmp/ut_verify_ecdsa_351.bin";
    std::vector<uint8_t> ecdsa_data(ECDSA_TOTAL_SIZE, 0xAA);
    createTempFile(ecdsa_path, ecdsa_data);
    auto r = Otacontainer_Signature_Verify(*paraRef, "package.bin", ecdsa_path);
    EXPECT_EQ(r, SignatureVerifyResult::E_USER_CERT_HASH_FAIL);
}

TEST_F(SecurityVerifyTest, SignatureVerify_RootKeyFetchFail) {
    g_stub_root_key_id_ret = -1;
    std::string ecdsa_path = "/tmp/ut_verify_ecdsa_rootfail.bin";
    std::vector<uint8_t> ecdsa_data(ECDSA_TOTAL_SIZE, 0xAA);
    createTempFile(ecdsa_path, ecdsa_data);
    auto r = Otacontainer_Signature_Verify(*paraRef, "package.bin", ecdsa_path);
    EXPECT_EQ(r, SignatureVerifyResult::E_ROOT_KEY_FETCH_FAIL);
}

TEST_F(SecurityVerifyTest, SignatureVerify_CertSignatureVerifyFail) {
    g_stub_akcipher_verify_ret = TEEC_ERROR_BUSY;
    std::string ecdsa_path = "/tmp/ut_verify_ecdsa_certfail.bin";
    std::vector<uint8_t> ecdsa_data(ECDSA_TOTAL_SIZE, 0xAA);
    createTempFile(ecdsa_path, ecdsa_data);
    auto r = Otacontainer_Signature_Verify(*paraRef, "package.bin", ecdsa_path);
    EXPECT_EQ(r, SignatureVerifyResult::E_CERT_SIGNATURE_VERIFY_FAIL);
}

TEST_F(SecurityVerifyTest, SignatureVerify_PublicKeyExtractionFail) {
    g_stub_ossl_param_bld_ok = false;
    std::string ecdsa_path = "/tmp/ut_verify_ecdsa_pkfail.bin";
    std::vector<uint8_t> ecdsa_data(ECDSA_TOTAL_SIZE, 0xAA);
    ecdsa_data[PUBLIC_KEY_OFFSET] = 0x04;
    createTempFile(ecdsa_path, ecdsa_data);
    auto r = Otacontainer_Signature_Verify(*paraRef, "package.bin", ecdsa_path);
    EXPECT_EQ(r, SignatureVerifyResult::E_PUBLIC_KEY_EXTRACTION_FAIL);
}

TEST_F(SecurityVerifyTest, SignatureVerify_UserKeyImportFail) {
    g_stub_key_import_ret = -1;
    std::string ecdsa_path = "/tmp/ut_verify_ecdsa_ukimportfail.bin";
    std::string pkg_path = "/tmp/ut_verify_pkg_ukimportfail.bin";
    std::vector<uint8_t> ecdsa_data(ECDSA_TOTAL_SIZE, 0xAA);
    ecdsa_data[PUBLIC_KEY_OFFSET] = 0x04;
    createTempFile(ecdsa_path, ecdsa_data);
    createTempFile(pkg_path, "package content");
    auto r = Otacontainer_Signature_Verify(*paraRef, pkg_path, ecdsa_path);
    EXPECT_EQ(r, SignatureVerifyResult::E_CONTAINER_SIGNATURE_VERIFY_FAIL);
}

TEST_F(SecurityVerifyTest, SignatureVerify_FullSuccess) {
    std::string ecdsa_path = "/tmp/ut_verify_ecdsa_ok.bin";
    std::string pkg_path = "/tmp/ut_verify_pkg_ok.bin";
    std::vector<uint8_t> ecdsa_data(ECDSA_TOTAL_SIZE, 0xAA);
    ecdsa_data[PUBLIC_KEY_OFFSET] = 0x04;
    createTempFile(ecdsa_path, ecdsa_data);
    createTempFile(pkg_path, "package content");
    auto r = Otacontainer_Signature_Verify(*paraRef, pkg_path, ecdsa_path);
    EXPECT_EQ(r, SignatureVerifyResult::E_SUCCESS);
}

// ── calculateHash tests ────────────────────────────────────────────────

TEST_F(SecurityVerifyTest, CalculateHash_NullHashFunction) {
    std::vector<uint8_t> hash_str;
    auto r = calculateHash(*paraRef, "file.bin", nullptr, hash_str, nullptr, 0);
    EXPECT_EQ(r, 1);
}

TEST_F(SecurityVerifyTest, CalculateHash_EmptyFilePathInFileMode) {
    std::vector<uint8_t> hash_str;
    auto r = calculateHash(*paraRef, "", EVP_sha256(), hash_str, nullptr, 0);
    EXPECT_EQ(r, 1);
}

TEST_F(SecurityVerifyTest, CalculateHash_ArrayModeZeroSize) {
    std::vector<uint8_t> hash_str;
    uint8_t arr[4] = {0};
    auto r = calculateHash(*paraRef, "", EVP_sha256(), hash_str, arr, 0);
    EXPECT_EQ(r, 1);
}

TEST_F(SecurityVerifyTest, CalculateHash_EvpCtxNewFail) {
    g_stub_evp_ctx_new_ok = false;
    std::vector<uint8_t> hash_str;
    uint8_t arr[4] = {0};
    auto r = calculateHash(*paraRef, "", EVP_sha256(), hash_str, arr, 4);
    EXPECT_EQ(r, 1);
}

TEST_F(SecurityVerifyTest, CalculateHash_DigestInitFail) {
    g_stub_evp_digest_init_ret = 0;
    std::vector<uint8_t> hash_str;
    uint8_t arr[4] = {0};
    auto r = calculateHash(*paraRef, "", EVP_sha256(), hash_str, arr, 4);
    EXPECT_EQ(r, 1);
}

TEST_F(SecurityVerifyTest, CalculateHash_ArrayModeSuccess) {
    std::vector<uint8_t> hash_str;
    uint8_t arr[4] = {0x01, 0x02, 0x03, 0x04};
    auto r = calculateHash(*paraRef, "", EVP_sha256(), hash_str, arr, 4);
    EXPECT_EQ(r, 0);
    EXPECT_EQ(hash_str.size(), 32u);
}

TEST_F(SecurityVerifyTest, CalculateHash_FileNotExists) {
    std::vector<uint8_t> hash_str;
    auto r = calculateHash(*paraRef, "/tmp/nonexistent_hash_xyz.bin", EVP_sha256(), hash_str, nullptr, 0);
    EXPECT_EQ(r, 1);
}

TEST_F(SecurityVerifyTest, CalculateHash_FileModeSuccess) {
    std::string path = "/tmp/ut_verify_hash_file.bin";
    createTempFile(path, "data for hashing");
    std::vector<uint8_t> hash_str;
    auto r = calculateHash(*paraRef, path, EVP_sha256(), hash_str, nullptr, 0);
    EXPECT_EQ(r, 0);
    EXPECT_EQ(hash_str.size(), 32u);
}

TEST_F(SecurityVerifyTest, CalculateHash_DigestFinalFail) {
    g_stub_evp_digest_final_ret = 0;
    std::vector<uint8_t> hash_str;
    uint8_t arr[4] = {0x01, 0x02, 0x03, 0x04};
    auto r = calculateHash(*paraRef, "", EVP_sha256(), hash_str, arr, 4);
    EXPECT_EQ(r, 1);
}

TEST_F(SecurityVerifyTest, CalculateHash_FileModeEmptyFile) {
    std::string path = "/tmp/ut_verify_hash_empty.bin";
    createTempFile(path, "");
    std::vector<uint8_t> hash_str;
    auto r = calculateHash(*paraRef, path, EVP_sha256(), hash_str, nullptr, 0);
    EXPECT_EQ(r, 0);
}

}  // namespace
