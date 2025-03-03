/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdbool.h>

#include "hb_pcie.h"
#include "common.h"


static int32_t bar_speed_test(int32_t handle, enum bar_test_mode test_mode, uint64_t loop)
{
	int ret;
	struct timeval ts, te;
	char *buf;
	int i;
	double diff;
	int test_size;
	int bar_offset = 0;

	test_size = TEST_BAR_SIZE;

	buf = (char *)malloc(test_size * 2);
	if (!buf) {
		printf("malloc %d failed\n", test_size * 2);
		return -1;
	}
	memset(buf, 0x55, test_size);

	if (test_mode == BAR_READ_TEST) {
		ret = hb_pcie_bar_write(handle, bar_offset, buf, test_size);
		if (ret) {
			printf("bar write failed\n");
			free(buf);
			return -1;
		}
		memset(buf + test_size, 0xaa, test_size);
	}

	gettimeofday(&ts, NULL);
	for (i = 0; i < loop; i++) {
		if (test_mode == BAR_READ_TEST) {
			ret = hb_pcie_bar_read(handle, bar_offset, buf + test_size, test_size);
		} else {
			ret = hb_pcie_bar_write(handle, bar_offset, buf, test_size);
		}

		if (ret) {
			printf("bar write/read failed\n");
			free(buf);
			return -1;
		}
	}
	gettimeofday(&te, NULL);

	diff = (te.tv_sec -ts.tv_sec) * 1000000 + (te.tv_usec - ts.tv_usec);

	printf("BAR %s :%0.1fMB/s\n", test_mode == BAR_READ_TEST ? "read":"write",
						((test_size * loop * 1000000) >> 20) / diff);

	if (test_mode == BAR_READ_TEST) {
		if (memcmp(buf, buf + test_size, test_size)) {
			printf("read data err\n");
		}
	}

	free((void *)buf);

	return 0;
}

static int32_t bar_test(int32_t handle, uint64_t loop)
{
	int32_t ret;
	uint32_t len;
	int64_t i;
	int64_t offset = 0;
	uint64_t bar_size;
	char *buf1, *buf2;

	bar_size = TEST_BAR_SIZE;
	buf1 = (char *)malloc(bar_size * 2);
	if (!buf1) {
		printf("malloc %lu failed\n", bar_size * 2);
		return -1;
	}
	buf2 = buf1 + bar_size;

	for (i = 0; i <= loop; i++) {
		len = rand() % bar_size + 1;
		offset = rand() % (bar_size - len);

		(void)memset(buf1, i, len);
		ret = hb_pcie_bar_write(handle, offset, buf1, len);
		if (ret) {
			printf("bar write failed\n");
			free(buf1);
			return -1;
		}
		(void)memset(buf2, 0xff, len);
		ret = hb_pcie_bar_read(handle, offset, buf2, len);
		if (ret) {
			printf("bar read failed\n");
			free(buf1);
			return -1;
		}
		if (memcmp(buf1, buf2, len)) {
			printf("BAR test @%lx(len:%x) failed\n", (unsigned long int)offset, (unsigned int)len);
			free(buf1);
			return -1;
		}
	}

	printf("BAR test success\n");
	free(buf1);

	return 0;
}

