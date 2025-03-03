#ifndef __COM_CRYPTO_H__
#define __COM_CRYPTO_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <gtest/gtest.h>
#include <openssl/asn1.h>
#include <openssl/asn1t.h>
#include <openssl/bn.h>
#include <openssl/conf.h>
#include <openssl/ec.h>
#include <openssl/engine.h>
#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/rsa.h>
#include <openssl/rand.h>
#include <openssl/ssl.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include <hb_crypto.h>
#include <hb_st_key_manager.h>
#include <hsm_engine.h>

#include "common_mem.h"

#define SZ_1M		0x100000

#define KEY_SPEC_USER_KEYRING -4
// key payload
#define payload_ecies_256 "new 256 keytype=0xA1000041"
#define payload_ecies_384 "new 384 keytype=0xA1000041"
#define payload_ecies_521 "new 521 keytype=0xA1000041"
#define payload_sm9_enc "new 256 keytype=0xA100004c"
#define payload_sm9_sign "new 256 keytype=0xA100004a"
#define payload_aead_128 "new 128 keytype=0xA0000010"
#define payload_aead_192 "new 192 keytype=0xA0000010"
#define payload_aead_256 "new 256 keytype=0xA0000010"
#define payload_aead_sm4 "new 128 keytype=0xA0000014"
#define payload_aes_128 "new 128 keytype=0xA0000010"
#define payload_aes_192 "new 192 keytype=0xA0000010"
#define payload_aes_256 "new 256 keytype=0xA0000010"
#define payload_sm4_128 "new 128 keytype=0xA0000014"
#define payload_x2559 "new 256 keytype=0xA1000044"
#define payload_x448 "new 448 keytype=0xA1000049"
#define payload_ed2559 "new 256 keytype=0xA1000043"
#define payload_ed448 "new 456 keytype=0xA1000048"
#define payload_sm9_kpp "new 256 keytype=0xA100004b"
#define payload_sm2_sign "new 256 keytype=0xA1000045"
#define payload_sm2_kpp "new 256 keytype=0xA1000046"
#define payload_sm2_enc "new 256 keytype=0xA1000047"
#define payload_rsa_2048 "new 2048 keytype=0xA1000030"
#define payload_rsa_3072 "new 3072 keytype=0xA1000030"
#define payload_rsa_4096 "new 4096 keytype=0xA1000030"

#define SHA256_ga 0X101
#define SHA384_ga 0X102
#define SHA512_ga 0X103
/*main*/
extern int   key_type;
extern int   key_size;
extern char *key_desc;
extern char *pubkey_path;
extern char *privkey_path;
extern char *file_name;
extern int   data_len;
extern char *aes_mode;
extern char *algo_name;

typedef struct bignum_st {
	BN_ULONG *d;
	int	  top;
	int	  dmax;
	int	  neg;
	int	  flags;
} bignum_st;

typedef struct HashParams {
	char *src_data;
	const uint8_t *kcapi_data;
	size_t data_len;
	uint8_t *digst;
	size_t digst_len;
	unsigned char hash[EVP_MAX_MD_SIZE];
	unsigned int hash_len;
	const EVP_MD *md;
	char *algo_name;
	char *key;
	int key_len;
} HashParams;

typedef struct AesParams {
	EVP_CIPHER_CTX	 *ctx;
	const EVP_CIPHER *cipher;
	char		 *alg_name;
	uint8_t		 *key;
	uint32_t	  keylen;
	uint8_t		 *in;
	uint32_t	  inlen;
	uint8_t		 *src_data;
	uint32_t	  data_len;
	uint8_t		 *iv;
	uint8_t		 *enc_out;
	uint8_t		 *dec_out;
	uint32_t	  outlen;
	int	  enclen;
	int	  declen;
} AesParams;

