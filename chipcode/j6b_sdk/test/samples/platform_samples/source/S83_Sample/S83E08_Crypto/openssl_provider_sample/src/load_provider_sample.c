#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <assert.h>

#include "openssl_provider_sample.h"

OSSL_LIB_CTX *g_libctx = NULL;
const char *provider_name = "provider=libhsm_provider";

int test_provider_load(OSSL_LIB_CTX **libctx_p)
{
    OSSL_LIB_CTX *libctx = NULL;
    int ret;

    libctx = OSSL_LIB_CTX_new();
    if (libctx == NULL) {
        printf("Failed to create OSSL_LIB_CTX");
        ret = -1;
        goto err;
    }

    if (!OSSL_LIB_CTX_load_config(libctx, "/etc/init.d/openssl.cnf")) {
        printf("Failed to load config");
        ret = -1;
        goto err;
    }

    *libctx_p = libctx;

    ret = 1;

    return ret;
err:

    if (NULL != libctx) {
        OSSL_LIB_CTX_free(libctx);
    }

    return ret;
}

void test_provider_free(OSSL_LIB_CTX **libctx)
{
    if (NULL != *libctx) {
        OSSL_LIB_CTX_free(*libctx);
        *libctx = NULL;
    }
}


