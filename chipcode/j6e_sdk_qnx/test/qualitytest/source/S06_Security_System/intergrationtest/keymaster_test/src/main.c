/*
 * Copyright (c) 2016, Linaro Limited
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 * this list of conditions and the following disclaimer in the documentation
 * and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#include <err.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <tee_client_api.h>
#include "hb_key_core.h"

typedef struct {
	unsigned int keysize;
	unsigned int keytype;
	unsigned int keyformat;
	unsigned int keycurve;
	hb_key_perm  keyperm;
	char rawpath[64];	/* 客户原生key file，填写路径 */
	char derpath[64];	/* 客户加密key，填写路径 */
	char pempath[64];	/* 客户raw签名，填写路径 */
	char savepath[64]; /* 存储路径 */
	char sym_raw[32];
	hb_key_rsa_t rsa_raw;
	hb_key_ec_t  ec_raw;
	hb_key_ed_t  ed_raw;
}hb_key_info_test;

hb_key_info_test keypair_info_map[] = {
	{
		.keysize = 128,
		.keytype = HB_KM_KEY_TYPE_AES,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.rawpath = "/userdata/hbst/aes128",
		.savepath = "/storage/secure/aes128new",
	},
	{
		.keysize = 192,
		.keytype = HB_KM_KEY_TYPE_AES,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.rawpath = "/userdata/hbst/aes192",
		.savepath = "/storage/secure/aes128new",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_AES,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.rawpath = "/userdata/hbst/aes256",
		.savepath = "/storage/secure/aes128new",
	},
	{
		.keysize = 128,
		.keytype = HB_KM_KEY_TYPE_SM4,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.rawpath = "/userdata/hbst/sm4_128",
		.savepath = "/storage/secure/sm4_128new",
	},
	{
		.keysize = 2048,
		.keytype = HB_KM_KEY_TYPE_RSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.rsa_raw = {
			.n = (uint32_t[]){0x5b677e77, 0xa7892b07, 0x38be87f3, 0x21687bf5, 0x518e0085, 0x41bebcb0, 0x16b68da7, 0x42761e2a, 0x4a0b7b65, 0xafe30e31, 0x8d84a1df, 0x927c073d, 0xb302169d, 0x7236cbb8, 0x6340786d, 0xf6f3fcc7, 0x8c180fb0, 0xff1b9b00, 0xa17bdb44, 0xb30fa996, 0x8ad8f580, 0xebce63b9, 0x2a3da6b4, 0x0318a5b0, 0x1e2e906a, 0x383aa501, 0x41bcf365, 0xa3591f6f, 0x71631197, 0xcf43a5d7, 0x3a944733, 0x4ab198e9, 0xcc65c948, 0xbc80599d, 0xd22ca750, 0x914b8f3c, 0xf44732c2, 0x2d26d2c4, 0x3a926a35, 0x217112e0, 0xea79e97e, 0xb035bc48, 0x96b1f6e9, 0xa6416464, 0xce684b1d, 0x3fcb09ec, 0xa7ad59bc, 0x907d1117, 0x28ef35c7, 0xf604adbd, 0x886b3558, 0x570194c7, 0xecdac5fd, 0xe9fb83ba, 0xea689255, 0xc9c50e0c, 0xfe4661ce, 0x410ad55b, 0x10001ceb, 0xa4ac7edc, 0x85bf7c08, 0xaa322435, 0x9c5fb8e2, 0xa8b47a8b},
			.e = (uint32_t[]){0x00010001},
			.d = (uint32_t[]){0x7381ccc1, 0x8d8168cf, 0x3b7acb38, 0xd5c87d80, 0x462eab4e, 0x89f51062, 0x6845528f, 0x6e38df01, 0xb02faa09, 0x9fce783e, 0x6323b5cd, 0x425cfb0d, 0x0ad1446a, 0x51dd6aea, 0x09849f86, 0x6ca8b58b, 0xe76fb8ff, 0xa93a0abd, 0x77dde5dd, 0xa780c558, 0x5cc6e3f2, 0x7cba03bc, 0x8762c0d0, 0x925c964c, 0x090802d8, 0x5afe7157, 0x40fe6e59, 0xf1639b99, 0x202baf31, 0xe601d901, 0xdf4414f1, 0xfaaee45b, 0x9cdacc52, 0xb7bb32cc, 0x3095a2e8, 0x52157b67, 0x374f639e, 0xbdb820cc, 0x4b286251, 0x0361085f, 0xa8a91643, 0xd73c609a, 0x18158fbd, 0x3febcbb0, 0xc88577d7, 0x7adb7a6a, 0xa9ae8878, 0x77692bbb, 0xba58fc51, 0x7aa38aa2, 0x8bd64341, 0x6969c6e1, 0x6cf35412, 0xf213a1e9, 0xc470bb41, 0xb1c13fad, 0x888dc63f, 0x601cf6b1, 0x1e7edeeb, 0xc358f752, 0x6b715cf8, 0x265f482f, 0x6f90eeee, 0x1f96d7c1},
			.p = (uint32_t[]){0xd4c29237, 0xcaf5daef, 0x83de6da8, 0x0401fb3a, 0x98ee910a, 0x201b5770, 0xd8723a3b, 0x6bc0f0a3, 0x44d805e3, 0x22bbc089, 0xc1fafd21, 0x8a1f7225, 0x45c259ff, 0x49a6261a, 0x84303c53, 0x2e9c7a2b, 0x797892bd, 0xd1753fcc, 0x5d5c713c, 0xcd79b03e, 0xde274a1d, 0x181abfd7, 0x4feadc52, 0xea94d9eb, 0x3d44d83b, 0x8d4fc797, 0x3ab81eae, 0x92f6a4b0, 0xf4167dba, 0xb7ebe70d, 0x55bdd3b9, 0xd35b30bf},
			.q = (uint32_t[]){0x4dad55c1, 0x813c1dc4, 0x5d51dda9, 0xa18cdc66, 0x832d5da7, 0xe1cf929d, 0x050a184d, 0xc5e31ec5, 0xc90238b9, 0x5e0945b9, 0xc734f7f1, 0x6194a37a, 0x07edec96, 0x27042e83, 0x239443ed, 0x00f24164, 0x948b7917, 0xa0af7bd7, 0xf48a1acc, 0x0b635e16, 0x00ba8a92, 0xe3fe9081, 0xafd001b1, 0xb2b7f4d7, 0x0939ff18, 0x3091e261, 0x9ccf55d4, 0x5e7a6307, 0xc3f88d07, 0x332d557a, 0x8f19394e, 0xcc56facd},
			.dp = (uint32_t[]){0x14d926cb, 0x5814a86c, 0xd8cb6063, 0xaa1c0b23, 0x9bb9ed50, 0x2fa3acb0, 0xb1772e5b, 0x56b03572, 0x6e073347, 0x7c01f414, 0x486c210c, 0xe24a0fc7, 0x9d7398a8, 0x1057d4ec, 0xfb1d1ebb, 0x88836f7e, 0x12d9fd45, 0xa5a0dbb7, 0x465c9fa2, 0x53e6d07e, 0x36e34487, 0x4c0e60e8, 0x241fd36d, 0xff5d73a5, 0x5d210a93, 0x7ded9828, 0xe07c2400, 0xa9e9d845, 0xc5cc7d08, 0x052bebcb, 0x034f7bc7, 0x4d30adc2},
			.dq = (uint32_t[]){0x5320afc1, 0x02bfddac, 0xf8016ac8, 0x8d013aeb, 0x4cb01527, 0xd8bc4503, 0xe9bd4c86, 0x43f19eba, 0x604e8993, 0xa16d745e, 0xcb8a7ad1, 0xb6e6307c, 0x13ac37a8, 0x83ac6ed9, 0xfc341b2c, 0x102a4a23, 0x687d64fc, 0x1284c75f, 0xe8155368, 0x566ba17e, 0x562f8734, 0x6e76d7aa, 0xba694e12, 0xdcf91949, 0x57b559d4, 0x346842e3, 0x08e86dd9, 0x1579245a, 0x77ea86ba, 0x285163e0, 0x75a02e27, 0x8d2874ff},
			.qinv = (uint32_t[]){0x0add4a06, 0x23fd3965, 0xe8166ef3, 0x23c5f68a, 0xc56def1f, 0xdf82e14b, 0x23a01c57, 0x32733705, 0x48c59fce, 0xe37da87c, 0xc6a49540, 0xc9f86d25, 0x893ec70f, 0x299aebec, 0x10b748e2, 0xb272c98e, 0x92747e86, 0xb8fbf0f4, 0x91211ea6, 0x35d15773, 0x032793b9, 0x8a585bd5, 0xc54b79c6, 0x4a480485, 0x81301c90, 0xf700c879, 0x1bb5485d, 0x9a6103f4, 0x8c8d912d, 0xc9d50b8e, 0x3e13792d, 0x8c5cc7ab},
			.size_n_in_words = 64,
			.size_e_in_words = 1,
		},
	},
	{
		.keysize = 3072,
		.keytype = HB_KM_KEY_TYPE_RSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.rsa_raw = {
		},
	},
	{
		.keysize = 4096,
		.keytype = HB_KM_KEY_TYPE_RSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.rsa_raw = {
		},
	},
	{
		.keysize = 2048,
		.keytype = HB_KM_KEY_TYPE_RSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/rsa_2048.raw",
		.savepath = "/storage/secure/rsa_2048.raw",		
	},
	{
		.keysize = 3072,
		.keytype = HB_KM_KEY_TYPE_RSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/rsa_3072.raw",
		.savepath = "/storage/secure/rsa_3072.raw",
	},
	{
		.keysize = 4096,
		.keytype = HB_KM_KEY_TYPE_RSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/rsa_4096.raw",
		.savepath = "/storage/secure/rsa_4096.raw",
	},
	{
		.keysize = 2048,
		.keytype = HB_KM_KEY_TYPE_RSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/rsa_2048.pem",
		.savepath = "/storage/secure/rsa_2048.pem",		
	},
	{
		.keysize = 3072,
		.keytype = HB_KM_KEY_TYPE_RSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/rsa_3072.pem",
		.savepath = "/storage/secure/rsa_3072.pem",
	},
	{
		.keysize = 4096,
		.keytype = HB_KM_KEY_TYPE_RSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/rsa_4096.pem",
		.savepath = "/storage/secure/rsa_4096.pem",
	},
	{
		.keysize = 2048,
		.keytype = HB_KM_KEY_TYPE_RSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/rsa_2048.der",
		.savepath = "/storage/secure/rsa_2048.der",		
	},
	{
		.keysize = 3072,
		.keytype = HB_KM_KEY_TYPE_RSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/rsa_3072.der",
		.savepath = "/storage/secure/rsa_3072.der",
	},
	{
		.keysize = 4096,
		.keytype = HB_KM_KEY_TYPE_RSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/rsa_4096.der",
		.savepath = "/storage/secure/rsa_4096.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ECDSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ec_raw = {
			.d = (uint8_t *)(uint32_t[]){},
			.x = (uint8_t *)(uint32_t[]){},
			.y = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 32,
			.size_pub_bytes = 64,
		},
	},
	{
		.keysize = 384,
		.keytype = HB_KM_KEY_TYPE_ECDSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ec_raw = {
			.d = (uint8_t *)(uint32_t[]){},
			.x = (uint8_t *)(uint32_t[]){},
			.y = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 48,
			.size_pub_bytes = 96,
		},
	},
	{
		.keysize = 521,
		.keytype = HB_KM_KEY_TYPE_ECDSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ec_raw = {
			.d = (uint8_t *)(uint32_t[]){},
			.x = (uint8_t *)(uint32_t[]){},
			.y = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 68,
			.size_pub_bytes = 136,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ECDSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/ecdsa_p256.raw",
		.savepath = "/storage/secure/ecdsa_p256.raw",		
	},
	{
		.keysize = 384,
		.keytype = HB_KM_KEY_TYPE_ECDSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/ecdsa_p384.raw",
		.savepath = "/storage/secure/ecdsa_p384.raw",
	},
	{
		.keysize = 521,
		.keytype = HB_KM_KEY_TYPE_ECDSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/ecdsa_p521.raw",
		.savepath = "/storage/secure/ecdsa_p521.raw",
	},	
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ECDSA_KEYPAIR, //ecies
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/ecdsa_p256.pem",
		.savepath = "/storage/secure/ecdsa_p256.pem",		
	},
	{
		.keysize = 384,
		.keytype = HB_KM_KEY_TYPE_ECDSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/ecdsa_p384.pem",
		.savepath = "/storage/secure/ecdsa_p384.pem",
	},
	{
		.keysize = 521,
		.keytype = HB_KM_KEY_TYPE_ECDSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/ecdsa_p521.pem",
		.savepath = "/storage/secure/ecdsa_p521.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ECDSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/ecdsa_p256.der",
		.savepath = "/storage/secure/ecdsa_p256.der",		
	},
	{
		.keysize = 384,
		.keytype = HB_KM_KEY_TYPE_ECDSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/ecdsa_p384.der",
		.savepath = "/storage/secure/ecdsa_p384.der",
	},
	{
		.keysize = 521,
		.keytype = HB_KM_KEY_TYPE_ECDSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/ecdsa_p521.der",
		.savepath = "/storage/secure/ecdsa_p521.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM2_DSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ec_raw = {
			.d = (uint8_t *)(uint32_t[]){},
			.x = (uint8_t *)(uint32_t[]){},
			.y = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 32,
			.size_pub_bytes = 68,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM2_DSA_KEYPAIR, //sm2_kep/sm2_pke
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/sm2.raw",
		.savepath = "/storage/secure/sm2.raw",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM2_DSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/sm2.pem",
		.savepath = "/storage/secure/sm2.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM2_DSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/sm2.der",
		.savepath = "/storage/secure/sm2.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED25519_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ed_raw = {
			.priv = (uint8_t *)(uint32_t[]){},
			.pub = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 32,
			.size_pub_bytes = 32,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED25519_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/ed25519.raw",
		.savepath = "/storage/secure/ed25519.raw",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED25519_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/ed25519.pem",
		.savepath = "/storage/secure/ed25519.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED25519_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/ed25519.der",
		.savepath = "/storage/secure/ed25519.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X25519_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ed_raw = {
			.priv = (uint8_t *)(uint32_t[]){},
			.pub = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 32,
			.size_pub_bytes = 32,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X25519_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/x25519.raw",
		.savepath = "/storage/secure/x25519.raw",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X25519_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/x25519.pem",
		.savepath = "/storage/secure/x25519.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X25519_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/x25519.der",
		.savepath = "/storage/secure/x25519.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED448_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ed_raw = {
			.priv = (uint8_t *)(uint32_t[]){},
			.pub = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 57,
			.size_pub_bytes = 57,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED448_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/ed448.raw",
		.savepath = "/storage/secure/ed448.raw",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED448_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/ed448.pem",
		.savepath = "/storage/secure/ed448.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED448_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/ed448.der",
		.savepath = "/storage/secure/ed448.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X448_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ed_raw = {
			.priv = (uint8_t *)(uint32_t[]){},
			.pub = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 56,
			.size_pub_bytes = 56,
		},
	},	
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X448_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/x448.raw",
		.savepath = "/storage/secure/x448.raw",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X448_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/x448.pem",
		.savepath = "/storage/secure/x448.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X448_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/x448.der",
		.savepath = "/storage/secure/x448.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_DSA_KEYPAIR, //sign
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ed_raw = {
			.priv = (uint8_t *)(uint32_t[]){},
			.pub = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 32,
			.size_pub_bytes = 128,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_DSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/sm9_sign.raw",
		.savepath = "/storage/secure/sm9_sign.raw",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_DSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/sm9_sign.pem",
		.savepath = "/storage/secure/sm9_sign.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_DSA_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/sm9_sign.der",
		.savepath = "/storage/secure/sm9_sign.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_PKE_KEYPAIR, //encrypt/ exc sm9_kep
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ed_raw = {
			.priv = (uint8_t *)(uint32_t[]){},
			.pub = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 32,
			.size_pub_bytes = 64,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_PKE_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/sm9_enc.raw",
		.savepath = "/storage/secure/sm9_enc.raw",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_PKE_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/sm9_enc.pem",
		.savepath = "/storage/secure/sm9_enc.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_PKE_KEYPAIR,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/sm9_enc.der",
		.savepath = "/storage/secure/sm9_enc.der",
	},
};

