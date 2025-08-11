/*
 *    COPYRIGHT NOTICE
 *   Copyright 2019 Horizon Robotics, Inc.
 *    All rights reserved.
*/
#include <linux/ctype.h>
#include <linux/types.h>
#include <linux/sizes.h>
#include <common.h>
#include <mapmem.h>
#include <asm/io.h>
#include <asm/global_data.h>
#include <fdt_support.h>
#include <env.h>
#include <dm/ofnode.h>
#include <regmap.h>
#include "socinfo.h"
#include <hb_info.h>
#include <asm/arch/hb_type.h>
#include <asm/arch/hb_regmap.h>

DECLARE_GLOBAL_DATA_PTR;

#define SCRATCHPAD	1024

static uint32_t ddr_vender;
static uint32_t ddr_size;
static uint32_t ddr_type;
static uint32_t ddr_freq;
uint32_t hobot_som_type;

static int hb_dtb_property_config(int offset, char *prop, int value)
{
	int  len;		/* new length of the property */
	int  ret;		/* return value */
	static char node_data[SCRATCHPAD] __aligned(4);/* property storage */

	fdt_getprop(hb_dtb, offset, prop, &len);
	if (len > SCRATCHPAD) {
		printf("prop (%d) doesn't fit in scratchpad!\n",
				len);
		return 1;
	}

	snprintf(node_data, sizeof(node_data), "%d", value);
	len = strlen(node_data) + 1;

	ret = fdt_setprop(hb_dtb, offset, prop, node_data, len);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	return 0;
}

static int hb_dtb_property_string_config(int offset, char *prop, const char *string)
{
        int  len;               /* new length of the property */
        int  ret;               /* return value */
        static char node_data[SCRATCHPAD] __aligned(4);/* property storage */

        fdt_getprop(hb_dtb, offset, prop, &len);
        if (len > SCRATCHPAD) {
                printf("prop (%d) doesn't fit in scratchpad!\n",
                                len);
                return 1;
        }

        snprintf(node_data, sizeof(node_data), "%s", string);
        len = strlen(node_data) + 1;

        ret = fdt_setprop(hb_dtb, offset, prop, node_data, len);
        if (ret < 0) {
                printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
                return 1;
        }

        return 0;
}

// static int hb_set_board_id(int offset)
// {
// 	int  ret;		/* return value */
// 	char *prop   = "board_id";
// 	char *prop_origin = "origin_board_id";
// 	uint32_t id = 0;

// 	/* set origin board id */
// 	ret = hb_board_id_get(&id);
// 	if (ret) {
// 		printf("get boardid failed\n");
// 		return ret;
// 	}
// 	ret = hb_dtb_property_config(offset, prop_origin, id);
// 	if (ret < 0) {
// 		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
// 		return ret;
// 	}

// 	ret = hb_dtb_property_config(offset, prop, id);
// 	if (ret < 0) {
// 		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
// 		return ret;
// 	}

// 	return ret;
// }

static int hb_set_chip_id(int offset)
{
	int ret;
	char *prop = "chip_id";
	uint32_t chip_id = 0;
#ifdef RELEASE_CODE_AFTER_BL31_REGMAP
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS), HOBOT_SCI_CHIPID, &chip_id);
#endif
	ret = hb_dtb_property_config(offset, prop, chip_id);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return ret;
	}
	return ret;
}

static int hb_set_adc_code(int offset)
{
#ifdef CONFIG_HOBOT_J6P
	int ret;
	uint32_t boardid_ch0 = 0;
	char buf[32] = {0};
	char *prop0 = "adc_boardid";
#ifdef RELEASE_CODE_AFTER_BL31_REGMAP
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS), HOBOT_SCI_BOARDID_CH0, &boardid_ch0);
#endif
	snprintf(buf, sizeof(buf), "0x%X", boardid_ch0);
	ret = hb_dtb_property_string_config(offset, prop0, buf);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return ret;
	}
	return ret;
#else
	int ret;
	uint32_t boardid_ch0 = 0;
	uint32_t boardid_ch1 = 0;
	char buf[32] = {0};
	char *prop0 = "adc_boardid";
#ifdef RELEASE_CODE_AFTER_BL31_REGMAP
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS), HOBOT_SCI_BOARDID_CH0, &boardid_ch0);
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS), HOBOT_SCI_BOARDID_CH1, &boardid_ch1);
#endif
	snprintf(buf, sizeof(buf), "0x%X", (boardid_ch0 << 4) | boardid_ch1);
	ret = hb_dtb_property_string_config(offset, prop0, buf);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return ret;
	}
	return ret;
#endif
}

static int hb_set_boot_mode(int offset)
{
	int  ret;		/* return value */
	char *prop   = "bootdevice_name";
	const char *boot_mode = env_get("kernel_in_dev");

	ret = hb_dtb_property_string_config(offset, prop, boot_mode);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	return ret;
}

static int hb_set_socuid(int offset)
{
	int  len;		/* new length of the property */
	int  ret;		/* return value */
	const void *ptmp;
	char *prop = "soc_uid";
	static char node_data[SCRATCHPAD] __aligned(4);/* property storage */

	ptmp = fdt_getprop(hb_dtb, offset, prop, &len);
	if (len > SCRATCHPAD) {
		printf("prop (%d) doesn't fit in scratchpad!\n",
				len);
		return 1;
	}

	if (ptmp != NULL)
		memcpy(node_data, ptmp, len);

	memset(node_data, 0, sizeof(node_data));
	ret = hb_get_socid(node_data);
	if(ret < 0) {
		printf("get_socuid error\n");
		return 1;
	}

	len = strlen(node_data) + 1;
	ret = fdt_setprop(hb_dtb, offset, prop, node_data, len);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	return 0;
}

