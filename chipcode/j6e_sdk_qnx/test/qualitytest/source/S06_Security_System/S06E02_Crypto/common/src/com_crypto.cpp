#include <fcntl.h>
#include <gtest/gtest.h>
#include <openssl/bio.h>
#include <openssl/bn.h>
#include <openssl/conf.h>
#include <openssl/ec.h>
#include <openssl/engine.h>
#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/obj_mac.h>
#include <openssl/ossl_typ.h>
#include <openssl/pem.h>
#include <openssl/rsa.h>
#include <openssl/sha.h>
#include <openssl/ssl.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "com_crypto.h"
#include "common_mem.h"

#ifdef TAG
#undef TAG
#endif

#define TAG "ComCrypto"

/*
 * @brief dynamic load hsm engine.
 * @param [out] ENGINE* e
 * @return 1-success, -1-fail
 */
int load_hsm_engine_dynamic(ENGINE** e) {
  int ret = 0;
  ENGINE* engine = NULL;
  OpenSSL_add_all_ciphers();
  OpenSSL_add_all_digests();
  OpenSSL_add_all_algorithms();

  engine = ENGINE_by_id(engine_hsm_id);
  if (engine) {
    test_debug(TAG, "Engine(dynamic) already loaded.");
  } else {
    ENGINE_load_dynamic();
    engine = ENGINE_by_id(engine_hsm_id);
    if (engine == NULL) {
      ERR_print_errors_fp(stderr);
      test_err(TAG, "failed to find hsm engine!");
      return -1;
    }
  }
  ret = ENGINE_init(engine);
  if (ret != 1) {
    ERR_print_errors_fp(stderr);
    test_err(TAG, "failed to init hsm engine!");
    ENGINE_free(engine);
    return -1;
  }

  *e = engine;
  return ret;
}

/*
 * @brief static load hsm engine.
 * @param [out] ENGINE* e
 * @return 0-success, -1-fail
 */
int load_hsm_engine_static(ENGINE** e) {
  ENGINE* engine = NULL;
  OpenSSL_add_all_ciphers();
  OpenSSL_add_all_digests();
  OpenSSL_add_all_algorithms();

  ENGINE_load_hsmEngine();

  engine = ENGINE_by_id(engine_hsm_id);
  if (engine) {
    test_debug(TAG, "Engine(static) already loaded.");
  } else {
    test_err(TAG, "failed to find hsm engine!");
    return -1;
  }
  *e = engine;

  return 0;
}


/*
 * @brief dynamic free hsm engine.
 * @param [in] ENGINE* e
 */
void free_hsm_engine_dynamic(ENGINE* e) {
  // Release the functional reference from ENGINE_init
  ENGINE_finish(e);
  // Release the structural reference from ENGINE_by_id
  ENGINE_free(e);
}

/*
 * @brief static free hsm engine.
 * @param [in] ENGINE* e
 */
void free_hsm_engine_static(ENGINE* e) {
  // Release the structural reference from ENGINE_by_id
  ENGINE_free(e);
}

// function define
/*
 * @brief Import key to tee.
 * @param [in] uint32_t keytype
 * @param [in] const uint8_t *key
 * @param [in] uint32_t key_len
 * @return < 0 fail,otherwise key_serial_t
 */
key_serial_t import_key_4_skcipher(uint32_t keytype,
                                   const uint8_t* key,
                                   uint32_t key_len) {
  key_serial_t key_id;
  hb_mem_common_buf_t tmp_buf;
  hb_key_meta_data* key_meta_data = NULL;

  EXPECT_EQ(hb_st_key_init(NULL, NULL), 0);

  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + key_len);
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
  EXPECT_NE(nullptr, key_meta_data);
  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + key_len);

  key_meta_data->version = 0xbadbeef;
  key_meta_data->key_src = 0;
  key_meta_data->export_type = 0;
  key_meta_data->key_st_type = 0;
  key_meta_data->key_type = keytype;
  key_meta_data->keysize = key_len;
  key_meta_data->keydata_len = key_len;
  key_meta_data->digest_len = 0;
  memcpy(key_meta_data->payload, key, key_len);

  key_id = hb_st_key_import(NULL, key_meta_data);
  EXPECT_GE(key_id, 0);
  if (key_id < 0) {
    test_err(TAG, "hb_st_key_import fail, key type=%d", keytype);
  }
  
  EXPECT_EQ(hb_st_key_deinit(), 0);
  if (key_meta_data) {
    free_hbmem(tmp_buf);
  }
  return key_id;
}

/*
 * @brief Print hash .
 * @param [in] char *pre_log
 * @param [in] int len
 * @param [in] unsigned char *hash
 */
void print_hash(char* pre_log, int len, unsigned char* hash) {
  test_info(TAG, "%s hash=", pre_log);
  for (int i = 0; i < len; i++) {
    test_info(TAG, "%02x", hash[i]);
  }
  test_info(TAG, "");
}

/*
 * @brief Import key to tee.
 * @param [in] char *filename
 * @param [in] size_t buflen
 * @param [in] char *description
 * @param [in] unsigned int key_type
 * @param [in] int32_t key_size
 * @return -1 fail,otherwise key_serial_t
 */