hb_key_info_test keypub_info_map[] = {
	{
		.keysize = 2048,
		.keytype = HB_KM_KEY_TYPE_RSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.rsa_raw = {
			.n = (uint32_t[]){0x5b677e77, 0xa7892b07, 0x38be87f3, 0x21687bf5, 0x518e0085, 0x41bebcb0, 0x16b68da7, 0x42761e2a, 0x4a0b7b65, 0xafe30e31, 0x8d84a1df, 0x927c073d, 0xb302169d, 0x7236cbb8, 0x6340786d, 0xf6f3fcc7, 0x8c180fb0, 0xff1b9b00, 0xa17bdb44, 0xb30fa996, 0x8ad8f580, 0xebce63b9, 0x2a3da6b4, 0x0318a5b0, 0x1e2e906a, 0x383aa501, 0x41bcf365, 0xa3591f6f, 0x71631197, 0xcf43a5d7, 0x3a944733, 0x4ab198e9, 0xcc65c948, 0xbc80599d, 0xd22ca750, 0x914b8f3c, 0xf44732c2, 0x2d26d2c4, 0x3a926a35, 0x217112e0, 0xea79e97e, 0xb035bc48, 0x96b1f6e9, 0xa6416464, 0xce684b1d, 0x3fcb09ec, 0xa7ad59bc, 0x907d1117, 0x28ef35c7, 0xf604adbd, 0x886b3558, 0x570194c7, 0xecdac5fd, 0xe9fb83ba, 0xea689255, 0xc9c50e0c, 0xfe4661ce, 0x410ad55b, 0x10001ceb, 0xa4ac7edc, 0x85bf7c08, 0xaa322435, 0x9c5fb8e2, 0xa8b47a8b},
			.e = (uint32_t[]){0x00010001},
			.size_n_in_words = 64,
			.size_e_in_words = 1,
		},
	},
	{
		.keysize = 3072,
		.keytype = HB_KM_KEY_TYPE_RSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.rsa_raw = {
		},
	},
	{
		.keysize = 4096,
		.keytype = HB_KM_KEY_TYPE_RSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.rsa_raw = {
		},
	},
	{
		.keysize = 2048,
		.keytype = HB_KM_KEY_TYPE_RSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/rsa_pub_2048.raw",
		.savepath = "/storage/secure/rsa_pub_2048.raw",		
	},
	{
		.keysize = 3072,
		.keytype = HB_KM_KEY_TYPE_RSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/rsa_pub_3072.raw",
		.savepath = "/storage/secure/rsa_pub_3072.raw",
	},
	{
		.keysize = 4096,
		.keytype = HB_KM_KEY_TYPE_RSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/rsa_pub_4096.raw",
		.savepath = "/storage/secure/rsa_pub_4096.raw",
	},
	{
		.keysize = 2048,
		.keytype = HB_KM_KEY_TYPE_RSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/rsa_pub_2048.pem",
		.savepath = "/storage/secure/rsa_pub_2048.pem",		
	},
	{
		.keysize = 3072,
		.keytype = HB_KM_KEY_TYPE_RSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/rsa_pub_3072.pem",
		.savepath = "/storage/secure/rsa_pub_3072.pem",
	},
	{
		.keysize = 4096,
		.keytype = HB_KM_KEY_TYPE_RSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/rsa_pub_4096.pem",
		.savepath = "/storage/secure/rsa_pub_4096.pem",
	},
	{
		.keysize = 2048,
		.keytype = HB_KM_KEY_TYPE_RSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/rsa_pub_2048.der",
		.savepath = "/storage/secure/rsa_pub_2048.der",		
	},
	{
		.keysize = 3072,
		.keytype = HB_KM_KEY_TYPE_RSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/rsa_pub_3072.der",
		.savepath = "/storage/secure/rsa_pub_3072.der",
	},
	{
		.keysize = 4096,
		.keytype = HB_KM_KEY_TYPE_RSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/rsa_pub_4096.der",
		.savepath = "/storage/secure/rsa_pub_4096.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ECDSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ec_raw = {
			.d = (uint8_t *)(uint32_t[]){},
			.x = (uint8_t *)(uint32_t[]){},
			.y = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 32,
			.size_pub_bytes = 64,
		},
	},
	{
		.keysize = 384,
		.keytype = HB_KM_KEY_TYPE_ECDSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ec_raw = {
			.d = (uint8_t *)(uint32_t[]){},
			.x = (uint8_t *)(uint32_t[]){},
			.y = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 48,
			.size_pub_bytes = 96,
		},
	},
	{
		.keysize = 521,
		.keytype = HB_KM_KEY_TYPE_ECDSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ec_raw = {
			.d = (uint8_t *)(uint32_t[]){},
			.x = (uint8_t *)(uint32_t[]){},
			.y = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 68,
			.size_pub_bytes = 136,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ECDSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/ecdsa_pub_p256.raw",
		.savepath = "/storage/secure/ecdsa_pub_p256.raw",		
	},
	{
		.keysize = 384,
		.keytype = HB_KM_KEY_TYPE_ECDSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/ecdsa_pub_p384.raw",
		.savepath = "/storage/secure/ecdsa_pub_p384.raw",
	},
	{
		.keysize = 521,
		.keytype = HB_KM_KEY_TYPE_ECDSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/ecdsa_pub_p521.raw",
		.savepath = "/storage/secure/ecdsa_pub_p521.raw",
	},	
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ECDSA_PUBKEY, //ecies
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/ecdsa_pub_p256.pem",
		.savepath = "/storage/secure/ecdsa_pub_p256.pem",		
	},
	{
		.keysize = 384,
		.keytype = HB_KM_KEY_TYPE_ECDSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/ecdsa_pub_p384.pem",
		.savepath = "/storage/secure/ecdsa_pub_p384.pem",
	},
	{
		.keysize = 521,
		.keytype = HB_KM_KEY_TYPE_ECDSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/ecdsa_pub_p521.pem",
		.savepath = "/storage/secure/ecdsa_pub_p521.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ECDSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/ecdsa_pub_p256.der",
		.savepath = "/storage/secure/ecdsa_pub_p256.der",		
	},
	{
		.keysize = 384,
		.keytype = HB_KM_KEY_TYPE_ECDSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/ecdsa_pub_p384.der",
		.savepath = "/storage/secure/ecdsa_pub_p384.der",
	},
	{
		.keysize = 521,
		.keytype = HB_KM_KEY_TYPE_ECDSA_PUBKEY,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/ecdsa_pub_p521.der",
		.savepath = "/storage/secure/ecdsa_pub_p521.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM2_DSA_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ec_raw = {
			.d = (uint8_t *)(uint32_t[]){},
			.x = (uint8_t *)(uint32_t[]){},
			.y = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 32,
			.size_pub_bytes = 68,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM2_DSA_PUBLIC_KEY, //sm2_kep/sm2_pke
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/sm2_pub.raw",
		.savepath = "/storage/secure/sm2_pub.raw",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM2_DSA_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/sm2_pub.pem",
		.savepath = "/storage/secure/sm2_pub.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM2_DSA_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/sm2_pub.der",
		.savepath = "/storage/secure/sm2_pub.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED25519_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ed_raw = {
			.priv = (uint8_t *)(uint32_t[]){},
			.pub = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 32,
			.size_pub_bytes = 32,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED25519_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/ed25519_pub.raw",
		.savepath = "/storage/secure/ed25519_pub.raw",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED25519_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/ed25519_pub.pem",
		.savepath = "/storage/secure/ed25519_pub.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED25519_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/ed25519_pub.der",
		.savepath = "/storage/secure/ed25519_pub.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X25519_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ed_raw = {
			.priv = (uint8_t *)(uint32_t[]){},
			.pub = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 32,
			.size_pub_bytes = 32,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X25519_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/x25519_pub.raw",
		.savepath = "/storage/secure/x25519_pub.raw",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X25519_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/x25519_pub.pem",
		.savepath = "/storage/secure/x25519_pub.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X25519_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/x25519_pub.der",
		.savepath = "/storage/secure/x25519_pub.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED448_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ed_raw = {
			.priv = (uint8_t *)(uint32_t[]){},
			.pub = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 57,
			.size_pub_bytes = 57,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED448_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/ed448_pub.raw",
		.savepath = "/storage/secure/ed448_pub.raw",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED448_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/ed448_pub.pem",
		.savepath = "/storage/secure/ed448_pub.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_ED448_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/ed448_pub.der",
		.savepath = "/storage/secure/ed448_pub.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X448_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ed_raw = {
			.priv = (uint8_t *)(uint32_t[]){},
			.pub = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 56,
			.size_pub_bytes = 56,
		},
	},	
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X448_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/x448_pub.raw",
		.savepath = "/storage/secure/x448_pub.raw",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X448_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/x448_pub.pem",
		.savepath = "/storage/secure/x448_pub.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_X448_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/x448_pub.der",
		.savepath = "/storage/secure/x448_pub.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_DSA_PUBLIC_KEY, //sign
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ed_raw = {
			.priv = (uint8_t *)(uint32_t[]){},
			.pub = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 32,
			.size_pub_bytes = 128,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_DSA_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/sm9_pub_sign.raw",
		.savepath = "/storage/secure/sm9_pub_sign.raw",
	},	
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_DSA_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/sm9_pub_sign.pem",
		.savepath = "/storage/secure/sm9_pub_sign.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_DSA_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/sm9_pub_sign.der",
		.savepath = "/storage/secure/sm9_pub_sign.der",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_PKE_PUBLIC_KEY, //encrypt/ exc sm9_kep
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.ed_raw = {
			.priv = (uint8_t *)(uint32_t[]){},
			.pub = (uint8_t *)(uint32_t[]){},
			.size_priv_bytes = 32,
			.size_pub_bytes = 64,
		},
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_PKE_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_RAW,
		.pempath = "/userdata/hbst/sm9_pub_enc.raw",
		.savepath = "/storage/secure/sm9_pub_enc.raw",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_PKE_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_PEM,
		.pempath = "/userdata/hbst/sm9_pub_enc.pem",
		.savepath = "/storage/secure/sm9_pub_enc.pem",
	},
	{
		.keysize = 256,
		.keytype = HB_KM_KEY_TYPE_SM9_PKE_PUBLIC_KEY,
		.keyformat = HB_KEY_ENC_TYPE_DER,
		.pempath = "/userdata/hbst/sm9_pub_enc.der",
		.savepath = "/storage/secure/sm9_pub_enc.der",
	},
};