typedef struct AeadParams {
	EVP_CIPHER_CTX	 *ctx;
	const EVP_CIPHER *cipher;
	uint8_t		 *src;
	uint32_t	  src_len;
	uint8_t		 *aad;
	uint32_t	  aad_len;
	uint8_t		 *key;
	uint32_t	  key_len;
	uint8_t		 *iv;
	uint32_t	  iv_len;
	uint8_t		 *out;
	uint32_t	  out_len;
	uint8_t		 *tag;
	uint32_t	  tag_len;
	char* aead_mode;
} AeadParams;

typedef struct EcdsaParams {
	ECDSA_SIG     *ecdsa_sig;
	EC_KEY	      *ec_key;
	EC_KEY_METHOD *ec_meth;
	key_serial_t keyid_pub;
	key_serial_t keyid_priv;
	int NID;
	BIGNUM	      *keyid;
	ENGINE	      *eng;
	uint8_t *src_data;
	size_t src_data_len;
	const EVP_MD	    *md;
	EVP_PKEY    *pkey;
	const uint8_t	    *message;
	uint32_t     message_len;
	uint8_t	    *signature;
	size_t	     signature_len;
	const uint8_t	    *digest;
	size_t	     digest_len;
} EcdsaParams;

typedef struct EddsaParams {
	key_serial_t keyid_pub;
	key_serial_t keyid_priv;
	EVP_PKEY    *pkey;
	int ph_flag;
	uint8_t	    *context;
	uint32_t     context_len;
	uint8_t	    *message;
	uint32_t     message_len;
	uint8_t	    *signature;
	size_t	     signature_len;
	int openssl_soft;
} EddsaParams;

typedef struct MacParams {
	const EVP_MD *md;
	const EVP_CIPHER *cipher;
	EVP_MD_CTX *ctx;
	unsigned char *key;
	uint32_t key_len;
	uint8_t *msg;
	size_t msg_len;
	uint8_t *prev;
	size_t prev_len;
} MacParams;

typedef struct RsaParams {
	EVP_PKEY     *pkey;
	EVP_PKEY_CTX *pkey_ctx;
	key_serial_t   keyid;
	key_serial_t   keyid_pub;
	key_serial_t   keyid_priv;
	const EVP_MD *md;
	uint8_t	     *src_data;
	size_t src_data_len;
	uint8_t *out_ct;
	uint8_t *out_pt;
	int key_len; 
	RSA *rsa_pri;
	uint8_t	     *message;
	size_t	      message_len;
	uint8_t	     *digest;
	size_t	      digest_len;
	uint8_t	     *signature;
	size_t	      signature_len;
	uint8_t	     *plain_text;
	size_t	      plain_text_len;
	uint8_t	     *cipher_text;
	size_t	      cipher_text_len;
	int	      padMode;
	int	      salt_len;
	int	      key_bitlen;
	uint8_t	     *label;
	int	      label_len;
	char	      *pubkey_file;
	char	      *privkey_file;
} RsaParams;

typedef struct Sm2Params {
	EVP_PKEY     *pkey;
	EVP_PKEY_CTX *pkey_ctx;
	uint8_t	     *plain_text;
	size_t	      plain_text_len;
	uint8_t	     *cipher_text;
	size_t	      cipher_text_len;
	uint8_t	     *digest;
	size_t	      digest_len;
	uint8_t	     *signature;
	size_t	      signature_len;
	uint8_t	     *user_id;
	size_t	      user_id_len;
	key_serial_t local_eph_key;
	key_serial_t peer_eph_key;
	int role;
	uint8_t *initiator_id; 
	size_t initiator_id_len; 
	uint8_t *responder_id; 
	size_t responder_id_len;
} Sm2Params;

/*GMAC*/
typedef struct {
	uint32_t alg;
	uint8_t *std_msg;
	uint32_t msg_bytes; // byte length of msg
	uint8_t *std_key;
	uint32_t key_bytes;
	uint8_t *std_iv;
	uint32_t iv_bytes;
	uint8_t *std_mac;
	uint32_t mac_bytes;
} GMAC_TEST_VECTOR;

