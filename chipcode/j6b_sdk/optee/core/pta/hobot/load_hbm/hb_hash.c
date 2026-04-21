/*
 * hb_hash.c --- Horizon specified hash
 *
 * Copyright (C) 2020, Schspa, all rights reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */
#include <stdint.h>
#include <string.h>
#include "include/hb_hash.h"

#define MAKEAVECTOR				0
#define MAX_PROC_LEN			(32*1024)	   //63K, because IP limiation (2^64-1 byte...)
#define SHA256_SIZE	 			32			  //sha256 size is 256 bits-> 32 bytes
#define HASH_SET_BLOCK_SIZE		64		//sha256 block size is 512 bits -> 64 bytes
#define DDT_SINGLE_INSTANCE_SIZE 4
#define WD_TIMEOUT_VALUE		0x40000
#define CMD0_FIFO_RAISE			0x001
#define WD_TIMEOUT				0x1000
#define FIFO_STAT_EMPTY			0x80000000
#define JOB_IDX					1
#define HASH_SET_LV3_BLK_SZ		(MAX_PROC_LEN*MAX_PROC_LEN/SHA256_SIZE)	   // in the caes this size is 32M
#define HASH_SET_MAX_SZ		        (MAX_PROC_LEN*HASH_SET_LV3_BLK_SZ/SHA256_SIZE) // It's large enough

#define HASH_SRC_BUF_L2_NUM_MAX 32*32
#define LV3_HASH_SET_DBG              0
#define LV1_2_HASH_SET_DBG            0

uint8_t hash_src_buf_l1[MAX_PROC_LEN]
	__attribute__ ((aligned(MAX_PROC_LEN)));

uint8_t hash_src_buf_l2[MAX_PROC_LEN]
	__attribute__ ((aligned(MAX_PROC_LEN)));

#define lv3_final_blk_num(x, y) (x==(y-1))

/*
 * need two level hash tree.
 */
static int _hash_set_lv3(void *src, void *dst, unsigned long src_len, hash_provider provider)
{
	int ret;
	unsigned long curr_len = 0, chunk_len = 0;
	//make it align to hash_block_size
	unsigned long hash_set_blk_mod = 0;
	unsigned long hash_set_blk_num = 0;
	unsigned int i = 0, j = 0;
	unsigned int hash_set_lv3 = 0, hash_set_blk_lv3_num = 0, hash_set_blk_lv3_mod = 0;
	unsigned int hash_set_l2_sz, l2_sz_mod;
	unsigned int hash_set_l3_sz; //, l3_sz_mod;
	hash_set_blk_num = src_len / MAX_PROC_LEN;
	hash_set_blk_mod = src_len % MAX_PROC_LEN;

	if (hash_set_blk_mod != 0)
		hash_set_blk_num += 1;

	if (src_len > HASH_SET_LV3_BLK_SZ) {
		hash_set_lv3 = 1;
		hash_set_blk_lv3_num = src_len/HASH_SET_LV3_BLK_SZ;
		hash_set_blk_lv3_mod = src_len%HASH_SET_LV3_BLK_SZ;

		if (hash_set_blk_lv3_mod !=0 )
			hash_set_blk_lv3_num ++;

		hash_set_blk_num = MAX_PROC_LEN/SHA256_SIZE;
	} else {
		hash_set_blk_lv3_num = 1;
	}

#if LV3_HASH_SET_DBG
	IMSG("xxx hash_set_blk_lv3_num = %d\n", hash_set_blk_lv3_num);
#endif
	for (j = 0; j < hash_set_blk_lv3_num; j++) {

		if (lv3_final_blk_num(j, hash_set_blk_lv3_num)) {

#if LV3_HASH_SET_DBG
			IMSG("final l3 blk process!\n");
#endif
			if (hash_set_blk_lv3_mod == 0)
				hash_set_blk_num = MAX_PROC_LEN/SHA256_SIZE;
			else {
				hash_set_blk_num = hash_set_blk_lv3_mod/MAX_PROC_LEN;
				hash_set_blk_mod = hash_set_blk_lv3_mod%MAX_PROC_LEN;
				if (hash_set_blk_mod != 0)
					hash_set_blk_num ++;
			}
		}

		for (i = 0; i < hash_set_blk_num; i++) {
			if ((src_len - curr_len) < MAX_PROC_LEN)
				chunk_len = src_len - curr_len;
			else
				chunk_len = MAX_PROC_LEN;
#if LV3_HASH_SET_DBG
			IMSG("hash_set_blk_num = %ld still in part src = %p, dst = %p len = %lx\n", hash_set_blk_num, src, dst + (SHA256_SIZE * i) + (HASH_SET_LV3_BLK_SZ * j), chunk_len);
#endif
			ret = provider(src, chunk_len, hash_src_buf_l1 + SHA256_SIZE * i);
			if (ret)
				return ret;

#if LV3_HASH_SET_DBG
			IMSG("l1 hash result: (%d %d)\n", i, j);
			for (int t=0;t<8; t++)
				IMSG("%x ", *(unsigned int *)(((hash_src_buf_l1 + (SHA256_SIZE * i) ))+t*4));
			IMSG("\n");

			IMSG("l1 dst = %p\n", dst + (SHA256_SIZE * i) + (HASH_SET_LV3_BLK_SZ * j));
#endif
			src += chunk_len;
			curr_len += chunk_len;
		}

		if (src_len > MAX_PROC_LEN) {
			hash_set_l2_sz = hash_set_blk_num * SHA256_SIZE;
			l2_sz_mod = hash_set_l2_sz % HASH_SET_BLOCK_SIZE;

			if (l2_sz_mod != 0) {
				if (hash_set_l2_sz <= sizeof(hash_src_buf_l1) - SHA256_SIZE)
					memset( (void *)(hash_src_buf_l1+hash_set_l2_sz), 0, SHA256_SIZE);
				hash_set_l2_sz =
					hash_set_l2_sz + HASH_SET_BLOCK_SIZE - l2_sz_mod;
			}

#if LV3_HASH_SET_DBG
			for (int b=0;b<16; b++)
				IMSG("%x ", *(unsigned int *)((  (hash_src_buf_l2 + SHA256_SIZE * j) + b*4)));
			IMSG("\n");
#endif
			ret = provider(hash_src_buf_l1, hash_set_l2_sz, (hash_src_buf_l2 + SHA256_SIZE * j));
			if (ret)
				return ret;

#if LV3_HASH_SET_DBG
			IMSG("l2 hash result src = %p, dst = %p, len = %x\n", dst + (HASH_SET_LV3_BLK_SZ * j), dst + SHA256_SIZE * j, hash_set_l2_sz);
			for (int b=0;b<8; b++)
				IMSG("%x \n", *(unsigned int *)((  (hash_src_buf_l2 + SHA256_SIZE * j)  + b*4)));
#endif

		}

		if (hash_set_lv3) {
			if (lv3_final_blk_num(j, hash_set_blk_lv3_num)) {

				// hash_block_size = hash_sisze*2, so if hash number is odd number, that means we need to add a padding for align to hash_block_size
				if (hash_set_blk_lv3_num % 2 == 0)
					hash_set_l3_sz = hash_set_blk_lv3_num*SHA256_SIZE;
				else {

					hash_set_l3_sz = (hash_set_blk_lv3_num+1)*SHA256_SIZE;
					// the value of padding number is 0, we need to make sure the data of padding area is 0,
					//IMSG("zero the address = %x\n", dst + SHA256_SIZE * (hash_set_blk_lv3_num));
					memset( (void *)(hash_src_buf_l2 + SHA256_SIZE * (hash_set_blk_lv3_num)), 0, SHA256_SIZE);
				}

				ret = provider(hash_src_buf_l2, hash_set_l3_sz, dst);
				if (ret)
					return ret;

#if LV3_HASH_SET_DBG
				IMSG("l3 hash result src = %p, dst = %p, len = %x\n", dst, dst, hash_set_l3_sz);
				for (int b=0;b<8; b++)
					IMSG("%x \n", *(unsigned int *)((  (dst)  + b*4)));
#endif

			}
		}
	}

	return 0;
}