#define MAX_KEY_PUB_INFO_ITEMS (sizeof(keypub_info_map)/sizeof(keypub_info_map[0]))
#define MAX_KEY_PAIR_INFO_ITEMS (sizeof(keypair_info_map)/sizeof(keypair_info_map[0]))

TEEC_Result hb_km_key_get_desc(uint32_t key_type, uint32_t key_bit_len, char *desc)
{
	TEEC_Result res = TEEC_SUCCESS;

	switch (key_type) {
		case HB_KM_KEY_TYPE_AES:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "aes_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}
		case HB_KM_KEY_TYPE_SM4:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "sm4_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}
		case HB_KM_KEY_TYPE_HMAC_SHA1:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "HMAC_SHA1_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}
		case HB_KM_KEY_TYPE_HMAC_SHA256:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "HMAC_SHA256_%x_%d_%d", key_type,key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}
		case HB_KM_KEY_TYPE_HMAC_SHA512:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "HMAC_SHA512_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}
		case HB_KM_KEY_TYPE_GENERIC_SECRET:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "Gsecret_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}
		case HB_KM_KEY_TYPE_RSA_KEYPAIR:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "RSA_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}	
        case HB_KM_KEY_TYPE_ECDSA_KEYPAIR:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "ECDSA_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}		
		case HB_KM_KEY_TYPE_ECDH_KEYPAIR:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "ECDH_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		} 
		case HB_KM_KEY_TYPE_SM2_DSA_KEYPAIR:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "SM2DSA_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}
		case HB_KM_KEY_TYPE_SM2_PKE_KEYPAIR:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "SM2PKE_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}
		case HB_KM_KEY_TYPE_SM2_KEP_KEYPAIR:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "SM2KEP_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}
		case HB_KM_KEY_TYPE_ED25519_KEYPAIR:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "ED25519_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}
		case HB_KM_KEY_TYPE_X25519_KEYPAIR:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "X25519_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}
		case HB_KM_KEY_TYPE_X448_KEYPAIR:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "X448_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}
		case HB_KM_KEY_TYPE_ED448_KEYPAIR:
		{
			res = snprintf(desc, HB_MAX_PATH_LEN, "ED448_%x_%d_%d", key_type, key_bit_len,getpid());
			if (res >= HB_MAX_PATH_LEN)
				return TEEC_ERROR_GENERIC;
			break;
		}
		default:
			return 1;
	}

    return res;
}