key_serial_t import_key_2_tee(char *filename, size_t buflen, char *description,
                              unsigned int key_type, int32_t key_size) {
  key_serial_t key_ser = -1;
  hb_key_meta_data *key_meta_data = NULL;
  char *key_data;
  hb_mem_common_buf_t tmp_buf;
  hb_mem_common_buf_t tmp_buf1;

  hb_st_key_init(NULL,NULL);

  tmp_buf = malloc_hbmem(buflen);
  key_data = (char*)tmp_buf.virt_addr;
  EXPECT_NE(nullptr, key_data);
  memset(key_data, 0, buflen);
  // get key
  int32_t keylen = read_file_data(filename, key_data, buflen);
  if (keylen <= 0) {
    test_err(TAG, "read key failed.");
    free(key_data);
    return -1;
  }
  test_info(TAG, "import_key_2_tee keylen:%d",keylen);

  tmp_buf1 = malloc_hbmem(sizeof(hb_key_meta_data) + keylen);
  key_meta_data = (hb_key_meta_data*)tmp_buf1.virt_addr;
  EXPECT_NE(nullptr, key_meta_data);
  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen);
  key_meta_data->version = 0xbadbeef;
  key_meta_data->key_src = 0;
  key_meta_data->export_type = 0;
  key_meta_data->key_st_type = 0b0; // 明文
  key_meta_data->key_type = key_type;
  key_meta_data->keysize = key_size;
  key_meta_data->keydata_len = keylen;
  memcpy(key_meta_data->payload, key_data, keylen);

  // import key
  if (description == NULL) {
    key_ser = hb_st_key_import(NULL, key_meta_data);
  } else {
    key_ser = hb_st_keydesc_import(NULL, key_meta_data, description);
  }
  if (key_ser < 0) {
    test_err(TAG, "import_key_2_tee failed");
  } else {
    test_info(TAG, "import key success, keyid:%ld", key_ser);
  }

  hb_st_key_deinit();

  if (key_data) {
    free_hbmem(tmp_buf);
  }
  if (key_meta_data) {
    free_hbmem(tmp_buf1);
  }

  return key_ser;
}

/*
 * @brief read key to tee.
 * @param [in] const char *filepath
 * @param [in] char *buffer
 * @param [in] size_t buflen
 * @return -1 fail,otherwise 0 success
 */
size_t read_file_data(const char *filepath, char *buffer, size_t buflen) {
  FILE *fp = NULL;
  size_t ret;

  fp = fopen(filepath, "r+");
  if (fp == NULL) {
    test_err(TAG, "open file failed!");
    return -1;
  }

  ret = fread(buffer, 1, buflen, fp);
  if (ret < 0) {
    test_err(TAG, "read file failed!");
  }

  fclose(fp);
  return ret;
}

/*
 * @brief When calling the rsa operation in hobot tee,
 * you need to import the key keyid in tee into the rsa structure.
 * @param [in] RSA *rsa
 * @param [in] key_serial_t keyid
 */
void insert_keyid(RSA *rsa, key_serial_t keyid) {
  // int offset;

  // offset = BN_num_bytes(rsa->n) - sizeof(key_serial_t) - 1;
  // memcpy((unsigned char *)(rsa->n->d) + offset, (unsigned char *)(&keyid),
  //        sizeof(key_serial_t));
}

/*
 * @brief Call the openssl interface to generate an rsa key pair,
 * and output it to a file in pem format.
 * @param [in] int keylen_bit, e.g. 2048
 * @param [in] char *fname_pubkey
 * @param [in] char *fname_privkey
 * @return 0 success,otherwise <0 fail
 */
int create_rsa_keypair_pem(int keylen_bit, char *fname_pubkey,
                           char *fname_privkey) {
  FILE *private_key_file;
  FILE *public_key_file;
  RSA *rsa_key = RSA_new();
  BIGNUM *e = BN_new();
  int ret = 0;

  if (!BN_set_word(e, RSA_F4)) {
    test_err(TAG, "Failed to set public exponent.");
    ret = -1;
    goto end;
  }

  if (RSA_generate_key_ex(rsa_key, keylen_bit, e, NULL) != 1) {
    test_err(TAG, "RSA key generation failed.");
    ret = -1;
    goto end;
  }

  // save private key
  private_key_file = fopen(fname_privkey, "wt");
  if (!private_key_file) {
    test_err(TAG, "Open private file failed.");
    ret = -1;
    goto end;
  }
  ret = PEM_write_RSAPrivateKey(private_key_file, rsa_key, NULL, NULL, 0, NULL, NULL);
  EXPECT_EQ(ret, 1);
  if (ret != 1)
  {
    test_err(TAG, "create Private pem file failed");
    goto end;
  }
  fclose(private_key_file);
  // save public key
  public_key_file = fopen(fname_pubkey, "wt");
  if (!public_key_file) {
    test_err(TAG, "Open private file failed.");
    ret = -1;
    goto end;
  }
  ret = PEM_write_RSA_PUBKEY(public_key_file, rsa_key);
  EXPECT_EQ(ret, 1);
  if (ret != 1)
  {
    test_err(TAG, "create public pem file failed");
    goto end;
  }
  fclose(public_key_file);

end:
  RSA_free(rsa_key);
  BN_free(e);

  return ret;
}


/*
 * @brief Call the openssl interface to generate an ecdsa key pair,
 * and output it to a file in pem format.
 * @param [in] int ecdsa_name, e.g. NID_secp521r1
 * @param [in] char *fname_pubkey
 * @param [in] char *fname_privkey
 * @return 0 success,otherwise <0 fail
 */
