#include "gtest/gtest.h"
#include "hb_secure_save.h"
#include "hb_key_manager.h"

#define MAX_DATA_LENGTH 128
#define MAX_LEN 256

struct SecSavTest : public ::testing::Test {
protected:
        void SetUp() override {
                ;
        }
        void TearDown() override {
                ;
        }
};

TEST_F(SecSavTest, OpenCloseSessionTest) {
        int64_t res;
        struct optee_ctx ctx = {0};

        res = hb_secsav_prepare_tee_session(&ctx);
        EXPECT_EQ(res, TEEC_SUCCESS);
        hb_secsav_terminate_tee_session(&ctx);
}

TEST_F(SecSavTest, ImportUnencryptedKeySpecExportUpdateKeyTest) {
        int64_t res;
        hb_key_meta_data *data;
        int32_t keyid = 123;
        const uint8_t *key = (const uint8_t*)"0123456789abcde0123456789abcde";
        int32_t keylength = 33;
        char * buffer;
        size_t buflen = MAX_LEN;
        uint32_t keytype;
        uint32_t keysize = 256;//TODO:
        const uint8_t *src = (const uint8_t*)"abcde0123456789abcde123456789";
        uint32_t size = 33;

        data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keylength);
        memset(data, 0, sizeof(hb_key_meta_data) + keylength);

        // read_file_data(rsa_key_path, data->payload, keylength);

        data->version	   = 0xbadbeef;
	data->key_src	   = 0;
	data->export_type = 0;
	data->key_st_type = 0b00000;
	data->key_type    = TEE_TYPE_AES;
	data->keysize	   = 256;
	data->keydata_len = keylength;
        memcpy(data->payload, key, keylength);

        res = hb_secsav_import_raw(data, sizeof(hb_key_meta_data) + keylength, "123456", &keyid);
        EXPECT_EQ(res, TEEC_SUCCESS);
        buffer = (char *)malloc(buflen);
        EXPECT_NE((int64_t)buffer, 0);
        res = hb_secsav_export_spec(keyid, buffer, &buflen);
        EXPECT_EQ(res, TEEC_SUCCESS);
        keytype = TEE_TYPE_AES;
        res = hb_secsav_update_key(keytype, keysize, (uint8_t *)src, size, keyid);
        EXPECT_EQ(res, TEEC_SUCCESS);

        res = hb_st_key_invalidate(keyid);
        EXPECT_EQ(res, TEEC_SUCCESS);
}

TEST_F(SecSavTest, StoreReadImportEncKeyTest) {
        int64_t res;
        hb_key_meta_data *data;
        hb_key_meta_data info_inq;
        size_t info_size = sizeof(hb_key_meta_data);
        int32_t keyid;
        const uint8_t *key = (const uint8_t *)"1234567890abcde1324567890abcde";
        int32_t keylength = 33;
        uint8_t *dst;
        uint32_t dstlen = 512;
        uint32_t key_type = 0;
        uint32_t keysize = 0;

        data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keylength);
        memset(data, 0, sizeof(hb_key_meta_data) + keylength);

        // data->key_st_type = 0;
        // data->key_type = 0;
        // data->data_type = 0;

        data->version	   = 0xbadbeef;
	data->key_src	   = 0;
	data->export_type = 0;
	data->key_st_type = 0b00000;
	data->key_type    = TEE_TYPE_AES;
	data->keysize	   = 256;
	data->keydata_len = keylength;
        memcpy(data->payload, key, keylength);

        dst = (uint8_t *)malloc(dstlen);

        res = hb_secsav_store((uint8_t *)data, sizeof(hb_key_meta_data) + keylength, dst, &dstlen);
        printf("-----------dstlen %d\n", dstlen);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secsav_info_inq((hb_key_meta_data *)dst, dstlen, &info_inq, &info_size);
        EXPECT_EQ(res, TEEC_SUCCESS);
        res = hb_secsav_import_enc((hb_key_meta_data *)dst, dstlen, "123456", (uint32_t *)&key_type, &keysize, &keyid);
        EXPECT_EQ(res, TEEC_SUCCESS);

        res = hb_st_key_invalidate(keyid);
        EXPECT_EQ(res, TEEC_SUCCESS);
}

