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
#include <tee_client_api.h>

#include "hb_key_core.h"

struct key_header_t {
	uint32_t magic;		/**< magic number */
	uint32_t keytype;	/**< key type */
	uint32_t keysize;	/**< key size */
	uint32_t keycurve;	/**< key size */
	uint32_t keydata_len;	/**< key data length */
	uint8_t  keydata[0];	/**< key data first char */
};

void hb_km_dump_addr(char *s, unsigned char *p, int n)
{
	int x;
	//dump("AESCCM_16", buf, 32);
	printf("//%s\n { ", s);
	for (x = 0; x < n; x++) {
		printf("0x%02x, ", p[x]);
		if((x+1)%16 == 0)
			printf("\n");
	}
	printf(" }\n");
}
void hb_km_dump_key_head(uint8_t *out_buf)
{
	struct key_header_t *key_head = NULL;
	key_head = (struct key_header_t *)out_buf;
	printf("read key_header_t:\n");
	printf("magic:       0x%x\n",key_head->magic);
	printf("keytype:     0x%x\n",key_head->keytype);
	printf("key_bit_len: 0x%x\n",key_head->keysize);
	printf("key_curve :  0x%x\n",key_head->keycurve);
	printf("keydatalen:  0x%x\n",key_head->keydata_len);
}
void hb_km_dump_key_info(uint8_t *out_buf)
{
	hb_key_info_req *p_req;
	p_req = (hb_key_info_req *)out_buf;
	printf("get key_info:\n");
	printf("key_id:      0x%lx\n",p_req->key_id);
	printf("key_type:    0x%x\n",p_req->key_type);
	printf("key_bit_len: 0x%x\n",p_req->key_bit_len);
	printf("key_curve :  0x%x\n",p_req->key_curve);
}
static int64_t hb_km_read_buffer(char *filepath,char **outbuf, int32_t *buflen)
{
	FILE *fp = NULL;
	int32_t ret;
	char *buffer = NULL;
	fp = fopen(filepath, "r");
	if(fp == NULL) {
		printf("%s:%d open file failed!\n", __func__, __LINE__);
		return -1;
	}
	fseek(fp, 0L, SEEK_END);
	*buflen = ftell(fp) + 1;
	if(*buflen < 0) {
		printf("%s:%d fseek error %d\n", __func__, __LINE__, *buflen);
		fclose(fp);
		return 0xffff;
	}
	fseek(fp, 0L, SEEK_SET);
	buffer = malloc(*buflen);
	if (buffer == NULL) {
		printf("%s:%d malloc error!\n", __func__, __LINE__);
		fclose(fp);
		return 0xffff;
	}
	buffer[*buflen - 1] = '\0';
	ret = fread(buffer, 1, *buflen - 1, fp);
	fclose(fp);
	if(ret < 0) {
		printf("%s:%d read file failed!\n", __func__, __LINE__);
		free(buffer);
		return 0xffff;
	}

	*outbuf = buffer;
	return 0;
}