int create_ecdsa_keypair_pem(int ecdsa_name, char *fname_pubkey,
                             char *fname_privkey) {
  int ret = 0;
  EC_KEY *ec_key = EC_KEY_new();
  if (!ec_key) {
    test_err(TAG, "EC_KEY create failed.");
    return -1;
  }

  EC_GROUP *ec_group = EC_GROUP_new_by_curve_name(ecdsa_name);
  if (!ec_group) {
    printf("Error: Failed to create EC_GROUP\n");
    EC_KEY_free(ec_key);
    return -1;
  }

  if (EC_KEY_set_group(ec_key, ec_group) != 1) {
    test_err(TAG, "Failed to set EC_GROUP for EC_KEY");
    EC_KEY_free(ec_key);
    EC_GROUP_free(ec_group);
    return -1;
  }

  if (EC_KEY_generate_key(ec_key) != 1) {
    test_err(TAG, "Ecdsa key pair generate failed.");
    EC_KEY_free(ec_key);
    return -1;
  }

  // 生成 Private pem
  FILE *private_key_file = fopen(fname_privkey, "wt");
  if (!private_key_file) {
    test_err(TAG, "Open private file failed.");
    EC_KEY_free(ec_key);
    return -1;
  }
  ret = PEM_write_ECPrivateKey(private_key_file, ec_key, NULL, NULL, 0, NULL, NULL);
  EXPECT_EQ(ret, 1);
  if (ret != 1)
  {
    test_err(TAG, "create Private pem file failed");
    EC_KEY_free(ec_key);
    return -1;
  }
  
  fclose(private_key_file);

  // 生成 public pem
  FILE *public_key_file = fopen(fname_pubkey, "wt");
  if (!public_key_file) {
    test_err(TAG, "open public file failed");
    EC_KEY_free(ec_key);
    return -1;
  }

  ret = PEM_write_EC_PUBKEY(public_key_file, ec_key);
  EXPECT_EQ(ret, 1);
  if (ret != 1)
  {
    test_err(TAG, "create public pem file failed");
    EC_KEY_free(ec_key);
    return -1;
  }
  fclose(public_key_file);

  EC_KEY_free(ec_key);

  return 0;
}

/*
 * @brief Create key to pem.
 * @param [in] EVP_PKEY* pkey_key
 * @param [in] int *buffer_len
 * @param [in] bool public_tmp,true: PUBKEY,false: PrivateKey
 * @param [out] char* pem_key
 */
char* create_key_to_pem(EVP_PKEY* pkey_key, int *buffer_len, bool public_tmp)
{
  char* pem_key = NULL;
  char* buffer = NULL;
  BIO* bio = BIO_new(BIO_s_mem());
  if (bio == NULL)
  {
    test_err(TAG, "Error creating BIO,test failed");
    return NULL;
  }

  if (public_tmp) {
    if (!PEM_write_bio_PUBKEY(bio, pkey_key))
    {
      test_err(TAG, "Failed to writing pkey key to PEM");
      BIO_free(bio);
      return NULL;
    }
  } else {
    if (!PEM_write_bio_PrivateKey(bio, pkey_key, NULL, NULL, 0, NULL, NULL))
    {
      test_err(TAG, "Failed to writing pkey key to PEM");
      BIO_free(bio);
      return NULL;
    }
  }

  long bio_len = BIO_get_mem_data(bio, &buffer);

  pem_key = (char *)malloc(bio_len + 1);
  if (pem_key == NULL)
  {
    test_err(TAG, "Failed to allocating memory for PEM key");
    BIO_free(bio);
    return NULL;
  }

  memcpy(pem_key, buffer, bio_len);
  pem_key[bio_len] = '\0';
  *buffer_len = bio_len + 1;

  BIO_free(bio);
  return pem_key;
}


/*
 * @brief Read the key of rsa from the pem file into the RSA structure.
 * @param [in] RSA** rsa
 * @param [in] bool public
 * @param [in] key_serial_t keyid
 * @param [in] char *filename_pub
 * @param [in] char *filename_priv
 * @return 0 success,otherwise <0 fail
 */
int pem_2_RSA(RSA **rsa, bool public_tmp, key_serial_t keyid,
              char *filename_pub, char *filename_priv) {
  int ret = 0;
  FILE *fp = NULL;

  if (public_tmp) {
    fp = fopen(filename_pub, "rt");
    if (fp == NULL) {
      test_err(TAG, "Failed to open rsa public key file.");
      return -1;
    }

    *rsa = PEM_read_RSA_PUBKEY(fp, rsa, NULL, NULL);
  } else {
    fp = fopen(filename_priv, "rt");
    if (fp == NULL) {
      test_err(TAG, "Failed to open rsa private key file.");
      return -1;
    }

    *rsa = PEM_read_RSAPrivateKey(fp, rsa, NULL, NULL);
  }

  if (*rsa == NULL) {
    ERR_print_errors_fp(stderr);
    ret = -1;
    goto end;
  }

  if (keyid > 0)
    insert_keyid(*rsa, keyid);

end:
  fclose(fp);
  return ret;
}

/*
 * @brief Read the key of ecdsa from the pem file into the eckey structure.
 * @param [in] EC_KEY **eckey
 * @param [in] bool public
 * @param [in] key_serial_t keyid
 * @param [in] BIGNUM* keyid_tmp
 * @param [in] char *filename_pub
 * @param [in] char *filename_priv
 * @return 0 success,otherwise <0 fail
 */
