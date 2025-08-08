#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <assert.h>

#include "cert_sample.h"
#include "hb_st_key_manager.h"
#include <hsm_crypto_interface.h>

#ifdef __linux__
ENGINE *hsm_engine;

int load_hsm_engine(ENGINE **e)
{
	int ret = 0;
	ENGINE *engine = NULL;

	engine = ENGINE_by_id(engine_hsm_id);
	if (engine == NULL) {
		ENGINE_load_dynamic();
		engine = ENGINE_by_id(engine_hsm_id);
		/* the engine isn't available */
		if (engine == NULL) {
			ERR_print_errors_fp(stderr);
			printf("failed to find hsm engine\n");
			return -1;
		}
	}

	ret = ENGINE_init(engine);
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		printf("failed to init hsm engine\n");
		ENGINE_free(engine);
		return -1;
	}

	*e = engine;
	return ret;
}

void free_hsm_engine(ENGINE *e)
{
	ENGINE_finish(e);
	ENGINE_free(e);
}
#endif

int invalidate_key(key_serial_t keyid)
{
	int64_t ret;

	if (keyid < 0) {
		return 0;
	}

	ret = hb_st_key_invalidate(keyid);
	if (ret) {
		printf("invalidate key id %ld fail\n", keyid);
		return -1;
	}

	return ret;
}

int read_cert_from_rpmb(unsigned char *cert_buffer, size_t *cert_len)
{
	int ret;
	hb_key_meta_data *key_meta_data;
	key_serial_t keyid;
	uint8_t *decrypt_data;

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data));
	if (key_meta_data == NULL) {
		printf("malloc fail\n");
		return -1;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data));
	key_meta_data->store_mode  = SECURE_STORAGE_PRIVATE_RPMB;

	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		printf("init secure storage fail\n");
		free(key_meta_data);
		return -1;
	}

	keyid = hb_st_keydesc_import("/storage/secure/encryptKeyForCert", key_meta_data, "private_key_sample");
	if (keyid < 0) {
		printf("import key fail\n");
		free(key_meta_data);
		return -1;
	}
	free(key_meta_data);

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data));
	memset(key_meta_data, 0, sizeof(hb_key_meta_data));
	key_meta_data->keyid = keyid;
	key_meta_data->digest_len = 32;
	key_meta_data->hash = 1;
	key_meta_data->cipher = 0;

	ret = hb_st_file_load("/storage/secure/cert", key_meta_data, &decrypt_data);
	free(key_meta_data);

	memcpy(cert_buffer, ((hb_key_meta_data *)decrypt_data)->payload, ((hb_key_meta_data *)decrypt_data)->keydata_len);
	*cert_len = ((hb_key_meta_data *)decrypt_data)->keydata_len;
	free(decrypt_data);

	hb_st_key_invalidate(keyid);

	ret = hb_st_key_deinit();

	return ret;
}

X509 *get_cert_from_rpmb()
{
	int ret;
	unsigned char *cert_buffer = NULL;
	size_t cert_len;
	BIO *bio = NULL;
	X509 *cert = NULL;

	cert_len = 4096;

	cert_buffer = malloc(cert_len);
	if (cert_buffer == NULL) {
		printf("malloc failed\n");
		return NULL;
	}

	ret = read_cert_from_rpmb(cert_buffer, &cert_len);
	if (ret) {
		printf("read cert failed\n");
		free(cert_buffer);
		return NULL;
	}

	bio = BIO_new_mem_buf(cert_buffer, cert_len);
	if (bio == NULL) {
		ERR_print_errors_fp(stderr);
		printf("new bio failed\n");
		free(cert_buffer);
		return NULL;
	}

	cert = PEM_read_bio_X509(bio, NULL, 0, NULL);
	BIO_free(bio);
	free(cert_buffer);
	if (cert == NULL) {
		ERR_print_errors_fp(stderr);
		printf("read x509 cert failed\n");
	}

	return cert;
}

char *convert_pkey_public_key_to_pem(EVP_PKEY *pkey_key, int *buffer_len)
{
	char *buffer = NULL;
	long bio_len;
	char *pem_key = NULL;
	BIO *bio = NULL;

	bio = BIO_new(BIO_s_mem());
	if (bio == NULL) {
		ERR_print_errors_fp(stderr);
		printf("Error creating BIO\n");
		return NULL;
	}

	if (!PEM_write_bio_PUBKEY(bio, pkey_key)) {
		ERR_print_errors_fp(stderr);
		printf("Error writing pkey key to PEM\n");
		BIO_free(bio);
		return NULL;
	}

	bio_len = BIO_get_mem_data(bio, &buffer);
	pem_key = (char *)malloc(bio_len + 1);
	if (pem_key == NULL) {
		printf("Error allocating memory for PEM key\n");
		BIO_free(bio);
		return NULL;
	}

	memcpy(pem_key, buffer, bio_len);
	pem_key[bio_len] = '\0';
	*buffer_len = bio_len + 1;

	BIO_free(bio);
	return pem_key;
}