key_serial_t hb_km_key_add_test(uint32_t key_type, uint32_t key_bit_len, 
							 uint32_t key_curve, hb_key_perm *perm,
							 char *key_name, uint32_t key_format)
{
	key_serial_t key_id = 0;

	switch (key_type) {
		case HB_KM_KEY_TYPE_AES:
		case HB_KM_KEY_TYPE_SM4:
		case HB_KM_KEY_TYPE_HMAC_SHA1:
		case HB_KM_KEY_TYPE_HMAC_SHA256:
		case HB_KM_KEY_TYPE_HMAC_SHA512:
		case HB_KM_KEY_TYPE_GENERIC_SECRET:
        {
			key_id = hb_km_key_add_skcipher(key_type,key_bit_len,key_curve,perm,key_name,key_format);
			if (key_id == HB_INVALID_KEY_ID) {
				printf("%s_%d\n",__func__,__LINE__);
				return key_id;
			}
			break;
        }
		case HB_KM_KEY_TYPE_RSA_KEYPAIR:
        case HB_KM_KEY_TYPE_ECDSA_KEYPAIR:
		case HB_KM_KEY_TYPE_ECDH_KEYPAIR:
        case HB_KM_KEY_TYPE_SM2_DSA_KEYPAIR:
		case HB_KM_KEY_TYPE_SM2_PKE_KEYPAIR:
		case HB_KM_KEY_TYPE_SM2_KEP_KEYPAIR:
		case HB_KM_KEY_TYPE_ED25519_KEYPAIR:
		case HB_KM_KEY_TYPE_X25519_KEYPAIR:
		case HB_KM_KEY_TYPE_X448_KEYPAIR:
		case HB_KM_KEY_TYPE_ED448_KEYPAIR:
		case HB_KM_KEY_TYPE_SM9_DSA_KEYPAIR:
		case HB_KM_KEY_TYPE_SM9_KEP_KEYPAIR:
		case HB_KM_KEY_TYPE_SM9_PKE_KEYPAIR:
		case HB_KM_KEY_TYPE_SM9_TEM_KEP_KEYPAIR:
		{
			key_id = hb_km_key_add_akcipher(key_type,key_bit_len,key_curve,perm,key_name,key_format);
			if (key_id == HB_INVALID_KEY_ID) {
				printf("%s_%d\n",__func__,__LINE__);
				return key_id;
			}
			break;
        }

		default:
			printf("%s: unknow key type\n", __func__);
			return 1;
	}

    return key_id;
}
TEEC_Result hb_km_key_read_test(key_serial_t key_id, uint32_t key_format, uint32_t key_public)
{
	uint8_t *out_buf;
	uint32_t out_len = HSM_KEY_SIZEW_MAX * 4 * 2;
	TEEC_Result res = TEEC_SUCCESS;
	// struct key_header_t *key_head = NULL;

	out_buf = (uint8_t *)malloc(out_len);
	printf("------------------out_len %d\n", out_len);

	res = hb_km_key_read_data(key_id, key_format, out_buf, &out_len, key_public);
	if(res == TEEC_SUCCESS){
		if(key_public){
			hb_km_dump_key_head(out_buf);
		}
		hb_km_dump_addr("keydata",out_buf,out_len);
		for (int i = 0; i < out_len; ++i) {
			printf("%x ", out_buf[i]);
		}
		printf("\n");
	}

	free(out_buf);

    return res;
}

