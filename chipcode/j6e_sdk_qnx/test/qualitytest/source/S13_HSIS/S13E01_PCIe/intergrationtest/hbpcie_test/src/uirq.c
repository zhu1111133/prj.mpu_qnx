/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include "hb_pcie.h"
#include "common.h"


static void uirq_handler(int id, void *d)
{
	static int32_t expect_id = 0;
	struct test_information *test_info = (struct test_information *)d;
	if (test_info == NULL) {
		printf("test_info is null \n");
		exit(-1);
	}
	if (test_info->uirq_info.install_handler_id >= 0) {
		printf("got interrupt%d\n", id);
	} else {
		printf("test finsh, then exit\n");
		exit(0);
	}

	if (test_info->wait_ack) {
		set_handler_ack(test_info, id, 1);
	}

	if (test_info->uirq_info.install_handler_id >= 32) {
		if (id != expect_id) {
			printf("got un-expect id, expected:%d\n", expect_id);
			exit(-1);
		}

		if (expect_id++ >= 32) {
			expect_id = 1;
		}

		if(id >= 31) {
			g_exit_flag = 1;
		}
	} else {
		g_exit_flag = 1;
	}
}

static uint32_t trigger_one_irq(struct test_information *test_info, uint32_t uirq_id)
{
	int ret;

	if (test_info->p2p_info.p2p_test_flag) {
		ret = hb_pcie_p2p_trigger_interrupt(test_info->handle, uirq_id);
		if (ret != HB_PCIE_ERR_NONE) {
			printf("P2P trigger interrupt%d failed: %d\n", uirq_id, ret);
			hb_pcie_deinit(test_info->handle);
			return -1;
		}

	} else {
		ret = hb_pcie_trigger_interrupt(test_info->handle, uirq_id);
		if (ret != HB_PCIE_ERR_NONE) {
			printf("trigger interrupt%d failed: %d\n", uirq_id, ret);
			hb_pcie_deinit(test_info->handle);
			return -1;
		}
	}

	if (test_info->wait_ack) {
		wait_handler_ack(test_info, uirq_id);
		set_handler_ack(test_info, uirq_id, 0);
	}

	printf("trigger int %d success\n", test_info->uirq_info.trigger_irq_id);

	return 0;
}

static uint32_t trigger_all_irq(struct test_information *test_info)
{
	int ret;
	int id = 0;

	if (test_info->p2p_info.p2p_test_flag) {
		(void)hb_pcie_p2p_connect(test_info->handle, test_info->p2p_info.p_cdid, test_info->p2p_info.p_bid);
	}

	while (1) {
		printf("trigger interrupt %d\n", id);

		ret = trigger_one_irq(test_info, id);
		if (ret != HB_PCIE_ERR_NONE) {
			printf("trigger interrupt%d failed: %d\n", id, ret);
			hb_pcie_deinit(test_info->handle);
			return -1;
		}

		if (++id >= hb_pcie_get_max_interrupt_num(test_info->handle)) {
			id = 0;
			break;
		}

		if (!test_info->wait_ack) {
			msleep(50);
		}
	}

	return 0;
}

static uint32_t uirq_trigger_init(struct test_information *test_info)
{
	int32_t handle;
	int32_t bar_ops_type = test_info->p2p_info.p2p_test_flag ? P2P_BAR_OPS : NORMAL_BAR_OPS;

	test_info->bar_info.bar_name_index = 0;
	test_info->bar_info.bar_flag = PCIE_UBAR_SHARED_FLAG | HB_PCIE_BAR_FLAG_CLEAR;

	handle = test_basic_info_init(test_info, bar_ops_type);
	if (handle < 0) {
		printf("init failed: %d\n", handle);
		return -1;
	}

	test_info->handle = handle;

	return handle;
}

static uint32_t trigger_irq_test(struct test_information *test_info)
{
	uint32_t ret;
	int32_t handle;

	handle = uirq_trigger_init(test_info);
	if (handle < 0) {
		return -1;
	}

	if (test_info->uirq_info.trigger_irq_id >= 32) {
		ret = trigger_all_irq(test_info);
		if (ret != 0) {
			printf("trigger all irq fail\n");
		}
	} else {
		ret = trigger_one_irq(test_info, test_info->uirq_info.trigger_irq_id);
		if (ret != 0) {
			printf("trigger int %d fail\n", test_info->uirq_info.trigger_irq_id);
		}
	}

	hb_pcie_deinit(handle);
	return ret;
}

