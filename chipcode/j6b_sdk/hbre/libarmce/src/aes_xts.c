// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (C) 2019, Linaro Limited
 * Copyright (C) 2021, Huawei Technologies Co., Ltd
 */

#include "aes_com_armv8a_ce.h"
#include "crypto_accel.h"
#include "aes_xts.h"

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief 
 * 
 * @param[in] key: The key
 * @param[in] keylen: The key length
 * @param[in] num_rounds: the num rounds
 * @param[in] skey: The symmetric key
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int rijndael_setup(const unsigned char *key, size_t keylen, int num_rounds,
	      symmetric_key *skey)
{
	int round_count = 0;

    if (NULL == key || NULL == skey) {
        printf("The input key/skey is NULL\n");
        return -1;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (keylen != 16 && keylen != 24 && keylen != 32) {
        printf("The input key1_len must be 16/24/32\n");
		return -1;
    }

	if (crypto_accel_aes_expand_keys(key, keylen, skey->rijndael.eK,
					 skey->rijndael.dK,
					 sizeof(skey->rijndael.eK),
					 &round_count))
		return -1;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (0 != num_rounds && (unsigned int)num_rounds != round_count)
		return -1;

	skey->rijndael.Nr = round_count;

	return 0;
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief Start XTS mode
 * 
 * @param[in] key1: The encrypt key
 * @param[in] key2: The tweak encrypt key
 * @param[in] keylen: The length of the keys (each) in octets
 * @param[in] num_rounds: The number of rounds for the cipher (0 == default)
 * @param[out] xts: XTS structure
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int armce_xts_start(const unsigned char *key1, const unsigned char *key2, size_t keylen, int num_rounds,
              symmetric_xts *xts)
{
    int err;

    /* check inputs */
    if (NULL == key1 || NULL == key2 || NULL == xts) {
        printf("The input key1/key2/xts is NULL\n");
        return -1;
    }

    /* schedule the two ciphers */
    if ((err = rijndael_setup(key1, keylen, num_rounds, &xts->key1)) != 0) {
        printf("The key1 setup fiiled\n");
        return err;
    }
    if ((err = rijndael_setup(key2, keylen, num_rounds, &xts->key2)) != 0) {
        printf("The key2 setup fiiled\n");
        return err;
    }

    return err;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_aes_xts_init(struct armce_aes_xts_ctx *c, const uint8_t *key1,
			       size_t key1_len, const uint8_t *key2,
			       size_t key2_len,
			       const uint8_t *iv,
			       size_t iv_len)
{
    if (key1_len != key2_len) {
        printf("The input key1_len and key2_len is not equal\n");
		return -1;
    }
	if (NULL != iv) {
        if (iv_len != sizeof(c->tweak)) {
            printf("The input iv_len and c->tweak is not equal\n");
			return -1;
        }
		memcpy(c->tweak, iv, sizeof(c->tweak));
	} else {
		memset(c->tweak, 0, sizeof(c->tweak));
	}

	if (armce_xts_start(key1, key2, key1_len, 0,
		      &c->state) == 0)
		return 0;
	else
		return -1;
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief  xts mult
 * 
 * @param[in] I: input char
 * 
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static void xts_mult_x(unsigned char *I)
{
    int x;
    unsigned char t, tt;

    t = 0;
    for (x = 0; x < 16; x++) {
        tt = I[x] >> 7;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        //coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
        I[x] = (((I[x] << 1) | t) & 0xFF);
        t = tt;
    }
    if (tt) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        I[0] ^= 0x87;
    }
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes ecb encrypt nblocks
 * 
 * @param[in] pt: the pt data
 * @param[out] ct: the ct data
 * @param[in] blocks: the blocks data
 * @param[in] skey: the symmetric key
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int aes_ecb_encrypt_nblocks(const unsigned char *pt, unsigned char *ct,
				   int blocks,
				   const symmetric_key *skey)
{
	assert(pt);
	assert(ct);
	assert(skey);

	crypto_accel_aes_ecb_enc(ct, pt, skey->rijndael.eK, skey->rijndael.Nr, blocks);

	return 0;
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief rijndael_ecb_encrypt
 * 
 * @param[in] pt: the pt data
 * @param[out] ct: the ct data
 * @param[in] skey: the symmetric key
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int rijndael_ecb_encrypt(const unsigned char *pt, unsigned char *ct,
			 const symmetric_key *skey)
{
	return aes_ecb_encrypt_nblocks(pt, ct, 1, skey);
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes ecb decrypt nblocks
 * 
 * @param[out] ct: the ct data
 * @param[in] pt: the pt data
 * @param[in] blocks: the blocks data
 * @param[in] skey: the symmetric key
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int aes_ecb_decrypt_nblocks(const unsigned char *ct, unsigned char *pt,
				   int blocks,
				   const symmetric_key *skey)
{
	assert(pt);
	assert(ct);
	assert(skey);

	crypto_accel_aes_ecb_dec(pt, ct, skey->rijndael.dK,
            skey->rijndael.Nr, blocks);

	return 0;
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief rijndael ecb decrypt
 * 
 * @param[out] ct: the ct data
 * @param[in] pt: the pt data
 * @param[in] skey: the symmetric key
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int rijndael_ecb_decrypt(const unsigned char *ct, unsigned char *pt,
			 const symmetric_key *skey)
{
	return aes_ecb_decrypt_nblocks(ct, pt, 1, skey);
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief tweak crypt
 * 
 * @param[in] P: the pt data
 * @param[out] C: the ct data
 * @param[in] T: the tt data
 * @param[in] xts: xts context
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int s_tweak_crypt(const unsigned char *P, unsigned char *C, unsigned char *T, const symmetric_xts *xts)
{
    unsigned long x;
    int err;

    /* tweak encrypt block i */
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    for (x = 0; x < 16; x++) {
        C[x] = P[x] ^ T[x];
    }

    if ((err = rijndael_ecb_encrypt(C, C, &xts->key1)) != 0) {
        return err;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    for (x = 0; x < 16; x++) {
        C[x] = C[x] ^ T[x];
    }

    /* LFSR the tweak */
    xts_mult_x(T);

    return 0;
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief  aes xts encrypt nblocks
 * 
 * @param[in] pt: Plaintext
 * @param[out] ct: Ciphertext
 * @param[in] blocks: The block data
 * @param[in] tweak: The 128--bit encryption tweak
 * @param[in] skey1: The symmetric key1
 * @param[in] skey2: The symmetric key2
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int aes_xts_encrypt_nblocks(const unsigned char *pt, unsigned char *ct,
				   unsigned long blocks, unsigned char *tweak,
				   const symmetric_key *skey1,
				   const symmetric_key *skey2)
{
	assert(pt);
	assert(ct);
	assert(tweak);
	assert(skey1);
	assert(skey2);
	assert(skey1->rijndael.Nr == skey2->rijndael.Nr);


	crypto_accel_aes_xts_enc(ct, pt, skey1->rijndael.eK,
				 skey1->rijndael.Nr, (int)blocks,
				 skey2->rijndael.eK, tweak);

	return 0;
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief  XTS Encryption
 * 
 * @param[in] pt: Plaintext 
 * @param[in] ptlen: Length of plaintext (and ciphertext)
 * @param[out] ct: Ciphertext
 * @param[in] tweak: The 128--bit encryption tweak (e.g. sector number)
 * @param[in] xts: The XTS structure
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int armce_xts_encrypt(const unsigned char *pt, unsigned long ptlen,
        unsigned char *ct, unsigned char *tweak, const symmetric_xts *xts)
{
    unsigned char PP[16], CC[16], T[16];
    unsigned long i, m, mo, lim;
    int err;

    /* check inputs */
    if (NULL == pt || NULL == ct || NULL == tweak || NULL == xts)
        return -1;

    /* get number of blocks */
    m = ptlen >> 4;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    mo = ptlen & 15;

    /* must have at least one full block */
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (m == 0) {
        return -1;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (mo == 0) {
        lim = m;
    } else {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        lim = m - 1;
    }

    /* if (aes_xts_encrypt_nblocks && lim > 0) { */
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (lim > 0) {
        /* use accelerated encryption for whole blocks */
        if ((err = aes_xts_encrypt_nblocks(pt, ct, lim, tweak, &xts->key1, &xts->key2)) != 0) {
            return err;
        }
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        ct += lim * 16;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        pt += lim * 16;

        /* tweak is encrypted on output */
        memcpy(T, tweak, sizeof(T));
    } else {
        /* encrypt the tweak */
        if ((err = rijndael_ecb_encrypt(tweak, T, &xts->key2)) != 0) {
            return err;
        }

#if 0
        for (i = 0; i < lim; i++) {
            if ((err = s_tweak_crypt(pt, ct, T, xts)) != 0) {
                return err;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            ct += 16;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            pt += 16;
       }
#endif
    }

    /* if ptlen not divide 16 then */
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (mo > 0) {
        /* CC = tweak encrypt block m-1 */
        if ((err = s_tweak_crypt(pt, CC, T, xts)) != 0) {
            return err;
        }

       /* Cm = first ptlen % 16 bytes of CC */
        for (i = 0; i < mo; i++) {
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            PP[i] = pt[16 + i];
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            ct[16 + i] = CC[i];
        }

        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        for (; i < 16; i++) {
            PP[i] = CC[i];
        }

        /* Cm-1 = Tweak encrypt PP */
        if ((err = s_tweak_crypt(PP, ct, T, xts)) != 0) {
            return err;
        }
    }

    /* Decrypt the tweak back */
    if ((err = rijndael_ecb_decrypt(T, tweak, &xts->key2)) != 0) {
        return err;
    }

    return err;
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief tweak uncrypt
 * 
 * @param[out] C: Plaintext 
 * @param[in] P: Ciphertext
 * @param[in] T: the tt data
 * @param[in] xts:  The XTS structure
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int s_tweak_uncrypt(const unsigned char *C, unsigned char *P, unsigned char *T, const symmetric_xts *xts)
{
    unsigned long x;
    int err;

    /* tweak encrypt block i */
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    for (x = 0; x < 16; x++) {
        P[x] = C[x] ^ T[x];
    }

    err = rijndael_ecb_decrypt(P, P, &xts->key1);

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    for (x = 0; x < 16; x++) {
        P[x] = P[x] ^ T[x];
    }

    /* LFSR the tweak */
    xts_mult_x(T);

    return err;
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief aes xts decrypt nblocks
 * 
 * @param[out] ct: Ciphertext
 * @param[in] pt: Plaintext 
 * @param[in] blocks: The block data
 * @param[in] tweak: The 128--bit encryption tweak (e.g. sector number)
 * @param[in] skey1: The symmetric key1
 * @param[in] skey2: The symmetric key2
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int aes_xts_decrypt_nblocks(const unsigned char *ct, unsigned char *pt,
				   unsigned long blocks, unsigned char *tweak,
				   const symmetric_key *skey1,
				   const symmetric_key *skey2)
{
    assert(pt);
    assert(ct);
    assert(tweak);
    assert(skey1);
    assert(skey2);
    assert(skey1->rijndael.Nr == skey2->rijndael.Nr);

    crypto_accel_aes_xts_dec(pt, ct, skey1->rijndael.dK,
                 skey1->rijndael.Nr, (int)blocks,
                 skey2->rijndael.eK, tweak);

    return 0;
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief  XTS Decryption
 * 
 * @param[out] ct: Ciphertext
 * @param[in] ptlen: Length of plaintext (and ciphertext)
 * @param[in] pt: Plaintext
 * @param[in] tweak: The 128--bit encryption tweak (e.g. sector number)
 * @param[in] xts: The XTS structure
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int armce_xts_decrypt(const unsigned char *ct, unsigned long ptlen,
        unsigned char *pt, unsigned char *tweak, const symmetric_xts *xts)
{
    unsigned char PP[16], CC[16], T[16];
    unsigned long i, m, mo, lim;
    int err;

    /* check inputs */
    if (NULL == pt || NULL == ct || NULL == tweak || NULL == xts)
        return -1;

    /* get number of blocks */
    m = ptlen >> 4;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    mo = ptlen & 15;

    /* must have at least one full block */
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (m == 0) {
        return -1;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (mo == 0) {
        lim = m;
    } else {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        lim = m - 1;
    }

    /* if (aes_xts_decrypt_nblocks && lim > 0) { */
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (lim > 0) {
        /* use accelerated decryption for whole blocks */
        if ((err = aes_xts_decrypt_nblocks(ct, pt, lim, tweak, &xts->key1, &xts->key2)) != 0) {
            return err;
        }
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        ct += lim * 16;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        pt += lim * 16;

        /* tweak is encrypted on output */
        memcpy(T, tweak, sizeof(T));
    } else {
        /* encrypt the tweak */
        if ((err = rijndael_ecb_encrypt(tweak, T, &xts->key2)) != 0) {
            return err;
        }

#if 0
        for (i = 0; i < lim; i++) {
            if ((err = s_tweak_uncrypt(ct, pt, T, xts)) != 0) {
                return err;
            }
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            ct += 16;
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            pt += 16;
       }
#endif
    }

    /* if ptlen not divide 16 then */
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (mo > 0) {
        memcpy(CC, T, 16);
        xts_mult_x(CC);

        /* PP = tweak decrypt block m-1 */
        if ((err = s_tweak_uncrypt(ct, PP, CC, xts)) != 0) {
            return err;
        }

        /* Pm = first ptlen % 16 bytes of PP */
        for (i = 0; i < mo; i++) {
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            CC[i] = ct[16 + i];
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            pt[16 + i] = PP[i];
        }
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        for (; i < 16; i++) {
            CC[i] = PP[i];
        }

        /* Pm-1 = Tweak uncrypt CC */
        if ((err = s_tweak_uncrypt(CC, pt, T, xts)) != 0) {
            return err;
        }
    }

    /* Decrypt the tweak back */
    if ((err = rijndael_ecb_decrypt(T, tweak, &xts->key2)) != 0) {
        return err;
    }

    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_aes_xts_update(struct armce_aes_xts_ctx *c, int mode,
				 const uint8_t *data, size_t len, uint8_t *dst)
{
	int armce_res = 0;
    if (mode == ARMCE_AES_ENCRYPT) {
        armce_res = armce_xts_encrypt(data, len, dst, c->tweak, &c->state);
    } else if (mode == ARMCE_AES_DECRYPT) {
        armce_res = armce_xts_decrypt(data, len, dst, c->tweak, &c->state);
    } else {
        printf("The input mode must be ARMCE_AES_ENCRYPT or ARMCE_AES_DECRYPT\n");
        return -1;
    }

	if (armce_res)
		return -1;

	return 0;
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief 
 * 
 * @param[in] skey:  The symmetric key
 * 
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static void rijndael_done(symmetric_key *skey)
{
}

/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief  Terminate XTS state
 * 
 * @param[in] xts: The state to terminate
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int armce_xts_done(symmetric_xts *xts)
{
   if (NULL == xts)
       return -1;

   rijndael_done(&xts->key1);
   rijndael_done(&xts->key2);
   return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void armce_aes_xts_final(struct armce_aes_xts_ctx *ctx)
{
	armce_xts_done(&ctx->state);
    memset(ctx, 0, sizeof(*ctx));
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void armce_aes_xts_copy_state(struct armce_aes_xts_ctx *dst,
			       struct armce_aes_xts_ctx *src)
{
	memcpy(dst->tweak, src->tweak, sizeof(src->tweak));
	dst->state = src->state;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void armce_aes_xts_free_ctx(struct armce_aes_xts_ctx *ctx)
{
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(ctx);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_aes_xts_alloc_ctx(struct armce_aes_xts_ctx **ctx_ret)
{
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    *ctx_ret = (struct armce_aes_xts_ctx *)calloc(1, sizeof(struct armce_aes_xts_ctx));
	if (NULL == (*ctx_ret))
		return -1;

	return 0;
}
