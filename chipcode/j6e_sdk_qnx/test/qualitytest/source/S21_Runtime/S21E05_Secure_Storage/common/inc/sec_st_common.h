#ifndef __SEC_ST_COMMON_H__
#define __SEC_ST_COMMON_H__

#ifdef __cplusplus
extern "C" {
#endif

#define DEFAULT_LEN       2048
#define PAY_LOAD_LEN          4096
#define SER_PUBKEY_PEM    (char *)"/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub.pem"
#define SER_PUBKER_SIGN   (char *)"/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/service_pubkey_pub_sig"
#define KEK_CIPHER        (char *)"/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/custom_kek_cipher"
#define KEK_SIG           (char *)"/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/custom_kek_sig"
#define enc_aes           (char *)"/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/encrypted_aes256"
#define KEY_SPEC_USER_KEYRING -4
#define mainpath           (char *)"/storage/secure/test"
#define backpath           (char *)"/storage/secure_bak/test"

#define KEY_SPEC_USER_KEYRING -4
#define KEYRING_ATTACHED -5
/*main*/
extern int pathindex;
extern int storetype;
extern int data_len;
extern int loop_time;
extern int ciphertype;
extern int hashtype;
extern int key_st_type;
extern char *desc_name;
extern char *keydesc1;
extern char *keydesc2;
typedef enum {
  /*对称密钥*/
  HB_ST_AES128_TEST = 0,
  HB_ST_SHA224_TEST,
  HB_ST_SHA256_TEST,
  HB_ST_SHA384_TEST,
  HB_ST_SHA512_TEST,
  HB_ST_SM4_TEST,
  HB_ST_GENERIC_SECRET_TEST,
  HB_ST_SHA3_224_TEST,
  HB_ST_SHA3_256_TEST,
  HB_ST_SHA3_384_TEST,
  HB_ST_SHA3_512_TEST,
  /*密钥对*/
  HB_ST_RSA2048_TEST,
  HB_ST_ECC521_TEST,
  HB_ST_ED25519_TEST,
  HB_ST_X25519_TEST,
  HB_ST_SM2_DSA_TEST,
  HB_ST_SM2_KEP_TEST,
  HB_ST_SM2_PKE_TEST,
  HB_ST_SM9_DSA_TEST,
  HB_ST_SM9_KEP_TEST,
  HB_ST_SM9_PKE_TEST,
  HB_ST_SM9_TEM_TEST,
  HB_ST_ED448_TEST,
  HB_ST_X448_TEST,
  /*sign test*/
  /*对称密钥*/
  HB_ST_AES256_SIGN_TEST,
  HB_ST_SHA224_SIGN_TEST,
  HB_ST_SHA256_SIGN_TEST,
  HB_ST_SHA384_SIGN_TEST,
  HB_ST_SHA512_SIGN_TEST,
  HB_ST_SM4_SIGN_TEST,
  HB_ST_GENERIC_SECRET_SIGN_TEST,
  HB_ST_SHA3_224_SIGN_TEST,
  HB_ST_SHA3_256_SIGN_TEST,
  HB_ST_SHA3_384_SIGN_TEST,
  HB_ST_SHA3_512_SIGN_TEST,
  /*密钥对*/
  HB_ST_RAS4096_SIGN_TEST,
  HB_ST_ECC521_SIGN_TEST,
  HB_ST_ED25519_SIGN_TEST,
  HB_ST_X25519_SIGN_TEST,
  HB_ST_SM2_DSA_SIGN_TEST,
  HB_ST_SM2_KEP_SIGN_TEST,
  HB_ST_SM2_PKE_SIGN_TEST,
  HB_ST_SM9_DSA_SIGN_TEST,
  HB_ST_SM9_KEP_SIGN_TEST,
  HB_ST_SM9_PKE_SIGN_TEST,
  HB_ST_SM9_TEM_SIGN_TEST,
  HB_ST_ED448_SIGN_TEST,
  HB_ST_X448_SIGN_TEST,
  /*公钥*/
  HB_ST_RAS4096PUB_TEST,
  HB_ST_ECC256PUB_TEST,
  HB_ST_ED25519PUB_TEST,
  HB_ST_X25519PUB_TEST,
  HB_ST_SM2DSAPUB_TEST,
  HB_ST_SM2KEPPUB_TEST,
  HB_ST_SM2PKEPUB_TEST,
  HB_ST_SM9DSAPUB_TEST,
  HB_ST_SM9KEPPUB_TEST,
  HB_ST_SM9PKEPUB_TEST,
  HB_ST_SM9TEMPUB_TEST,
  HB_ST_ED448PUB_TEST,
  HB_ST_X448PUB_TEST,
} hb_st_key_type_test;

typedef struct {
  unsigned int keysize;
  unsigned int keytype;
  char newkey[128]; /* 设备生成key，填写命令 */
  char rawkey[128]; /* 客户原生key，填写路径 */
  char kekkey[128]; /* 客户加密key，填写路径 */
  char rawsig[128]; /* 客户raw签名，填写路径 */
  char keksig[128]; /* 客户kek签名，填写路径 */
  char nkpath[128]; /* 存储路径 */
  char rkpath[128]; /* 存储路径 */
  char kkpath[128]; /* 存储路径 */
} hb_st_key_info_test;


#ifdef __cplusplus
}
#endif /* End of the 'extern "C"' block */
#endif /* SEC_ST_COMMON_H */