TEEC_Result hb_km_key_revoke(key_serial_t key_id)
{
    hb_key_revoke_req *p_req = NULL;
	hb_key_desc desc;
	// int32_t name_len;
	TEEC_Result ret = TEEC_SUCCESS;

	memset(&desc, 0, sizeof(hb_key_desc));

	p_req = &desc.srv.revoke_req;
	desc.magic = HB_KM_HEAD_MAGIC;
	p_req->key_id = key_id;

	ret = hb_km_key_invalidate(&desc, sizeof(hb_key_desc));
	sleep(1);
	if (ret != 0) {
		printf("%s:fail(0x%x)\n",__func__,ret);
		return ret;
	}
	else {
		printf("%s:success\n",__func__);
	}

	return 0;
}
TEEC_Result hb_km_key_getinfo(key_serial_t key_id)
{
    hb_key_info_req *p_req = NULL;
	hb_key_desc desc;
	TEEC_Result ret = TEEC_SUCCESS;

	memset(&desc, 0, sizeof(hb_key_desc));

	p_req = &desc.srv.info_req;
	desc.magic = HB_KM_HEAD_MAGIC;
	p_req->key_id = key_id;

	ret = hb_km_get_key_info(&desc, sizeof(hb_key_desc));
	sleep(1);
	if (ret != 0) {
		printf("%s:fail(0x%x)\n",__func__,ret);
		return ret;
	}

	hb_km_dump_key_info((uint8_t *)p_req);

	return 0;
}
TEEC_Result hb_km_key_read_data(key_serial_t key_id, uint32_t key_format, uint8_t *out_buf, uint32_t *out_len,uint32_t is_pub)
{
    hb_key_export_req *p_req = NULL;
	hb_key_desc desc;
	TEEC_Result res = TEEC_SUCCESS;

	memset(&desc, 0, sizeof(hb_key_desc));

	p_req = &desc.srv.export_req;
	desc.magic = HB_KM_HEAD_MAGIC;
	p_req->key_id = key_id;
	p_req->key_format = key_format;
	p_req->key_data_addr = out_buf;
	p_req->key_data_len = *out_len;
	if(is_pub) {
		p_req->key_export_flag |= HB_KF_PORT_PUBKEY;
	} else {
		p_req->key_export_flag &= (~HB_KF_PORT_PUBKEY);
	}

	res = hb_km_key_read(&desc, sizeof(hb_key_desc));
	sleep(1);
	if (res != TEEC_SUCCESS) {
		printf("%s_%d fail\n",__func__,__LINE__);
		return res;
	}
	*out_len = p_req->key_data_len;

	return res;
}

key_serial_t hb_km_key_import_plain(uint32_t key_type, uint32_t key_bit_len,
							 uint32_t key_curve, uint8_t *key_data,hb_key_perm *perm,
							 char *key_name, uint32_t key_format)
{
    hb_key_import_req *p_req = NULL;
	hb_key_desc desc;
	uint32_t name_len = 0;
	uint32_t read_len = 0;
	uint8_t  *out_buf = NULL;
	key_serial_t key_id;
	TEEC_Result res = TEEC_SUCCESS;

	memset(&desc, 0, sizeof(hb_key_desc));

	p_req = &desc.srv.import_req;
	desc.magic = HB_KM_HEAD_MAGIC;
	p_req->key_type = key_type;
	p_req->key_bit_len = key_bit_len;
	p_req->key_curve = key_curve;
	p_req->key_import_flag &= (~HB_KF_PORT_KEYINFO);
	p_req->key_import_flag &= (~HB_KF_PORT_PUBKEY);
	p_req->key_perm.key_flags = perm->key_flags;
	p_req->key_perm.key_usage = perm->key_usage;
	p_req->key_format = key_format;

	if(key_name)
	{
		name_len = strlen(key_name);

		if(name_len > (HB_MAX_PATH_LEN-1))
		{
			printf("%s_%d:INVALID name\n",__func__,__LINE__);
			return HB_INVALID_KEY_ID;
		}
		strncpy(p_req->key_name,key_name,name_len);
	}

	if(access((char *)key_data,F_OK) == 0) {
		printf("File(%s) exist\n",key_data);
		res = hb_km_read_buffer((char *)key_data, (char **)&out_buf, (int32_t *)&read_len);
		if(res) {
			return TEEC_ERROR_GENERIC;
		}
		p_req->key_data_addr = out_buf;
		p_req->key_data_len = read_len;
	} else {
		read_len = strlen((char *)key_data);
		if(read_len > 2048)
		{
			return TEEC_ERROR_GENERIC;
		}
		p_req->key_data_addr = key_data;
		p_req->key_data_len = read_len;
	}

	key_id = hb_km_key_import(&desc, sizeof(hb_key_desc));
	sleep(1);
	if (key_id == HB_INVALID_KEY_ID) {
		printf("%s_%d fail\n",__func__,__LINE__);
	} else {
		printf("%s : key_id = %ld\n",p_req->key_name,key_id);
	}

	free(out_buf);
	return key_id;
}

