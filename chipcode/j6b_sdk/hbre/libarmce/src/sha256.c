// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (C) 2018, ARM Limited
 * Copyright (C) 2019, Linaro Limited
 */

#include <limits.h>

#include "crypto_accel.h"
#include "sha256.h"

 /**
  * @NO{S06E01C04U}
  * @ASIL{B}
  * @brief  SHA-256 context setup
  * 
  * @param[in/out] ctx: aes context
  * @param[in/out] is224: is 224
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
static int armce_sha256_starts_ret(armce_sha256_context *ctx, int is224)
{
    if (NULL == ctx)
        return -1;

    if (is224 != 0 && is224 != 1)
        return -1;

    ctx->total[0] = 0;
    ctx->total[1] = 0;

    if (is224 == 0) {
        /* SHA-256 */
        ctx->state[0] = 0x6A09E667;
        ctx->state[1] = 0xBB67AE85;
        ctx->state[2] = 0x3C6EF372;
        ctx->state[3] = 0xA54FF53A;
        ctx->state[4] = 0x510E527F;
        ctx->state[5] = 0x9B05688C;
        ctx->state[6] = 0x1F83D9AB;
        ctx->state[7] = 0x5BE0CD19;
    } else {
        /* SHA-224 */
        ctx->state[0] = 0xC1059ED8;
        ctx->state[1] = 0x367CD507;
        ctx->state[2] = 0x3070DD17;
        ctx->state[3] = 0xF70E5939;
        ctx->state[4] = 0xFFC00B31;
        ctx->state[5] = 0x68581511;
        ctx->state[6] = 0x64F98FA7;
        ctx->state[7] = 0xBEFA4FA4;
    }

    ctx->is224 = is224;

    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_sha256_init(armce_sha256_context *ctx)
{
    memset(ctx, 0, sizeof(armce_sha256_context));
    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_sha256_starts(armce_sha256_context *ctx,
                            int is224)
{
    return armce_sha256_starts_ret(ctx, is224);
}

static int armce_internal_sha256_process(armce_sha256_context *ctx,
				    const unsigned char data[64])
{
	if (NULL == ctx || NULL == data)
        return -1;

	crypto_accel_sha256_compress(ctx->state, data, 1);

	return 0;
}

 /**
  * @NO{S06E01C04U}
  * @ASIL{B}
  * @brief SHA-256 process buffer
  * 
  * @param[in/out] ctx: aes context
  * @param[in/out] input: The input data
  * @param[in/out] ilen: The input length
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
static int armce_sha256_update_ret(armce_sha256_context *ctx,
                               const unsigned char *input,
                               size_t ilen)
{
    int ret = -1;
    size_t fill;
    uint32_t left;

    if (NULL == ctx || NULL == input)
        return -1;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (ilen == 0)
        return 0;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    left = ctx->total[0] & 0x3F;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
    fill = (size_t)(64 - left);

    ctx->total[0] += (uint32_t) ilen;
    ctx->total[0] &= 0xFFFFFFFF;

    if (ctx->total[0] < (uint32_t) ilen)
        ctx->total[1]++;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (left && ilen >= fill) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
        memcpy(ctx->buffer + left, input, fill);

        if((ret = armce_internal_sha256_process(ctx, ctx->buffer)) != 0)
            return ret;

        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        input += fill;
        ilen  -= fill;
        left = 0;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    while (ilen >= 64) {
        if((ret = armce_internal_sha256_process(ctx, input)) != 0)
            return ret;

        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        input += 64;
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        ilen  -= 64;
    }

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if(ilen > 0)
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
        memcpy(ctx->buffer + left, input, ilen);

    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_sha256_update(armce_sha256_context *ctx,
                            const unsigned char *input,
                            size_t ilen)
{
    return armce_sha256_update_ret(ctx, input, ilen);
}

/*
 * SHA-256 final digest
 */
/**
 * @NO{S06E01C04U}
 * @ASIL{B}
 * @brief SHA-256 final digest
 * 
 * @param[in/out] ctx: aes context
 * @param[in/out] output: the output data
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int armce_sha256_finish_ret(armce_sha256_context *ctx,
                               unsigned char output[32])
{
    int ret = -1;
    uint32_t used;
    uint32_t high, low;

    if (NULL == ctx || NULL == output)
        return ret;

    /*
     * Add padding: 0x80 then 0x00 until 8 bytes remain for the length
     */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    used = ctx->total[0] & 0x3F;

    ctx->buffer[used++] = 0x80;

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (used <= 56) {
        /* Enough room for padding + length in current block */
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        memset(ctx->buffer + used, 0, (unsigned int)(56 - used));
    } else {
        /* We'll need an extra block */
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        memset(ctx->buffer + used, 0, (unsigned int)(64 - used));

        if ((ret = armce_internal_sha256_process(ctx, ctx->buffer)) != 0)
            return ret;

        memset(ctx->buffer, 0, 56);
    }

    /*
     * Add message length
     */
    high = (ctx->total[0] >> 29)
         | (ctx->total[1] <<  3);
    low  = (ctx->total[0] <<  3);

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ARMCE_PUT_UINT32_BE(high, ctx->buffer, 56);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ARMCE_PUT_UINT32_BE(low,  ctx->buffer, 60);

    if ((ret = armce_internal_sha256_process(ctx, ctx->buffer)) != 0)
        return ret;

    /*
     * Output final state
     */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ARMCE_PUT_UINT32_BE(ctx->state[0], output,  0);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ARMCE_PUT_UINT32_BE(ctx->state[1], output,  4);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ARMCE_PUT_UINT32_BE(ctx->state[2], output,  8);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ARMCE_PUT_UINT32_BE(ctx->state[3], output, 12);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ARMCE_PUT_UINT32_BE(ctx->state[4], output, 16);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ARMCE_PUT_UINT32_BE(ctx->state[5], output, 20);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ARMCE_PUT_UINT32_BE(ctx->state[6], output, 24);

    if (ctx->is224 == 0)
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        ARMCE_PUT_UINT32_BE(ctx->state[7], output, 28);

    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_sha256_final(armce_sha256_context *ctx,
                            unsigned char output[32])
{
    return armce_sha256_finish_ret(ctx, output);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_sha256_free(armce_sha256_context *ctx)
{
    if(ctx == NULL)
        return -1;

    memset(ctx, 0, sizeof(armce_sha256_context));
    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int armce_sha256_clone(armce_sha256_context *dst,
                           const armce_sha256_context *src)
{
    if (NULL == dst || NULL == src)
        return -1;

    *dst = *src;
    return 0;
}