static void hb_get_ddr_info(void)
{
	uint32_t ddr_info = 0;
	/* init ddr type */
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),HOBOT_SCI_DRAM_INFO, &ddr_info);
	ddr_vender = DDR_VENDER_SEL(ddr_info);
	ddr_type = DDR_TYPE_SEL(ddr_info);
	ddr_freq = DDR_FREQ_SEL(ddr_info);
	/* init ddr size */
#ifdef CONFIG_NR_DRAM_BANKS
	{
		int i;
		phys_size_t size = 0;

		for (i = 0; i < CONFIG_NR_DRAM_BANKS; ++i) {
			if (gd->bd->bi_dram[i].size) {
				size += gd->bd->bi_dram[i].size;
			}
		}

		ddr_size = size / SZ_1M;
	}
#endif

}
void hb_get_ddr_board_info(uint32_t *ddr_size_t,
		uint32_t *ddr_type_t, uint32_t *ddr_vender_t)
{
	hb_get_ddr_info();
	*ddr_size_t = ddr_size;
	*ddr_type_t = ddr_type;
	*ddr_vender_t = ddr_vender;
}
static int hb_set_ddr_property(int offset)
{
	int  ret;
	char *prop_type = "ddr_type";
	char *prop_size = "ddr_size";
	char *prop_vender = "ddr_vender";
	char *prop_freq = "ddr_freq";
	char buf[64] = {0};

	hb_get_ddr_info();
	/* set ddr_vender */
	ret = hb_dtb_property_config(offset, prop_vender, ddr_vender);
        if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	/* set ddr_size */
	snprintf(buf, sizeof(buf), "0x%x", ddr_size);
	ret = hb_dtb_property_string_config(offset, prop_size, buf);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	/* set ddr_type */
	ret = hb_dtb_property_config(offset, prop_type, ddr_type);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	/* set ddr_freq */
	ret = hb_dtb_property_config(offset, prop_freq, ddr_freq);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	return ret;
}

// static int hb_set_board_type(int offset)
// {
// 	int  ret;
// 	char *prop_som_type = "som_name";
// 	char *prop_base_board_type = "base_board_name";

// 	/* set ddr_vender */
// 	ret = hb_dtb_property_config(offset, prop_som_type, hobot_som_type);
// 	if (ret < 0) {
// 		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
// 		return 1;
// 	}

// 	/* set ddr_vender */
// 	ret = hb_dtb_property_string_config(offset, prop_base_board_type,
// 		hb_hardware_name_get());
// 	if (ret < 0) {
// 		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
// 		return 1;
// 	}

// 	return ret;
// }

#ifdef CONFIG_HOBOT_J6P
static int hb_set_soc_name(int offset)
{
	int  ret;		/* return value */
	char *prop   = "soc_name";
	const char *soc_name = hb_get_soc_name();

	ret = hb_dtb_property_string_config(offset, prop, soc_name);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	return ret;
}

static int hb_set_hw_name(int offset)
{
	int  ret;		/* return value */
	char *prop   = "hw_name";
	const char *hw_name = hb_get_hw_name();

	ret = hb_dtb_property_string_config(offset, prop, hw_name);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	return ret;
}

static int hb_set_board_version(int offset)
{
	int  ret;		/* return value */
	char *prop   = "version";
	const char *version = hb_get_version();

	ret = hb_dtb_property_string_config(offset, prop, version);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	return ret;
}

static int hb_set_pcie_mode(int offset)
{
	int  ret;		/* return value */
	char *prop   = "pcie_mode";
	const char *pcie_mode = hb_get_pcie_mode();

	ret = hb_dtb_property_string_config(offset, prop, pcie_mode);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	return ret;
}

static int hb_set_pg_map(void *fdt_blob, int offset)
{
	int  ret;		/* return value */
	char *prop   = "pg_map";
	u32 pg_map = 0;

	pg_map = hb_get_pg_map();

	ret = fdt_setprop_u32(fdt_blob, offset, prop, pg_map);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	return ret;
}
#endif

int hb_fdt_set_board_info(void *fdt_blob)
{
	char *pathp  = "/soc/boardinfo";
	int  nodeoffset;	/* node offset from libfdt */
	int  ret;		/* return value */

	hb_dtb = fdt_blob;
	nodeoffset = fdt_path_offset(fdt_blob, pathp);
	if (nodeoffset < 0) {
		/*
		 * Not found or something else bad happened.
		 */
		printf("%s: libfdt fdt_path_offset() returned %s\n",
			__func__, fdt_strerror(nodeoffset));
		return 1;
	}

	/* set bootdevice_name */
	ret = hb_set_boot_mode(nodeoffset);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	/* set socuid */
	ret = hb_set_socuid(nodeoffset);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	/* set ddr size, ddr freq, ddr vender and ddr type */
	ret = hb_set_ddr_property(nodeoffset);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	/* set som type and base board type */
	// ret = hb_set_board_type(nodeoffset);
	// if (ret < 0) {
	// 	printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
	// 	return 1;
	// }

	/* set board id and origin board id */
	// ret = hb_set_board_id(nodeoffset);
	// if (ret < 0) {
	// 	printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
	// 	return 1;
	// }

	ret = hb_set_chip_id(nodeoffset);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	ret = hb_set_adc_code(nodeoffset);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

#ifdef CONFIG_HOBOT_J6P
	ret = hb_set_soc_name(nodeoffset);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	ret = hb_set_hw_name(nodeoffset);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	ret = hb_set_board_version(nodeoffset);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	ret = hb_set_pcie_mode(nodeoffset);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}

	ret = hb_set_pg_map(fdt_blob, nodeoffset);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return 1;
	}
#endif

	return 0;
}
