/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
 
/**
 * @file tee_engine_pkey.h
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */

#ifndef HB_TEE_ENGINE_PKEY_H
#define HB_TEE_ENGINE_PKEY_H

#include <crypto/evp.h>

struct tee_pkey_meth {
	EVP_PKEY_METHOD *hmac;
	EVP_PKEY_METHOD *cmac;
	EVP_PKEY_METHOD *hsm_engine_cmac;
	EVP_PKEY_METHOD *rsa;
	EVP_PKEY_METHOD *ecc;
	EVP_PKEY_METHOD *sm2;
	EVP_PKEY_METHOD *ed25519;
	EVP_PKEY_METHOD *x25519;
	EVP_PKEY_METHOD *ed448;
	EVP_PKEY_METHOD *x448;
};

extern struct tee_pkey_meth tee_pkey_method;

int tee_engine_create_pkey(void);

/* ecx */
int tee_pkey_create_ecxdh(void);


#endif /* HB_TEE_ENGINE_PKEY_H */
