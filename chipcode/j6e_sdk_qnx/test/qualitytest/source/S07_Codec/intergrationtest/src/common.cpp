#ifdef __cplusplus
extern "C" {
#endif				/* __cplusplus */
#include <libavutil/md5.h>
#ifdef __cplusplus
}
#endif				/* __cplusplus */
//#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <sys/mman.h>
#include "include/common.h"

#define TAG "[COMMON]"

using namespace ::testing;

int allocate_ion_mem(int fd, ion_buffer_t *vb)
{
	int ret = 0;
	int64_t hbmem_flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
							HB_MEM_USAGE_PRIV_HEAP_DMA;
	hb_mem_common_buf_t com_buf = {0, };

	if (fd <= 0 || !vb) {
		printf("%s Invalid ion handle(%d) or buffer handle(%p).\n",
			TAG, fd, vb);
		return -1;
	}

	ret = hb_mem_alloc_com_buf(vb->size, hbmem_flags, &com_buf);
	if (ret != 0) {
		printf("%s Failed to allocate ion memory.(%d)\n",
			TAG, ret);
		return -1;
	}

	vb->fd = com_buf.fd;
	vb->handle = 0;
	vb->phys_addr = com_buf.phys_addr;
	vb->virt_addr = (uint64_t)com_buf.virt_addr;

	return ret;
}

int release_ion_mem(int fd, ion_buffer_t *vb)
{
	int32_t ret;

	if (fd <= 0 || !vb) {
		printf("%s Invalid ion handle(%d) or buffer handle(%p).\n",
			TAG, fd, vb);
		return -1;
	}

	ret = hb_mem_free_buf(vb->fd);

	return ret;
}

uint64_t osal_gettime(void)
{
	struct timespec tp;

	clock_gettime(CLOCK_MONOTONIC, &tp);

	return ((uint64_t)tp.tv_sec*1000 + tp.tv_nsec/1000000);
}

uint64_t osal_gettimeus(void)
{
	struct timespec tp;

	clock_gettime(CLOCK_MONOTONIC, &tp);

	return ((uint64_t)tp.tv_sec*1000000 + tp.tv_nsec/1000);
}

int compare_md5_value(int md5Size, FILE* md5TargetFile,
			uint8_t *srcDataVir, int srcLen)
{
	int idx, ret = 0;
	uint8_t md5TargetVal[MD5_SIZE] = {0,};

	for (idx = 0; idx < md5Size*2; idx++) {
		uint8_t c, v;
		if (feof(md5TargetFile)) {
			printf("%s No more md5 value(idx=%d).\n", TAG, idx);
			return -1;
		}
		if (fscanf(md5TargetFile, "%c", &c) <= 0) {
			printf("%s scan md5 value failed.\n", TAG);
			return -1;
		}
		v = (c <= '9' ? c - '0' : c - 'a' + 10);
		if (idx & 1) {
			md5TargetVal[idx / 2] |= v;
		} else {
			md5TargetVal[idx / 2] = v << 4;
		}
	}
	uint8_t md5CurVal[MD5_SIZE] = {0,};
	av_md5_sum(md5CurVal, srcDataVir, srcLen);
	for (idx = 0; idx < md5Size; idx++) {
		if (md5CurVal[idx] != md5TargetVal[idx]) {
			printf("%s Mismatch md5 index=%d src=0x%x target=0x%x.\n",
				TAG, idx, md5CurVal[idx], md5TargetVal[idx]);
			break;
		}
	}
	if (idx == md5Size) {
		ret = 1;
	} else {
		ret = 0;
		printf("%s Target md5: ", TAG);
		for (idx = 0; idx < md5Size; idx++) {
			printf("%02x", md5TargetVal[idx]);
		}
		printf("\n");
		printf("%s Current md5(src vir %p, len %d): ", TAG, srcDataVir, srcLen);
		for (idx = 0; idx < md5Size; idx++) {
			printf("%02x", md5CurVal[idx]);
		}
		printf("\n");
	}
	return ret;
}

void store_md5_value(uint8_t* md5ValBuffer, uint8_t *srcDataVir, int32_t srcLen)
{
       av_md5_sum(md5ValBuffer, srcDataVir, srcLen);
       printf("%s Current md5(src vir %p, len %d): ", TAG, srcDataVir, srcLen);
	   for (int32_t idx = 0; idx < MD5_SIZE; idx++) {
               printf("%02x", md5ValBuffer[idx]);
       }
       printf("\n");
}