TEEC_Result hb_km_key_update_plain(uint32_t key_id, uint32_t key_type, uint32_t key_bit_len,
							 uint32_t key_curve, uint8_t *key_data, uint32_t key_format)
{
    hb_key_update_req *p_req = NULL;
	hb_key_desc desc;
	uint32_t read_len = 0;
	uint8_t  *out_buf = NULL;
	TEEC_Result res = TEEC_SUCCESS;

	memset(&desc, 0, sizeof(hb_key_desc));

	p_req = &desc.srv.update_req;
	desc.magic = HB_KM_HEAD_MAGIC;
	p_req->key_id = key_id;
	p_req->key_type = key_type;
	p_req->key_bit_len = key_bit_len;
	p_req->key_curve = key_curve;
	p_req->key_format = key_format;

	if(access((char *)key_data,F_OK) == 0) {
		printf("File(%s) exist\n",key_data);
		res = hb_km_read_buffer((char *)key_data, (char **)&out_buf, (int32_t *)&read_len);
		if(res) {
			printf("read failed\n");
			return TEEC_ERROR_GENERIC;
		}
		p_req->key_data_addr = out_buf;
		p_req->key_data_len = read_len;
	} else {
		read_len = strlen((char *)key_data);
		if(read_len > 2048)
		{
			return TEEC_ERROR_GENERIC;
		}
		p_req->key_data_addr = key_data;
		p_req->key_data_len = read_len;
	}

	res = hb_km_key_update(&desc, sizeof(hb_key_desc));
	sleep(1);
	if (res != TEEC_SUCCESS) {
		printf("%s_%d fail\n",__func__,__LINE__);
		return res;
	}
	else {
		printf("%s success!\n", __func__);
	}
	free(out_buf);

	return res;
}

#define PBKDF_TEE_MAX_HASH_CMD_LEN 8 
#define PBKDF_TEE_HASH_NAME_LEN    16
#define PBKDF_TEE_MAX_PASSWD_LEN   32   
#define PBKDF_TEE_MAX_SALT_LEN     32

const char *key_type = "secure-key";

/* 用于tee派生fde passwd */
unsigned char fde_passwd_seed[] = {
	0xe4, 0x05, 0x8c, 0x56, 0x18, 0xdd, 0x2d, 0x48,
	0x1b, 0x06, 0x22, 0x91, 0x68, 0x93, 0xa9, 0x6a,
	0x2a, 0x01, 0xeb, 0xe6, 0x3c, 0x24, 0x47, 0x91,
	0xe1, 0xd6, 0xef, 0xd6, 0xa7, 0xc5, 0xf3, 0xbb,
};

/* 用于tee派生fde passwd */
unsigned char fde_salt_value[] = {
	0xb7, 0x9c, 0x4b, 0x93, 0x14, 0x44, 0x13, 0x73,
	0x36, 0x86, 0x07, 0x9c, 0x53, 0x81, 0xaf, 0x9f,
	0xaf, 0x31, 0x67, 0x92, 0xc3, 0x6d, 0x3b, 0xb7,
	0x0e, 0x86, 0x1e, 0x2d, 0xb7, 0x84, 0x76, 0x16,
};
	
/* 用于tee派生fde passwd：暂未使用 */
unsigned char fde_hash_value[] = {
	0xf1, 0x7a, 0x2c, 0x9a, 0xd3, 0x54, 0x96, 0x77,
	0x2d, 0xe4, 0xa5, 0x12, 0xb0, 0x7d, 0xbb, 0xf2,
};

