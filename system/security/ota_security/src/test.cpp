// #include "hb_st_key_manager.h"
// #include <hsm_crypto_interface.h>
// #include "string.h"
// #include "stdlib.h"
// #include "stdio.h"

// #include <openssl/pem.h>
// #include <openssl/core_dispatch.h>
// #include <openssl/core_names.h>
// #include <openssl/ecdsa.h>
// #include <openssl/obj_mac.h>

// #include <openssl/provider.h>
// #include <hsm_provider.h>
// #include <openssl/evp.h>

// static int SHA256_ecdsa256(unsigned char* input, size_t input_len, unsigned char* output)
// {
// 	unsigned int hash_len = 0;
//     EVP_MD_CTX *ctx = EVP_MD_CTX_new();
//     if (!ctx) return -1;

//     EVP_DigestInit_ex(ctx, EVP_sha256(), NULL);

//     EVP_DigestUpdate(ctx, input, input_len);

//     EVP_DigestFinal_ex(ctx, output, &hash_len);

//     EVP_MD_CTX_free(ctx);
// /*
// 	printf("hash_len = %d\n", hash_len);
//     for (unsigned int i = 0; i < hash_len; i++) {
//         printf("%02x", output[i]);
//     }
//     printf("\n");
// */
//     return 0;
// }

// static size_t read_file_data(const unsigned char *filepath, unsigned char *buffer, size_t buflen)
// {
// 	FILE *fp = NULL;
// 	size_t ret;

// 	fp = fopen((const char *)filepath, "r");
// 	if (fp == NULL) {
// 		printf("Unknow filepath %s\n", filepath);
// 		return 0;
// 	}
// 	ret = fread(buffer, 1, buflen, fp);
// 	fclose(fp);
// 	return ret;
// }

// static int der_to_raw_ecdsa256(unsigned char* der_sig, size_t der_len, unsigned char* raw_sig) {
//     ECDSA_SIG* sig = NULL;
//     const BIGNUM *r_bn = NULL, *s_bn = NULL;
//     int r_len, s_len;
//     int ret = -1;

//     sig = d2i_ECDSA_SIG(NULL, &der_sig, der_len);
//     if (sig == NULL) {
//         goto cleanup;
//     }

//     ECDSA_SIG_get0(sig, &r_bn, &s_bn);
//     if (r_bn == NULL || s_bn == NULL) {
//         goto cleanup;
//     }

//     r_len = BN_num_bytes(r_bn);
//     s_len = BN_num_bytes(s_bn);

//     if (r_len != 32 || s_len != 32) {
//         goto cleanup;
//     }

//     BN_bn2bin(r_bn, raw_sig + (32 - r_len));
//     BN_bn2bin(s_bn, raw_sig + 64 - s_len);

//     ret = 0;

// cleanup:
//     if (sig) {
//         ECDSA_SIG_free(sig);
//     }
//     return ret;
// }

// int ecdsa_verify_hsm_crypto( unsigned char *src, size_t src_len,
// 								unsigned char *key, uint32_t keylen,
// 								unsigned char *sig, size_t sig_len)
// {
//     TEEC_Result result;
// 	struct hb_crypto_st context;
// 	hb_akcipher_config config;
// 	struct hb_akcipher_params akcipher_param;

// 	memset(&config, 0, sizeof(config));

// 	config.algo = TA_ALGO_ECDSA_P256;
// 	config.mode = EN_MODE_VERIFY;
// 	config.key = key;
// 	config.keylen = keylen;

//     result = hb_akcipher_init(&context, &config);
//     if (result != TEEC_SUCCESS) {
//         printf("Failed to initialize ecdsa sign context: 0x%x\n", result);
//         return result;
//     }

// 	memset(&akcipher_param, 0, sizeof(akcipher_param));

// 	akcipher_param.algo = TA_ALGO_ECDSA_P256;

// 	result = hb_akcipher_verify(&context, &akcipher_param, src, src_len, sig, sig_len);
//     if (result != TEEC_SUCCESS) {
//         printf("Failed to ecdsa verify: 0x%x\n", result);
// 		hb_akcipher_destroy(&context);
//         return result;
//     } else {
// 		printf("ECDSA verify success\n");
// 	}

// 	hb_akcipher_destroy(&context);

//     return TEEC_SUCCESS;
// }

// int64_t Ecdsa256_sample()
// {
// 	int64_t ret;
// 	hb_key_meta_data *key_meta_data = NULL;
// 	ret = hb_st_key_init(NULL, NULL);
// 	if (ret != 0) {
// 		return ret;
// 	}

// 	int64_t ecdsa256_pub_keyid;

// 	unsigned char *ecdsa256_pub_path = (unsigned char *)"./ecdsa_public_key.pem";
// 	unsigned char *ecdsa256_sig_path = (unsigned char *)"./signature.bin";
// 	unsigned char *data_path = (unsigned char *)"./data.txt";

// 	unsigned char ecdsa256_pub[512] = {0};
// 	unsigned char ecdsa256_sig_der[100] = {0};
// 	unsigned char ecdsa256_sig_raw[64] = {0};
// 	unsigned char data[64] = {0};
// 	unsigned char data_hash[64] = {0};

