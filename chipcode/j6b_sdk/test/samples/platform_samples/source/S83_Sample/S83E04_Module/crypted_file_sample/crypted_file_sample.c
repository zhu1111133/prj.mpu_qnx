#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include <log.h>

#include "crypted_file_sample.h"

#define MAX_FILE_LENGTH	(1024*1024)

unsigned char src[MAX_FILE_LENGTH];
unsigned char dst[MAX_FILE_LENGTH];

void usage(const char *filename) {
	printf("%s 0/1 [src_file_name] [dst_file_name] [key_file_name]\n", filename);
	printf("0 is encrypt, 1 is decrypt\n");
}

int main(int argc, char *argv[]) {
	key_serial_t keyid;
	unsigned char *key;
	unsigned char *iv = (unsigned char *)"0123456789012345";
	FILE *fp = NULL;
	int64_t src_len;
	int64_t dst_len;
	int64_t length;
	int ret;

	if (argc < 5) {
		usage(argv[0]);
		return 0;
	}

	ret = test_provider_load(&g_libctx);
	if (ret != 1) {
		printf("Load provider failed\n");
		return 0;
	}

	keyid = import_keyfile(argv[4]);
	if (keyid < 0) {
		test_provider_free(&g_libctx);
		return -1;
	}
	key = (unsigned char *)&keyid;

	fp = fopen(argv[2], "r");
	if (fp == NULL) {
		ALOGE("Unknow filepath %s\n", argv[2]);
		invalidate_key(keyid);
		test_provider_free(&g_libctx);
		return 0;
	}

	src_len = fread(src, 1, MAX_FILE_LENGTH, fp);
	fclose(fp);
	if (src_len == 0) {
		invalidate_key(keyid);
		test_provider_free(&g_libctx);
		return -1;
	}

	if (argv[1][0] == '0') {
		dst_len = skcipher_encrypt(key, sizeof(keyid), src, src_len,
	                                  iv, strlen((char *)iv), dst, HSM_PROVIDER_CIPHER_CBC_AES_128);
		if (dst_len < 0) {
			printf("skcipher encrypt failed\n");
			invalidate_key(keyid);
			test_provider_free(&g_libctx);
			return -2;
		}
	} else {
		dst_len = skcipher_decrypt(key, sizeof(keyid), src, src_len,
	                                     iv, strlen((char *)iv), dst, HSM_PROVIDER_CIPHER_CBC_AES_128);
		if (dst_len < 0) {
			printf("skcipher decrypt failed\n");
			invalidate_key(keyid);
			test_provider_free(&g_libctx);
			return -3;
		}
	}

	fp = fopen(argv[3], "w");
	if (fp == NULL) {
		ALOGE("Unknow filepath %s\n", argv[3]);
		invalidate_key(keyid);
		test_provider_free(&g_libctx);
		return -1;
	}

	length = fwrite(dst, 1, dst_len, fp);
	fclose(fp);
	if (length < dst_len) {
		ALOGE("Write fail %s\n", argv[3]);
		invalidate_key(keyid);
		test_provider_free(&g_libctx);
		return -1;
	}

	invalidate_key(keyid);
	test_provider_free(&g_libctx);

	return 0;
}