/*ECIES*/
typedef enum curve_name_t {
	P_CURVE_256 = 1,
	P_CURVE_384,
	P_CURVE_521,
	P_CURVE_SM2,
	X_CURVE_25519,
	X_CURVE_448,
	CURVE_TYPE_MAX,
} curve_name;

/*CCM*/
typedef struct {
	uint32_t pt_len;
	uint32_t iv_len;
	uint32_t aad_len;
	uint32_t tag_len;
} ccm_test_vector;

/*GCM*/
typedef struct {
	uint32_t pt_len;
	uint32_t iv_len;
	uint32_t aad_len;
	uint32_t tag_len;
} gcm_test_vector;

/*SM2*/
typedef struct {
	size_t msg_len;
	size_t digest_len;
	size_t usr_id_len;
} sm2_sign_test_vector;

/*SM9*/
typedef struct {
	size_t id_length;
	size_t msg_length;
} SM9_TEST_VECTOR;

/*rsa digest*/
typedef struct {
	int msg_len;
	int digest_len;
	int diest_algo;
	int salt_len;
} rsa_sign_test_vector;

typedef struct {
	int key_len;
	int plain_len;
} rsa_pkcsv1_5_enc_test_vector;

typedef struct {
	int key_len;
	int plain_len;
	int label_len;
} rsa_oaep_enc_test_vector;

/*ecies*/
typedef struct ECIES_TEST_VECTOR {
	uint32_t kdf_hash_type;
	uint32_t hmac_hash_type;
	uint32_t hmac_key_len;
	uint32_t kdf_share_info_len;
	uint32_t hmac_share_info_len;
} ECIES_TEST_VECTOR;

typedef struct ecies_key_params {
  uint32_t algo;
  uint32_t key_bitlen;
  curve_name curve;
} ecies_key_params;

/*eddsa*/
typedef struct {
  size_t msg_len;
  int  ph_flag;
  size_t context_len;
} eddsa_sign_test_vector;


int  load_hsm_engine_dynamic(ENGINE **e);
void free_hsm_engine_dynamic(ENGINE *e);
int  load_hsm_engine_static(ENGINE **e);
void free_hsm_engine_static(ENGINE *e);


void print_hash(char *pre_log, int len, unsigned char *hash);

int test_ecies_enc_dec(ECIES_TEST_VECTOR* params, uint8_t* pt, size_t pt_len);
/*
 * @brief Test gmac.
 * @param [in] hb_gmac_config *gmac_config
 * @param [in] const uint8_t *key
 * @param [in] uint32_t keylen
 * @param [in] const uint8_t *message
 * @param [in] size_t msg_len
 * @param [in] const uint8_t *std_mac
 * @param [in] size_t std_mac_len
 */
int test_gmac(hb_gmac_config *gmac_config,const uint8_t *key, uint32_t keylen,
	      uint8_t *message, size_t msg_len, uint8_t *std_mac,
	      size_t std_mac_len);

/*
 * @brief sm9 sign verify.
 * @param [in] uint8_t *id
 * @param [in] size_t id_len
 * @param [in] uint8_t *msg
 * @param [in] size_t msg_len
 */
int test_sm9_sign_verify(uint8_t *id, size_t id_len, uint8_t *msg,
			 size_t msg_len);

/*
 * @brief sm9 encrypt decrypt.
 * @param [in] uint8_t *id
 * @param [in] size_t id_len
 * @param [in] uint8_t *pt
 * @param [in] size_t pt_len
 */
int test_sm9_encrypt_decrypt(uint8_t *id, size_t id_len, uint8_t *pt,
			     size_t pt_len);

/*
 * @brief sm9 sign verify.
 * @param [in] uint8_t *id
 * @param [in] size_t id_len
 * @param [in] uint8_t *msg
 * @param [in] size_t msg_len
 */
int test_sm9_sign_verify(uint8_t *id, size_t id_len, uint8_t *msg,
			 size_t msg_len);