static int32_t p2p_uirq_install_init(struct test_information *test_info, uint32_t uirq_id) {
	uint32_t ret;
	int32_t handle;

	handle = test_basic_info_init(test_info, NORMAL_BAR_OPS);
	if (handle < 0) {
		printf("init failed: %d\n", handle);
		return -1;
	}

	test_info->handle = handle;
	ret = hb_pcie_p2p_connect(handle, test_info->p2p_info.p_cdid, test_info->p2p_info.p_bid);
	if (ret != HB_PCIE_ERR_NONE) {
		printf("p2p connect fail\n");
		hb_pcie_deinit(handle);
		return ret;
	}
	/*uirq_id equal to handle_id*/
	ret = hb_pcie_p2p_install_interrupt_handler(handle, uirq_id, uirq_handler, (void *)test_info);
	if (ret != HB_PCIE_ERR_NONE) {
		printf("install handler %d failed: %d\n", uirq_id, ret);
		hb_pcie_p2p_disconnect(handle);
		hb_pcie_deinit(handle);
		return ret;
	}

	return HB_PCIE_ERR_NONE;
}

static int32_t normal_uirq_install_init(struct test_information *test_info, uint32_t uirq_id) {
	uint32_t ret;
	int32_t handle;

	handle = test_basic_info_init(test_info, NORMAL_BAR_OPS);
	if (handle < 0) {
		printf("init failed: %d\n", handle);
		return -1;
	}
	test_info->handle = handle;
	ret = hb_pcie_install_interrupt_handler(handle, uirq_id, uirq_handler, (void *)test_info);
	if (ret != HB_PCIE_ERR_NONE) {
		printf("install handler %d failed: %d\n", uirq_id, ret);
		hb_pcie_deinit(handle);
		return ret;
	}

	return HB_PCIE_ERR_NONE;
}

static int32_t uirq_install_init(struct test_information *test_info, uint32_t uirq_id) {
	uint32_t ret;

	test_info->bar_info.bar_name_index = 0;
	test_info->bar_info.bar_flag = PCIE_UBAR_SHARED_FLAG | HB_PCIE_BAR_FLAG_CLEAR;

	if (test_info->p2p_info.p2p_test_flag) {
		ret = p2p_uirq_install_init(test_info, uirq_id);
	} else {
		ret = normal_uirq_install_init(test_info, uirq_id);
	}

	return ret;
}

int32_t install_irq_handler_test(struct test_information *test_info)
{
	uint32_t i;
	uint32_t ret;

	if (test_info->uirq_info.install_handler_id >= 32) {
		for (i = 0; i < 32; i++) {
			ret = uirq_install_init(test_info, i);
			if (ret != 0) {
				return -1;
			}
		}
	} else {
		ret = uirq_install_init(test_info, test_info->uirq_info.install_handler_id);
		if (ret != 0) {
			return -1;
		}
	}

	printf("wait uirq trigger...\n");
	while (1) {
		if (g_exit_flag != 0) {
			exit(1);
		}
		msleep(200);
	}
}

uint32_t pcie_uirq_test(struct test_information *test_info)
{
	uint32_t ret = -1;

	if (test_info->uirq_info.install_handler_id >= 0) {
		ret = install_irq_handler_test(test_info);
	} else if (test_info->uirq_info.trigger_irq_id >= 0) {
		ret = trigger_irq_test(test_info);
	} else {
		printf("invalid uirq test param\n");
	}

	return ret;
}

uint32_t install_guard_irq(struct test_information *test_info)
{
	uint32_t ret;
	uint32_t handle = test_info->handle;

	test_info->uirq_info.install_handler_id = TEST_GUARD_URIQ_ID;

	ret = hb_pcie_install_interrupt_handler(handle, TEST_GUARD_URIQ_ID,
													uirq_handler, (void *)test_info);
	if (ret != HB_PCIE_ERR_NONE) {
		printf("install handler %d failed: %d\n", TEST_GUARD_URIQ_ID, ret);
		hb_pcie_deinit(handle);
	}

	return ret;
}