TEEC_Result hb_km_key_add_revoke_test_all(void)
{
	uint32_t i = 0;
	uint32_t key_type;
	uint32_t key_bit_len;
	uint32_t key_curve;
	char *key_name = NULL;
	uint32_t key_format;
	key_serial_t key_id;
	TEEC_Result res = 0;
	char key_desc[HB_MAX_PATH_LEN];

	for(i = 0; i < MAX_KEY_PAIR_INFO_ITEMS; i++)
	{
		key_type = keypair_info_map[i].keytype;
		key_bit_len = keypair_info_map[i].keysize;
		key_format = keypair_info_map[i].keyformat;
		key_curve = keypair_info_map[i].keycurve;
		
		if(!keypair_info_map[i].keyperm.key_flags)
		{
			keypair_info_map[i].keyperm.key_flags = HB_KF_USAGE_MASK;
		}
		hb_km_key_get_desc(key_type, key_bit_len,key_desc);
		key_id = hb_km_key_add_test(key_type, key_bit_len, 
							key_curve, &keypair_info_map[i].keyperm,
							key_name,  key_format);
		if (key_id == HB_INVALID_KEY_ID) {
			printf("%s:generate key(%x,%d) fail\n",__func__,key_type,key_bit_len);
			return key_id;
		}

		printf("%s:generate key(%s) success\n",__func__,key_desc);
		res = hb_km_key_revoke(key_id);
		if(res == HB_INVALID_KEY_ID)
		{
			printf("%s:fail\n",__func__);
			return HB_KEY_ERR;
		}
		printf("%s:delete key(%s;0x%lx) success\n",__func__,key_desc,key_id);
	}

	for(i = 0; i < MAX_KEY_PUB_INFO_ITEMS; i++)
	{
		key_type = keypub_info_map[i].keytype;
		key_bit_len = keypub_info_map[i].keysize;
		key_format = keypub_info_map[i].keyformat;
		key_curve = keypub_info_map[i].keycurve;
		
		if(!keypub_info_map[i].keyperm.key_flags)
		{
			keypub_info_map[i].keyperm.key_flags = HB_KF_USAGE_MASK;
		}
		hb_km_key_get_desc(key_type, key_bit_len,key_desc);
		key_id = hb_km_key_add_test(key_type, key_bit_len,
							key_curve, &keypub_info_map[i].keyperm,
							key_name,  key_format);
		if (key_id == HB_INVALID_KEY_ID) {
			printf("%s:generate key(%x,%d) fail\n",__func__,key_type,key_bit_len);
			return key_id;
		}

		printf("%s:generate key(%s) success\n",__func__,key_desc);
		res = hb_km_key_revoke(key_id);
		if(res == HB_INVALID_KEY_ID)
		{
			printf("%s:fail\n",__func__);
			return HB_KEY_ERR;
		}
		printf("%s:delete key(%s;0x%lx) success\n",__func__,key_desc,key_id);
	}
	return 0;
}
TEEC_Result hb_km_key_read_write_test_all(void)
{
	uint32_t i = 0;
	uint32_t key_type;
	uint32_t key_bit_len;
	uint32_t key_curve;
	char *key_name = NULL;
	uint32_t key_format;
	key_serial_t key_id;
	char key_desc[HB_MAX_PATH_LEN];
	uint8_t *out_buf;
	uint32_t out_len = HSM_KEY_SIZEW_MAX*4;
	char *file_path = NULL;
	TEEC_Result res = TEEC_SUCCESS;

	out_buf = (uint8_t *)malloc(out_len);
	for(i = 0; i < MAX_KEY_PAIR_INFO_ITEMS; i++)
	{
		key_type = keypair_info_map[i].keytype;
		key_bit_len = keypair_info_map[i].keysize;
		key_format = keypair_info_map[i].keyformat;
		key_curve = keypair_info_map[i].keycurve;

		hb_km_key_get_desc(key_type, key_bit_len,key_desc);

		if(!keypair_info_map[i].keyperm.key_flags)
		{
			keypair_info_map[i].keyperm.key_flags = HB_KF_USAGE_MASK;
		}

		if(access(keypair_info_map[i].derpath, F_OK)==0)
		{
			file_path = keypair_info_map[i].rawpath;
		} else if(access(keypair_info_map[i].pempath, F_OK)==0){
			file_path = keypair_info_map[i].pempath;
		} else if(access(keypair_info_map[i].derpath, F_OK)==0){
			file_path = keypair_info_map[i].derpath;
		} else{
			free(out_buf);
			return HB_KEY_ERR;
		}

		key_id = hb_km_key_import_plain(key_type, 
								key_bit_len, key_curve, (uint8_t *)file_path,
								&keypair_info_map[i].keyperm, key_desc, key_format);
		if(key_id == HB_INVALID_KEY_ID)
		{
			printf("%s:fail\n",__func__);
			free(out_buf);
			return HB_KEY_ERR;
		}

		printf("%s:generate key(%s) success\n",__func__,key_desc);

		res = hb_km_key_getinfo(key_id);
		if(res)
		{
			printf("%s:fail\n",__func__);
		}

		res = hb_km_key_read_data(key_id, key_format, out_buf, &out_len, 1);
		if(res == TEEC_SUCCESS) {
			strncat(key_desc, "_pub", HB_MAX_PATH_LEN - strlen(key_desc) - 1);
			hb_km_dump_key_head(out_buf);
			hb_km_dump_addr(key_desc, out_buf, out_len);
		}

		res = hb_km_key_read_data(key_id, key_format, out_buf, &out_len, 0);
		if(res == TEEC_SUCCESS) {
			strncat(key_desc, "_pub", HB_MAX_PATH_LEN - strlen(key_desc) - 1);
			hb_km_dump_key_head(out_buf);
			hb_km_dump_addr(key_desc, out_buf, out_len);
		}

		if(access(keypair_info_map[i].derpath, F_OK)==0)
		{
			file_path = keypair_info_map[i].rawpath;
		} else if(access(keypair_info_map[i].pempath, F_OK)==0){
			file_path = keypair_info_map[i].pempath;
		} else if(access(keypair_info_map[i].derpath, F_OK)==0){
			file_path = keypair_info_map[i].derpath;
		} else{
			free(out_buf);
			return HB_KEY_ERR;
		}
		res = hb_km_key_update_plain(key_id, key_type, key_bit_len, key_curve,(uint8_t *)file_path,key_format);
		if(res)
		{
			printf("%s:fail\n",__func__);
			free(out_buf);
			return HB_KEY_ERR;
		}

		res = hb_km_key_read_data(key_id, key_format, out_buf, &out_len, 1);
		if(res == TEEC_SUCCESS) {
			strncat(key_desc, "_pub", HB_MAX_PATH_LEN - strlen(key_desc) - 1);
			hb_km_dump_key_head(out_buf);
			hb_km_dump_addr(key_desc, out_buf, out_len);
		}

		res = hb_km_key_read_data(key_id, key_format, out_buf, &out_len, 0);
		if(res == TEEC_SUCCESS) {
			strncat(key_desc, "_pub", HB_MAX_PATH_LEN - strlen(key_desc) - 1);
			hb_km_dump_key_head(out_buf);
			hb_km_dump_addr(key_desc, out_buf, out_len);
		}
		res = hb_km_key_revoke(key_id);
		if(res == HB_INVALID_KEY_ID)
		{
			printf("%s:fail\n",__func__);
			goto exit;
		}
		printf("%s:delete key(%s;0x%lx) success\n",__func__,key_desc,key_id);
	}

	for(i = 0; i < MAX_KEY_PUB_INFO_ITEMS; i++)
	{
		key_type = keypub_info_map[i].keytype;
		key_bit_len = keypub_info_map[i].keysize;
		key_format = keypub_info_map[i].keyformat;
		key_curve = keypub_info_map[i].keycurve;

		if(!keypub_info_map[i].keyperm.key_flags)
		{
			keypub_info_map[i].keyperm.key_flags = HB_KF_USAGE_MASK;
		}
		hb_km_key_get_desc(key_type, key_bit_len,key_desc);
		key_id = hb_km_key_add_test(key_type, key_bit_len,
							key_curve, &keypub_info_map[i].keyperm,
							key_name,  key_format);
		if (key_id == HB_INVALID_KEY_ID) {
			printf("%s:generate key(%x,%d) fail\n",__func__,key_type,key_bit_len);
			goto exit;
		}

		res = hb_km_key_getinfo(key_id);
		if(res)
		{
			printf("%s:fail\n",__func__);
		}

		res = hb_km_key_read_data(key_id, key_format, out_buf, &out_len, 1);
		if(res == TEEC_SUCCESS) {
			strncat(key_desc, "_pub", HB_MAX_PATH_LEN - strlen(key_desc) - 1);
			hb_km_dump_key_head(out_buf);
			hb_km_dump_addr(key_desc, out_buf, out_len);
		}

		res = hb_km_key_read_data(key_id, key_format, out_buf, &out_len, 0);
		if(res == TEEC_SUCCESS) {
			strncat(key_desc, "_pub", HB_MAX_PATH_LEN - strlen(key_desc) - 1);
			hb_km_dump_key_head(out_buf);
			hb_km_dump_addr(key_desc, out_buf, out_len);
		}

		printf("%s:generate key(%s) success\n",__func__,key_desc);
		res = hb_km_key_revoke(key_id);
		if(res == HB_INVALID_KEY_ID)
		{
			printf("%s:fail\n",__func__);
			goto exit;
		}
		printf("%s:delete key(%s;0x%lx) success\n",__func__,key_desc,key_id);
	}

exit:
	free(out_buf);
	return 0;
}

