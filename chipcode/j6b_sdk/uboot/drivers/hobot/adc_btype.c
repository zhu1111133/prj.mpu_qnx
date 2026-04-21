/*
 * adc_btype.c --- BoardType setup according to adc.
 *
 * Copyright (C) 2023, ming.yu, all rights reserved.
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
// #define DEBUG
#include <common.h>
#include <asm/io.h>
#include <linux/printk.h>
#include <malloc.h>
#include <dm/device.h>
#include <dm/ofnode.h>
#include <adc.h>
#include <asm-generic/gpio.h>
#include <hb_info.h>
//#include <dt-bindings/board/hb_board_id.h>
//#include <hb_info.h>

#define HB_BOARDID_ADC_NUM   2
//#define DEBUG
typedef int board_type_fn(ofnode node, int32_t id);
typedef int (*board_setter)(const char* str);

static int do_hb_board_id(ofnode node, int32_t id)
{
	hb_board_id_set(id);
	return 0;
}

static int do_hb_board_type_common(ofnode node, int32_t id,  char *dts_name, board_setter setter)
{
	int32_t ret = 0;
	const char *str;

	debug("%s:%s:%d,dts name:%s, id:%d\n", __FILE__,__func__, __LINE__, dts_name, id);
	/* select board name from hardware_array via hdname_idx*/
	ret = ofnode_read_string_count(node, dts_name);
	if (ret > id) {
		ret = ofnode_read_string_index(node, dts_name, id, &str);
		if (!ret) {
			debug("parse board name success:%s\n", str);
			setter(str);
		} else {
			pr_err("Failed to read hardware_array string at index %d, ret:%d\n",
				id, ret);
				return -1;
		}
	} else {
		pr_err("Failed to read hardware_array or num less than hdname_idx, ret:%d\n", ret);
		return -1;
	}
	return 0;
}
static int do_hb_hardware_array(ofnode node, int32_t id)
{
	return do_hb_board_type_common(node, id, "hardware_array", hb_hardware_name_set);
}

static int do_hb_eth_array(ofnode node, int32_t id)
{
	return do_hb_board_type_common(node, id, "ethact_array", hb_ethact_name_set);
}

static int do_hb_sub_board(ofnode node, int32_t id)
{
	return do_hb_board_type_common(node, id, "sub_board_name", hb_sboard_name_set);
}

static int do_hb_sub_board_ver(ofnode node, int32_t id)
{
	return do_hb_board_type_common(node, id, "sub_board_version", hb_board_version_set);
}

static int do_hb_sub_board_j6(ofnode node, int32_t id)
{
	return do_hb_board_type_common(node, id, "sub_board_j6", hb_sboard_j6_set);
}

static int do_hb_net0_ipaddr(ofnode node, int32_t id)
{
	return do_hb_board_type_common(node, id, "net_eth0_ipaddr", hb_eth0_ip_set);
}

static int do_hb_net1_ipaddr(ofnode node, int32_t id)
{
	return do_hb_board_type_common(node, id, "net_eth1_ipaddr", hb_eth1_ip_set);
}

static int do_hb_pcie_node(ofnode node, int32_t id)
{
	return do_hb_board_type_common(node, id, "pcie_mode", hb_pcie_mode_set);
}

static int do_hb_board_name(ofnode node, int32_t id)
{
	return do_hb_board_type_common(node, id, "board_name_array", hb_board_name_set);
}

static int do_hb_set_label(ofnode node, int32_t id)
{
	return do_hb_board_type_common(node, id, "label_array", hb_label_set);
}

enum array_num {
	HB_BOARD_ID = 4,
	HB_HARDWARE_ARRAY,
	HB_ETH_ARRAY,
	HB_SUB_BOARD_NAME,
	HB_SUB_BOARD_VER,
	HB_SUB_BOARD_J6,
	HB_NET0_IPADDR,
	HB_NET1_IPADDR,
	HB_PCIE_MODE,
	HB_BOARD_NAME,
	HB_LABEL_NAME,
	HB_ARRAY_NUM_MAX,
};

