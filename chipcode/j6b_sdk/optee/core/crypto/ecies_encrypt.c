// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2017, Linaro Limited
 * Copyright 2020 NXP
 * Copyright 2021, SumUp Service GmbH
 */

 #include <stdint.h>
 #include <stdio.h>
 #include <assert.h>
 #include <compiler.h>
 #include <crypto/crypto.h>
 #include <crypto/crypto_impl.h>
 #include <kernel/panic.h>
 #include <string.h>
 #include <utee_defines.h>
 #include <drvcrypt.h>
 #include <hsm_crypto_drv.h>
 #include <stdlib.h>
 #include <tee_api_defines_extensions.h>
 
 


//struct ecies_ctx ctx = {0};
#define CryptoConf_CryptoKey_ECCP256_RBSA_KEY 0x12345678
#define TEE_ALG_SHA256_D                      0x50000004
#define TEE_SUCCESS_D                         0x00000000
#define TEE_ERROR_SHORT_BUFFER_D              0xFFFF0010
#define EXIT_FAILURE_D                        1

TEE_Result optee_hsm_ecies_encrypt(struct ecies_ctx *ctx) 
{
    TEE_Result res = TEE_ERROR_GENERIC;
    const uint32_t HSM_PUBLIC_KEY_ID = CryptoConf_CryptoKey_ECCP256_RBSA_KEY; // KeyID from KeyImage for ECC256
    const char *plaintext_str = "Hello, lets try to encrypt you";
    uint8_t plaintext_buf[100];
    size_t plaintext_len = strlen(plaintext_str);
    // 1 byte (0x04) + 32 bytes (Ephemeral X) + 32 bytes (Ephemeral Y)
    // + Data_Length + 32 bytes (MAC for SHA256)
    // Total approx: 65 bytes + plaintext_len + 32 bytes = 97 + plaintext_len
    const size_t MAX_CIPHERTEXT_SIZE = 97 + plaintext_len;
    uint8_t ciphertext_buf[MAX_CIPHERTEXT_SIZE];
    uint32_t ciphertext_len = sizeof(ciphertext_buf);
    uint32_t ciphertext_max_len = ciphertext_len;
    uint8_t kdf_share_info[] = "Abcd";
    uint8_t hmac_share_info[] = "Abcd";
    memcpy(plaintext_buf, plaintext_str, plaintext_len);

    ctx->flag = 0;
    ctx->algo = TEE_ALG_ECIES_P256;
    ctx->keyid = HSM_PUBLIC_KEY_ID;
    ctx->kdf_hash_mode = TEE_ALG_SHA256_D;
    ctx->hmac_hash_mode = TEE_ALG_SHA256_D;
    ctx->hmac_key_len = 32;
    ctx->kdf_share_info_data = kdf_share_info;
    ctx->kdf_share_info_len = sizeof(kdf_share_info) - 1;
    ctx->hmac_share_info_data = hmac_share_info;
    ctx->hmac_share_info_len = sizeof(hmac_share_info) - 1; 
    ctx->src = plaintext_buf;
    ctx->srclen = (uint32_t)plaintext_len;
    ctx->dst = ciphertext_buf;
    ctx->dstlen = &ciphertext_max_len;
    //EMSG("Starting ECIES encryption with HSM Key ID 0x%x...\n", HSM_PUBLIC_KEY_ID);
    res = hsm_ecies_encrypt(ctx);
    if (res != TEE_SUCCESS_D) {
        //printf("Error: ECIES encryption failed with result 0x%x.\n", res);
        if (res == TEE_ERROR_SHORT_BUFFER_D) {
            //printf("  Required buffer size: %u bytes.\n", *ctx->dstlen);
        }
        return EXIT_FAILURE_D;
    }
    return TEE_SUCCESS_D ;
    EMSG("\nECIES encryption successful!\n");
    //EMSG("Original plaintext length: %u bytes\n", ctx.srclen);
    //EMSG("Ciphertext length: %u bytes\n", *ctx->dstlen);
    //EMSG("Ciphertext (hex):\n");
    for (size_t i = 0; i < *ctx->dstlen; i++) {
        EMSG("%02x", ctx->dst[i]);
        if ((i + 1) % 32 == 0) {
            EMSG("\n");
        } else if ((i + 1) % 4 == 0) {
            EMSG(" ");
        }
    }
    //EMSG("\n");
    return res;

}

