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

/*****************************************************************************/
/* File Includes                                                             */
/*****************************************************************************/

#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "byteorder.h"

#define SHA1_DIGEST_SIZE    20
#define SHA1_HMAC_BLOCK_SIZE    64

#define SHA_DIGEST_WORDS 5
#define SHA_WORKSPACE_WORDS 80
/*
 * SHA transform algorithm, originally taken from code written by
 * Peter Gutmann, and placed in the public domain.
 */

/* The SHA f()-functions.  */

#define f1(x,y,z)   (z ^ (x & (y ^ z)))        /* x ? y : z */
#define f2(x,y,z)   (x ^ y ^ z)                 /* XOR */
#define f3(x,y,z)   ((x & y) + (z & (x ^ y))) /* majority */

/* The SHA Mysterious Constants */

#define K1  0x5A827999L            /* Rounds  0-19: sqrt(2) * 2^30 */
#define K2  0x6ED9EBA1L            /* Rounds 20-39: sqrt(3) * 2^30 */
#define K3  0x8F1BBCDCL            /* Rounds 40-59: sqrt(5) * 2^30 */
#define K4  0xCA62C1D6L            /* Rounds 60-79: sqrt(10) * 2^30 */

typedef struct
 {

uint64_t count;

uint32_t state[5];

uint8_t buffer[64];

} SHA1_CTX;


/**
 * rol32 - rotate a 32-bit value left
 * @word: value to rotate
 * @shift: bits to roll
 */
static inline uint32_t rol32(uint32_t word, unsigned int shift)
{

return (word << shift) | (word >> (32 - shift));

}



/**
 * ror32 - rotate a 32-bit value right
 * @word: value to rotate
 * @shift: bits to roll
 */
/*static inline uint32_t ror32(uint32_t word, unsigned int shift)
{
    return (word >> shift) | (word << (32 - shift));
}*/

/**
 * sha_transform - single block SHA1 transform
 *
 * @digest: 160 bit digest to update
 * @data:   512 bits of data to hash
 * @W:      80 words of workspace (see note)
 *
 * This function generates a SHA1 digest for a single 512-bit block.
 * Be warned, it does not handle padding and message digest, do not
 * confuse it with the full FIPS 180-1 digest algorithm for variable
 * length messages.
 *
 * Note: If the hash is security sensitive, the caller should be sure
 * to clear the workspace. This is left to the caller to avoid
 * unnecessary clears between chained hashing operations.
 */
void sha_transform(uint32_t * digest, const uint8_t * in, uint32_t * W)
{

uint32_t a, b, c, d, e, t, i;


for (i = 0; i < 16; i++)

W[i] = be32_to_cpu(((const uint32_t *)in)[i]);


for (i = 0; i < 64; i++)

W[i + 16] = rol32(W[i + 13] ^ W[i + 8] ^ W[i + 2] ^ W[i], 1);


a = digest[0];

b = digest[1];

c = digest[2];

d = digest[3];

e = digest[4];


for (i = 0; i < 20; i++) {

t = f1(b, c, d) + K1 + rol32(a, 5) + e + W[i];

e = d;
		d = c;
		c = rol32(b, 30);
		b = a;
		a = t;

}


for (; i < 40; i++) {

t = f2(b, c, d) + K2 + rol32(a, 5) + e + W[i];

e = d;
		d = c;
		c = rol32(b, 30);
		b = a;
		a = t;

}


for (; i < 60; i++) {

t = f3(b, c, d) + K3 + rol32(a, 5) + e + W[i];

e = d;
		d = c;
		c = rol32(b, 30);
		b = a;
		a = t;

}


for (; i < 80; i++) {

t = f2(b, c, d) + K4 + rol32(a, 5) + e + W[i];

e = d;
		d = c;
		c = rol32(b, 30);
		b = a;
		a = t;

}


digest[0] += a;

digest[1] += b;

digest[2] += c;

digest[3] += d;

digest[4] += e;

}



static void sha1_init(SHA1_CTX * ctx)
{

ctx->state[0] = 0x67452301;

ctx->state[1] = 0xEFCDAB89;

ctx->state[2] = 0x98BADCFE;

ctx->state[3] = 0x10325476;

ctx->state[4] = 0xC3D2E1F0;

}

static void sha1_update(SHA1_CTX * ctx, const uint8_t * data,
unsigned int len)
{

SHA1_CTX * sctx = ctx;

unsigned int partial, done;

const uint8_t *src;


partial = sctx->count & 0x3f;

sctx->count += len;

done = 0;

src = data;


if ((partial + len) > 63) {

uint32_t temp[SHA_WORKSPACE_WORDS];


if (partial) {

done = -partial;

memcpy(sctx->buffer + partial, data, done + 64);

src = sctx->buffer;

}


		do {

sha_transform(sctx->state, src, temp);

done += 64;

src = data + done;

} while (done + 63 < len);


memset(temp, 0, sizeof(temp));

partial = 0;

}

memcpy(sctx->buffer + partial, src, len - done);

}



/* Add padding and return the message digest. */
static void sha1_final(SHA1_CTX * ctx, uint8_t * out)
{

SHA1_CTX * sctx = ctx;

uint32_t * dst = (uint32_t *) out;

uint32_t i, index, padlen;

uint64_t bits;

static const uint8_t padding[64] = { 0x80, };


bits = cpu_to_be64(sctx->count << 3);


	    /* Pad out to 56 mod 64 */
	    index = sctx->count & 0x3f;

padlen = (index < 56) ? (56 - index) : ((64 + 56) - index);

sha1_update(ctx, padding, padlen);


	    /* Append length */
	    sha1_update(ctx, (const uint8_t *)&bits, sizeof(bits));


	    /* Store state in digest */
	    for (i = 0; i < 5; i++)

dst[i] = cpu_to_be32(sctx->state[i]);


	    /* Wipe context */
	    memset(sctx, 0, sizeof(*sctx));

}



/**
 * sha1_vector - SHA1 hash for data vector
 * @addr: Pointers to the data areas
 * @len: Lengths of the data
 * @mac: Buffer for the hash
 * Returns: none
 */
void sha1(const uint8_t * addr, size_t len, uint8_t * digest)
{

SHA1_CTX ctx = {
	0};


sha1_init(&ctx);

sha1_update(&ctx, addr, len);

sha1_final(&ctx, digest);

}