/*
 * only need one level hash tree.
 */
static int _hash_set_lv1_2(void *src, void *dst, unsigned long src_len,
			hash_provider provider)
{
	//make it align to hash_block_size
	unsigned long curr_len = 0, chunk_len = 0;
	unsigned long hash_set_blk_mod = 0;
	unsigned long hash_set_blk_num = 0;
	unsigned int i = 0;
	unsigned int hash_set_l2_sz, l2_sz_mod;
	int ret;
	hash_set_blk_num = src_len / MAX_PROC_LEN;
	hash_set_blk_mod = src_len % MAX_PROC_LEN;

	if (hash_set_blk_mod != 0)
		hash_set_blk_num += 1;

	for (i = 0; i < hash_set_blk_num; i++) {
		if ((src_len - curr_len) < MAX_PROC_LEN)
			chunk_len = src_len - curr_len;
		else
			chunk_len = MAX_PROC_LEN;
#if LV1_2_HASH_SET_DBG
		IMSG("still in part src = %p, dst = %p len = %lx at loop %d\n", src, dst + SHA256_SIZE*i, chunk_len, i);
#endif
		ret = provider(src, chunk_len, hash_src_buf_l1 + SHA256_SIZE * i);
		if (ret)
			return ret;


#if LV1_2_HASH_SET_DBG
		int h;
		for (h=0;h<8;h++)
			IMSG("0x%x ", *(unsigned int*)(dst + SHA256_SIZE * i + h*4));
		IMSG("\n");
#endif

		src += chunk_len;
		curr_len += chunk_len;
	}

	hash_set_l2_sz = hash_set_blk_num * SHA256_SIZE;
	l2_sz_mod = hash_set_l2_sz % HASH_SET_BLOCK_SIZE;

	if (l2_sz_mod != 0) {
		// the hash_set_l2_sz is either 32 or 64, if l2_sz_mod == 0,
		// it means hash_set_l2_sz = 64, we must clear the padding
		// area for the 32 byte size case

		memset((void *)(hash_src_buf_l1 + hash_set_l2_sz), 0,
			l2_sz_mod);

		hash_set_l2_sz =
			hash_set_l2_sz + HASH_SET_BLOCK_SIZE - l2_sz_mod;
	}
#if LV1_2_HASH_SET_DBG
	int g;
	IMSG("XXX siz= %d\n", hash_set_l2_sz);
	for (g = 0; g < 128; g++)
		IMSG("0x%x ", *(unsigned int *)(dst + g * 4));
	IMSG("\n");
#endif
	ret = provider(hash_src_buf_l1, hash_set_l2_sz, dst);
	if (ret)
		return ret;

	return 0;
}

/*cal hash tree function, sha256 is only the subfunc*/
int hb_hash(void *src, size_t len, void *dst, hash_provider provider)
{
	if (len > HASH_SET_LV3_BLK_SZ)
		return _hash_set_lv3(src, dst, len, provider);
	else if (len > MAX_PROC_LEN)
		return _hash_set_lv1_2(src, dst, len, provider);
	else
		return provider(src, len, dst);
}