int hb_km_key_add_test_main(int argc, char *argv[])
{
	uint32_t key_type = 0;
	uint32_t key_bit_len = 0;
	uint32_t key_curve = 0;
	hb_key_perm perm = {0};
	char *key_name = NULL;
	uint32_t key_format = 0;
	key_serial_t key_id;

	if(argc > 2)
		key_type = strtoul(argv[2],0,0);
	if(argc > 3)
		key_bit_len = strtoul(argv[3],0,0);
	if(argc > 4)
		key_curve = strtoul(argv[4],0,0);
	if(argc > 5)
		key_format = strtoul(argv[5],0,0);	
	if(argc > 6)
		perm.key_usage = strtoul(argv[6],0,0);
	if(argc > 7)
		perm.key_flags = strtoul(argv[7],0,0);
	if(!perm.key_flags)
	{
		perm.key_flags = HB_KF_USAGE_MASK;
	}
	if(argc > 8)
		key_name = argv[8];

	key_id = hb_km_key_add_test(key_type, key_bit_len, key_curve, &perm, key_name, key_format);
	if(key_id == HB_INVALID_KEY_ID)
	{
		printf("%s:fail\n",__func__);
		return HB_KEY_ERR;
	}
	return 0;
}

int hb_km_key_revoke_test_main(int argc, char *argv[])
{
	key_serial_t key_id = 0;
	TEEC_Result res;

	if(argc > 2)
		key_id = strtoul(argv[2],0,0);

	if (strncmp(argv[2], "all", 3) == 0)
	{
		hb_km_clear_all_key(0,0);
		return 0;
	}

	res = hb_km_key_revoke(key_id);
	if(res)
	{
		printf("%s:fail\n",__func__);
		return HB_KEY_ERR;
	}
	return 0;
}

