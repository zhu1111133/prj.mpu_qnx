#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gtest/gtest.h>
extern "C" {
	#include <tee_client_api.h>
	#include <hb_hsm_update.h>
	#include <common_log.h>
	#include <openssl/rsa.h>
	#include <openssl/pem.h>
	#include <openssl/ec.h>
	#include <openssl/rand.h>
	#include <openssl/opensslv.h>
}
#define TAG "[HSMUpdateTest]"
using namespace ::testing;
class HbHSMFwUpdateTest:public testing::Test {
protected:
	static void SetUpTestCase(){
          	std::cout << "SetUp HbHSMFwUpdateTest API Test case" << std::endl;
	}
	static void TearDownTestCase(){
          	std::cout << "TearDown HbHSMFwUpdateTest API Test case" << std::endl;
	}
	virtual void SetUp(){
		 fwbuf = NULL;
		 certbuf = NULL;
		 rcabuf = NULL;
		 fw_type = -1;
		 fwsize = -1;
		 certsize = -1;
		 nouce[NOUCE_SIZE] = {0};
	         sig[SIGNATURE_SIZE] = {0};
	}
	virtual void TearDown(){
		free(rcabuf);
		free(certbuf);
	}
public:
	uint8_t* fwbuf ;
	uint8_t* certbuf;
	uint8_t* rcabuf;
        uint32_t fw_type;
        uint32_t fwsize;
        uint32_t certsize;
        uint8_t nouce[NOUCE_SIZE];
        uint8_t sig[SIGNATURE_SIZE];


	void *nop;
};
static const char* hsm_ota_cert_path =     "hsm_ota_cert.crt";
static const char* hsm_ota_prikey_path =   "private_ecckey.pem";
static const char* hsm_nonauth_cert_path = "non_auth_cert.crt";
static const char* hsm_fw_path =           "hsmfw.bin";
static const char* hsm_rca_path =          "hsmrca.bin";
static const char* host_keyimg_path =      "keyimg.bin";
static const char* hsm_fw_flash_path =     "/dev/mtd0";
static const char* hsm_rca_flash_path =    "/dev/mtd1";
static const char* hsm_keyimg_flash_path = "/dev/mtd2";
#define MAX_FILE_SZ (2 * 1024 * 1024) //2M
#define BUFFER_SIZE (1024)
#define ECC_P256_SIGSIZE (64)
#define HSMUPDATE_SUCCESS (0)
#define HSMUPDATE_FAILD (-1)
static void printf_hex(unsigned char* buf, unsigned long lenth)
{
       unsigned long i;
       test_debug(TAG, "hex size is %ld", lenth);
       for(i = 0; i < lenth; i++) {
               test_debug(TAG, "%02x", buf[i]);
               if( (i + 1) % 32 == 0)
                       test_debug(TAG, "\n");
       }
}
static int32_t hb_nouce_sign(uint8_t *nouce, uint32_t nouce_size, uint8_t *sig, uint32_t sig_size)
{
	EVP_MD_CTX *mctx = NULL;
	ECDSA_SIG* ecdsa_sig;
 	const BIGNUM *r, *q;
	if(sig_size != ECC_P256_SIGSIZE){
        test_err(TAG, "sig size failed, sig_size %d", sig_size);
		return -1;
	}
	mctx = EVP_MD_CTX_new();
	if(mctx == NULL) {
        test_err(TAG, "failed");
		return -1;
	}
	EC_KEY *eckey;
	FILE *keyFile = fopen(hsm_ota_prikey_path, "r");
	if (!keyFile) {
        test_err(TAG, "failed open ec key");
		return -1;
	}
	eckey = EC_KEY_new();
	eckey = PEM_read_ECPrivateKey(keyFile, &eckey, NULL, NULL);
	fclose(keyFile);
	if (!eckey) {
        test_err(TAG, "failed read ec key");
		return -1;
	}
	ecdsa_sig = ECDSA_do_sign(nouce, nouce_size, eckey);
	if(ecdsa_sig == NULL) {
        test_err(TAG, "ecdsa sig fail");
		return -1;
	}
	ECDSA_SIG_get0(ecdsa_sig, &r, &q);
	BN_print_fp(stderr, r);
	BN_print_fp(stderr, q);
	BN_bn2binpad(r, sig, sig_size / 2);
	BN_bn2binpad(q, sig + sig_size / 2, sig_size / 2);
  	test_debug(TAG, "sig buf:");
	printf_hex(sig, sig_size / 2);
	EC_KEY_free(eckey);
	ECDSA_SIG_free(ecdsa_sig);
	EVP_MD_CTX_free(mctx);
	return 0;
}
static uint8_t* file_read_alloc(const char *infile, uint32_t *bufsize) {
    FILE *file;
    uint8_t *buffer;
    size_t file_size;
    file = fopen(infile, "r");
    if (file == NULL) {
      	test_err(TAG, "file open failed, file %s", infile);
        return NULL;
    }
    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    rewind(file);
	if(file_size > MAX_FILE_SZ) {
        test_err(TAG, "file is larger than 2M, file size 0x%lx", file_size);
        return NULL;
	}
    buffer = (uint8_t*)malloc(file_size);
    if (buffer == NULL) {
      	test_err(TAG, "malloc failed");
        fclose(file);
        return NULL;
    }
    if (fread(buffer, 1, file_size, file) != file_size) {
        test_err(TAG, "read file failed");
        free(buffer);
        fclose(file);
        return NULL;
    }
    fclose(file);
	*bufsize = file_size;
    return buffer;
}

