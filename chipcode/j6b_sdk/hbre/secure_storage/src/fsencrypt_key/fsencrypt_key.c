//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hb_st_server.c
 *
 * @NO{S21E05C01}
 * @ASIL{B}
 */

#include <stdio.h>
#include "hb_key_manager.h"

#define HOBOT_KEY_LENTH            32
#define PBKDF_TEE_MAX_HASH_CMD_LEN 8
#define PBKDF_TEE_HASH_NAME_LEN    16
#define PBKDF_TEE_MAX_PASSWD_LEN   32
#define PBKDF_TEE_MAX_SALT_LEN     32
#define FSCRYPT_MAX_KEY_SIZE       64
#define MAX_NAME_LENGTH            30

typedef int32_t key_serial;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_03
static unsigned char fbe_passwd_seed[] = {
	0xf4, 0x05, 0x8c, 0x56, 0x18, 0xdd, 0x2d, 0x48,
	0x1b, 0x07, 0x24, 0x91, 0x68, 0x93, 0xa9, 0x6a,
	0x2a, 0x01, 0xeb, 0xe6, 0x3c, 0x24, 0x47, 0x91,
	0xe1, 0xd6, 0xaf, 0xd6, 0xa7, 0xc5, 0xf3, 0xbb,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_03
static unsigned char fbe_salt_value[] = {
	0xb7, 0x9c, 0x4b, 0x93, 0x14, 0x44, 0x13, 0x73,
	0x36, 0x86, 0x07, 0x9c, 0x53, 0x81, 0xaf, 0x9f,
	0xaf, 0x31, 0x67, 0x92, 0xc3, 0x6d, 0x3b, 0xb7,
	0x0e, 0x86, 0x1e, 0x2d, 0xb7, 0x84, 0x76, 0x16,
};
/* static unsigned char fbe_hash_value[] = {
 *     0xf3, 0x7a, 0xbc, 0x9a, 0xd3, 0x54, 0x96, 0x77,
 *     0x2d, 0xe5, 0xa5, 0xf2, 0xb0, 0x7d, 0xbb, 0xf2,
 * }; */

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
static int fbe_get_key(uint8_t raw_key[FSCRYPT_MAX_KEY_SIZE])
{
	int res = 0;
	key_serial_t keyid;
	hb_key_desc desc;

	memset(&desc, 0, sizeof(hb_key_desc));
	memcpy(desc.srv.derive_req.Sch.fde_schme.passwd, fbe_passwd_seed, HB_KDF_MAX_PASSWD_LEN);
	memcpy(desc.srv.derive_req.Sch.fde_schme.salt, fbe_salt_value, HB_KDF_MAX_SALT_LEN);
	desc.srv.derive_req.kdf_type = HB_KDF_ALGO_PBKDF2_FDE;
	desc.srv.derive_req.Sch.fde_schme.interation = 1;
	desc.srv.derive_req.Sch.fde_schme.key_len = HOBOT_KEY_LENTH;
	keyid = hb_km_key_derive(&desc, sizeof(desc), NULL, 0);
	if (keyid < 0)
		return 1;

	memset(raw_key, 0, FSCRYPT_MAX_KEY_SIZE);
	memcpy(raw_key, desc.srv.derive_req.Sch.fde_schme.fde_data, HOBOT_KEY_LENTH);

	return res;
}

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_04
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int main(int argc, char *argv[])
{
	uint8_t key[FSCRYPT_MAX_KEY_SIZE];
	char *name = "fbe_key";
	size_t written = 0;
	int err = 0;

	if (argc != 1) {
	printf("Usage: %s <no argument>\n", argv[0]);
	return 1;
	}

	int ret = fbe_get_key(key);
	if (ret != 0) {
	printf("Failed to generate key\n");
	return 1;
	}

	//coverity[misra_c_2012_rule_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	FILE *fp = fopen(name, "wb");
	if (fp == NULL) {
	printf("Failed to open file\n");
	return 1;
	}

	written = fwrite(key, 1, FSCRYPT_MAX_KEY_SIZE, fp);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (written != FSCRYPT_MAX_KEY_SIZE) {
		printf("fwrite error\n");
		err = 1;
	}
	if(fclose(fp) != 0) {
		printf("fclose error\n");
		err = 1;
	}

	return err;
}