/*
 * @brief aead hobot enctry hobot dectry.
 * @param [in] ENGINE *e
 */
int test_aead_hobot_openssl(ENGINE *e);

/*
 * @brief aead third enctry hobot dectry.
 * @param [in] ENGINE *e
 */
int test_aead_3rd_openssl(ENGINE *e);

/*
 * @brief ecdh and 25519 x448 kpp.
 * @param [in] ENGINE *e
 * @param [in] int nid
 * @param [in] int keylen
 */
int test_ecx_derive_gen(ENGINE *e, int nid, int keylen);


/*
 * @brief Generate data of specified length for testing
 * @param [in] char* key_payload
 * @param [in] char* key_desc
 * @param [out] char* keyid_str
 */
int keyid_genarate(char *key_payload, char *key_desc);


/*
 * @brief When calling the rsa operation in hobot tee,
 * you need to import the key keyid in tee into the rsa structure.
 * @param [in] RSA *rsa
 * @param [in] key_serial_t keyid
 */
void insert_keyid(RSA *rsa, key_serial_t keyid);

/*
 * @brief Call the openssl interface to generate an rsa key pair,
 * and output it to a file in pem format.
 * @param [in] int keylen_bit, e.g. 2048
 * @param [in] char *fname_pubkey
 * @param [in] char *fname_privkey
 */
int create_rsa_keypair_pem(int keylen_bit, char *fname_pubkey,
			   char *fname_privkey);

/*
 * @brief Call the openssl interface to generate an ecdsa key pair,
 * and output it to a file in pem format.
 * @param [in] int ecdsa_name, e.g. NID_secp521r1
 * @param [in] char *fname_pubkey
 * @param [in] char *fname_privkey
 */
int create_ecdsa_keypair_pem(int ecdsa_name, char *fname_pubkey,
			     char *fname_privkey);

/*
 * @brief Generate an aes key using random numbers and output it to a file.
 * @param [in] int keylen_bit, e.g. 256
 * @param [in] char *filename
 */
int create_aes_key_file(int keylen_bit, char *filename);

/*
 * @brief Read the key of rsa from the pem file into the RSA structure.
 * @param [in] RSA** rsa
 * @param [in] bool public
 * @param [in] key_serial_t keyid
 * @param [in] char *filename_pub
 * @param [in] char *filename_priv
 */
int pem_2_RSA(RSA **rsa, bool public_tmp, key_serial_t keyid,
	      char *filename_pub, char *filename_priv);

/*
 * @brief Read the key of ecdsa from the pem file into the eckey structure.
 * @param [in] EC_KEY **eckey
 * @param [in] bool public
 * @param [in] key_serial_t keyid
 * @param [in] BIGNUM* keyid_tmp
 * @param [in] char *filename_pub
 * @param [in] char *filename_priv
 */
int pem_2_ECDSA(EC_KEY **eckey, bool public_tmp, key_serial_t keyid,
		BIGNUM *keyid_tmp, char *filename_pub, char *filename_priv);

/*
 * @brief Import key to tee.
 * @param [in] const char *filepath
 * @param [in] char *buffer
 * @param [in] size_t buflen
 */
size_t read_file_data(const char *filepath, char *buffer, size_t buflen);

/*
 * @brief Import key to tee.
 * @param [in] char *filename
 * @param [in] size_t buflen
 * @param [in] char *description
 * @param [in] unsigned int key_type
 * @param [in] int32_t key_size
 * @return key_serial_t 
 */
key_serial_t import_key_2_tee(char *filename, size_t buflen,char *description,
			      unsigned int key_type, int32_t key_size);

/*
 * @brief Using third-party open software algorithms for RSA enc/dec.
 * @param void *arg
 * @param [in] bool tmp
 * @return >0 success,otherwise -1 fail
 */
int third_party_rsa_enc_dec(void *arg, bool tmp_rsa);
/*
 * @brief Using hobot algorithms for RSA enc/dev.
 * @param void *arg
 * @param [in] bool tmp
* @return >0 success,otherwise -1 fail
 */