TEST_F(SecSavTest, GetKeyInfo) {
        int64_t res;
        hb_key_meta_data *data;
        int32_t keyid = 123;
        const uint8_t *key = (const uint8_t *)"0123456789abcde0123456789abcde";
        int32_t keylength = 33;
        hb_key_desc desc = {0};
        hb_key_info_req *p_req = NULL;

        data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + keylength);
        memset(data, 0, sizeof(hb_key_meta_data) + keylength);

        data->version	   = 0xbadbeef;
	data->key_src	   = 0;
	data->export_type = 0;
	data->key_st_type = 0b00000;
	data->key_type    = TEE_TYPE_AES;
	data->keysize	   = 256;
	data->keydata_len = keylength;
        memcpy(data->payload, key, keylength);

        res = hb_secsav_import_raw(data, sizeof(hb_key_meta_data) + keylength, "123456", &keyid);
        EXPECT_EQ(res, TEEC_SUCCESS);

        p_req = &desc.srv.info_req;
	desc.magic = HB_KM_HEAD_MAGIC;
	p_req->key_id = keyid;
        res = hb_km_get_key_info(&desc, sizeof(hb_key_desc));
	EXPECT_EQ(res, TEEC_SUCCESS);

        res = hb_st_key_invalidate(keyid);
        EXPECT_EQ(res, TEEC_SUCCESS);
}

#define PBKDF_TEE_MAX_HASH_CMD_LEN 8
#define PBKDF_TEE_HASH_NAME_LEN    16
#define PBKDF_TEE_MAX_PASSWD_LEN   32
#define PBKDF_TEE_MAX_SALT_LEN     32

/* 用于tee派生fde passwd */
unsigned char fde_passwd_seed[] = {
	0xe4, 0x05, 0x8c, 0x56, 0x18, 0xdd, 0x2d, 0x48,
	0x1b, 0x06, 0x22, 0x91, 0x68, 0x93, 0xa9, 0x6a,
	0x2a, 0x01, 0xeb, 0xe6, 0x3c, 0x24, 0x47, 0x91,
	0xe1, 0xd6, 0xef, 0xd6, 0xa7, 0xc5, 0xf3, 0xbb,
};

/* 用于tee派生fde passwd */
unsigned char fde_salt_value[] = {
	0xb7, 0x9c, 0x4b, 0x93, 0x14, 0x44, 0x13, 0x73,
	0x36, 0x86, 0x07, 0x9c, 0x53, 0x81, 0xaf, 0x9f,
	0xaf, 0x31, 0x67, 0x92, 0xc3, 0x6d, 0x3b, 0xb7,
	0x0e, 0x86, 0x1e, 0x2d, 0xb7, 0x84, 0x76, 0x16,
};
	
/* 用于tee派生fde passwd：暂未使用 */
unsigned char fde_hash_value[] = {
	0xf1, 0x7a, 0x2c, 0x9a, 0xd3, 0x54, 0x96, 0x77,
	0x2d, 0xe4, 0xa5, 0x12, 0xb0, 0x7d, 0xbb, 0xf2,
};

TEST_F(SecSavTest, DeriveAndClearAllKey) {
        int64_t res;
        int32_t keyid = 123;
        hb_key_desc desc = {0};
        hb_key_derive_req *p_req = NULL;

        desc.magic = HB_KM_HEAD_MAGIC;
	p_req = &desc.srv.derive_req;
	p_req->kdf_type = HB_KDF_ALGO_PBKDF2_FDE;
	p_req->Sch.fde_schme.interation = 1;
	p_req->Sch.fde_schme.key_len = HB_KDF_FDE_KEY_LEN;
	memcpy(p_req->Sch.fde_schme.passwd, fde_passwd_seed, PBKDF_TEE_MAX_PASSWD_LEN);
	memcpy(p_req->Sch.fde_schme.salt, fde_salt_value, PBKDF_TEE_MAX_SALT_LEN);

	keyid = hb_km_key_derive(&desc, sizeof(hb_key_desc), fde_salt_value, PBKDF_TEE_MAX_SALT_LEN);
        EXPECT_NE(keyid, HB_INVALID_KEY_ID);

        res = hb_km_clear_all_key(NULL, 0);
        EXPECT_EQ(res, TEEC_SUCCESS);

        sleep(10);
        res = system("kill $(ps -aux | grep \"hb_st_server\" | grep -v \"grep\" | awk '{print $2}')");
        EXPECT_EQ(res, 0);
        sleep(10);
}