TEEC_Result hb_km_key_derive_fde(uint32_t iter_times)
{
	key_serial_t key_id;
    hb_key_derive_req *p_req = NULL;
	hb_key_desc desc;

	memset(&desc, 0, sizeof(hb_key_desc));

	desc.magic = HB_KM_HEAD_MAGIC;
	p_req = &desc.srv.derive_req;
	p_req->kdf_type = HB_KDF_ALGO_PBKDF2_FDE;
	p_req->Sch.fde_schme.interation = iter_times;
	p_req->Sch.fde_schme.key_len = HB_KDF_FDE_KEY_LEN;
	memcpy(p_req->Sch.fde_schme.passwd, fde_passwd_seed, PBKDF_TEE_MAX_PASSWD_LEN);
	memcpy(p_req->Sch.fde_schme.salt, fde_salt_value, PBKDF_TEE_MAX_SALT_LEN);

	key_id = hb_km_key_derive(&desc, sizeof(hb_key_desc), fde_salt_value, HB_KDF_FDE_KEY_LEN);
	sleep(1);
	if (key_id == HB_INVALID_KEY_ID) {
		printf("%s_%d fail\n",__func__,__LINE__);
		return HB_INVALID_KEY_ID;
	}
#if 0
	res =hex2bin(p_req->Sch.fde_schme.fde_data, ss, HB_KDF_FDE_KEY_LEN);
	if (res < 0){
		//printf("%s_%d fail(%d)\n",__FUNCTION__,__LINE__,res);
		goto out;
	}
#endif
	hb_km_dump_addr("derivekey",p_req->Sch.fde_schme.fde_data,HB_KDF_FDE_KEY_LEN);

	return key_id;
}

TEEC_Result hb_km_key_derive_keyid(uint32_t kdf_type, key_serial_t key_id, uint32_t iter_times)
{
	key_serial_t target_key_id;
    hb_key_derive_req *p_req = NULL;
	hb_key_desc desc;

	memset(&desc, 0, sizeof(hb_key_desc));

	desc.magic = HB_KM_HEAD_MAGIC;
	p_req = &desc.srv.derive_req;
	p_req->kdf_type = kdf_type;

	switch(kdf_type){
		case HB_KDF_ALGO_ANS_X963:
		{
			p_req->Sch.x963_scheme.hash_algo = HB_KM_HASH_ALG_SHA256;
			p_req->Sch.x963_scheme.src_key_id = key_id;
			p_req->Sch.x963_scheme.info_addr = fde_salt_value;
			p_req->Sch.x963_scheme.info_length = PBKDF_TEE_MAX_SALT_LEN;
			break;
		}

		case HB_KDF_ALGO_PBKDF2HMAC:
		{
			p_req->Sch.pbkdf_scheme.hash_algo = HB_KM_HASH_ALG_SHA256;
			p_req->Sch.pbkdf_scheme.src_key_id = key_id;
			p_req->Sch.pbkdf_scheme.iterations = iter_times;
			p_req->Sch.pbkdf_scheme.salt_addr = fde_salt_value;
			p_req->Sch.pbkdf_scheme.salt_length = PBKDF_TEE_MAX_SALT_LEN;
			break;
		}
		default:
			break;
	}

	target_key_id = hb_km_key_derive(&desc, sizeof(hb_key_desc), fde_salt_value, PBKDF_TEE_MAX_SALT_LEN);
	sleep(1);
	if (target_key_id == HB_INVALID_KEY_ID) {
		printf("%s_%d fail\n",__func__,__LINE__);
		return HB_INVALID_KEY_ID;
	}
#if 0
	res =hex2bin(p_req->Sch.fde_schme.fde_data, ss, HB_KDF_FDE_KEY_LEN);
	if (res < 0){
		//printf("%s_%d fail(%d)\n",__FUNCTION__,__LINE__,res);
		goto out;
	}
#endif
	//hb_km_dump_addr("derivekey",p_req->Sch.fde_schme.fde_data,HB_KDF_FDE_KEY_LEN);

	return target_key_id;
}