int hb_km_key_get_info_main(int argc, char *argv[])
{
	key_serial_t key_id = 0;
	TEEC_Result res;

	if(argc > 2)
		key_id = strtoul(argv[2], 0, 0);

	res = hb_km_key_getinfo(key_id);
	if(res)
	{
		printf("%s:fail\n",__func__);
		return HB_KEY_ERR;
	}
	return 0;
}

int hb_km_key_read_test_main(int argc, char *argv[])
{
	uint32_t key_format = 0;
	uint32_t key_public = 0;
	key_serial_t key_id = 0;
	TEEC_Result res;

	if(argc > 2)
		key_id = strtoul(argv[2],0,0);
	if(argc > 3)
		key_format = strtoul(argv[3],0,0);
	if(argc > 4)
		key_public = strtoul(argv[4],0,0);

	res = hb_km_key_read_test(key_id ,key_format,key_public);
	if(res)
	{
		printf("%s:fail\n",__func__);
		return HB_KEY_ERR;
	}
	return 0;
}

int hb_km_key_import_test_main(int argc, char *argv[])
{
	uint32_t key_type = 0;
	uint32_t key_bit_len = 0;
	uint32_t key_curve = 0;
	hb_key_perm perm = {0};
	char *key_name = NULL;
	char *key_data = NULL;
	uint32_t key_format  = 0;
	key_serial_t key_id;
	int ret = 0;

	if(argc > 2)
		key_type = strtoul(argv[2],0,0);
	if(argc > 3)
		key_bit_len = strtoul(argv[3],0,0);
	if(argc > 4)
		key_curve = strtoul(argv[4],0,0);
	if(argc > 5)
		key_format = strtoul(argv[5],0,0);	
	if(argc > 6)
		perm.key_usage = strtoul(argv[6],0,0);
	if(argc > 7)
		perm.key_flags = strtoul(argv[7],0,0);

	if(!perm.key_flags)
	{
		perm.key_flags = HB_KF_USAGE_MASK;
	}
	if(argc > 8)
		key_name = argv[8];
	if(argc > 9)
		key_data = argv[9];

	if (NULL == key_data) {
		ret = HB_KEY_ERR;
		goto exit;
	}
	key_id = hb_km_key_import_plain(key_type, key_bit_len, key_curve,(uint8_t *)key_data, &perm, key_name, key_format);
	if(key_id == HB_INVALID_KEY_ID)
	{
		printf("%s:fail\n",__func__);
		ret = HB_KEY_ERR;
		goto exit;
	}
exit:
	return ret;
}
int hb_km_key_update_test_main(int argc, char *argv[])
{
	key_serial_t key_id = 0;
	uint32_t key_type = 0;
	uint32_t key_bit_len = 0;
	uint32_t key_curve = 0;
	char *key_data = NULL;
	uint32_t key_format = 0;
	TEEC_Result res = TEEC_SUCCESS;
	int ret = 0;

	if(argc > 2)
		key_id = strtoul(argv[2],0,0);
	if(argc > 3)
		key_type = strtoul(argv[3],0,0);
	if(argc > 4)
		key_bit_len = strtoul(argv[4],0,0);
	if(argc > 5)
		key_curve = strtoul(argv[5],0,0);
	if(argc > 6)
		key_format = strtoul(argv[6],0,0);
	if(argc > 7)
		key_data = argv[7];

	if (NULL == key_data) {
		ret = HB_KEY_ERR;
		goto exit;
	}

	res = hb_km_key_update_plain(key_id, key_type, key_bit_len, key_curve,(uint8_t *)key_data,key_format);
	if(res)
	{
		printf("%s:fail\n",__func__);
		ret = HB_KEY_ERR;
	}
exit:
	return ret;
}

