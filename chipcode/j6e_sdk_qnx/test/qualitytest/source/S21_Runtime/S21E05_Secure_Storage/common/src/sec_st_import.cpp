#include <gtest/gtest.h>
#include "sec_st_function.h"
#ifdef TAG
#undef TAG
#endif

#define TAG "importTest"
unsigned char default_data[] = {
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0x11,
    0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0x11, 0x22, 0x33,
    0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    0x66, 0x77, 0x88, 0x99, 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
    0x88, 0x99, 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99,
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0x11,
    0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0x11, 0x22, 0x33,
    0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    0x66, 0x77, 0x88, 0x99};
char map_file_path[][128] = {
    "/storage/secure/testfile1",     "/storage/secure/testfile2",
    "/storage/secure/testfile3",     "/storage/secure/testfile4",
    "/storage/secure/testfile5",     "/storage/secure/testfile6",
    "/storage/secure/testfile7",     "/storage/secure/testfile8",
    "/storage/secure/encryptedkey1", "/storage/secure/encryptedkey2",
    "/storage/secure/decryptedkey",  "/storage/secure/userkey",
    "/storage/secure/userkey2",      "/storage/secure/testkey",
};

hb_st_key_info_test key_info_map[] = {
    /* 对称密钥*/
    {128, TEE_TYPE_AES, "new 128 keytype=0xA0000010",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes128kek", "", "",
     "/storage/secure/aes128new", "/storage/secure/aes128",
     "/storage/secure/aes128kek"},
    {224, TEE_TYPE_HMAC_SHA224, "new 224 keytype=0xA0000003",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha224",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha224kek", "", "", 
     "/storage/secure/hmacsha224new", "/storage/secure/hmacsha224",
     "/storage/secure/hmacsha224kek"},
    {256, TEE_TYPE_HMAC_SHA256, "new 256 keytype=0xA0000004",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha256",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha256kek", "", "",
     "/storage/secure/hmacsha256new", "/storage/secure/hmacsha256",
     "/storage/secure/hmacsha256kek"},
    {384, TEE_TYPE_HMAC_SHA384, "new 384 keytype=0xA0000005",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha384",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha384kek", "", "",
     "/storage/secure/hmacsha384new", "/storage/secure/hmacsha384",
     "/storage/secure/hmacsha384kek"},
    {512, TEE_TYPE_HMAC_SHA512, "new 512 keytype=0xA0000006",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha512",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha512kek", "", "",
     "/storage/secure/hmacsha512new", "/storage/secure/hmacsha512",
     "/storage/secure/hmacsha512kek"},
    {128, TEE_TYPE_SM4, "new 128 keytype=0xA0000014",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm4",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm4kek", "", "",
     "/storage/secure/sm4new", "/storage/secure/sm4",
     "/storage/secure/sm4kek"},
    {512, TEE_TYPE_GENERIC_SECRET, "new 512 keytype=0xA0000000",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/secret",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/secretkek", "", "",
     "/storage/secure/secretnew", "/storage/secure/secret",
     "/storage/secure/secretkek"},
    {48, TEE_TYPE_HMAC_SHA3_224, "new 48 keytype=0xA0000008",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_224",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_224kek", "", "",
     "/storage/secure/sha3_224new", "/storage/secure/sha3_224",
     "/storage/secure/sha3_224kek"},
    {48, TEE_TYPE_HMAC_SHA3_256, "new 48 keytype=0xA0000009",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_256",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_256kek", "", "",
     "/storage/secure/sha3_256new", "/storage/secure/sha3_256",
     "/storage/secure/sha3_256kek"},
    {48, TEE_TYPE_HMAC_SHA3_384, "new 48 keytype=0xA000000A",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_384",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_384kek", "", "",
     "/storage/secure/sha3_384new", "/storage/secure/sha3_384",
     "/storage/secure/sha3_384kek"},
    {64, TEE_TYPE_HMAC_SHA3_512, "new 64 keytype=0xA000000B",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_512",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_512kek", "", "",
     "/storage/secure/sha3_512new", "/storage/secure/sha3_512",
     "/storage/secure/sha3_512kek"},
    /*密钥对*/
    {2048, TEE_TYPE_RSA_KEYPAIR, "new 2048 keytype=0xA1000030",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa2048kek", "", "",
     "/storage/secure/rsa2048new", "/storage/secure/rsa2048",
     "/storage/secure/rsa2048kek"},
    {256, TEE_TYPE_ECDSA_KEYPAIR, "new 256 keytype=0xA1000041",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256kek", "", "",
     "/storage/secure/ecdsa256new", "/storage/secure/ecdsa256",
     "/storage/secure/ecdsa256kek"},
    {256, TEE_TYPE_ED25519_KEYPAIR, "new 256 keytype=0xA1000043",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519kek", "", "",
     "/storage/secure/ed25519new", "/storage/secure/ed25519",
     "/storage/secure/ed25519kek"},
    {256, TEE_TYPE_X25519_KEYPAIR, "new 256 keytype=0xA1000044",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519kek", "", "",
     "/storage/secure/x25519new", "/storage/secure/x25519",
     "/storage/secure/x25519kek"},
    {256, TEE_TYPE_SM2_DSA_KEYPAIR, "new 256 keytype=0xA1000045",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2dsa",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2dsakek", "", "", 
     "/storage/secure/sm2dsanew", "/storage/secure/sm2dsa", 
     "/storage/secure/sm2dsakek"},
    {256, TEE_TYPE_SM2_KEP_KEYPAIR, "new 256 keytype=0xA1000046",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2kep",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2kepkek", "", "", 
     "/storage/secure/sm2kepnew", "/storage/secure/sm2kep", 
     "/storage/secure/sm2kepkek"},
    {256, TEE_TYPE_SM2_PKE_KEYPAIR, "new 256 keytype=0xA1000047",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2pke",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2pkekek", "", "", 
     "/storage/secure/sm2pkenew", "/storage/secure/sm2pke", 
     "/storage/secure/sm2pkekek"},
    {256, TEE_TYPE_SM9_DSA_KEYPAIR, "new 256 keytype=0xA100004a",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9dsa",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9dsakepkek", "", "", 
     "/storage/secure/sm9dsanew", "/storage/secure/sm9dsa", 
     "/storage/secure/sm9dsakek"},
    {256, TEE_TYPE_SM9_KEP_KEYPAIR, "new 256 keytype=0xA100004b",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9kep",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9kepkek", "", "", 
     "/storage/secure/sm9kepnew", "/storage/secure/sm9kep", 
     "/storage/secure/sm9kepkek"},
    {256, TEE_TYPE_SM9_PKE_KEYPAIR, "new 256 keytype=0xA100004c",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9pke",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9pkekek", "", "", 
     "/storage/secure/sm9pkenew", "/storage/secure/sm9pke", 
     "/storage/secure/sm9pkekek"},
    {256, TEE_TYPE_SM9_TEM_KEP_KEYPAIR, "new 256 keytype=0xA100004d",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9temkep",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9temkepkek", "", "", 
     "/storage/secure/sm9temkepnew", "/storage/secure/sm9temkep", 
     "/storage/secure/sm9temkepkek"},
    {456, TEE_TYPE_ED448_KEYPAIR, "new 456 keytype=0xA1000048",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed448",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed448kek", "", "", 
     "/storage/secure/ed448new", "/storage/secure/ed448", 
     "/storage/secure/ed448kek"},
    {448, TEE_TYPE_X448_KEYPAIR, "new 448 keytype=0xA1000049",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x448",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x448kek", "", "", 
     "/storage/secure/x448new", "/storage/secure/x448", 
     "/storage/secure/x448kek"},
    /*sign test*/
    /*对称密钥*/
    {256, TEE_TYPE_AES, "new 256 keytype=0xA0000010",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256kek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256sign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/aes256keksign", "/storage/secure/aes256new",
     "/storage/secure/aes256sign", "/storage/secure/aes256keksign"},
    {28, TEE_TYPE_HMAC_SHA224, "new 24 keytype=0xA0000003",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha224",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha224kek", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha224sign", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha224keksign", "/storage/secure/hmacsha224new",
     "/storage/secure/hmacsha224sign","/storage/secure/hmacsha224keksign"},
    {32, TEE_TYPE_HMAC_SHA256, "new 32 keytype=0xA0000004",
    "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha256",
    "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha256kek",
    "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha256sign", 
    "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha256keksign", "/storage/secure/hmacsha256new", 
    "/storage/secure/hmacsha256sign",  "/storage/secure/hmacsha256keksign"},
    {48, TEE_TYPE_HMAC_SHA384, "new 48 keytype=0xA0000005",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha384",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha384kek", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha384sign", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha384keksign","/storage/secure/hmacsha384new",
     "/storage/secure/hmacsha384sign","/storage/secure/hmacsha384keksign"},
    {64, TEE_TYPE_HMAC_SHA512, "new 64 keytype=0xA0000006",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha512",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha512kek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha512sign", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/hmacsha512keksign","/storage/secure/hmacsha512new",
     "/storage/secure/hmacsha512sign","/storage/secure/hmacsha512keksign"},
    {128, TEE_TYPE_SM4, "new 128 keytype=0xA0000014",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm4",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm4kek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm4sign", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm4keksign","/storage/secure/sm4new", 
     "/storage/secure/sm4sign","/storage/secure/sm4keksign"},
    {512, TEE_TYPE_GENERIC_SECRET, "new 512 keytype=0xA0000000",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/secret",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/secretkek", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/secretsign", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/secretkeksign","/storage/secure/secretnew", 
     "/storage/secure/secretsign","/storage/secure/secretkeksign"},
    {36, TEE_TYPE_HMAC_SHA3_224, "new 36 keytype=0xA0000008",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_224",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_224kek", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_224sign", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_224keksign","/storage/secure/sha3_224new", 
     "/storage/secure/sha3_224sign","/storage/secure/sha3_224keksign"},
    {36, TEE_TYPE_HMAC_SHA3_256, "new 36 keytype=0xA0000009",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_256",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_256kek", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_256sign", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_256keksign","/storage/secure/sha3_256new", 
     "/storage/secure/sha3_256sign","/storage/secure/sha3_256keksign"},
    {48, TEE_TYPE_HMAC_SHA3_384, "new 48 keytype=0xA000000A",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_384",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_384kek", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_384sign", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_384keksign","/storage/secure/sha3_384new", 
     "/storage/secure/sha3_384sign","/storage/secure/sha3_384keksign"},
    {64, TEE_TYPE_HMAC_SHA3_512, "new 64 keytype=0xA000000B",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_512",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_512kek", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_512sign", 
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sha3_512keksign","/storage/secure/sha3_512new", 
     "/storage/secure/sha3_512sign","/storage/secure/sha3_512keksign"},

    /*密钥对*/
    {4096, TEE_TYPE_RSA_KEYPAIR, "new 4096 keytype=0xA1000030",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096kek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096sign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096keksign", "/storage/secure/rsa4096new",
     "/storage/secure/rsa4096sign", "/storage/secure/rsa4096keksign"},
    {256, TEE_TYPE_ECDSA_KEYPAIR, "new 256 keytype=0xA1000041",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256kek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256sign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256keksign",
     "/storage/secure/ecdsa256new", "/storage/secure/ecdsa256sign",
     "/storage/secure/ecdsa256keksign"},
    {256, TEE_TYPE_ED25519_KEYPAIR, "new 256 keytype=0xA1000043",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519kek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519sign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519keksign", "/storage/secure/ed25519new",
     "/storage/secure/ed25519sign", "/storage/secure/ed25519keksign"},
    {256, TEE_TYPE_X25519_KEYPAIR, "new 256 keytype=0xA1000044",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519kek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519sign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519keksign", "/storage/secure/x25519new",
     "/storage/secure/x25519sign", "/storage/secure/x25519keksign"},
    {256, TEE_TYPE_SM2_DSA_KEYPAIR, "new 256 keytype=0xA1000045",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2dsa",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2dsakek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2dsasign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2dsakeksign", "/storage/secure/sm2dsanew",
     "/storage/secure/sm2dsasign", "/storage/secure/sm2dsakeksign"},
    {256, TEE_TYPE_SM2_KEP_KEYPAIR, "new 256 keytype=0xA1000046",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2kep",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2kepkek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2kepsign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2kepkeksign", "/storage/secure/sm2kepnew",
     "/storage/secure/sm2kepsign", "/storage/secure/sm2kepkeksign"},
    {256, TEE_TYPE_SM2_PKE_KEYPAIR, "new 256 keytype=0xA1000047",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2pke",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2pkekek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2pkesign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2pkekeksign", "/storage/secure/sm2pkenew",
     "/storage/secure/sm2pkesign", "/storage/secure/sm2pkekeksign"},
    {256, TEE_TYPE_SM9_DSA_KEYPAIR, "new 256 keytype=0xA100004a",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9dsa",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9dsakepkek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9dsasign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9dsakeksign", "/storage/secure/sm9dsanew",
     "/storage/secure/sm9dsasign", "/storage/secure/sm9dsakeksign"},
    {256, TEE_TYPE_SM9_KEP_KEYPAIR, "new 256 keytype=0xA100004b",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9kep",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9kepkek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9kepsign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9kepkeksign", "/storage/secure/sm9kepnew",
     "/storage/secure/sm9kepsign", "/storage/secure/sm9kepkeksign"},
    {256, TEE_TYPE_SM9_PKE_KEYPAIR, "new 256 keytype=0xA100004c",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9pke",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9pkekek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9pkesign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9pkekeksign", "/storage/secure/sm9pkenew",
     "/storage/secure/sm9pkesign", "/storage/secure/sm9pkekeksign"},
    {256, TEE_TYPE_SM9_TEM_KEP_KEYPAIR, "new 256 keytype=0xA100004d",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9temkep",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9temkepkek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9temkepsign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9temkepkeksign", "/storage/secure/sm9temkepnew",
     "/storage/secure/sm9temkepsign", "/storage/secure/sm9temkepkeksign"},
    {456, TEE_TYPE_ED448_KEYPAIR, "new 456 keytype=0xA1000048",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed448",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed448kek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed448sign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed448keksign", "/storage/secure/ed448new",
     "/storage/secure/ed448sign", "/storage/secure/ed448keksign"},
    {448, TEE_TYPE_X448_KEYPAIR, "new 448 keytype=0xA1000049",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x448",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x448kek",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x448sign",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x448keksign", "/storage/secure/x448new",
     "/storage/secure/x448sign", "/storage/secure/x448keksign"},

    /* 公钥 */
    {4096, TEE_TYPE_RSA_PUBLIC_KEY, "new 4096 keytype=0xA0000030",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/rsa4096pub", "", "", "", "", "", ""},
    {256, TEE_TYPE_ECDSA_PUBLIC_KEY, "new 256 keytype=0xA0000041",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ecdsa256pub", "", "", "", "", "", ""},
    {256, TEE_TYPE_ED25519_PUBLIC_KEY, "new 256 keytype=0xA0000043",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed25519pub", "", "", "", "", "", ""},
    {256, TEE_TYPE_X25519_PUBLIC_KEY, "new 256 keytype=0xA0000044",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x25519pub", "", "", "", "", "", ""},
     /*new*/
    {256, TEE_TYPE_SM2_DSA_PUBLIC_KEY, "new 256 keytype=0xA0000045",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2dsapub", "", "", "", "", "", ""},
    {256, TEE_TYPE_SM2_KEP_PUBLIC_KEY, "new 256 keytype=0xA0000046",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2keppub", "", "", "", "", "", ""},
    {256, TEE_TYPE_SM2_PKE_PUBLIC_KEY, "new 256 keytype=0xA0000047",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm2pkepub", "", "", "", "", "", ""},
    {256, TEE_TYPE_SM9_DSA_PUBLIC_KEY, "new 256 keytype=0xA000004a",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9dsapub", "", "", "", "", "", ""},
    {256, TEE_TYPE_SM9_KEP_PUBLIC_KEY, "new 256 keytype=0xA000004b",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9keppub", "", "", "", "", "", ""},
    {256, TEE_TYPE_SM9_PKE_PUBLIC_KEY, "new 256 keytype=0xA000004c",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9pkepub", "", "", "", "", "", ""},
    {256, TEE_TYPE_SM9_TEM_KEP_PUBLIC_KEY, "new 256 keytype=0xA000004d",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/sm9temkeppub", "", "", "", "", "", ""},
    {456, TEE_TYPE_ED448_PUBLIC_KEY, "new 456 keytype=0xA0000048",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/ed448pub", "", "", "", "", "", ""},
    {448, TEE_TYPE_X448_PUBLIC_KEY, "new 448 keytype=0xA0000049",
     "/map/deploy/testcase/S21_Runtime/S21E05_Secure_Storage/bin/hbst/x448pub", "", "", "", "", "", ""}};
    

void thread_store_read_import_01010() {
  key_serial_t key_ser;
  hb_mem_common_buf_t tmp_buf;
  tmp_buf.virt_addr = NULL;
  char* custom_kek_cipher_path = KEK_CIPHER;
  char* custom_kek_sig_path = KEK_SIG;
  char custom_kek_cipher_data[4096] = {0};
  char custom_kek_sig_data[2048] = {0};
  size_t kek_cipherlen;
  size_t kek_siglen;

  kek_cipherlen = read_file_data(custom_kek_cipher_path, custom_kek_cipher_data, 4096);
  EXPECT_GT(kek_cipherlen, (size_t)0);

  kek_siglen = read_file_data(custom_kek_sig_path, custom_kek_sig_data, 2048);
  EXPECT_GT(kek_siglen, (size_t)0);
  EXPECT_EQ(hb_st_key_init(NULL, NULL), 0);
  hb_key_meta_data* key_meta_data;
  int keydata_len = kek_cipherlen;
  int dig_len = kek_siglen;
  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + keydata_len + dig_len);
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);

  key_meta_data->version = 0xbadbeef;
  key_meta_data->key_src = 0;
  key_meta_data->export_type = 0;
  key_meta_data->key_st_type = key_st_type;//0b01010; /*密文，需要一级密钥解密 bit1 = 1，需要一级公钥验签bit4 = 1*/
  key_meta_data->key_type = TEE_TYPE_AES;
  key_meta_data->keysize = 256;
  key_meta_data->keydata_len = keydata_len;
  key_meta_data->digest_len = dig_len;
  memcpy(key_meta_data->payload, custom_kek_cipher_data, keydata_len);
  memcpy(key_meta_data->payload + keydata_len, custom_kek_sig_data, dig_len);
  test_info(TAG, "kekciper path:%s",custom_kek_cipher_path);
  test_info(TAG, "sign path:%s",custom_kek_sig_path);
  /* 导入公钥 */
  key_ser = hb_st_key_import(NULL, key_meta_data);
  test_info(TAG, "key id:%ld",key_ser);
  EXPECT_GT(key_ser, 0);
  if (tmp_buf.virt_addr){
    free_hbmem(tmp_buf);
    tmp_buf.virt_addr = NULL;
  }
  EXPECT_EQ(hb_st_key_invalidate(key_ser), HBST_OK);
  EXPECT_EQ(hb_st_key_deinit(), 0);
}

void thread_store_read_import_00010() {
  key_serial_t key_ser;
  hb_mem_common_buf_t tmp_buf;
  char custom_kek_cipher_data[4096] = {0};
  size_t kek_cipherlen = 0;
  kek_cipherlen = read_file_data(KEK_CIPHER,custom_kek_cipher_data, 4096);
  EXPECT_GT(kek_cipherlen, (size_t)0);
  
  hb_key_meta_data* key_meta_data;
  int keydata_len = kek_cipherlen;

  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + keydata_len);
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
  EXPECT_EQ(hb_st_key_init(NULL, NULL), 0);
  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len);
  key_meta_data->version = 0xbadbeef;
  key_meta_data->key_src = 0;
  key_meta_data->export_type = 0;
  key_meta_data->key_st_type = 0b00010; /*密文，需要一级密钥解密 bit1 = 1*/
  key_meta_data->key_type = TEE_TYPE_AES;
  key_meta_data->keysize = 256;
  key_meta_data->keydata_len = keydata_len;
  memcpy(key_meta_data->payload, custom_kek_cipher_data, keydata_len);
  test_info(TAG,"path:%s",KEK_CIPHER);

  /* 导入公钥 */
  key_ser = hb_st_key_import(NULL, key_meta_data);
  test_info(TAG,"key ser %ld", key_ser);
  EXPECT_GT(key_ser, 0);
  EXPECT_EQ(hb_st_key_invalidate(key_ser),0);
  if (tmp_buf.virt_addr)
    free_hbmem(tmp_buf);
  EXPECT_EQ(hb_st_key_deinit(), 0);
}

void thread_store_read_import_00100(hb_st_key_type_test key_type_test) {
  key_serial_t key_ser;
  hb_mem_common_buf_t tmp_buf;
  hb_key_meta_data* key_meta_data;
  int use_sign = 0;
  char custom_cipher_data[4096] = {0};
  char custom_sig_data[4096] = {0};
  size_t keylen = 0;
  size_t siglen = 0;
  if (strlen(key_info_map[key_type_test].keksig) == 0)
    use_sign = 0;
  else
    use_sign = 1;
  keylen = read_file_data(key_info_map[key_type_test].kekkey,
                          custom_cipher_data, 4096);
  EXPECT_GT(keylen, (size_t)0);

  if (use_sign == 1) {
    siglen = read_file_data(key_info_map[key_type_test].keksig, custom_sig_data,
                            4096);
    EXPECT_GT(siglen, (size_t)0);
  }
  EXPECT_EQ(hb_st_key_init(NULL, NULL), 0);
  test_info(TAG, "kekkey path:%s",key_info_map[key_type_test].kekkey);
  test_info(TAG, "keksign path:%s",key_info_map[key_type_test].keksig);
  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + keylen + siglen);
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + siglen);

  key_meta_data->version = 0xbadbeef;
  key_meta_data->key_src = 0;
  key_meta_data->export_type = 0;
  key_meta_data->key_st_type = 0b00100; /*客户kek加密，bit2 = 1*/
  key_meta_data->key_type = key_info_map[key_type_test].keytype;
  key_meta_data->keysize = key_info_map[key_type_test].keysize;
  key_meta_data->keydata_len = keylen;
  memcpy(key_meta_data->payload, custom_cipher_data, keylen);
  if (use_sign == 1) {
    key_meta_data->digest_len = siglen;
    memcpy(key_meta_data->payload + keylen, custom_sig_data, siglen);
  }
  key_ser = hb_st_key_import(NULL, key_meta_data);
  test_info(TAG,"key ser %ld", key_ser);
  EXPECT_GT(key_ser, 0);
  EXPECT_EQ(hb_st_key_invalidate(key_ser),0);
  if (tmp_buf.virt_addr)
    free_hbmem(tmp_buf);
  EXPECT_EQ(hb_st_key_deinit(), 0);
}

void thread_store_read_import_00000(hb_st_key_type_test key_type_test) {
  key_serial_t key_ser;
  hb_mem_common_buf_t tmp_buf;
  hb_key_meta_data* key_meta_data;
  int use_sign = 0;
  char custom_cipher_data[4096] = {0};
  char custom_sig_data[4096] = {0};
  size_t keylen = 0;
  size_t siglen = 0;
  if (strlen(key_info_map[key_type_test].rawsig) == 0)
    use_sign = 0;
  else
    use_sign = 1;
  test_info(TAG,"read_file_data:%s", key_info_map[key_type_test].rawkey);
  keylen = read_file_data(key_info_map[key_type_test].rawkey,
                          custom_cipher_data, 4096);
  EXPECT_GT(keylen, (size_t)0);
  if (use_sign == 1) {
    test_info(TAG,"read_file_data:%s", key_info_map[key_type_test].rawsig);
    siglen = read_file_data(key_info_map[key_type_test].rawsig, custom_sig_data,
                            4096);
    EXPECT_GT(siglen, (size_t)0);
    test_info(TAG, "keysign path:%s",key_info_map[key_type_test].rawsig);
  }
  EXPECT_EQ(hb_st_key_init(NULL, NULL), 0);
  test_info(TAG, "key path:%s",key_info_map[key_type_test].rawkey);
  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + keylen + siglen);
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;

  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keylen + siglen);

  key_meta_data->version = 0xbadbeef;
  key_meta_data->key_src = 0;
  key_meta_data->export_type = 0;
  key_meta_data->key_st_type = 0b0; /*明文*/
  key_meta_data->key_type = key_info_map[key_type_test].keytype;
  key_meta_data->keysize = key_info_map[key_type_test].keysize;
  key_meta_data->keydata_len = keylen;
  memcpy(key_meta_data->payload, custom_cipher_data, keylen);
  if (use_sign == 1) {
    key_meta_data->digest_len = siglen;
    memcpy(key_meta_data->payload + keylen, custom_sig_data, siglen);
  }
  /* 导入 */
  key_ser = hb_st_key_import(NULL, key_meta_data);
  test_info(TAG,"key ser %ld", key_ser);
  EXPECT_EQ(hb_st_key_invalidate(key_ser),0);
  if (tmp_buf.virt_addr)
    free_hbmem(tmp_buf);
  EXPECT_GT(key_ser, 0);
  EXPECT_EQ(hb_st_key_deinit(), 0);
}

void thread_store_read_import_00001(hb_st_key_type_test key_type_test) {
  key_serial_t key_ser;
  hb_mem_common_buf_t tmp_buf;
  int64_t ret;
  char des[64];
  char read_buf[PAY_LOAD_LEN];
  size_t buflen = key_info_map[key_type_test].keysize;
  char* pload = key_info_map[key_type_test].newkey;
  int pload_len = strlen(pload);
  hb_key_meta_data* key_meta_data;
  /* 生成密钥 */
  hb_get_hwrng(des, sizeof(des));
  if(key_type_test == 21){
    key_ser = sm9GenkeyTest(false);
  }else{
    key_ser = hb_st_key_add("secure-key", des, pload, pload_len, -4);
  }
  EXPECT_GT(key_ser, 0);
  test_info(TAG,"add key ser %ld", key_ser);
  /* 导出密钥 */
  ret = hb_st_skey_read(key_ser, read_buf, buflen);
  EXPECT_GT(ret, 0);
  buflen = ret;
  /* 注销密钥 */
  test_info(TAG,"key invalidate");
  ret = hb_st_key_invalidate(key_ser);
  EXPECT_EQ(ret, 0);
  int keydata_len = buflen;
  EXPECT_EQ(hb_st_key_init(NULL, NULL), 0);
  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + keydata_len);
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;

  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len);
  key_meta_data->version = 0xbadbeef;
  key_meta_data->key_src = 0;
  key_meta_data->export_type = 0;
  key_meta_data->key_st_type = 0b00001; /*设备kek加密，bit0 = 1*/
  key_meta_data->key_type = key_info_map[key_type_test].keytype;
  key_meta_data->keysize = key_info_map[key_type_test].keysize;
  key_meta_data->keydata_len = keydata_len;
  key_meta_data->digest_len = 0;
  memcpy(key_meta_data->payload, read_buf, keydata_len);
  /* 导入密钥 */
  key_ser = hb_st_key_import(NULL, key_meta_data);
  test_info(TAG,"import key ser %ld", key_ser);
  EXPECT_GT(key_ser, 0);
  EXPECT_EQ(hb_st_key_invalidate(key_ser),0);
  EXPECT_EQ(hb_st_key_deinit(), 0);
  if (tmp_buf.virt_addr){
    free_hbmem(tmp_buf);
    tmp_buf.virt_addr = NULL;
  }
}


void thread_store_read_import_10000() {
  key_serial_t key_ser;
  hb_mem_common_buf_t tmp_buf;
  char* ser_pubkey_pub_path = SER_PUBKEY_PEM;
  char* ser_pubkey_pubsig_path = SER_PUBKER_SIGN;
  
  char ser_pubkey_pub_data[2048] = {0};
  char ser_pubkey_pub_sig[2048] = {0};
  size_t serpublen;
  size_t serpubsiglen;
  serpublen = read_file_data(ser_pubkey_pub_path, ser_pubkey_pub_data, 2048);
  EXPECT_GT(serpublen, (size_t)0);
  serpubsiglen =
      read_file_data(ser_pubkey_pubsig_path, ser_pubkey_pub_sig, 2048);
  EXPECT_GT(serpubsiglen, (size_t)0);

  EXPECT_EQ(hb_st_key_init(NULL, NULL), 0);

  hb_key_meta_data* key_meta_data;
  int keydata_len = serpublen;
  int dig_len = serpubsiglen;

  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + keydata_len + dig_len);
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;

  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len);
  test_info(TAG, "pem path:%s",ser_pubkey_pub_path);
  test_info(TAG, "sign path:%s",ser_pubkey_pubsig_path);
  key_meta_data->version = 0xbadbeef;
  key_meta_data->key_src = 0;
  key_meta_data->export_type = 0;
  key_meta_data->key_st_type = 0b10000; /*明文，需要一级公钥验签bit4 = 1*/
  key_meta_data->key_type = TEE_TYPE_RSA_PUBLIC_KEY;
  key_meta_data->keysize = 2048;
  key_meta_data->keydata_len = keydata_len;
  key_meta_data->digest_len = dig_len;
  memcpy(key_meta_data->payload, ser_pubkey_pub_data, keydata_len);
  memcpy(key_meta_data->payload + keydata_len, ser_pubkey_pub_sig,
         serpubsiglen);

  /* 导入公钥 */
  key_ser = hb_st_key_import(NULL, key_meta_data);
  test_info(TAG, "key id:%ld",key_ser);
  EXPECT_GT(key_ser, 0);
  //EXPECT_EQ(hb_st_key_invalidate(key_ser),0);
  EXPECT_EQ(hb_st_key_deinit(), 0);
  if (tmp_buf.virt_addr)
    free_hbmem(tmp_buf);
}

