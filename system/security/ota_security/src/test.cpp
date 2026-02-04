// #include "hb_st_key_manager.h"
// #include "hsm_crypto_interface.h"
// #include "string.h"
// #include "stdlib.h"
// #include "stdio.h"
// #include <iostream>
// #include <iomanip>
// #include <memory>

// #include <openssl/pem.h>
// #include <openssl/core_dispatch.h>
// #include <openssl/core_names.h>
// #include <openssl/ecdsa.h>
// #include <openssl/obj_mac.h>

// #include <openssl/provider.h>
// #include <openssl/evp.h>
// #include "ota_verify.hpp"


// static int SHA256_ecdsa256(bosch::bsw::otaclient::ComponentParameterRef &m_paraRef, unsigned char* input, size_t input_len, unsigned char* output)
// {
// 	unsigned int hash_len = 0;
//     EVP_MD_CTX *ctx = EVP_MD_CTX_new();
//     if (!ctx) return -1;

//     EVP_DigestInit_ex(ctx, EVP_sha256(), NULL);

//     EVP_DigestUpdate(ctx, input, input_len);

//     EVP_DigestFinal_ex(ctx, output, &hash_len);

//     EVP_MD_CTX_free(ctx);

// 	Log_Debug(m_paraRef.log) << "hash_len = " << hash_len << std::endl;
//     for (unsigned int i = 0; i < hash_len; i++) {
//         Log_Debug(m_paraRef.log) << std::setfill('0') << std::setw(2) << std::hex << static_cast<int>(output[i]);
//     }
//     Log_Debug(m_paraRef.log) << std::endl;

//     return 0;
// }

// static size_t read_file_data(bosch::bsw::otaclient::ComponentParameterRef &m_paraRef, const unsigned char *filepath, unsigned char *buffer, size_t buflen)
// {
// 	FILE *fp = NULL;
// 	size_t ret;

// 	fp = fopen((const char *)filepath, "r");
// 	if (fp == NULL) {
// 		Log_Debug(m_paraRef.log) << "Unknown filepath " << filepath << std::endl;
// 		return 0;
// 	}
// 	ret = fread(buffer, 1, buflen, fp);
// 	fclose(fp);
// 	return ret;
// }

// static int der_to_raw_ecdsa256(const unsigned char* der_sig, size_t der_len, unsigned char* raw_sig) {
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

// int ecdsa_verify_hsm_crypto_test( bosch::bsw::otaclient::ComponentParameterRef &m_paraRef, unsigned char *src, size_t src_len,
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
//         Log_Debug(m_paraRef.log) << "Failed to initialize ecdsa sign context: 0x" << std::hex << result << std::endl;
//         return result;
//     }

// 	memset(&akcipher_param, 0, sizeof(akcipher_param));

// 	akcipher_param.algo = TA_ALGO_ECDSA_P256;

// 	result = hb_akcipher_verify(&context, &akcipher_param, src, src_len, sig, sig_len);
//     if (result != TEEC_SUCCESS) {
//         Log_Debug(m_paraRef.log) << "Failed to ecdsa verify: 0x" << std::hex << result << std::endl;
// 		hb_akcipher_destroy(&context);
//         return result;
//     } else {
// 		Log_Debug(m_paraRef.log) << "ECDSA verify success" << std::endl;
// 	}

// 	hb_akcipher_destroy(&context);

//     return TEEC_SUCCESS;
// }

// int64_t Ecdsa256_sample(bosch::bsw::otaclient::ComponentParameterRef &m_paraRef)
// {
// 	int64_t ret;
// 	hb_key_meta_data *key_meta_data = NULL;
// 	ret = hb_st_key_init(NULL, NULL);
// 	if (ret != 0) {
// 		return ret;
// 	}

// 	int64_t ecdsa256_pub_keyid;

// 	unsigned char *ecdsa256_pub_path = (unsigned char *)"/ota/root_public_key.pem";
// 	unsigned char *ecdsa256_sig_path = (unsigned char *)"/ota/signature_binary.bin";
// 	unsigned char *data_path = (unsigned char *)"/ota/original_data.bin";

// 	unsigned char ecdsa256_pub[512] = {0};
// 	unsigned char ecdsa256_sig_der[100] = {0};
// 	unsigned char ecdsa256_sig_raw[64] = {0};
// 	unsigned char data[300] = {0};
// 	unsigned char data_hash[64] = {0};

// 	size_t pub_len;
// 	size_t sig_len;
// 	size_t data_len;

// 	int dig_len = 0;

// 	pub_len = read_file_data(m_paraRef,ecdsa256_pub_path, ecdsa256_pub, 512);
// 	if (pub_len == 0) {
// 		ret = -1;
// 		Log_Debug(m_paraRef.log) << __func__ << " " << __LINE__ << std::endl;
// 		goto __exit;
// 	}

// 	//print public key
// 	Log_Debug(m_paraRef.log) << "ecdsa256_pub: ";
// 	for (size_t i = 0; i < pub_len; i++) {
// 		Log_Debug(m_paraRef.log) << std::setfill('0') << std::setw(2) << std::hex << static_cast<int>(ecdsa256_pub[i]);
// 	}
// 	Log_Debug(m_paraRef.log) << std::endl;

// 	sig_len = read_file_data(m_paraRef,ecdsa256_sig_path, ecdsa256_sig_der, 100);
// 	if (sig_len == 0) {
// 		ret = -1;
// 		Log_Debug(m_paraRef.log) << __func__ << " " << __LINE__ << std::endl;
// 		goto __exit;
// 	}

