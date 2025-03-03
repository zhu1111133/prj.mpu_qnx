/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "hb_pcie.h"
#include "common.h"


int32_t map_rc_test(struct test_information *test_info)
{
	int32_t ret;
	char *rc_dma_buf;
	uint64_t remote_dma_buf_mapped_phys;
	uint64_t local_dma_buf_phys, remote_dma_buf_phys;
	struct element eles;
	int32_t handle;

	test_info->bar_info.bar_name_index = 0;
	test_info->bar_info.bar_flag = HB_PCIE_BAR_FLAG_CLEAR;
	handle = test_dma_info_init(test_info, TEST_DMA_BUF_SIZE);
	if (handle < 0) {
		return -1;
	}

	ret = hb_pcie_request_dma(handle, test_info->dma_info.channel);
	if (ret < 0) {
		printf("request DMA failed: %d\n", ret);
		goto err_request_dma;
	}

	ret = get_dma_buf_phys(handle, &remote_dma_buf_phys, &local_dma_buf_phys, test_info->rc_mode);

	if (ret != HB_PCIE_ERR_NONE) {
		printf("get dma buf phy fail: %d\n", ret);
		goto err_get_dma_buf;
	}

	if (!test_info->dma_info.local_dma_buf) {
		printf("mmap dma buf 0x%lx failed\n", local_dma_buf_phys);
		ret = -1;
		goto err_get_dma_buf;
	}
	printf("local dma buf 0x%lx mapped to %p\n", local_dma_buf_phys,
								(void *)test_info->dma_info.local_dma_buf);

	/* map RC memory on EP PCI space */
	ret = hb_pcie_map_pci(handle, remote_dma_buf_phys,
				&remote_dma_buf_mapped_phys, (void **)&rc_dma_buf, TEST_DMA_BUF_SIZE);
	if (ret != HB_PCIE_ERR_NONE) {
		printf("hb_pcie_map_rc_mem failed: %d\n", ret);
		goto err_map_rc;
	}

	printf("remote dma buf 0x%lx(0x%lx) mapped to %p\n", remote_dma_buf_mapped_phys,
															remote_dma_buf_phys, rc_dma_buf);

	/* write RC memory directly */
	random_buf(rc_dma_buf, TEST_DMA_BUF_SIZE);

	/* read RC memory to EP via DMA */
	eles.dest = local_dma_buf_phys;
	eles.src = remote_dma_buf_phys;
	eles.size = TEST_DMA_BUF_SIZE;
	ret = hb_pcie_dma_read(handle, &eles, 1, 1);
	if (ret != HB_PCIE_ERR_NONE) {
		printf("hb_pcie_read_mem: %d\n", ret);
		goto err_dma_read;
	}

	/* compare buf */
	if (memcmp(rc_dma_buf, test_info->dma_info.local_dma_buf, TEST_DMA_BUF_SIZE)) {
		printf("dma compare failed\n");
		ret = -1;
		goto err_mem_cmp;
	}

	ret = hb_pcie_trigger_interrupt(handle, TEST_GUARD_URIQ_ID);
	if (ret != HB_PCIE_ERR_NONE) {
		printf("trigger int %d failed: %d\n", TEST_GUARD_URIQ_ID, ret);
		goto err_trigger_interrupt;
	}

	printf("map rc test success\n");

err_trigger_interrupt:
err_mem_cmp:
err_dma_read:
	if (test_info->unmap_flag != 0) {
		hb_pcie_unmap_pci(handle, remote_dma_buf_mapped_phys,
									rc_dma_buf, TEST_DMA_BUF_SIZE);
	}
err_map_rc:
err_get_dma_buf:
	hb_pcie_release_dma(handle);
err_request_dma:
	test_dma_info_deinit(test_info);

	return ret;
}