// 	size_t pub_len;
// 	size_t sig_len;
// 	size_t data_len;

// 	int dig_len = 0;

// 	pub_len = read_file_data(ecdsa256_pub_path, ecdsa256_pub, 512);
// 	if (pub_len == 0) {
// 		ret = -1;
// 		printf("%s %d\n\r", __func__, __LINE__);
// 		goto __exit;
// 	}

// 	sig_len = read_file_data(ecdsa256_sig_path, ecdsa256_sig_der, 100);
// 	if (sig_len == 0) {
// 		ret = -1;
// 		printf("%s %d\n\r", __func__, __LINE__);
// 		goto __exit;
// 	}
// 	ret = der_to_raw_ecdsa256(ecdsa256_sig_der, sig_len, ecdsa256_sig_raw);
// 	if (ret != 0) {
// 		printf("%s %d\n\r", __func__, __LINE__);
// 		goto __exit;
// 	}

// 	data_len = read_file_data(data_path, data, 64);
// 	if (data_len == 0) {
// 		ret = -1;
// 		printf("%s %d\n\r", __func__, __LINE__);
// 		goto __exit;
// 	}
// 	SHA256_ecdsa256(data, data_len, data_hash);

// 	/* store the ecdsa256 pub key into RPMB */
// 	printf("store the ecdsa256 pub key into RPMB\n");
// 	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + pub_len + dig_len);
// 	if (key_meta_data == NULL) {
// 		ret = -1;
// 		printf("%s %d\n\r", __func__, __LINE__);
// 		goto __exit;
// 	}
// 	memset(key_meta_data, 0, sizeof(hb_key_meta_data) + pub_len + dig_len);
// 	key_meta_data->version	   = 0xbadbeef;
// 	key_meta_data->key_src	   = 0;
// 	key_meta_data->export_type = 0;
// 	key_meta_data->key_st_type = 0b00000;
// 	key_meta_data->key_type    = TEE_TYPE_ECDSA_PUBLIC_KEY;
// 	key_meta_data->keysize	   = 256;
// 	key_meta_data->keydata_len = pub_len;
// 	key_meta_data->digest_len  = dig_len;
// 	key_meta_data->store_mode  = 0;  // RPMB
// 	memcpy(key_meta_data->payload, ecdsa256_pub, pub_len);

// 	ret = hb_st_key_store("/storage/secure/ecdsa256_pub", key_meta_data);
// 	if (ret != 0) {
// 		printf("%s %d\n\r", __func__, __LINE__);
// 		goto __exit;
// 	}

// 	/* import the ecdsa256 pub key into HSM and get keyid */
// 	printf("import the ecdsa256 pub key into HSM and get keyid\n");
// 	ecdsa256_pub_keyid = hb_st_keydesc_import("/storage/secure/ecdsa256_pub", key_meta_data, "ecdsa256_pub");
// 	if (ecdsa256_pub_keyid < 0) {
// 		printf("%s %d\n\r", __func__, __LINE__);
// 		ret = ecdsa256_pub_keyid;
// 		goto __exit;
// 	} else {
// 		printf("ecdsa_pub keyid = %ld\n", ecdsa256_pub_keyid);
// 	}

// 	/* using keyid to verify signature */
// 	printf("using keyid to verify signature\n");
// 	ret = ecdsa_verify_hsm_crypto(data_hash, 32, (unsigned char *)&ecdsa256_pub_keyid, sizeof(ecdsa256_pub_keyid), ecdsa256_sig_raw, 64);
//     if (ret) {
// 		printf("%s %d: ecdsa256 verify fail\n", __func__, __LINE__);
// 		ret = -6;
// 		goto __exit;
//     }

// 	/* release the keyid and remove the key from RPMB */
// 	printf("release the keyid and remove the key from RPMB\n");
// /*
// 	ret = hb_st_key_info_read("/storage/secure/ecdsa256_pub", key_meta_data);
// 	if (ret != 0) {
// 		printf("%s %d\n\r", __func__, __LINE__);
// 		goto __exit;
// 	}
// */
// 	ret = hb_st_key_invalidate(ecdsa256_pub_keyid);
// 	if (ret != 0) {
// 		printf("%s %d\n\r", __func__, __LINE__);
// 		goto __exit;
// 	}

// 	ret = hb_st_key_delete("/storage/secure/ecdsa256_pub", key_meta_data);

// __exit:
// 	if (key_meta_data != NULL)
// 		free(key_meta_data);

// 	hb_st_key_deinit();
// 	return ret;
// }

// int main(int argc, char *argv[])
// {
// 	int64_t ret;
// 	int retVal = 0;
// 	printf("-----Ecdsa256 sample\n\r");
// 	ret = Ecdsa256_sample();
// 	if (ret == 0) {
// 		printf("-----Pass \n\r");
// 	} else {
// 		printf("-----Fail %lx\n\r", ret);
// 		retVal = 1;
// 	}
// 	return retVal;
// }