static int32_t p2p_bar_test(int handle, enum bar_test_mode test_mode, uint32_t bid, uint32_t cdid, int loop)
{
	int ret;
	uint32_t len;
	int64_t i;
	int64_t offset = 0;
	uint64_t bar_size;
	char *buf1, *buf2;
	uint64_t local_dma_buf_phys;
	uint64_t local_dma_buf_iova;
	bar_size = TEST_BAR_SIZE;

	ret = hb_pcie_p2p_connect(handle, cdid, bid);
	if (ret) {
		printf("pcie p2p connect fail %d\n", ret);
		return -1;
	}

	ret = hb_pcie_p2p_bar_request(handle, "p2p_test_bar", bar_size, PCIE_UBAR_SHARED_FLAG);
	if(ret) {
		printf("pcie p2p bar request fail %d\n", ret);
		goto err_bar_request;
	}

	if (test_mode > NORMAL_BAR_TEST_MODE_ID) {
		ret = hb_pcie_mem_alloc(handle, bar_size * 2, 0, &local_dma_buf_phys, &local_dma_buf_iova, (void **)&buf1);
		if (ret) {
			printf("pcie mem alloc fail %d\n", ret);
			goto err_mem_alloc;
		}
	} else {
		buf1 = (char *)malloc(bar_size * 2);
	}
	if (!buf1) {
		printf("malloc %lu failed\n", bar_size * 2);
		goto err_mem_alloc;
	}
	buf2 = buf1 + bar_size;

	for (i = 0; i <= loop; i++) {
		offset = 0;
		len = bar_size;

		memset(buf1, 0xab, len);
		if (test_mode > NORMAL_BAR_TEST_MODE_ID) {
			ret = hb_pcie_p2p_dma_bar_write(handle, local_dma_buf_iova, offset, len);
		} else {
			ret = hb_pcie_p2p_bar_write(handle, offset, buf1, len);
		}

		if (ret) {
			printf("bar write failed\n");
			goto err_bar_rw;
		}
		memset(buf2, 0xff, len);
		if (test_mode > NORMAL_BAR_TEST_MODE_ID) {
			ret = hb_pcie_p2p_dma_bar_read(handle, local_dma_buf_iova + bar_size, offset, len);
		} else {
			ret = hb_pcie_p2p_bar_read(handle, offset, buf2, len);
		}
		if (ret) {
			printf("bar read failed\n");
			goto err_bar_rw;
		}
		if (memcmp(buf1, buf2, len)) {
			printf("BAR test @%lx(len:%x) failed\n", (unsigned long int)offset, (unsigned int)len);
			ret = -1;
			goto err_bar_rw;
		}
	}

	printf("p2p BAR test success\n");
	ret = 0;

err_bar_rw:
	if (test_mode > NORMAL_BAR_TEST_MODE_ID) {
		hb_pcie_mem_free(handle, bar_size * 2, local_dma_buf_iova, (void *)buf1);
	} else {
		free(buf1);
	}
err_mem_alloc:
	hb_pcie_p2p_bar_release(handle);
err_bar_request:
	hb_pcie_p2p_disconnect(handle);

	return ret;
}