key_serial_t hb_km_key_add_skcipher(uint32_t key_type, uint32_t key_bit_len,
							 uint32_t key_curve, hb_key_perm *perm,
							 char *key_name, uint32_t key_format)
{
	key_serial_t key_id;
    hb_key_gen_req *p_req = NULL;
	hb_key_desc desc;
	int32_t name_len;

	memset(&desc, 0, sizeof(hb_key_desc));

	p_req = &desc.srv.gen_req;
	desc.magic = HB_KM_HEAD_MAGIC;
	p_req->key_type = key_type;
	p_req->key_bit_len = key_bit_len;
	p_req->key_perm.key_flags = perm->key_flags;
	p_req->key_perm.key_usage = perm->key_usage;
	p_req->key_format = key_format;

	if(key_name)
	{
		name_len = strlen(key_name);

		if(name_len > (HB_MAX_PATH_LEN-1))
		{
			printf("%s_%d:INVALID name\n",__func__,__LINE__);
			return HB_INVALID_KEY_ID;	
		}
		strncpy(p_req->key_name,key_name,name_len);
	}

	key_id = hb_km_key_add(&desc,sizeof(hb_key_desc));
	sleep(1);
	if (key_id == HB_INVALID_KEY_ID) {
		printf("%s_%d\n",__func__,__LINE__);
		return key_id;
	}
	printf("%s : key_id = %ld\n",p_req->key_name,key_id);

	return key_id;
}
key_serial_t hb_km_key_add_akcipher(uint32_t key_type, uint32_t key_bit_len, 
							 uint32_t key_curve, hb_key_perm *perm,
							 char *key_name, uint32_t key_format)
{
	key_serial_t key_id;
    hb_key_gen_req *p_req = NULL;
	hb_key_desc desc;
	int32_t name_len;

	memset(&desc, 0, sizeof(hb_key_desc));

	p_req = &desc.srv.gen_req;
	desc.magic = HB_KM_HEAD_MAGIC;
	p_req->key_type = key_type;
	p_req->key_bit_len = key_bit_len;
	p_req->key_curve = key_curve;
	p_req->key_perm.key_flags = perm->key_flags;
	p_req->key_perm.key_usage = perm->key_usage;
	p_req->key_format = key_format;

	if(key_name)
	{
		name_len = strlen(key_name);

		if(name_len > (HB_MAX_PATH_LEN-1))
		{
			printf("%s_%d:INVALID name\n",__func__,__LINE__);
			return HB_INVALID_KEY_ID;	
		}
		strncpy(p_req->key_name,key_name,name_len);
	}

	key_id = hb_km_key_add(&desc,sizeof(hb_key_desc));
	sleep(1);
	if (key_id == HB_INVALID_KEY_ID) {
		printf("%s_%d\n",__func__,__LINE__);
		return key_id;
	}
	printf("%s : key_id = %ld\n",p_req->key_name,key_id);

	return key_id;
}

key_serial_t hb_km_key_searchkey(char *key_name)
{
	key_serial_t key_id;
    hb_key_search_req *p_req = NULL;
	hb_key_desc desc;
	int32_t name_len;

	memset(&desc, 0, sizeof(hb_key_desc));

	p_req = &desc.srv.search_req;
	desc.magic = HB_KM_HEAD_MAGIC;

	if(key_name)
	{
		name_len = strlen(key_name);

		if(name_len > (HB_MAX_PATH_LEN-1))
		{
			printf("%s_%d:INVALID name\n",__func__,__LINE__);
			return HB_INVALID_KEY_ID;	
		}
		printf("key_name length %ld\n", strlen(key_name));
		strncpy(p_req->key_name,key_name,name_len);
	}

	key_id = hb_km_key_search(&desc,sizeof(hb_key_desc));
	sleep(1);
	if (key_id == HB_INVALID_KEY_ID) {
		printf("%s_%d\n",__func__,__LINE__);
		return key_id;
	}
	printf("%s : key_id = %ld\n",p_req->key_name,key_id);

	return key_id;
}