int hb_km_key_derive_test_main(int argc, char *argv[])
{
	key_serial_t key_id = 0;
	uint32_t iter_times = 0;

	if (strncmp(argv[2], "fde", 6) == 0)
	{
		if(argc > 3)
			iter_times = strtoul(argv[3],0,0);
		key_id = hb_km_key_derive_fde(iter_times);
		return key_id;
	}
	if (strncmp(argv[2], "pbkdf", 6) == 0)
	{
		if(argc > 3)
			key_id = strtoul(argv[3],0,0);
		if(argc > 4)
			iter_times = strtoul(argv[4],0,0);
		key_id = hb_km_key_derive_keyid(HB_KDF_ALGO_PBKDF2HMAC, key_id, iter_times);
		return key_id;
	}
	if (strncmp(argv[2], "ansx963", 7) == 0)
	{
		if(argc > 3)
			key_id = strtoul(argv[3],0,0);
		if(argc > 4)
			iter_times = strtoul(argv[4],0,0);
		key_id = hb_km_key_derive_keyid(HB_KDF_ALGO_ANS_X963,key_id, iter_times);
		return key_id;
	}

	return 0;
}

int hb_km_key_search_test_main(int argc, char *argv[])
{
	key_serial_t key_id;
	char *key_name = NULL;

	if(argc > 2)
		key_name = argv[2];

	printf("argc %d, key_name %x\n", argc, (unsigned int)key_name);
	key_id = hb_km_key_searchkey(key_name);
	if(key_id < 0)
	{
		printf("%s:fail\n",__func__);
		return HB_KEY_ERR;
	}
	return 0;
}

void hb_km_test_usage(void)
{
	printf("hb_km_test all !\n");
	printf("hb_km_test add     keytype keybitlen key_curve key_format key_usage key_flags key_name!\n");
	//HB_KM_KEY_TYPE_AES HB_KEY_ENC_TYPE_RAW(3) HB_KEY_USAGE_GENERAL(0) 0 aes_key_1
	printf("example:hb_km_test add 0xA0000010 256 0 3 0 0 aes_key_1!\n");
	printf("hb_km_test del     key_id!\n");
	printf("hb_km_test getinfo key_id!\n");
	printf("hb_km_test read    key_id key_format is_public!\n");	
	printf("example:hb_km_test read    key_id 3!\n");
	printf("hb_km_test import  keytype keybitlen key_curve key_format key_usage key_flags key_name keypath!\n");
	printf("hb_km_test update  keyid keytype keybitlen key_curve key_format keypath!\n");
	printf("hb_km_test derive  fde iterations!\n");
	printf("hb_km_test derive  pbkdf   key_id iterations!\n");
	printf("hb_km_test derive  ansx963 key_id iterations!\n");
}

int main(int argc, char *argv[])
{
	TEEC_Result res  = 0;

	if(argc==1)
	{
		sleep(3);
		printf("agrc=1\n");
		hb_km_test_usage();
		res = 1;
		sleep(3);
		goto _exit;
	}

	if (strncmp(argv[1], "add", 3) == 0)
	{
		if(argc < 8)
		{
			printf("fail:agrc=%d\n",argc);
			hb_km_test_usage();
			res = 1;
			goto _exit;
		}
		res = hb_km_key_add_test_main(argc, argv);
		if(res != 0)
		{
			goto _exit;
		}
	}
	else if (strncmp(argv[1], "del", 3) == 0)
	{
		if(argc < 3)
		{
			printf("fail:agrc=%d\n",argc);
			hb_km_test_usage();
			res = 1;
			goto _exit;
		}
		res = hb_km_key_revoke_test_main(argc, argv);
		if(res != 0)
		{
			goto _exit;
		}
	}
	else if (strncmp(argv[1], "getinfo", 7) == 0)
	{
		if(argc < 3)
		{
			printf("fail:agrc=%d\n",argc);
			hb_km_test_usage();
			res = 1;
			goto _exit;
		}
		res = hb_km_key_get_info_main(argc, argv);
		if(res != 0)
		{
			goto _exit;
		}
	}
	else if (strncmp(argv[1], "read", 3) == 0)
	{
		if(argc < 5)
		{
			printf("fail:agrc=%d\n",argc);
			hb_km_test_usage();
			res = 1;
			goto _exit;
		}
		res = hb_km_key_read_test_main(argc, argv);
		if(res != 0)
		{
			goto _exit;
		}
	}
	else if (strncmp(argv[1], "import", 6) == 0)
	{
		if(argc < 9)
		{
			printf("fail:agrc=%d\n",argc);
			hb_km_test_usage();
			res = 1;
			goto _exit;
		}
		res = hb_km_key_import_test_main(argc, argv);
		if(res != 0)
		{
			goto _exit;
		}
	}
	else if (strncmp(argv[1], "update", 6) == 0)
	{
		if(argc < 8)
		{
			printf("fail:agrc=%d\n",argc);
			hb_km_test_usage();
			res = 1;
			goto _exit;
		}
		res = hb_km_key_update_test_main(argc, argv);
		if(res != 0)
		{
			goto _exit;
		}
	}
	else if (strncmp(argv[1], "derive", 6) == 0)
	{
		if(argc < 3)
		{
			printf("fail:agrc=%d\n",argc);
			hb_km_test_usage();
			res = 1;
			goto _exit;
		}
		res = hb_km_key_derive_test_main(argc, argv);
		if(res == HB_INVALID_KEY_ID)
		{
			goto _exit;
		}
	}
	else if (strncmp(argv[1], "search", 6) == 0)
	{
		if(argc < 3)
		{
			printf("fail:agrc=%d\n",argc);
			hb_km_test_usage();
			res = 1;
			goto _exit;
		}
		res = hb_km_key_search_test_main(argc, argv);
		if(res == HB_INVALID_KEY_ID)
		{
			goto _exit;
		}
	}
 	else if (strncmp(argv[1], "all", 3) == 0)
	{
		res = hb_km_key_add_revoke_test_all();
		if(res != 0)
		{
			printf("hb_km_key_add_test_all faile!\n");
		} //import/export/update
		res = hb_km_key_read_write_test_all();
		if(res != 0)
		{
			printf("hb_km_key_add_test_all faile!\n");
		}
	}

_exit:
	return res;
}