int pem_2_ECDSA(EC_KEY **eckey, bool public_tmp, key_serial_t keyid,
                BIGNUM *keyid_tmp, char *filename_pub, char *filename_priv) {
  FILE *fp = NULL;
  int ret = 0;

  if (public_tmp) {
    fp = fopen(filename_pub, "rt");
    if (fp == NULL) {
      test_err(TAG, "Failed to open ecdsa public key file.");
      return -1;
    }

    *eckey = PEM_read_EC_PUBKEY(fp, eckey, NULL, NULL);
  } else {
    fp = fopen(filename_priv, "rt");
    if (fp == NULL) {
      test_err(TAG, "Failed to open ecdsa private key file.");
      return -1;
    }

    *eckey = PEM_read_ECPrivateKey(fp, eckey, NULL, NULL);
  }

  if (*eckey == NULL) {
    ERR_print_errors_fp(stderr);
    ret = -1;
    goto end;
  }

  if (keyid > 0 && keyid_tmp != NULL) {
    if (!BN_set_word(keyid_tmp, (BN_ULONG)keyid)) {
      ret = -1;
      goto end;
    }
    // (*eckey)->priv_key = keyid_tmp;
  }

end:
  fclose(fp);
  return ret;
}

// test data
/*GMAC*/
uint8_t std_gmac_msg[256] = {
    0xd9, 0x31, 0x32, 0x25, 0xf8, 0x84, 0x06, 0xe5, 0xa5, 0x59, 0x09, 0xc5,
    0xaf, 0xf5, 0x26, 0x9a, 0x86, 0xa7, 0xa9, 0x53, 0x15, 0x34, 0xf7, 0xda,
    0x2e, 0x4c, 0x30, 0x3d, 0x8a, 0x31, 0x8a, 0x72, 0x1c, 0x3c, 0x0c, 0x95,
    0x95, 0x68, 0x09, 0x53, 0x2f, 0xcf, 0x0e, 0x24, 0x49, 0xa6, 0xb5, 0x25,
    0xb1, 0x6a, 0xed, 0xf5, 0xaa, 0x0d, 0xe6, 0x57, 0xba, 0x63, 0x7b, 0x39,
    0x1a, 0xaf, 0xd2, 0x55, 0xB4, 0xD1, 0x4B, 0x82, 0xE0, 0x03, 0xCA, 0x48,
    0x4C, 0x28, 0x1B, 0x5D, 0x4D, 0x9B, 0xBC, 0x29, 0xF3, 0x61, 0xD1, 0x61,
    0x79, 0x36, 0xF5, 0x3E, 0x37, 0xEF, 0x97, 0x73, 0xB3, 0x31, 0x8C, 0x8C,
    0x4E, 0xCB, 0x31, 0x9E, 0x26, 0x4D, 0xF6, 0x29, 0xBE, 0x8C, 0x41, 0x1B,
    0xF5, 0xC4, 0xBE, 0x45, 0x03, 0x62, 0x56, 0xE4, 0xD8, 0x2F, 0x64, 0x5A,
    0x4D, 0x0A, 0xDF, 0x44, 0x55, 0xB1, 0x31, 0xA1, 0x7B, 0xC6, 0x74, 0x21,
    0x86, 0xC4, 0x2E, 0x28, 0x3A, 0xA5, 0xBA, 0xD5, 0x4A, 0x18, 0xEC, 0x14,
    0x3B, 0xAF, 0x1E, 0x6C, 0x85, 0x7F, 0x32, 0xEC, 0x5D, 0x92, 0xB1, 0x96,
    0xCF, 0x7E, 0x31, 0x13, 0x71, 0xBD, 0xA2, 0xEA, 0xE8, 0xDF, 0xD0, 0x82,
    0xCF, 0xEB, 0x58, 0x3A, 0x41, 0xCF, 0xCE, 0xAA, 0x78, 0x0F, 0xD1, 0x7F,
    0xBA, 0xE9, 0x31, 0xDE, 0xF7, 0x17, 0xB4, 0x5B, 0xB8, 0x6F, 0x15, 0xD6,
    0x01, 0xF5, 0x44, 0xFB, 0xCC, 0xB2, 0x43, 0x5F, 0x80, 0xE8, 0x9D, 0x6F,
    0x21, 0x87, 0x06, 0x37, 0x86, 0x01, 0xEA, 0x99, 0x15, 0x6E, 0x8A, 0x88,
    0xAA, 0xED, 0x8C, 0xE6, 0x14, 0x2F, 0xB6, 0x65, 0xB6, 0xEE, 0xEB, 0x6F,
    0x06, 0xEA, 0x9D, 0x45, 0xB0, 0x14, 0x04, 0x00, 0x59, 0xB4, 0x26, 0x77,
    0x32, 0xD7, 0x33, 0xB2, 0xF0, 0x92, 0xE8, 0x5E, 0x40, 0xF2, 0x21, 0x04,
    0xC4, 0xF0, 0x9C, 0x80};
uint8_t std_gmac_key[32] = {0xfe, 0xff, 0xe9, 0x92, 0x86, 0x65, 0x73, 0x1c,
                            0x6d, 0x6a, 0x8f, 0x94, 0x67, 0x30, 0x83, 0x08,
                            0xfe, 0xff, 0xe9, 0x92, 0x86, 0x65, 0x73, 0x1c,
                            0x6d, 0x6a, 0x8f, 0x94, 0x67, 0x30, 0x83, 0x08};
uint8_t std_gmac_iv[12] = {0xca, 0xfe, 0xba, 0xbe, 0xfa, 0xce,
                           0xdb, 0xad, 0xde, 0xca, 0xf8, 0x88};