int hobot_rsa_enc_dec(void *arg, bool tmp_rsa);

/*
 * @brief Using third-party open source software algorithms for rsa sign.
 * @param [in]
 */
int third_party_rsa_sign(void *arg);

/*
 * @brief Using hobot open source software algorithms for rsa sign.
 * @param [in]
 */
int hobot_rsa_sign(void *arg);

/*
 * @brief Using hobot open source software algorithms for rsa verify.
 * @param [in]
 */
int hobot_rsa_verify(void *arg);

/*
 * @brief Using third-party open source software algorithms for ecdsa sign.
 * @param [in]
 */
int third_party_ecdsa_sign(void *arg);

/*
 * @brief Using third-party open source software algorithms for ecdsa verify.
 * @param [in]
 */
int third_party_ecdsa_verify(void *arg);

/*
 * @brief Using hobot algorithms for Ecdsa prepare key.
 * @param [in] bool pub
 */
int hobot_ecdsa_init(void *arg, bool pub);

/*
 * @brief Using hobot algorithms for Ecdsa sign.
 * @param [in]
 */
int hobot_ecdsa_sign(void *arg);

/*
 * @brief Using hobot algorithms for Ecdsa verify.
 * @param [in]
 */
int hobot_ecdsa_verify(void *arg);

key_serial_t import_key_4_skcipher(uint32_t keytype, const uint8_t *key,
			       uint32_t key_len);


/*
 * @brief Using openssl generate key for Ecdsa.
 * @param [in] ENGINE *e
 * @param [in] curve_name curve
 * @param [in] const EVP_MD *md
 * @param [in] const unsigned char *msg
 * @param [in] size_t msg_len
 */
int test_ecdsa_digest_sign_verify_hobot(ENGINE *e, curve_name curve,
					  const EVP_MD	      *md,
					  const unsigned char *msg,
					  size_t	       msg_len);

/*
 * @brief Using Derived key for Ecdsa digest.
 * @param [in] ENGINE *e
 * @param [in] curve_name curve
 * @param [in] const EVP_MD *md
 * @param [in] const unsigned char *msg
 * @param [in] size_t msg_len
 * @return 0 success,otherwise < 0 fail
 */
int test_ecdsa_digest_sign_verify_3rd(ENGINE *e, curve_name curve,
				      const EVP_MD	  *md,
				      const unsigned char *msg, size_t msg_len);

/*
 * @brief Using openssl generate key for Ecdsa pkey.
 * @param [in] ENGINE *e
 * @param [in] curve_name curve
 * @param [in] const EVP_MD *digest
 * @param [in] const unsigned char *digest_len
 * @param [in] size_t msg_len
 * @return 0 success,otherwise <0 fail
 */
int test_ecdsa_pkey_sign_verify_hobot(ENGINE *e, curve_name curve,
					const unsigned char *digest,
					size_t		     digest_len);

/*
 * @brief Using Derived key for Ecdsa pkey.
 * @param [in] ENGINE *e
 * @param [in] curve_name curve
 * @param [in] const EVP_MD *digest
 * @param [in] const unsigned char *digest_len
 * @param [in] size_t msg_len
 * @return 0 success,otherwise <0 fail
 */
int test_ecdsa_pkey_sign_verify_3rd(ENGINE *e, curve_name curve,
				    const unsigned char *digest,
				    size_t		 digest_len);


/*
 * @brief Using openssl api for sha2/sha3/sm3 algorithm.
 * @param [in]
 */
int do_sha_algo(void* arg, ENGINE *e);

/*
 * @brief Using openssl api for hmac(sha2/sha3/sm3) algorithm.
 * @param [in]
 */
int do_hmac_algo(void *arg);

/*
 * @brief Using openssl api for hmac(sha2/sha3/sm3) algorithm.
 * @param [in] const EVP_MD *md
 * @param [in] ENGINE *e
 * @param [in] uint8_t *key
 * @param [in] uint32_t keylen
 * @param [in] uint32_t len
 */