static board_type_fn *bard_type[] = {
	[HB_BOARD_ID] = do_hb_board_id,
	[HB_HARDWARE_ARRAY] = do_hb_hardware_array,
	[HB_ETH_ARRAY] = do_hb_eth_array,
	[HB_SUB_BOARD_NAME] = do_hb_sub_board,
	[HB_SUB_BOARD_VER] = do_hb_sub_board_ver,
	[HB_SUB_BOARD_J6] = do_hb_sub_board_j6,
	[HB_NET0_IPADDR] = do_hb_net0_ipaddr,
	[HB_NET1_IPADDR] = do_hb_net1_ipaddr,
	[HB_PCIE_MODE] = do_hb_pcie_node,
	[HB_BOARD_NAME] = do_hb_board_name,
	[HB_LABEL_NAME] = do_hb_set_label,

};

__weak void adc_btype_set(ulong board_type)
{
	printf("%s: Please implement this!!!\n", __func__);
}

static int adc_btype_setup(ofnode node)
{
	u32 *btype_array;
	u32 btype_array_len;
	uint32_t values[2] = {0};
	int ret = 0;
	int i, j;

#ifdef RELEASE_CODE_AFTER_BL31_REGMAP
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
			HOBOT_SCI_BOARDID_CH0, &values[0]);
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
			HOBOT_SCI_BOARDID_CH1, &values[1]);
#endif
	ret = ofnode_read_size(node, "board_type_array");
	if (ret < 0) {
		pr_err("Failed to get board_type_array!!!\n");
		return -EINVAL;
	}
	btype_array_len = ret / sizeof(u32);
	btype_array = malloc(ret);
	if (!btype_array) {
		pr_err("Failed to alloc memory for btype_array\n");
		ret = -ENOMEM;
		return ret;
	}

	ret = ofnode_read_u32_array(node, "board_type_array", btype_array, btype_array_len);
	if (ret < 0) {
		pr_err("Failed to read for btype_array with status %d\n",
			ret);

		goto free_btype_array;
	}

	for (i = 0; i < btype_array_len; i+= HB_ARRAY_NUM_MAX) {
		debug("bype: ");
		for (j = 0; j < HB_BOARDID_ADC_NUM; j++) {
			debug("[%u - %u] <%u> ", btype_array[i + (j * 2)],
				btype_array[i + (j * 2) + 1], values[j]);
		}
		debug("--> 0x%08x %d %d\n", btype_array[i + HB_BOARDID_ADC_NUM * 2],
				btype_array[i + HB_BOARDID_ADC_NUM * 2 + 1],
				btype_array[i + HB_BOARDID_ADC_NUM * 2 + 2]);

		for (j = 0; j < HB_BOARDID_ADC_NUM; j++) {
			if ((values[j] < btype_array[i + (j * 2)]) ||
				(values[j] > btype_array[i + (j * 2) + 1])) {
				break;
			}
		}

		if (j == HB_BOARDID_ADC_NUM) {
			board_type_fn *board_fn;
			int32_t m = HB_BOARD_ID;
			for (m = HB_BOARD_ID; m < HB_ARRAY_NUM_MAX; m++) {
				board_fn = bard_type[m];
				board_fn(node, btype_array[i + m]);
			}

			break;
		}
	}

	ret = 0;
free_btype_array:
	free(btype_array);
	return ret;
}


/**
 * hobot_adc_btype_probe() - Basic probe
 * @dev:	corresponding system controller interface device
 *
 * Return: 0 if all goes good, else appropriate error message.
 */
static int hobot_adc_btype_probe(struct udevice *dev)
{
	debug("%s(dev=%p)\n", __func__, dev);
	int ret = 0;

	ret = adc_btype_setup(dev->node_);
	if (ret < 0) {
		pr_err("adc btype setup failed\n");
		return ret;
	}
	return ret;
}

static const struct udevice_id hobot_adc_btype_ids[] = {
	{
		.compatible = "hobot,adc-type",
	},
	{ /* Sentinel */ },
};

U_BOOT_DRIVER(hobot_adc_btype) = {
	.name = "hobot_adc_btype",
	.id = UCLASS_FIRMWARE,
	.of_match = hobot_adc_btype_ids,
	.probe = hobot_adc_btype_probe,
};