// AES-128
uint8_t std_aes128_gmac_msg256[] = {0x02, 0x5E, 0x1B, 0xA3, 0xC0, 0x8E,
                                    0x56, 0x76, 0x9A, 0xD6, 0xF1, 0x91,
                                    0x17, 0x4D, 0xA1, 0x43};
uint8_t std_aes128_gmac_msg201[] = {0x19, 0xDB, 0xF4, 0x6A, 0x10, 0x04,
                                    0x3D, 0x92, 0xA6, 0x35, 0x6F, 0x75,
                                    0xC3, 0x02, 0x41, 0x96};
uint8_t std_aes128_gmac_msg120[] = {0xB5, 0xF1, 0x33, 0xF6, 0x92, 0x12,
                                    0x7B, 0x83, 0xE8, 0xCD, 0xFA, 0x64,
                                    0x6F, 0x0F, 0x47, 0x86};
uint8_t std_aes128_gmac_msg65[] = {0x0B, 0x06, 0x32, 0x60, 0xFD, 0x9C,
                                   0xA6, 0xF9, 0x06, 0xE8, 0x0A, 0x25,
                                   0x2A, 0xF2, 0x90, 0x86};
uint8_t std_aes128_gmac_msg32[] = {0xCA, 0x7D, 0xA8, 0xCC, 0x9F, 0x33,
                                   0xCD, 0xD8, 0xEF, 0xD2, 0xC1, 0x6B,
                                   0x65, 0xBB, 0x58, 0x0F};
uint8_t std_aes128_gmac_msg16[] = {0x9F, 0xAB, 0xF3, 0x5A, 0x23, 0x4F,
                                   0x48, 0x8E, 0xF5, 0x52, 0xF3, 0xCF,
                                   0xDB, 0xB9, 0x9B, 0x5A};
uint8_t std_aes128_gmac_msg15[] = {0x67, 0x4D, 0xE6, 0x20, 0x9E, 0x76,
                                   0xFD, 0x0C, 0x7A, 0xB9, 0xEB, 0x01,
                                   0x72, 0x21, 0xCD, 0xCB};
uint8_t std_aes128_gmac_msg1[] = {0x1F, 0x8A, 0xFA, 0xE2, 0xF4, 0x9A,
                                  0x88, 0x43, 0xA3, 0x6A, 0x96, 0x88,
                                  0x5A, 0x8A, 0xDE, 0xD8};
uint8_t std_aes128_gmac_msg0[] = {0x32, 0x47, 0x18, 0x4B, 0x3C, 0x4F,
                                  0x69, 0xA4, 0x4D, 0xBC, 0xD2, 0x28,
                                  0x87, 0xBB, 0xB4, 0x18};

GMAC_TEST_VECTOR vector_aes128_gmac[9] = {
    {TA_ALGO_AES_GMAC, std_gmac_msg, 256, std_gmac_key, 16, std_gmac_iv, 12,
     std_aes128_gmac_msg256, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 201, std_gmac_key, 16, std_gmac_iv, 12,
     std_aes128_gmac_msg201, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 120, std_gmac_key, 16, std_gmac_iv, 12,
     std_aes128_gmac_msg120, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 65, std_gmac_key, 16, std_gmac_iv, 12,
     std_aes128_gmac_msg65, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 32, std_gmac_key, 16, std_gmac_iv, 12,
     std_aes128_gmac_msg32, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 16, std_gmac_key, 16, std_gmac_iv, 12,
     std_aes128_gmac_msg16, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 15, std_gmac_key, 16, std_gmac_iv, 12,
     std_aes128_gmac_msg15, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 1, std_gmac_key, 16, std_gmac_iv, 12,
     std_aes128_gmac_msg1, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 0, std_gmac_key, 16, std_gmac_iv, 12,
     std_aes128_gmac_msg0, 16},
};

// AES-192
uint8_t std_aes192_gmac_msg256[] = {0x59, 0xB1, 0xC6, 0xBD, 0xDE, 0x16,
                                    0xC5, 0x0E, 0x1F, 0xE6, 0xA6, 0x4A,
                                    0x7A, 0x88, 0x78, 0x90};
uint8_t std_aes192_gmac_msg201[] = {0x2A, 0xA3, 0x9E, 0x66, 0x64, 0x33,
                                    0x24, 0x28, 0x79, 0x4F, 0x34, 0xE1,
                                    0x3C, 0x51, 0x71, 0xED};
uint8_t std_aes192_gmac_msg120[] = {0xE0, 0xD4, 0xF2, 0xDE, 0x5D, 0xDB,
                                    0xDE, 0xC3, 0x4B, 0x8D, 0xBC, 0x3C,
                                    0x40, 0x0C, 0xD5, 0x2B};
uint8_t std_aes192_gmac_msg65[] = {0x34, 0x0D, 0x8B, 0xC1, 0x48, 0x22,
                                   0x5C, 0x1C, 0x1F, 0xF9, 0xC3, 0x2D,
                                   0xF7, 0xB6, 0xDB, 0x49};
uint8_t std_aes192_gmac_msg32[] = {0xB2, 0x35, 0x0E, 0x9D, 0xE0, 0x13,
                                   0x5F, 0x11, 0xCE, 0xC1, 0x19, 0xA5,
                                   0x12, 0xAF, 0x6D, 0x46};
uint8_t std_aes192_gmac_msg16[] = {0x48, 0x2A, 0x50, 0xBC, 0x5F, 0x7D,
                                   0xC2, 0x88, 0xE0, 0x42, 0x31, 0xC5,
                                   0x05, 0xFE, 0xE2, 0x42};