int read_pem_pubkey_from_cert(X509 *cert, char **key_buffer, int *pubkey_len)
{
	char *pubkey_buffer;

	EVP_PKEY *pubkey = X509_get_pubkey(cert);
	if (pubkey == NULL) {
		printf("get public key from cert fail\n");
		return -1;
	}

	pubkey_buffer = convert_pkey_public_key_to_pem(pubkey, pubkey_len);
	if (pubkey_buffer == NULL) {
		printf("convert pkey to pem fail\n");
		EVP_PKEY_free(pubkey);
		return -1;
	}

	*key_buffer = pubkey_buffer;
	EVP_PKEY_free(pubkey);
	return 0;
}

int sign_with_private_key_hsm(key_serial_t keyid, const unsigned char *msg, size_t msg_len, unsigned char *sig, size_t *sig_len)
{
	int ret;

#ifdef __QNX__
    ret = rsa_sign_hsm_crypto(TA_ALGO_RSASSA_PKCS1_V1_5_SHA256, EN_MODE_SIGN, msg, msg_len,
            (uint8_t *)&keyid, sizeof(keyid), sig, sig_len, 0);
	if (ret) {
		printf("rsa sign test failed\n");
		return -1;
	}
#endif

#ifdef __linux__
	const EVP_MD *md = EVP_sha256();
	int pad_mode = RSA_PKCS1_PADDING;
	ret = rsa_digest_sign(hsm_engine, md, keyid, msg, msg_len, sig, sig_len, pad_mode);
	if (ret) {
		printf("rsa sign test failed\n");
		return -1;
	}
#endif

	return 0;
}

int verify_with_cert_openssl_soft(X509 *cert, const unsigned char *msg, size_t msg_len, unsigned char *sig, size_t sig_len)
{
	int ret;
	const EVP_MD *md = EVP_sha256();
	int pad_mode = RSA_PKCS1_PADDING;
	EVP_PKEY *pubkey = NULL;

	pubkey = X509_get0_pubkey(cert);
	if (pubkey == NULL) {
		printf("get public key from cert fail\n");
		return -1;
	}

	ret = rsa_digest_verify(NULL, pubkey, md, 0, msg, msg_len, sig, sig_len, pad_mode);
	if (ret) {
		printf("rsa verify with openssl failed\n");
		return -1;
	}

	return 0;
}

int verify_with_cert_hsm(X509 *cert, const unsigned char *msg, size_t msg_len, unsigned char *sig, size_t sig_len)
{
	int ret;
	char *pubkey_pem_buffer;
	int pubkey_pem_len;
	key_serial_t keyid = -1;
#ifdef __linux__
	const EVP_MD *md = EVP_sha256();
	int pad_mode = RSA_PKCS1_PADDING;
#endif
	hb_key_meta_data *key_meta_data;

	/* read pem public key from cert */
	ret = read_pem_pubkey_from_cert(cert, &pubkey_pem_buffer, &pubkey_pem_len);
	if (ret) {
		printf("rsa verify with openssl failed\n");
		return -1;
	}

	/* import pem public key to hsm */
	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + pubkey_pem_len);
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + pubkey_pem_len);

	key_meta_data->version     = 0xbadbeef;
	key_meta_data->key_src     = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b00000;/*明文，需要一级公钥验签bit4 = 1*/
	key_meta_data->key_type    = TEE_TYPE_RSA_PUBLIC_KEY;
	key_meta_data->keysize     = 2048;
	key_meta_data->keydata_len = pubkey_pem_len;
	key_meta_data->digest_len  = 0;
	memcpy(key_meta_data->payload, pubkey_pem_buffer, pubkey_pem_len);

	keyid = hb_st_key_import(NULL, key_meta_data);
    if (keyid < 0) {
        printf("import rsa public key fail\n");
        free(pubkey_pem_buffer);
        free(key_meta_data);
        return -1;
	}
		printf("import key id %ld success\n", keyid);

	free(pubkey_pem_buffer);
	free(key_meta_data);

#ifdef __QNX__
    ret = rsa_sign_hsm_crypto(TA_ALGO_RSASSA_PKCS1_V1_5_SHA256, EN_MODE_VERIFY, msg, msg_len,
            (uint8_t *)&keyid, sizeof(keyid), sig, &sig_len, RSA_PSS_SALTLEN_AUTO);
	if (ret) {
		printf("rsa verify with hsm failed\n");
		invalidate_key(keyid);
		return -1;
	}
