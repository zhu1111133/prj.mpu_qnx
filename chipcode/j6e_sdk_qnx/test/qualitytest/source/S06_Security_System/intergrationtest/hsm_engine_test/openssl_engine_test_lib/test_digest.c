#include "openssl_engine_test_lib.h"

int test_digest_steps(const EVP_MD *md, ENGINE *e, unsigned char *msg, size_t len, 
							unsigned char *prev, unsigned int *prevLen)
{
    int ret = -1;
    EVP_MD_CTX *ctx;
    unsigned char digest[64] = {0};
    unsigned int dLen = sizeof(digest);
	size_t update_len;

    ctx = EVP_MD_CTX_new();
	if (ctx == NULL) {
		Log_Error("%s %d: new md ctx fail\n", __func__, __LINE__);
		ret = -1;
		goto err;
	}

    ret = EVP_DigestInit_ex(ctx, md, e);
	if (ret != 1) {
		Log_Error("%s %d: digest init fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

	if (len > 3) {
		update_len = get_random_number(1, len - 2);
		//Log_Debug("%s %d: digest update1 %ld len src\n", __func__, __LINE__, update_len);
	    ret = EVP_DigestUpdate(ctx, msg, update_len);
		if (ret != 1) {
			Log_Error("%s %d: digest update first half fail 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}

		msg += update_len;
		len -= update_len;
		update_len = get_random_number(1, len);
		//Log_Debug("%s %d: digest update2 %ld len src\n", __func__, __LINE__, update_len);

	    ret = EVP_DigestUpdate(ctx, msg, update_len);
		if (ret != 1) {
			Log_Error("%s %d: digest update second half fail 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}

		msg += update_len;
		len -= update_len;
		update_len = len;

		if (update_len > 0) {
		    ret = EVP_DigestUpdate(ctx, msg, update_len);
			if (ret != 1) {
				Log_Error("%s %d: digest update the left fail 0x%x\n", __func__, __LINE__, ret);
				ret = -1;
				goto err;
			}
		}
	}else {
		ret = EVP_DigestUpdate(ctx, msg, len);
		if (ret != 1) {
			Log_Error("%s %d: digest update the left fail 0x%x\n", __func__, __LINE__, ret);
			ret = -1;
			goto err;
		}
	}

    ret = EVP_DigestFinal_ex(ctx, digest, &dLen);
	if (ret != 1) {
		Log_Error("%s %d: digest final fail 0x%x\n", __func__, __LINE__, ret);
		ret = -1;
		goto err;
	}

    //PRINT_BUFFER("Digest", digest, dLen);

    if (*prevLen == 0) {
		/* store the result */
        memcpy(prev, digest, dLen);
        *prevLen = dLen;
		ret = 0;
    }
    else {
		/* compare the result */
        if (memcmp(digest, prev, *prevLen) != 0) {
			Log_Error("%s %d:digest result mismatch\n", __func__, __LINE__);
			PRINT_BUFFER("expect", prev, *prevLen);
			PRINT_BUFFER("actual", digest, dLen);
            ret = -1;
        }
        else {
			ret = 0;
        }
    }

err:
    EVP_MD_CTX_free(ctx);

    return ret;
}

int test_digest_oneshot(const EVP_MD *md, ENGINE *e, unsigned char *msg, size_t len, 
								unsigned char *prev, unsigned int *prevLen)
{
    int ret;
    unsigned char digest[64] = {0};
    unsigned int dLen = sizeof(digest);

	ret = EVP_Digest(msg, len, digest, &dLen, md, e);
	if (ret != 1) {
		Log_Error("%s %d: digest final fail 0x%x\n", __func__, __LINE__, ret);
		return -1;
	}

    //PRINT_BUFFER("Digest", digest, dLen);

    if (*prevLen == 0) {
		/* store the result */
        memcpy(prev, digest, dLen);
        *prevLen = dLen;
		ret = 0;
    }
    else {
		/* compare the result */
        if (memcmp(digest, prev, *prevLen) != 0) {
			Log_Error("%s %d:digest result mismatch\n", __func__, __LINE__);
			PRINT_BUFFER("expect", prev, *prevLen);
			PRINT_BUFFER("actual", digest, dLen);
            ret = -1;
        }
        else {
			ret = 0;
        }
    }

    return ret;
}

/******************************************************************************/
int test_digest(const EVP_MD *md, ENGINE *e, uint32_t len)
{
    int ret = 0;
    unsigned char digest[64];
    unsigned int dLen;
	uint8_t *msg = NULL;

	printf("********************************************************************************\n");
	printf("%s-hash test: src len %d \n", EVP_MD_name(md), len);
	printf("********************************************************************************\n");

	if (len > 0) {
	    msg = (uint8_t *)malloc(len);
		if (msg == NULL) {
			Log_Error("%s %d: malloc len %d fail\n", __func__, __LINE__, len);
			return -1;
		}

	    RAND_bytes(msg, len);
	}

    dLen = 0;

#ifndef QEMU_ENV
	printf("hash with openssl\n");
    ret = test_digest_steps(md, NULL, msg, len, digest, &dLen);
    if (ret != 0) {
		Log_Error("%s %d: steps digest with openssl fail\n", __func__, __LINE__);
		goto err;
    }
#endif
	printf("hash with hsm engine\n");

	if(len < SZ_1M) {
		ret = test_digest_steps(md, e, msg, len, digest, &dLen);
	    if (ret != 0) {
			Log_Error("%s %d: steps digest with hsm engine fail\n", __func__, __LINE__);
			goto err;
	    }
	}

	ret = test_digest_oneshot(md, e, msg, len, digest, &dLen);
    if (ret != 0) {
		Log_Error("%s %d: one shot digest with hsm engine fail\n", __func__, __LINE__);
		goto err;
    }

	free(msg);
    return 0;

err:
	free(msg);
	return -1;
}