void thread_store_read_import_kek() {
  key_serial_t key_ser;
  hb_mem_common_buf_t tmp_buf;
  tmp_buf.virt_addr = NULL;
  char* custom_kek_cipher_path = KEK_CIPHER;
  char* custom_kek_sig_path = KEK_SIG;
  char custom_kek_cipher_data[4096] = {0};
  char custom_kek_sig_data[2048] = {0};
  size_t kek_cipherlen = 0;
  size_t kek_siglen = 0;
  kek_cipherlen = read_file_data(custom_kek_cipher_path, custom_kek_cipher_data, 4096);
  EXPECT_GT(kek_cipherlen, (size_t)0);
  kek_siglen = read_file_data(custom_kek_sig_path, custom_kek_sig_data, 2048);
  EXPECT_GT(kek_siglen, (size_t)0);
  EXPECT_EQ(hb_st_key_init(NULL, NULL), 0);
  hb_key_meta_data* key_meta_data;
  int keydata_len = kek_cipherlen;
  int dig_len = kek_siglen;

  tmp_buf = malloc_hbmem(sizeof(hb_key_meta_data) + keydata_len + dig_len);
  key_meta_data = (hb_key_meta_data*)tmp_buf.virt_addr;
  memset(key_meta_data, 0, sizeof(hb_key_meta_data) + keydata_len + dig_len );

  key_meta_data->version = 0xbadbeef;
  key_meta_data->key_src = 0;
  key_meta_data->export_type = 0;
  key_meta_data->key_st_type = key_st_type;//客户kek，导入客户kek密文前需要先导入
  key_meta_data->key_type = TEE_TYPE_AES;
  key_meta_data->keysize = 256;
  key_meta_data->keydata_len = keydata_len;
  key_meta_data->digest_len = dig_len;
  memcpy(key_meta_data->payload, custom_kek_cipher_data, keydata_len);
  memcpy(key_meta_data->payload + keydata_len, custom_kek_sig_data, dig_len);
  test_info(TAG, "kekciper path:%s",custom_kek_cipher_path);
  test_info(TAG, "keksig path:%s",custom_kek_sig_path);
  /* 导入公钥 */
  key_ser = hb_st_key_import(NULL, key_meta_data);
  test_info(TAG, "key id:%ld",key_ser);
  EXPECT_GT(key_ser, 0);
  if (tmp_buf.virt_addr){
    free_hbmem(tmp_buf);
    tmp_buf.virt_addr = NULL;
  }
  //EXPECT_EQ(hb_st_key_invalidate(key_ser), HBST_OK);
  EXPECT_EQ(hb_st_key_deinit(), 0);
}