#endif
#ifdef __linux__
	/* rsa verify with hsm */
	ret = rsa_digest_verify(hsm_engine, NULL, md, keyid, msg, msg_len, sig, sig_len, pad_mode);
	if (ret) {
		printf("rsa verify with hsm failed\n");
		invalidate_key(keyid);
		return -1;
	}
#endif

	invalidate_key(keyid);

	return 0;
}

static size_t read_file_data(const char *filepath, char *buffer, size_t buflen)
{
	FILE *fp = NULL;
	size_t ret;

	fp = fopen(filepath, "r");
	if (fp == NULL) {
		printf("Unknow filepath %s\n", filepath);
		return 0;
	}
	ret = fread(buffer, 1, buflen, fp);
	fclose(fp);
	return ret;
}

int store_import_private_key(key_serial_t *keyid)
{
	int64_t ret;
	char *ser_private_path = (char *)"/app/sample/S83_Sample/S83E08_Crypto/cert_sample/cert/private_key.pem";
	size_t serprilen;
	char *ser_private_data = NULL;
	hb_key_meta_data *key_meta_data = NULL;

	ser_private_data = malloc(4096);
	if (ser_private_data == NULL) {
		printf("malloc fail\n");
		return -1;
	}

	//store key
	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		printf("init secure storage fail\n");
		ret = -1;
		goto err;
	}
	serprilen = read_file_data(ser_private_path, ser_private_data, 4096);
	if (serprilen == 0) {
		printf("read key fail\n");
		ret = -1;
		goto err;
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + serprilen);
	if (key_meta_data == NULL) {
		printf("malloc fail\n");
		ret = -1;
		goto err;
	}

	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + serprilen);
	key_meta_data->version     = 0xbadbeef;
	key_meta_data->key_src     = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b00000;
	key_meta_data->key_type    = TEE_TYPE_RSA_KEYPAIR;
	key_meta_data->keysize     = 2048;
	key_meta_data->keydata_len = serprilen;
	key_meta_data->digest_len  = 0;
	key_meta_data->store_mode  = SECURE_STORAGE_PRIVATE_RPMB;
	memcpy(key_meta_data->payload, ser_private_data, serprilen);

	ret = hb_st_key_store("/storage/secure/private_key", key_meta_data);
	if (ret < 0) {
		printf("key store fail\n");
		ret = -1;
		goto err;
	}

	free(key_meta_data);
	key_meta_data = NULL;

	//import key
	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data));
	if (key_meta_data == NULL) {
		printf("malloc fail\n");
		ret = -1;
		goto err;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data));
	key_meta_data->store_mode  = SECURE_STORAGE_PRIVATE_RPMB;

	*keyid = hb_st_keydesc_import("/storage/secure/private_key", key_meta_data, "private_key_sample");
	if (*keyid < 0) {
		printf("import key fail\n");
		ret = -1;
		goto err;
	}

	ret = hb_st_key_deinit();
	if (ret < 0) {
		printf("deinit fail\n");
		ret = -1;
		goto err;
	}

	ret = 0;

err:
	if (key_meta_data != NULL) {
		free(key_meta_data);
		key_meta_data = NULL;
	}
	if (ser_private_data != NULL) {
		free(ser_private_data);
		ser_private_data = NULL;
	}

	return ret;
}