uint8_t std_aes192_gmac_msg15[] = {0x52, 0x0E, 0x0B, 0xA8, 0xF5, 0x3A,
                                   0x9C, 0x16, 0x48, 0xCE, 0x24, 0xAE,
                                   0x52, 0x9F, 0x0C, 0xB0};
uint8_t std_aes192_gmac_msg1[] = {0x9E, 0x6E, 0xFB, 0x23, 0x7C, 0xFA,
                                  0x28, 0x6E, 0x70, 0x3D, 0xE2, 0x45,
                                  0x1C, 0x31, 0xB3, 0x5F};
uint8_t std_aes192_gmac_msg0[] = {0xC8, 0x35, 0xAA, 0x88, 0xAE, 0xBB,
                                  0xC9, 0x4F, 0x5A, 0x02, 0xE1, 0x79,
                                  0xFD, 0xCF, 0xC3, 0xE4};

GMAC_TEST_VECTOR vector_aes192_gmac[9] = {
    {TA_ALGO_AES_GMAC, std_gmac_msg, 256, std_gmac_key, 24, std_gmac_iv, 12,
     std_aes192_gmac_msg256, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 201, std_gmac_key, 24, std_gmac_iv, 12,
     std_aes192_gmac_msg201, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 120, std_gmac_key, 24, std_gmac_iv, 12,
     std_aes192_gmac_msg120, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 65, std_gmac_key, 24, std_gmac_iv, 12,
     std_aes192_gmac_msg65, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 32, std_gmac_key, 24, std_gmac_iv, 12,
     std_aes192_gmac_msg32, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 16, std_gmac_key, 24, std_gmac_iv, 12,
     std_aes192_gmac_msg16, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 15, std_gmac_key, 24, std_gmac_iv, 12,
     std_aes192_gmac_msg15, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 1, std_gmac_key, 24, std_gmac_iv, 12,
     std_aes192_gmac_msg1, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 0, std_gmac_key, 24, std_gmac_iv, 12,
     std_aes192_gmac_msg0, 16},
};

// AES-256
uint8_t std_aes256_gmac_msg256[] = {0xC5, 0x6E, 0x37, 0x53, 0xF5, 0xC0,
                                    0x53, 0x19, 0x43, 0xCE, 0x61, 0x9A,
                                    0x10, 0x8D, 0x50, 0x18};
uint8_t std_aes256_gmac_msg201[] = {0x66, 0x3D, 0xF5, 0x23, 0x4B, 0xF0,
                                    0xE1, 0x73, 0xE6, 0x18, 0x43, 0x42,
                                    0xA4, 0xDB, 0x70, 0xFF};
uint8_t std_aes256_gmac_msg120[] = {0x31, 0x4F, 0xBC, 0x45, 0x64, 0x70,
                                    0x1E, 0x06, 0x3C, 0x18, 0xD6, 0x43,
                                    0xC7, 0x4E, 0x75, 0x88};
uint8_t std_aes256_gmac_msg65[] = {0x17, 0x90, 0xD1, 0xCA, 0xE5, 0xAC,
                                   0x17, 0x2A, 0x37, 0x8E, 0x2C, 0x18,
                                   0x1D, 0x2E, 0x79, 0x1F};
uint8_t std_aes256_gmac_msg32[] = {0x2C, 0xE1, 0x7D, 0x9C, 0xF1, 0xB6,
                                   0x33, 0x52, 0xE8, 0xE9, 0x04, 0x74,
                                   0x4C, 0x30, 0xE0, 0x2F};
uint8_t std_aes256_gmac_msg16[] = {0xE1, 0x85, 0xF2, 0x8B, 0x96, 0xC0,
                                   0xA2, 0xF9, 0x9B, 0x73, 0x3A, 0xB7,
                                   0xD7, 0xE5, 0x86, 0xE9};
uint8_t std_aes256_gmac_msg15[] = {0xFA, 0x86, 0x7D, 0xC5, 0xA7, 0x95,
                                   0x43, 0xA8, 0x1A, 0xC0, 0xF5, 0xD2,
                                   0xF2, 0x05, 0xAB, 0xA1};
uint8_t std_aes256_gmac_msg1[] = {0x26, 0xF3, 0x3C, 0x3B, 0xA0, 0x5F,
                                  0xEB, 0x98, 0xD1, 0x4A, 0x07, 0xCF,
                                  0x30, 0xC5, 0x0B, 0x28};
uint8_t std_aes256_gmac_msg0[] = {0xFD, 0x2C, 0xAA, 0x16, 0xA5, 0x83,
                                  0x2E, 0x76, 0xAA, 0x13, 0x2C, 0x14,
                                  0x53, 0xEE, 0xDA, 0x7E};

GMAC_TEST_VECTOR vector_aes256_gmac[9] = {
    {TA_ALGO_AES_GMAC, std_gmac_msg, 256, std_gmac_key, 32, std_gmac_iv, 12,
     std_aes256_gmac_msg256, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 201, std_gmac_key, 32, std_gmac_iv, 12,
     std_aes256_gmac_msg201, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 120, std_gmac_key, 32, std_gmac_iv, 12,
     std_aes256_gmac_msg120, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 65, std_gmac_key, 32, std_gmac_iv, 12,
     std_aes256_gmac_msg65, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 32, std_gmac_key, 32, std_gmac_iv, 12,
     std_aes256_gmac_msg32, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 16, std_gmac_key, 32, std_gmac_iv, 12,
     std_aes256_gmac_msg16, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 15, std_gmac_key, 32, std_gmac_iv, 12,
     std_aes256_gmac_msg15, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 1, std_gmac_key, 32, std_gmac_iv, 12,
     std_aes256_gmac_msg1, 16},
    {TA_ALGO_AES_GMAC, std_gmac_msg, 0, std_gmac_key, 32, std_gmac_iv, 12,
     std_aes256_gmac_msg0, 16},
};