int test_hmac(const EVP_MD *md, ENGINE *e, uint32_t len, uint8_t *key,
	      uint32_t keylen);
/*
 * @brief Using openssl api for cmac algorithm.
 * @param [in] const EVP_CIPHER *c
 * @param [in] ENGINE *e
 * @param [in] uint32_t len
 * @param [in] uint8_t *key
 * @param [in] uint32_t keylen
 */
int test_cmac(const EVP_CIPHER *c, ENGINE *e, uint32_t len, uint8_t *key,
	      uint32_t keylen);

/*
 * @brief Using openssl generate key for rsa digest.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise -1 fail
 */
int test_rsa_digest_sign_verify_3rd(ENGINE *e, const EVP_MD *md, int padmod,
			int salt_len,unsigned char *msg, int msg_len);

/*
 * @brief Using Derived key for rsa digest.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise -1 fail
 */
int test_rsa_digest_sign_verify_hobot(ENGINE *e, const EVP_MD *md, int padmod,
			int salt_len, unsigned char *msg, int msg_len, key_serial_t keyid);

/*
 * @brief Using openssl generate key for rsa pkey.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise <0 fail
 */
int test_rsa_pkey_sign_verify_3rd(void *arg, ENGINE *e);

/*
 * @brief Using Derived key for rsa pkey.
 * @param [in] ENGINE *e
 * @return 0 success,otherwise <0 fail
 */
int test_rsa_pkey_sign_verify_hobot(void *arg, ENGINE *e, key_serial_t keyid);

/*
 * @brief aes enctry and decrypt.
 * @param [in] bool enc,true:encrypt,false: decrypt
 * @param [in] int type
 */
int aes_crypto_openssl(void *arg, ENGINE *e, int pad, bool enc);

/*
 * @brief sm2 3rd encrypt hobot decrypt.
 * @param [in] ENGINE *e
 * @param [in] uint8_t *plain_text
 * @param [in] size_t plain_text_len
 * @return 0 success,otherwise <0 fail
 */
int test_sm2_3rd_enc_hobot_dec(ENGINE *e, uint8_t *plain_text,
                                 size_t plain_text_len);

/*
 * @brief sm2 hobot encrypt hobot decrypt.
 * @param [in] ENGINE *e
 * @param [in] uint8_t *plain_text
 * @param [in] size_t plain_text_len
 * @return 0 success,otherwise <0 fail
 */
int test_sm2_hobot_enc_dec(ENGINE *e, uint8_t *plain_text,
									size_t plain_text_len);

/*
 * @brief hobot sign ,hobot verify.  sign: data -> sign -> (data + sign),verify:
 * data+sign ->verify
 * @param [in] ENGINE *e
 * @param [in] const unsigned char *digest ,to be verify data
 * @param [in] size_t digest_len,to be verify data len
 * @param [in] const unsigned char *user_id
 * @param [in] size_t user_id_len
 * @return 0 success,otherwise <0 fail
 */
int test_sm2_sign_verify_hobot(ENGINE *e,unsigned char *digest,int digest_len,
                             unsigned char *usr, int usr_len);

/*
 * @brief sm2 sign,hobot verify:
 * data+sign ->verify
 * @param [in] ENGINE *e
 * @param [in] unsigned char *digest
 * @param [in] int digest_len
 * @param [in] unsigned char *usr
 * @param [in] int usr_len
 * @return 0 success,otherwise <0 fail
 */
int test_sm2_sign_verify_3rd(ENGINE *e, unsigned char *digest, int digest_len,
                             unsigned char *usr, int usr_len);

/*
 * @brief Using libkcapi for aes encrypt/decrypt.
 * @param [in]
 */
int kcapi_aes_crypto(void *arg, bool enc_flag);


/*
 * @brief Using libkcapi for hash in ree.
 * @param [in]
 */
