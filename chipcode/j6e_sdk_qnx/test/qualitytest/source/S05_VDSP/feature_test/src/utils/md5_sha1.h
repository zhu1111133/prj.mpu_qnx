/*
 * @Author: zhangsc
 * @Date: 2020-05-09 14:30:45
 * @LastEditTime: 2020-05-09 17:26:38
 * @LastEditors: Please set LastEditors
 * @Description: In User Settings Edit
 * @FilePath: /testbench/hobot_module/src/tools/sha1.h
 */

/*
 * Cryptographic API.
 *
 * SHA1 Secure Hash Algorithm.
 *
 * Derived from cryptoapi implementation, adapted for in-place
 * scatterlist interface.
 *
 * Copyright (c) Alan Smithee.
 * Copyright (c) Andrew McDonald <andrew@mcdonald.org.uk>
 * Copyright (c) Jean-Francois Dive <jef@linuxbe.org>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the Free
 * Software Foundation; either version 2 of the License, or (at your option)
 * any later version.
 *
 */

#ifndef MD5_SHA1_H
#define MD5_SHA1_H

/*****************************************************************************/
/* File Includes                                                             */
/*****************************************************************************/
#if defined __linux__
#include <linux/types.h>
#elif defined __QNX__
// #include <sys/types.h>
#endif
/*****************************************************************************/
/* Constants Definitions                                                     */
/*****************************************************************************/
#define SHA1_DIGEST_SIZE    20
#define SHA1_HMAC_BLOCK_SIZE    64

#define SHA_DIGEST_WORDS 5
#define SHA_WORKSPACE_WORDS 80

#define MD5_DIGEST_LENGTH               (16)
/*****************************************************************************/
/* Export Function Declarations                                              */
/*****************************************************************************/

extern void md5(const uint8_t *addr, size_t len, uint8_t *digest);
extern void sha1(const uint8_t *addr, size_t len, uint8_t *digest);

#endif /* MD5_SHA1_H */