// 	//print der signature
// 	Log_Debug(m_paraRef.log) << "ecdsa256_sig_der: ";
// 	for (size_t i = 0; i < sig_len; i++) {
// 		Log_Debug(m_paraRef.log) << std::setfill('0') << std::setw(2) << std::hex << static_cast<int>(ecdsa256_sig_der[i]);
// 	}
// 	Log_Debug(m_paraRef.log) << std::endl;

// 	ret = der_to_raw_ecdsa256(ecdsa256_sig_der, sig_len, ecdsa256_sig_raw);
// 	if (ret != 0) {
// 		Log_Debug(m_paraRef.log) << __func__ << " " << __LINE__ << std::endl;
// 		goto __exit;
// 	}

// 	//print raw signature
// 	Log_Debug(m_paraRef.log) << "ecdsa256_sig_raw: ";
// 	for (size_t i = 0; i < sizeof(ecdsa256_sig_raw); i++) {
// 		Log_Debug(m_paraRef.log) << std::setfill('0') << std::setw(2) << std::hex << static_cast<int>(ecdsa256_sig_raw[i]);
// 	}
// 	Log_Debug(m_paraRef.log) << std::endl;

// 	data_len = read_file_data(m_paraRef,data_path, data, 300);
// 	if (data_len == 0) {
// 		ret = -1;
// 		Log_Debug(m_paraRef.log) << __func__ << " " << __LINE__ << std::endl;
// 		goto __exit;
// 	}

// 	//print data
// 	Log_Debug(m_paraRef.log) << "data: ";
// 	for (size_t i = 0; i < data_len; i++) {
// 		Log_Debug(m_paraRef.log) << std::setfill('0') << std::setw(2) << std::hex << static_cast<int>(data[i]);
// 	}
// 	Log_Debug(m_paraRef.log) << std::endl;

// 	SHA256_ecdsa256(m_paraRef,data, data_len, data_hash);

// 	/* store the ecdsa256 pub key into RPMB */
// 	Log_Debug(m_paraRef.log) << "store the ecdsa256 pub key into RPMB" << std::endl;
// 	key_meta_data = (hb_key_meta_data *)malloc(sizeof(hb_key_meta_data) + pub_len + dig_len);
// 	if (key_meta_data == NULL) {
// 		ret = -1;
// 		Log_Debug(m_paraRef.log) << __func__ << " " << __LINE__ << std::endl;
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
// 		Log_Debug(m_paraRef.log) << __func__ << " " << __LINE__ << std::endl;
// 		goto __exit;
// 	}

// 	/* import the ecdsa256 pub key into HSM and get keyid */
// 	Log_Debug(m_paraRef.log) << "import the ecdsa256 pub key into HSM and get keyid" << std::endl;
// 	ecdsa256_pub_keyid = hb_st_keydesc_import("/storage/secure/ecdsa256_pub", key_meta_data, "ecdsa256_pub");
// 	if (ecdsa256_pub_keyid < 0) {
// 		Log_Debug(m_paraRef.log) << __func__ << " " << __LINE__ << std::endl;
// 		ret = ecdsa256_pub_keyid;
// 		goto __exit;
// 	} else {
// 		Log_Debug(m_paraRef.log) << "ecdsa_pub keyid = " << ecdsa256_pub_keyid << std::endl;
// 	}

// 	/* using keyid to verify signature */
// 	Log_Debug(m_paraRef.log) << "using keyid to verify signature" << std::endl;
// 	ret = ecdsa_verify_hsm_crypto_test(m_paraRef, data_hash, 32, (unsigned char *)&ecdsa256_pub_keyid, sizeof(ecdsa256_pub_keyid), ecdsa256_sig_raw, 64);
//     if (ret) {
// 		Log_Debug(m_paraRef.log) << __func__ << " " << __LINE__ << ": ecdsa256 verify fail" << std::endl;
// 		ret = -6;
// 		goto __exit;
//     }

// 	/* release the keyid and remove the key from RPMB */
// 	Log_Debug(m_paraRef.log) << "release the keyid and remove the key from RPMB" << std::endl;
// /*
// 	ret = hb_st_key_info_read("/storage/secure/ecdsa256_pub", key_meta_data);
// 	if (ret != 0) {
// 		printf("%s %d\n\r", __func__, __LINE__);
// 		goto __exit;
// 	}
// */
// 	ret = hb_st_key_invalidate(ecdsa256_pub_keyid);
// 	if (ret != 0) {
// 		Log_Debug(m_paraRef.log) << __func__ << " " << __LINE__ << std::endl;
// 		goto __exit;
// 	}

// 	ret = hb_st_key_delete("/storage/secure/ecdsa256_pub", key_meta_data);

// __exit:
// 	if (key_meta_data != NULL)
// 		free(key_meta_data);

// 	hb_st_key_deinit();
// 	return ret;
// }

// // int main(int argc, char *argv[])
// // {
// // 	int64_t ret;
// // 	int retVal = 0;
// // 	printf("-----Ecdsa256 sample\n\r");
// // 	ret = Ecdsa256_sample();
// // 	if (ret == 0) {
// // 		printf("-----Pass \n\r");
// // 	} else {
// // 		printf("-----Fail %lx\n\r", ret);
// // 		retVal = 1;
// // 	}
// // 	return retVal;
// // }
