// SPDX-License-Identifier: GPL-2.0+
/*
 * Hobot memory map driver
 *
 * Copyright (c) 2025 Horizon Robotics Co., Ltd
 */

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <mach/hobot_mmap.h>
#include <sort.h>

struct mm_region map[HOBOT_MAX_MMAP_REGIONS] __section(".data");
struct mm_region *mem_map __section(".data");

static uint32_t init_mem_map(struct mm_region* map, struct j6_ddr_info *bank)
{
	uint32_t i;

	for (i = 0U; i < J6X_CFG_MAX_DDR_BANK; i++) {
		if (bank[i].size == 0UL)
			break;

		map[i].virt  = bank[i].start;
		map[i].phys  = bank[i].start;
		map[i].size  = bank[i].size;
		map[i].attrs = MMAP_DDR_BANK_ATTR;
	}

	return i;
}

/* Sort memory regions by start address */
static int mem_cmp(const void *a, const void *b)
{
	const struct mm_region *ma = a;
	const struct mm_region *mb = b;

	if (ma->virt < mb->virt)
		return -1;

	if (ma->virt > mb->virt)
		return 1;

	return 0;
}

/*
 * carve_mem_region_inplace - carve regions B out of regions A (in-place)
 *
 * @A:     memory regions array, input and output
 * @A_cnt: pointer to number of valid entries in A
 * @A_max: max number of entries A[] can hold
 * @B:     regions to remove (will be sorted internally)
 * @B_cnt: number of regions in B (must NOT overlap each other)
 *
 * Return: 0 on success, -1 if A_max is insufficient
 */
static int carve_mem_region_inplace(struct mm_region *A, uint32_t *A_cnt,
				    uint32_t A_max, struct mm_region *B, uint32_t B_cnt)
{
	/* Temporary result buffer */
	struct mm_region out[A_max];
	uint32_t out_cnt = 0;
	uint32_t i, j;
	unsigned long a_start;
	unsigned long a_end;
	unsigned long cur;
	unsigned long attr;
	unsigned long b_start;
	unsigned long b_end;

	if (*A_cnt >= A_max) {
		printf("ERROR: A_cnt(%d) >= A_max(%d)\n", *A_cnt, A_max);
		return -1;
	}

	if (B_cnt == 0U) {
		/* Nothing to carve */
		debug("INFO: no carve regions, skip memory carve\n");
		return 0;
	}

	/* Step 1: sort B so we can carve from left to right */
	qsort(B, B_cnt, sizeof(*B), mem_cmp);

	/* Step 2: carve each A region independently */
	for (i = 0; i < *A_cnt; i++) {
		a_start = A[i].virt;
		a_end   = A[i].virt + A[i].size;
		cur     = a_start;
		attr    = A[i].attrs;

		for (j = 0; j < B_cnt && cur < a_end; j++) {
			b_start = B[j].virt;
			b_end   = B[j].virt + B[j].size;

			/* B is completely before current cursor */
			if (b_end <= cur)
				continue;

			/* B is completely after this A region */
			if (b_start >= a_end)
				break;

			/*
			 * Safe region:
			 * [cur, b_start) is not covered by any previous or future B
			 */
			if (cur < b_start) {
				if (out_cnt >= A_max) {
					printf("%s:%d ERROR: memory carve overflow: A_max=%d\n",
							__func__, __LINE__, A_max);
					return -ENOMEM;
				}

				out[out_cnt].virt = cur;
				out[out_cnt].phys = cur;
				out[out_cnt].size  = b_start - cur;
				out[out_cnt].attrs = attr;
				out_cnt++;
			}

			/* Skip over carved region */
			if (b_end > cur)
				cur = b_end;
		}

		/* Remaining tail part of A */
		if (cur < a_end) {
			if (out_cnt >= A_max) {
				printf("%s:%d ERROR: memory carve overflow: A_max=%d\n",
				       __func__, __LINE__, A_max);
				return -ENOMEM;
			}

			out[out_cnt].virt = cur;
			out[out_cnt].phys = cur;
			out[out_cnt].size  = a_end - cur;
			out[out_cnt].attrs = attr;
			out_cnt++;
		}
	}

	/* Step 3: overwrite A with carved result */
	memcpy(A, out, out_cnt * sizeof(*A));
	*A_cnt = out_cnt;

	return 0;
}

static uint32_t append_mem_region(struct mm_region *map, uint32_t m_size, uint32_t max,
				  struct mm_region *append, uint32_t a_size)
{
	uint32_t i;
	uint32_t idx = m_size;

	for (i = 0U; i < a_size; i++) {
		if (idx == max)
			break;

		memcpy(&map[idx], &append[i], sizeof(*map));
		idx++;
	}

	return idx;
}

void build_mem_map(void)
{
	struct j6_ddr_info *p_ddr_bank = NULL;
	uint32_t size = 0;
	int ret = 0;

	p_ddr_bank = DDR_BANK_P;
	if (p_ddr_bank == NULL) {
		printf("%s: ddr bank empty\n", __func__);
		return;
	}

	size = init_mem_map(map, p_ddr_bank);

	ret = carve_mem_region_inplace(map, &size, HOBOT_MAX_MMAP_REGIONS,
				       hb_secure_region, hb_secure_region_num);
	if (ret)
		return;

	size = append_mem_region(map, size, HOBOT_MAX_MMAP_REGIONS,
				 hb_extern_region, hb_extern_region_num);

	mem_map = map;
}