// SM4
uint8_t std_sm4_gmac_msg256[] = {0x8F, 0xCC, 0x4D, 0x99, 0xE7, 0x5B,
                                 0xEF, 0xCD, 0xA6, 0x94, 0xF0, 0xA4,
                                 0x6C, 0x5D, 0x99, 0x9C};
uint8_t std_sm4_gmac_msg201[] = {0x61, 0x8D, 0x55, 0x4B, 0xF6, 0x9F,
                                 0x0D, 0xF5, 0x1B, 0x38, 0xEA, 0xA5,
                                 0x78, 0x9C, 0x6B, 0x7B};
uint8_t std_sm4_gmac_msg120[] = {0x61, 0x29, 0x30, 0xE6, 0x59, 0xFA,
                                 0x7A, 0x6D, 0x09, 0x4D, 0x19, 0x5A,
                                 0xF9, 0xDE, 0x46, 0x74};
uint8_t std_sm4_gmac_msg65[] = {0x74, 0x8E, 0xC4, 0x62, 0x34, 0xF3, 0xB1, 0x86,
                                0x06, 0xCA, 0x58, 0xEE, 0x45, 0x46, 0xF9, 0x41};
uint8_t std_sm4_gmac_msg32[] = {0xFF, 0x58, 0x26, 0x87, 0xDC, 0x1B, 0x29, 0xDC,
                                0xF6, 0x8D, 0x89, 0x9D, 0xA8, 0xD8, 0x7E, 0x09};
uint8_t std_sm4_gmac_msg16[] = {0x98, 0xC4, 0x7A, 0x94, 0xFE, 0x8E, 0x04, 0xA3,
                                0xD9, 0x89, 0x0F, 0xA4, 0x64, 0x98, 0xFC, 0x27};
uint8_t std_sm4_gmac_msg15[] = {0xBE, 0x7D, 0xD6, 0x54, 0x46, 0xB9, 0xFB, 0x49,
                                0xC1, 0xE3, 0xF1, 0x6B, 0x25, 0xCC, 0x6A, 0x43};
uint8_t std_sm4_gmac_msg1[] = {0xFE, 0x7D, 0xDF, 0x62, 0x32, 0xA6, 0x5F, 0x62,
                               0x7E, 0xDC, 0xAC, 0x8E, 0xA6, 0x8F, 0x6E, 0x3A};
uint8_t std_sm4_gmac_msg0[] = {0xDE, 0xF4, 0x97, 0x57, 0x54, 0x8F, 0x6E, 0x02,
                               0xB0, 0x24, 0xB6, 0xEE, 0xB7, 0x77, 0xA5, 0x9B};

GMAC_TEST_VECTOR vector_sm4_gmac[9] = {
    {TA_ALGO_SM4_GMAC, std_gmac_msg, 256, std_gmac_key, 16, std_gmac_iv, 12,
     std_sm4_gmac_msg256, 16},
    {TA_ALGO_SM4_GMAC, std_gmac_msg, 201, std_gmac_key, 16, std_gmac_iv, 12,
     std_sm4_gmac_msg201, 16},
    {TA_ALGO_SM4_GMAC, std_gmac_msg, 120, std_gmac_key, 16, std_gmac_iv, 12,
     std_sm4_gmac_msg120, 16},
    {TA_ALGO_SM4_GMAC, std_gmac_msg, 65, std_gmac_key, 16, std_gmac_iv, 12,
     std_sm4_gmac_msg65, 16},
    {TA_ALGO_SM4_GMAC, std_gmac_msg, 32, std_gmac_key, 16, std_gmac_iv, 12,
     std_sm4_gmac_msg32, 16},
    {TA_ALGO_SM4_GMAC, std_gmac_msg, 16, std_gmac_key, 16, std_gmac_iv, 12,
     std_sm4_gmac_msg16, 16},
    {TA_ALGO_SM4_GMAC, std_gmac_msg, 15, std_gmac_key, 16, std_gmac_iv, 12,
     std_sm4_gmac_msg15, 16},
    {TA_ALGO_SM4_GMAC, std_gmac_msg, 1, std_gmac_key, 16, std_gmac_iv, 12,
     std_sm4_gmac_msg1, 16},
    {TA_ALGO_SM4_GMAC, std_gmac_msg, 0, std_gmac_key, 16, std_gmac_iv, 12,
     std_sm4_gmac_msg0, 16},
};

/*AES*/
uint8_t std_iv[16] = {0xca, 0xfe, 0xba, 0xbe, 0xfa, 0xce, 0xdb, 0xad,
                      0xde, 0xca, 0xf8, 0x88, 0x73, 0x1c, 0x6d, 0x6a};
int plainlen[5] = {16, 32, 64, 128, 1024};
size_t ecdh_length[6] = {8, 10, 32, 40, 48, 66};
size_t pt_length[6] = {1, 16, 32, 64, 1024, 16384};
size_t data_length[9] = {16, 32, 64, 1024, 16384, 32768, 65536, SZ_1M};

/*CCM*/
uint8_t std_ccm_iv[16] = {0xca, 0xfe, 0xba, 0xbe, 0xfa, 0xce, 0xdb, 0xad,
                          0xde, 0xca, 0xf8, 0x88, 0xfe, 0xff, 0xe9, 0x92};