static int32_t p2p_bar_speed_test(int32_t handle, enum bar_test_mode test_mode,
								 uint32_t bid, uint32_t cdid, uint64_t loop)
{
	int i;
	int ret;
	struct timeval ts, te;
	char *buf;
	double diff;
	int test_size;
	int bar_offset = 0;
	uint64_t local_dma_buf_phys;
	uint64_t local_dma_buf_iova;
	bool read_flag = false;

	test_size = TEST_BAR_SIZE;
	if ((test_mode == BAR_READ_TEST) || (test_mode == BAR_DMA_READ_TEST)) {
		read_flag = true;
	}

	ret = hb_pcie_p2p_connect(handle, cdid, bid);
	if (ret) {
		printf("pcie p2p connect fail %d\n", ret);
		return -1;
	}

	ret = hb_pcie_p2p_bar_request(handle, "p2p_test_bar\n", test_size, PCIE_UBAR_SHARED_FLAG);
	if(ret) {
		printf("pcie p2p bar request fail %d\n", ret);
		goto err_bar_request;
	}

	if (test_mode > NORMAL_BAR_TEST_MODE_ID) {
		ret = hb_pcie_mem_alloc(handle, test_size * 2, 0, &local_dma_buf_phys, &local_dma_buf_iova, (void **)&buf);
		if (ret) {
			printf("pcie mem alloc fail %d\n", ret);
			goto err_mem_alloc;
		}
	} else {
		buf = (char *)malloc(test_size * 2);
	}
	if (!buf) {
		printf("malloc bur failed\n");
		ret = -1;
		goto err_mem_alloc;
	}

	memset(buf, 0x55, test_size);

	if (read_flag) {
		if (test_mode > NORMAL_BAR_TEST_MODE_ID) {
			ret = hb_pcie_p2p_dma_bar_write(handle, local_dma_buf_iova, bar_offset, test_size);
		} else {
			ret = hb_pcie_p2p_bar_write(handle, bar_offset, buf, test_size);
		}
		if (ret) {
			printf("bar write failed\n");
			goto err_bar_rw;
		}
		memset(buf + test_size, 0xaa, test_size);
	}

	gettimeofday(&ts, NULL);
	for (i = 0; i < loop; i++) {
		if (read_flag) {
			if (test_mode > NORMAL_BAR_TEST_MODE_ID) {
				ret = hb_pcie_p2p_dma_bar_read(handle, local_dma_buf_iova + test_size, bar_offset, test_size);
			} else {
				ret = hb_pcie_p2p_bar_read(handle, bar_offset, buf + test_size, test_size);
			}
		} else {
			if (test_mode > NORMAL_BAR_TEST_MODE_ID) {
				ret = hb_pcie_p2p_dma_bar_write(handle, local_dma_buf_iova, bar_offset, test_size);
			} else {
				ret = hb_pcie_p2p_bar_write(handle, bar_offset, buf, test_size);
			}
		}
		if (ret) {
			printf("bar write failed\n");
			goto err_bar_rw;
		}
	}
	gettimeofday(&te, NULL);

	diff = (te.tv_sec -ts.tv_sec) * 1000000 + (te.tv_usec - ts.tv_usec);

	printf("BAR %s :%0.1fMB/s\n", read_flag?"read":"write",
							((test_size * loop * 1000000) >> 20) / diff);

	if (read_flag) {
		if (memcmp(buf, buf + test_size, test_size)) {
			printf("read data err\n");
		}
	}

	ret = 0;

err_bar_rw:
	if (test_mode > NORMAL_BAR_TEST_MODE_ID) {
		hb_pcie_mem_free(handle, test_size * 2, local_dma_buf_iova, (void *)buf);
	} else {
		free(buf);
	}
err_mem_alloc:
	hb_pcie_p2p_bar_release(handle);
err_bar_request:
	hb_pcie_p2p_disconnect(handle);

	return ret;
}

uint32_t pcie_bar_test(struct test_information *test_info)
{
	int32_t handle;
	int32_t ret;

	if (test_info->bar_info.bar_test_mode > BAR_TEST_MODE_MAX_ID) {
		printf("bar test mode invalid\n");
		return -1;
	}

	test_info->bar_info.bar_name_index = 0;
	handle = test_basic_info_init(test_info, NORMAL_BAR_OPS);
	if (handle < 0) {
		printf("basic info init fail\n");
		return -1;
	}

	if (test_info->p2p_info.p2p_test_flag == true) {
		if (test_info->bar_info.bar_loop >= 10) {
			ret = p2p_bar_speed_test(handle, test_info->bar_info.bar_test_mode, test_info->p2p_info.p_bid,
								test_info->p2p_info.p_cdid, test_info->bar_info.bar_loop);
		} else {
			ret = p2p_bar_test(handle, test_info->bar_info.bar_test_mode, test_info->p2p_info.p_bid,
												test_info->p2p_info.p_cdid, test_info->bar_info.bar_loop);
		}
	} else {
		if (test_info->bar_info.bar_test_mode > NORMAL_BAR_TEST_MODE_ID) {
			printf("bar test mode invalid\n");
			ret = -1;
			goto err_bar_test;
		}
		if (test_info->bar_info.bar_loop > 10) {
			ret = bar_speed_test(handle, test_info->bar_info.bar_test_mode, test_info->bar_info.bar_loop);
			goto err_bar_test;
		} else {
			ret = bar_test(handle, test_info->bar_info.bar_loop);
			goto err_bar_test;
		}
	}

err_bar_test:
	hb_pcie_bar_release(handle);
	hb_pcie_deinit(handle);

	return ret;
}