int kcapi_hash(void *arg);

/*
 * @brief Using hobot algorithms for Ecdsa verify.
 * @param [in] int nid
 * @param [in] EVP_PKEY **key
 * @param [out] int
 * @return 0 success,otherwise <0 fail
 */
int openssl_generate_ec_pkey_key(int nid, EVP_PKEY **key);

char* create_key_to_pem(EVP_PKEY* pkey_key, int *buffer_len, bool public_tmp);

int test_sm9_keyexchange(uint8_t *id1, size_t id1_len, 
							uint8_t *id2, size_t id2_len, ENGINE *e);

int test_sm2_derive_gen(ENGINE *e, unsigned char *initiator_id, 
                      int initiator_id_len, unsigned char *responder_id, 
                      int responder_id_len,int keylen);

int test_eddsa_sign_verify_hobot(ENGINE *e, curve_name curve, int ph_flag,
                                 size_t context_len, unsigned char *msg,
                                 int msg_len);

int test_eddsa_sign_verify_3rd(ENGINE *e, curve_name curve,unsigned char *msg,
                               int msg_len);

int rsa_evp_enc_dec(void *arg, ENGINE *e, key_serial_t	keyid);

int rsa_evp_3rd_enc_dec(void *arg, ENGINE *e, key_serial_t keyid, 
						EVP_PKEY *openssl_pkey);

int openssl_generate_rsa_pkey_key(int nid, int key_bitlen,
                                         EVP_PKEY **key);

int aes_crypto_openssl_armce(void* arg, ENGINE *e, int pad);
int test_hmac_oneshot(const EVP_MD *md, ENGINE *e, uint8_t *key,
                        unsigned char *msg, size_t len, unsigned char *prev, 
                        unsigned int *prevLen);

extern uint8_t			    std_ccm_iv[16];
extern uint8_t			    std_ccm_tag[32];
extern ccm_test_vector		    ccm_vector[9];
extern uint8_t			    std_gcm_iv[12];
extern uint8_t			    std_gcm_tag[32];
extern gcm_test_vector		    gcm_vector[9];
extern rsa_pkcsv1_5_enc_test_vector rsa_1_5_enc_vector[12];
extern int rsa_data_len[];
extern int rsa_data_len1[];
extern int rsa_data_len2[];
extern int rsa_data_len3[];
extern int rsa_data_len4[];
extern int rsa_data_len5[];
extern int rsa_data_len6[];
extern int rsa_data_len7[];
extern int rsa_data_len8[];
extern int rsa_data_len9[];
extern int rsa_data_len10[];
extern int rsa_data_len11[];
extern sm2_sign_test_vector	    sm2_sign_vector[8];
extern sm2_sign_test_vector	    sm2_kep_vector[8];
extern size_t			    pt_length[6];
extern size_t			    data_length[9];
extern int			    plainlen[5];
extern size_t			    key_length[3];
extern uint8_t			    std_iv[16];
extern size_t			    Sm4_key_len;
extern size_t			    Xts_key_len[2];
extern rsa_sign_test_vector	    rsa_sign_vector[9];
extern ECIES_TEST_VECTOR	    ecies_vector[5];
extern GMAC_TEST_VECTOR		    vector_aes128_gmac[9];
extern GMAC_TEST_VECTOR		    vector_aes192_gmac[9];
extern GMAC_TEST_VECTOR		    vector_aes256_gmac[9];
extern GMAC_TEST_VECTOR		    vector_sm4_gmac[9];
extern SM9_TEST_VECTOR		    sm9_sign_vector[8];
extern SM9_TEST_VECTOR		    sm9_enc_vector[12];
extern SM9_TEST_VECTOR		    sm9_kpp_vector[8];
extern size_t ecdh_length[6];
extern eddsa_sign_test_vector eddsa_sign_vector[7];

#ifdef __cplusplus
}
#endif /* End of the 'extern "C"' block */
#endif /* COM_CRYPTO_H */