uint8_t std_ccm_tag[32] = {0xfe, 0xff, 0xe9, 0x92, 0x86, 0x65, 0x73, 0x1c,
                           0x6d, 0x6a, 0x8f, 0x94, 0x67, 0x30, 0x83, 0x08};

ccm_test_vector ccm_vector[9] = {
    {1, 7, 16, 4},        {5, 8, 0, 6},        {16, 9, 16, 8},
    {101, 10, 128, 10},   {4096, 11, 256, 12}, {5000, 12, 1024, 14},
    {16384, 13, 800, 16}, {SZ_1M, 9, 0, 8},    {SZ_1M, 11, 100, 10},
};

/*GCM*/
uint8_t std_gcm_iv[12] = {0xca, 0xfe, 0xba, 0xbe, 0xfa, 0xce,
                          0xdb, 0xad, 0xde, 0xca, 0xf8, 0x88};
uint8_t std_gcm_tag[32] = {0xfe, 0xff, 0xe9, 0x92, 0x86, 0x65, 0x73, 0x1c,
                           0x6d, 0x6a, 0x8f, 0x94, 0x67, 0x30, 0x83, 0x08};

gcm_test_vector gcm_vector[9] = {
    {0, 12, 16, 12},       {1, 12, 0, 13},      {16, 12, 16, 14},
    {101, 12, 128, 15},    {4096, 12, 256, 16}, {5000, 12, 512, 12},
    {16384, 12, 1024, 13}, {SZ_1M, 12, 0, 14},  {SZ_1M, 12, 1024, 15},
};

/*SM2*/
sm2_sign_test_vector sm2_sign_vector[] = {
    {1, 32, 11},      {16, 32, 100},    {256, 32, 200},   {1000, 32, 0},
    {1024, 32, 8192}, {3000, 32, 5000}, {4096, 32, 1024}, {16384, 32, 8096},
};

sm2_sign_test_vector sm2_kep_vector[] = {
  {8,    0,       0},
  {10,  0,       100},  
  {16,  100,     0},
  {24,  64,     128},
  {30,  1024,     1000},
  {32,  2048,     4096},  
  {32,  512,     8191},
  {32,  8191,     8191},
};

/*SM9*/
SM9_TEST_VECTOR sm9_enc_vector[] = {
    {1, 128},     {128, 1},     {256, 1024},  {500, 512},
    {1024, 128},  {4096, 128},  {8191, 8192}, {1024, 1024},
    {512, 10000}, {1024, 1024}, {128, 128},   {8000, 16384},
};

SM9_TEST_VECTOR sm9_sign_vector[] = {
    {1, 128},    {128, 1},    {256, 64},    {500, 512},
    {1024, 128}, {4096, 256}, {8191, 1024}, {8000, 1024},
};

SM9_TEST_VECTOR sm9_kpp_vector[] = {
  {1,      1024},
  {128,    1},
  {256,    512},  
  {500,    10},
  {1024,    20},
  {4096,    400},
  {8191,    8191},
  {8000,    8000},  
};


/*rsa digest*/
rsa_sign_test_vector rsa_sign_vector[] = {
    {1, 32, SHA256_ga, RSA_PSS_SALTLEN_DIGEST},
    {16, 32, SHA256_ga, RSA_PSS_SALTLEN_MAX},
    {256, 48, SHA384_ga, RSA_PSS_SALTLEN_DIGEST},
    {1000, 64, SHA512_ga, RSA_PSS_SALTLEN_DIGEST},
    {1024, 64, SHA512_ga, 40},
    {3000, 64, SHA512_ga, 0},
    {4096, 32, SHA256_ga, RSA_PSS_SALTLEN_AUTO},
    {16384, 48, SHA384_ga, 30},
};

int rsa_data_len[] = {16, 32, 64, 245};
int rsa_data_len1[] = {1, 16, 32, 64, 373};
int rsa_data_len2[] = {1, 16, 32, 64, 501};
int rsa_data_len3[] = {1, 16, 32, 64, 190};
int rsa_data_len4[] = {1, 16, 32, 64, 318};
int rsa_data_len5[] = {1, 16, 32, 64, 446};
int rsa_data_len6[] = {1, 16, 32, 64, 158};
int rsa_data_len7[] = {1, 16, 32, 64, 286};
int rsa_data_len8[] = {1, 16, 32, 64, 414};
int rsa_data_len9[] = {1, 16, 32, 64, 126};
int rsa_data_len10[] = {1, 16, 32, 64, 254};
int rsa_data_len11[] = {1, 16, 32, 64, 382};

/*eddsa*/
eddsa_sign_test_vector eddsa_sign_vector[7] = {
  {1,     0,    0},
  {16,     0,    100},
  {110,     1,    0},
  {200,     1,    255},
  {256,     0,    120},
  {512,     1,    0},
  {1024,     0,    255},
};

/*ecies*/
ECIES_TEST_VECTOR ecies_vector[] = {
    {TA_ALGO_SHA384, TA_ALGO_SHA512, 10, 0, 0},
    {TA_ALGO_SHA224, TA_ALGO_SM3, 11, 0, 128},
    {TA_ALGO_SHA256, TA_ALGO_SM3, 16, 128, 0},
    {TA_ALGO_SM3, TA_ALGO_SHA224, 96, 512, 512},
    {TA_ALGO_SHA256, TA_ALGO_SHA512, 128, 1024, 1024},
};
