/*
 * fdt_setup.c --- Description
 *
 * Copyright (C) 2023, horizon, all rights reserved.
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
#include <common.h>
#include <dm.h>
#include <errno.h>
#include <malloc.h>
#include <asm/sections.h>
#include <asm/io.h>
#include <linux/libfdt.h>
#include <fdt_support.h>
#include <console.h>
#include <env.h>
#include <asm/arch/hb_fdt_setup.h>
#include <linux/sizes.h>
#include <hb_info.h>
#include <regmap.h>
#include <mach/hb_regmap.h>

#define ION_CMA_NAME "ion_cma"
#define ION_RESERVED_NAME "ion_reserved"
#define ION_CARVEOUT_NAME "ion_carveout"

#define ION_CMA_COMP "ion-cma"
#define ION_RESERVED_COMP "ion-pool"
#define ION_CARVEOUT_COMP "ion-carveout"
#define ION_UNCACHE_RESERVED_NAME "ion_uncache"
#define ION_UNCACHE_RESERVED_COMP "ion-uncache"

#define DEFAULT_CARVEOUT_1_SIZE_FOR_4G_NON_INTERLEAVE 0x80000000 // 2G
#define DEFAULT_CARVEOUT_2_SIZE_FOR_4G_NON_INTERLEAVE 0x80000000 // 2G
#define DEFAULT_CMA_SIZE_FOR_4G_NON_INTERLEAVE		  0x20000000 // 512M
#define DEFAULT_UNCACHE_SIZE_FOR_4G_NON_INTERLEAVE	  0x40000000 // 1G

#define DEFAULT_CARVEOUT_1_BASE_FOR_4G_NON_INTERLEAVE 0x40C0000000
#define DEFAULT_CARVEOUT_2_BASE_FOR_4G_NON_INTERLEAVE 0x4140000000
#define DEFAULT_CMA_BASE_FOR_4G_NON_INTERLEAVE		  0x41C0000000
#define DEFAULT_UNCACHE_BASE_FOR_4G_NON_INTERLEAVE	  0x41E0000000

#define DEFAULT_BELOW_4G_MEM_BASE					0x80000000
#define DEFAULT_BELOW_4G_MEM_SIZE					0x80000000	//2G

#define DEFAULT_PRE_RESERVED_SIZE					0x40000000 //1G

DECLARE_GLOBAL_DATA_PTR;

#define SCRATCHPAD	1024

static struct fdt_header *hb_dtb;

static uint32_t ddr_vender;
static uint32_t ddr_size;
static uint32_t ddr_type;
static uint32_t ddr_freq;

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
	int ret;
	uint32_t boardid_ch0 = 0;
	uint32_t boardid_ch1 = 0;
	char buf[32] = {0};
	char *prop0 = "adc_boardid";
#ifdef RELEASE_CODE_AFTER_BL31_REGMAP
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS), HOBOT_SCI_BOARDID_CH0, &boardid_ch0);
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS), HOBOT_SCI_BOARDID_CH1, &boardid_ch1);
#endif
	snprintf(buf, sizeof(buf), "0x%X", boardid_ch0);
	ret = hb_dtb_property_string_config(offset, prop0, buf);
	if (ret < 0) {
		printf("libfdt fdt_setprop(): %s\n", fdt_strerror(ret));
		return ret;
	}
	return ret;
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
		struct sci_boot_flags *boot_flags_p = (struct sci_boot_flags *)SCI_BOOT_FLAGS_BASE;

		for (i = 0; i < J6X_CFG_MAX_DDR_BANK; i++) {
			if (boot_flags_p->ddr_bank[i].size == 0)
				break;

			size += boot_flags_p->ddr_bank[i].size;
		}

		ddr_size = size / SZ_1M;
	}
#endif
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

static int hb_fdt_setup_board_info(void *fdt_blob)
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

	return 0;
}

static void bonding_setup(void *blob)
{
	debug("to do implement\n");
}

#ifdef CONFIG_CONSOLE_RECORD
static void membuff_setup(void *blob)
{
	int nodeoff;

	nodeoff = fdt_path_offset(blob, "/soc");
	if (nodeoff < 0) {
		pr_err("cannot find /soc\n");
		return;
	}
	nodeoff = fdt_add_subnode(blob, nodeoff, "membuff");
	if (nodeoff < 0) {
		pr_err("cannot create subnode\n");
		return;
	}

	fdt_setprop_string(blob, nodeoff, "compatible", "hobot,uboot-log");
	fdt_setprop_u64(blob, nodeoff, "membuff-start", (uint64_t)gd->console_out.start);
	fdt_setprop_u64(blob, nodeoff, "membuff-size", (uint64_t)CONFIG_CONSOLE_RECORD_OUT_SIZE);
}
#endif

static void fdt_set_allnode_status_by_compatible(void *fdt, const char *compat,
				 enum fdt_status status)
{
	int ret;
	int offset;
	int startoffset = -1;

	do {
		offset = fdt_node_offset_by_compatible(fdt, startoffset, compat);
		if (offset < 0)
			return;
		startoffset = offset;
		ret = fdt_set_node_status(fdt, offset, status);
		if (ret)
			continue;
	} while (1);
}

static void fdt_set_status_by_env(void *fdt_blob)
{
	struct {
		const char *listname;
		enum fdt_status status;
        } fdt_status[] = {
		{ "fdt-blacklist", FDT_STATUS_DISABLED },
		{ "fdt-whitelist", FDT_STATUS_OKAY },
	};
	char *current, *temp;
	int i;

	for (i = 0; i < ARRAY_SIZE(fdt_status); i++) {
		const char *listname = env_get(fdt_status[i].listname);

		if (!listname)
			continue;

		temp = strdup(listname);
		current = temp;

		current = strtok(temp, ";");
		while (current) {
			fdt_set_allnode_status_by_compatible(
				fdt_blob, current, fdt_status[i].status);
			current = strtok(NULL, ";");
		}

		free(temp);
	}
}

static void reserved_uboot_memory(void *blob)
{
	ulong bss_start, bss_end;
	ulong stack_limit;
	ulong ramdump_on = env_get_ulong("enable_ramdump", 16, 0);

	if (!ramdump_on) {
		debug("skip reserved uboot memory");
		return;
	}

	bss_start = (ulong)&__bss_start;
	bss_end = (ulong)&__bss_end;

	printf("Reserve reloc addr at %08lX -> %08llX\n",
		gd->start_addr_sp, gd->ram_top);
	fdt_add_mem_rsv(blob, gd->start_addr_sp, (gd->ram_top - gd->start_addr_sp));

	stack_limit = gd->start_addr_sp - SZ_8M; // reserved 8MB stack for uboot
	printf("Reserve memory after relocated at %08lX -> %08lX\n",
		stack_limit, gd->start_addr_sp);

	fdt_add_mem_rsv(blob, stack_limit, SZ_8M);
}

int ft_board_setup(void *blob, struct bd_info *bd)
{
	/*
	 * Add a subnode(membuff) under the soc node
	 */
#ifdef CONFIG_CONSOLE_RECORD
	struct fdt_memory console_tables;
	console_tables.start = (u64)(gd->console_out.start);
	console_tables.end = (u64)(gd->console_out.start) + CONFIG_CONSOLE_RECORD_OUT_SIZE - 1;
	fdtdec_add_reserved_memory(blob, "bootloader-recoder", &console_tables, NULL, 0, NULL, 0);
	membuff_setup(blob);
#endif
	bonding_setup(blob);
	hb_fdt_setup_board_info(blob);

	fdt_set_status_by_env(blob);
	reserved_uboot_memory(blob);

	return 0;
}