int store_cert_to_rpmb()
{
	int64_t ret;
	hb_key_meta_data *key_meta_data;
	int64_t key_ser;
	char *ser_cert_path = (char *)"/app/sample/S83_Sample/S83E08_Crypto/cert_sample/cert/certificate.pem";
	size_t certlen;
	char *ser_cert_data;
	char *payload_buf;
	size_t payload_len;

	ser_cert_data = malloc(4096);
	if (ser_cert_data == NULL) {
		printf("malloc fail\n");
		return -1;
	}

	//store cert
	key_ser = hb_st_key_add("secure-key", "encryptKeyForCert", "new 128 keytype=0xA0000010", strlen("new 128 keytype=0xA0000010"), -4);

	certlen = read_file_data(ser_cert_path, ser_cert_data, 4096);
	if (certlen == 0) {
		printf("read key fail\n");
		free(ser_cert_data);
		return -1;
	}

	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + certlen);
	if (key_meta_data == NULL) {
		printf("malloc fail\n");
		free(ser_cert_data);
		return -1;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + certlen);
	key_meta_data->keydata_len = certlen;
	key_meta_data->keyid = key_ser;
	key_meta_data->digest_len = 32;
	key_meta_data->hash = 1;
	key_meta_data->cipher = 0;
	key_meta_data->store_mode  = SECURE_STORAGE_PRIVATE_RPMB;
	memcpy(key_meta_data->payload, ser_cert_data, certlen);

	ret = hb_st_key_init(NULL, NULL);
	if (ret != 0) {
		printf("init secure storage fail\n");
		free(key_meta_data);
		free(ser_cert_data);
		return -1;
	}

	ret = hb_st_file_store("/storage/secure/cert", key_meta_data, NULL);
	if (ret < 0) {
		printf("key store fail\n");
		free(key_meta_data);
		free(ser_cert_data);
		return -1;
	}

	free(key_meta_data);
	free(ser_cert_data);

	//store key
	payload_buf = malloc(1024);
	if (payload_buf == NULL) {
		printf("malloc fail\n");
		return -1;
	}

	payload_len = hb_st_skey_read(key_ser, payload_buf, 1024);

	key_meta_data = malloc(sizeof(hb_key_meta_data) + payload_len);
	if (key_meta_data == NULL) {
		printf("%s:%d malloc space failed\n", __func__, __LINE__);
		free(payload_buf);
		return -1;
	}
	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + payload_len);

	key_meta_data->version     = 0xbadbeef;
	key_meta_data->key_src     = 0;
	key_meta_data->export_type = 0;
	key_meta_data->key_st_type = 0b00001;/*设备kek加密，bit0 = 1*/
	key_meta_data->key_type    = TEE_TYPE_AES;
	key_meta_data->keysize     = 128;
	key_meta_data->keydata_len = (uint32_t)payload_len;
	key_meta_data->digest_len  = 0;
	key_meta_data->store_mode  = SECURE_STORAGE_PRIVATE_RPMB;
	memcpy(key_meta_data->payload, (unsigned char *)payload_buf, payload_len);

	ret = hb_st_key_store("/storage/secure/encryptKeyForCert", key_meta_data);
	free(key_meta_data);
	if (ret != HBST_OK) {
		printf("%s:%d store key failed!\n", __func__, __LINE__);
		free(payload_buf);
		return ret;
	}

	hb_st_key_invalidate(key_ser);

	free(payload_buf);

	ret = hb_st_key_deinit();

	return 0;
}

int main(int argc, char *argv[])
{
	int ret;
	key_serial_t keyid = -1;
	const char *data = " This is the data to be signed. ";
	size_t data_len = strlen(data);
	unsigned char sig[600];
	size_t sig_len = sizeof(sig);
	X509 *cert = NULL;

	// init OpenSSL
	OpenSSL_add_all_algorithms();
	ERR_load_crypto_strings();

	/* import private_key.pem to rpmb, get keyid */
	ret = store_import_private_key(&keyid);
	if (ret < 0) {
		printf("import private key fail\n");
		return -1;
	} else {
		printf("import private key success\n");
	}

#ifdef __linux__
	/* load hsm engine */
	ret = load_hsm_engine(&hsm_engine);
	if (ret != 1) {
		printf("load hsm engine fail\n");
		invalidate_key(keyid);
		return -1;
	}
#endif

	/* rsa sign using hsm */
	ret = sign_with_private_key_hsm(keyid, (const unsigned char *)data, data_len, sig, &sig_len);
	if (ret) {
		printf("rsa sign with hsm fail\n");
		invalidate_key(keyid);
		ret = -1;
		goto err;
	} else {
		printf("rsa sign with hsm success\n");
	}

	invalidate_key(keyid);

	/* store cert into rpmb */
	ret = store_cert_to_rpmb();
	if (ret) {
		printf("store cert into rpmb fail\n");
		ret = -1;
		goto err;
	} else {
		printf("store cert into rpmb success\n");
	}

	/* get cert from rpmb */
	cert = get_cert_from_rpmb();
	if (cert == NULL) {
		printf("get rpmb from cert fail\n");
		ret = -1;
		goto err;
	}

	/* rsa verify using openssl soft */
    ret = verify_with_cert_openssl_soft(cert, (const unsigned char *)data, data_len, sig, sig_len);
    if (ret) {
        printf("rsa verify with openssl soft fail\n");
        ret = -1;
        goto err;
    } else {
        printf("rsa verify with openssl soft success\n");
    }

	/* rsa verify using hsm */
	ret = verify_with_cert_hsm(cert, (const unsigned char *)data, data_len, sig, sig_len);
	if (ret) {
		printf("rsa verify with hsm fail\n");
		ret = -1;
		goto err;
	} else {
		printf("rsa verify with hsm success\n");
	}

	printf("cert sample test success\n");

	ret = 0;

err:
	if (cert != NULL) {
		X509_free(cert);
		cert = NULL;
	}
#ifdef __linux__
	/* free hsm engine */
	free_hsm_engine(hsm_engine);
#endif
	/* release openssl */
	EVP_cleanup();
	ERR_free_strings();

	return ret;
}