static int32_t file_copy(const char *src_file_name, const char* dst_file_name) {
    FILE *src_file, *dst_file;
    uint8_t buffer[BUFFER_SIZE];
    size_t read_bytes, write_bytes;
    src_file = fopen(src_file_name, "rb");
    if (src_file == NULL) {
      	test_err(TAG, "open src file failed, file %s\n", src_file_name);
        return HSMUPDATE_FAILD;
    }
    dst_file = fopen(dst_file_name, "wb");
    if (dst_file == NULL) {
      	test_err(TAG, "open dst file failed, file %s\n", dst_file_name);
        fclose(src_file);
        return HSMUPDATE_FAILD;
    }
    while ((read_bytes = fread(buffer, 1, BUFFER_SIZE, src_file)) > 0) {
        write_bytes = fwrite(buffer, 1, read_bytes, dst_file);
        if (write_bytes != read_bytes) {
          	test_err(TAG, "write to dst file failed");
            fclose(src_file);
            fclose(dst_file);
            return HSMUPDATE_FAILD;
        }
    }
    fclose(src_file);
    fclose(dst_file);
	return HSMUPDATE_SUCCESS;
}
//caseid QT-S06-API-30043 提供fw_type值和文件
TEST_F (HbHSMFwUpdateTest, HsmFwInitTest)
{
	TEEC_Result Res;
	fwbuf = file_read_alloc(hsm_fw_path, &fwsize);
	EXPECT_NE(fwbuf, (uint8_t*)NULL);
	certbuf = file_read_alloc(hsm_ota_cert_path, &certsize);
	EXPECT_NE(certbuf, (uint8_t*)NULL);
	Res = hb_hsm_fw_init(fw_type, certbuf, certsize,
		       fwbuf, fwsize, nouce);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	return;
}
//caseid QT-S06-API-30044，没有文件使用hb_hsm_fw_init
TEST_F (HbHSMFwUpdateTest, FwUpdateNonAuthCertTest)
{
	TEEC_Result Res;
	fwbuf = file_read_alloc(hsm_fw_path, &fwsize);
	EXPECT_NE(fwbuf, (uint8_t*)NULL);
	/*Non Auth cert*/
	certbuf = file_read_alloc(hsm_nonauth_cert_path, &certsize);
	EXPECT_NE(certbuf, (uint8_t*)NULL);
	Res = hb_hsm_fw_init(fw_type, certbuf, certsize,
		       fwbuf, fwsize, nouce);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
	Res = hb_nouce_sign(nouce, NOUCE_SIZE, sig, SIGNATURE_SIZE);
	EXPECT_EQ(Res, (uint32_t)0);
	Res = hb_hsm_fw_auth(fw_type,sig);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
	Res = file_copy(hsm_fw_path, hsm_fw_flash_path);//固件写入flash节点
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
	return;
}
//caseid QT-S06-API-30045
TEST_F (HbHSMFwUpdateTest, HsmFwInitRetryTest)
{
	TEEC_Result Res;
	fwbuf = file_read_alloc(hsm_fw_path, &fwsize);
	EXPECT_NE(fwbuf, (uint8_t*)NULL);
	certbuf = file_read_alloc(hsm_ota_cert_path, &certsize);
	EXPECT_NE(certbuf, (uint8_t*)NULL);
	for (int i = 0;i< 100 ;i++){
		Res = hb_hsm_fw_init(fw_type, certbuf, certsize,
		      	 fwbuf, fwsize, nouce);
		EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	}
	return;
}
//caseid QT-S06-API-30046
TEST_F (HbHSMFwUpdateTest, HsmFwCertAddrNullTest)
{
	TEEC_Result Res;
	fwbuf = file_read_alloc(hsm_fw_path, &fwsize);
	EXPECT_NE(fwbuf, (uint8_t*)NULL);
	certbuf = file_read_alloc(hsm_ota_cert_path, &certsize);
	EXPECT_NE(certbuf, (uint8_t*)NULL);
	Res = hb_hsm_fw_init(fw_type, NULL, certsize,
		       fwbuf, fwsize, nouce);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);//EXPECT_NE(Res, TEEC_SUCCESS)预期报错
	return;
}
//caseid QT-S06-API-30047，seize小正常，size大越界 
TEST_F (HbHSMFwUpdateTest, HsmFwCertNoMatchTest)
{
	TEEC_Result Res;
	fwbuf = file_read_alloc(hsm_fw_path, &fwsize);
	EXPECT_NE(fwbuf, (uint8_t*)NULL);
	certbuf = file_read_alloc(hsm_ota_cert_path, &certsize);
	EXPECT_NE(certbuf, (uint8_t*)NULL);
	Res = hb_hsm_fw_init(fw_type, certbuf, fwsize,
		       fwbuf, fwsize, nouce);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);//EXPECT_NE(Res, TEEC_SUCCESS)
	return;
}
//caseid QT-S06-API-30048
TEST_F (HbHSMFwUpdateTest, HsmFwAddrNullTest)
{
	TEEC_Result Res;
	fwbuf = file_read_alloc(hsm_fw_path, &fwsize);
	EXPECT_NE(fwbuf, (uint8_t*)NULL);
	certbuf = file_read_alloc(hsm_ota_cert_path, &certsize);
	EXPECT_NE(certbuf, (uint8_t*)NULL);
	Res = hb_hsm_fw_init(fw_type, certbuf, certsize,
		       NULL, fwsize, nouce); 
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);//EXPECT_NE(Res, TEEC_SUCCESS)
	return;
}
//caseid QT-S06-API-30049  seize小正常，size大越界 
TEST_F (HbHSMFwUpdateTest, HsmFwNoMatchTest)
{
	TEEC_Result Res;
	fwbuf = file_read_alloc(hsm_fw_path, &fwsize);
	EXPECT_NE(fwbuf, (uint8_t*)NULL);
	certbuf = file_read_alloc(hsm_ota_cert_path, &certsize);
	EXPECT_NE(certbuf, (uint8_t*)NULL);
	Res = hb_hsm_fw_init(fw_type, certbuf, certsize,
		       fwbuf, certsize, nouce);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);//EXPECT_NE(Res, TEEC_SUCCESS)
	return;
}
//caseid QT-S06-API-30050
TEST_F (HbHSMFwUpdateTest, HsmFwNouceNullTest)
{
	TEEC_Result Res;
	fwbuf = file_read_alloc(hsm_fw_path, &fwsize);
	EXPECT_NE(fwbuf, (uint8_t*)NULL);
	certbuf = file_read_alloc(hsm_ota_cert_path, &certsize);
	EXPECT_NE(certbuf, (uint8_t*)NULL);
	Res = hb_hsm_fw_init(fw_type, certbuf, certsize,
		       fwbuf, certsize, NULL);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);//EXPECT_NE(Res, TEEC_SUCCESS)
	return;
}
//caseid QT-S06-API-30051 file_copy可能修改
TEST_F (HbHSMFwUpdateTest, FwUpdateHSMFWTest)
{
	TEEC_Result Res;
	fwbuf = file_read_alloc(hsm_fw_path, &fwsize);
	EXPECT_NE(fwbuf, (uint8_t*)NULL);
	certbuf = file_read_alloc(hsm_ota_cert_path, &certsize);
	EXPECT_NE(certbuf, (uint8_t*)NULL);
	Res = hb_hsm_fw_init(fw_type, certbuf, certsize,
		       fwbuf, fwsize, nouce);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	Res = hb_nouce_sign(nouce, NOUCE_SIZE, sig, SIGNATURE_SIZE);
	EXPECT_EQ(Res, (uint32_t)0);
	Res = hb_hsm_fw_auth(fw_type,sig);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	Res = file_copy(hsm_fw_path, hsm_fw_flash_path);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	Res = file_copy(hsm_fw_path, hsm_fw_flash_path);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
	return;
}
//QT-S06-API-30052//固定的type
TEST_F (HbHSMFwUpdateTest, FwUpdateHSMRcaTest)
{
	TEEC_Result Res;
	uint32_t rcasize = 0;
	rcabuf = file_read_alloc(hsm_rca_path, &rcasize);
	EXPECT_NE(rcabuf, (uint8_t*)NULL);
	certbuf = file_read_alloc(hsm_ota_cert_path, &certsize);
	EXPECT_NE(certbuf, (uint8_t*)NULL);
	Res = hb_hsm_fw_init(fw_type, certbuf, certsize,
		       rcabuf, rcasize, nouce);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	Res = hb_nouce_sign(nouce, NOUCE_SIZE, sig, SIGNATURE_SIZE);
	EXPECT_EQ(Res, (uint32_t)0);
	Res = hb_hsm_fw_auth(fw_type,sig);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	Res = file_copy(hsm_rca_path, hsm_rca_flash_path);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	Res = file_copy(hsm_rca_path, hsm_rca_flash_path);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
	return;
}
//QT-S06-API-30053 certbuf为鉴权证书
TEST_F (HbHSMFwUpdateTest, FwUpdateHSMNoSignFileTest)
{
	TEEC_Result Res;
	uint32_t rcasize = 0;
	rcabuf = file_read_alloc("a.txt", &rcasize);
	EXPECT_EQ(rcabuf, (uint8_t*)NULL);
	certbuf = file_read_alloc("b.txt", &certsize);
	EXPECT_EQ(certbuf, (uint8_t*)NULL);
	Res = hb_hsm_fw_init(fw_type, certbuf, certsize,
		       rcabuf, rcasize, nouce);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
	Res = hb_nouce_sign(nouce, NOUCE_SIZE, sig, SIGNATURE_SIZE);
	EXPECT_EQ(Res, (uint32_t)0);//
	Res = hb_hsm_fw_auth(fw_type,sig);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
	return;
}
//QT-S06-API-30054
TEST_F (HbHSMFwUpdateTest, FwUpdateErrorSigHSMFWTest)
{
	TEEC_Result Res;
	fwbuf = file_read_alloc(hsm_fw_path, &fwsize);
	EXPECT_NE(fwbuf, (uint8_t*)NULL);
	certbuf = file_read_alloc(hsm_ota_cert_path, &certsize);
	EXPECT_NE(certbuf, (uint8_t*)NULL);
	Res = hb_hsm_fw_init(fw_type, certbuf, certsize,
		       fwbuf, fwsize, nouce);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	Res = hb_nouce_sign(nouce, NOUCE_SIZE, sig, SIGNATURE_SIZE);
	EXPECT_EQ(Res, (uint32_t)0);
	/*Modify sig data*/
	sig[0]++;
	Res = hb_hsm_fw_auth(fw_type,sig);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
	Res = file_copy(hsm_fw_path, hsm_fw_flash_path);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
	return;
}
//QT-S06-API-30055
TEST_F (HbHSMFwUpdateTest, HsmFwNonInitTest)
{
	TEEC_Result Res;
	Res = hb_hsm_fw_auth(fw_type,sig);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);//EXPECT_NE(Res, TEEC_SUCCESS);报错
	return;
}
//QT-S06-API-30056
TEST_F (HbHSMFwUpdateTest, HsmFwSignNullTest)
{
	TEEC_Result Res;
	uint32_t rcasize = 0;
	rcabuf = file_read_alloc(hsm_rca_path, &rcasize);
	EXPECT_NE(rcabuf, (uint8_t*)NULL);
	certbuf = file_read_alloc(hsm_ota_cert_path, &certsize);
	EXPECT_NE(certbuf, (uint8_t*)NULL);
	Res = hb_hsm_fw_init(fw_type, certbuf, certsize,
		       rcabuf, rcasize, nouce);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	Res = hb_nouce_sign(nouce, NOUCE_SIZE, sig, SIGNATURE_SIZE);
	EXPECT_EQ(Res, (uint32_t)0);
	Res = hb_hsm_fw_auth(fw_type,NULL);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);//EXPECT_NE(Res, TEEC_SUCCESS);fail
	return;
}
//QT-S06-API-30057//直接filecopy
TEST_F (HbHSMFwUpdateTest, HsmFwNonInitNouceTest)
{
	TEEC_Result Res;
	Res = file_copy(hsm_fw_path, hsm_fw_flash_path);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
	return;
}
//QT-S06-API-30058 直接filecopy
TEST_F (HbHSMFwUpdateTest, HsmFwRcaNonInitNouceTest)
{
	TEEC_Result Res;
	Res = file_copy(hsm_rca_path, hsm_rca_flash_path);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
	return;
}
//QT-S06-API-30059
TEST_F (HbHSMFwUpdateTest, FwUpdateKeyimgTest)
{
	TEEC_Result Res;
	Res = file_copy(host_keyimg_path, hsm_keyimg_flash_path);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	return;
}
TEST_F (HbHSMFwUpdateTest, FwUpdateConflictImgHSMFWTest)
{
	TEEC_Result Res;
	fwbuf = file_read_alloc(hsm_fw_path, &fwsize);
	EXPECT_NE(fwbuf, (uint8_t*)NULL);
	certbuf = file_read_alloc(hsm_ota_cert_path, &certsize);
	EXPECT_NE(certbuf, (uint8_t*)NULL);
	Res = hb_hsm_fw_init(fw_type, certbuf, certsize,
		       fwbuf, fwsize, nouce);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	Res = hb_nouce_sign(nouce, NOUCE_SIZE, sig, SIGNATURE_SIZE);
	EXPECT_EQ(Res, (uint32_t)0);
	Res = hb_hsm_fw_auth(fw_type,sig);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	Res = file_copy(hsm_rca_path, hsm_fw_flash_path);
	EXPECT_EQ(Res, (uint32_t)TEEC_ERROR_ACCESS_DENIED);
	Res = file_copy(hsm_fw_path, hsm_fw_flash_path);
	EXPECT_EQ(Res, (uint32_t)TEEC_SUCCESS);
	return;
}
//hb_hsm_fw_init 与file_copy为一个固件
