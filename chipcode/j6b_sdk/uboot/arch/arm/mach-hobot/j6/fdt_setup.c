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
#include <mtd_node.h>
#include <jffs2/load_kernel.h>
#include <console.h>
#include <env.h>
#include <hobot_j6x_sysinfo.h>
#include <regmap.h>
#include <asm/arch/hb_regmap.h>
#include <asm/arch/hb_fdt_setup.h>
#include <linux/sizes.h>

#define ION_CMA_NAME "ion_cma"
#define ION_RESERVED_NAME "ion_reserved"
#define ION_CARVEOUT_NAME "ion_carveout"

#define ION_CMA_COMP "ion-cma"
#define ION_RESERVED_COMP "ion-pool"
#define ION_CARVEOUT_COMP "ion-carveout"
#ifdef CONFIG_HOBOT_J6P
#define ION_UNCACHE_RESERVED_NAME "ion_uncache"
#define ION_UNCACHE_RESERVED_COMP "ion-uncache"
#endif

#define DEFAULT_CARVEOUT_1_SIZE_FOR_4G_NON_INTERLEAVE 0x80000000 // 2G
#define DEFAULT_CARVEOUT_2_SIZE_FOR_4G_NON_INTERLEAVE 0x20000000 // 2G
#define DEFAULT_CMA_SIZE_FOR_4G_NON_INTERLEAVE		  0x80000000 // 512M

#define DEFAULT_CARVEOUT_1_BASE_FOR_4G_NON_INTERLEAVE 0x400000000
#define DEFAULT_CARVEOUT_2_BASE_FOR_4G_NON_INTERLEAVE 0x800000000
#define DEFAULT_CMA_BASE_FOR_4G_NON_INTERLEAVE		  0xC80000000

#define DEFAULT_BELOW_4G_MEM_BASE					0x80000000
#define DEFAULT_BELOW_4G_MEM_SIZE					0x80000000	//2G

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

	fdt_setprop_string(blob, nodeoff,
			"compatible", "hobot,uboot-log");
	fdt_setprop_u64(blob, nodeoff,
	                "membuff-start", (uint64_t)gd->console_out.start);
	fdt_setprop_u64(blob, nodeoff,
	                "membuff-size",
	                (uint64_t)CONFIG_CONSOLE_RECORD_OUT_SIZE);
}
#endif

#if defined (CONFIG_OF_LIBFDT) && defined (CONFIG_OF_BOARD_SETUP)
__weak int hb_fdt_set_board_info(void *fdt_blob)
{
	debug(" %s is not implemented\n", __func__);
	return 0;
}

static void bonding_setup(void *blob)
{
	debug("to do implement\n");
}

#if CONFIG_IS_ENABLED(TARGET_FPGA)
static struct alias_to_sys hb_alias_sys[] = { {HB_PERI_SYS, "mmc0"} };

static void fdt_set_status_by_sysinfo(void *fdt_blob)
{
	u32 sysinfo;
	s32 count, i;

	sysinfo = readl(SYSINFO_ADDR);
	count = sizeof(hb_alias_sys) / sizeof(struct alias_to_sys);
	for (i = 0; i < count; i++) {
		if (!((sysinfo & hb_alias_sys[i].this_sys) == 0)) {
			printf("HB_FDT: %s disabled\n", hb_alias_sys[i].alias);
			fdt_set_status_by_alias(fdt_blob, hb_alias_sys[i].alias, FDT_STATUS_DISABLED);
		}
	}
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

static int hb_set_reserved_size(void *blob, u64 size, const char *name, const char *comp_name,
				u64 start)
{
	int rsv_offset, nodeoffset;
	u32 dma_ranges[4];
	int ret;

	rsv_offset = fdt_find_or_add_subnode(blob, 0, "reserved-memory");
	if (rsv_offset < 0) {
		/*
		 * Not found or something else bad happened.
		 */
		printf("libfdt fdt_find_or_add_subnode() returned %s\n",
			fdt_strerror(rsv_offset));
		return 1;
	}
	nodeoffset = fdt_find_or_add_subnode(blob, rsv_offset, name);
	if (nodeoffset < 0) {
		/*
		 * Not found or something else bad happened.
		 */
		printf("libfdt fdt_find_or_add_subnode() returned %s\n",
			fdt_strerror(nodeoffset));
		return 1;
	}

	ret = fdt_setprop_u64(blob, nodeoffset, "size", size);
	if (ret < 0) {
		printf("setup [%s] memory_size(): %s\n", name, fdt_strerror(ret));
		return 1;
	}

	ret = fdt_setprop_string(blob, nodeoffset, "compatible", comp_name);
	if (ret < 0) {
		printf("setup compatible failed: %s\n", fdt_strerror(ret));
		return 1;
	}

	dma_ranges[0] =	cpu_to_fdt32((start >> 32) & 0xffffffff);
	dma_ranges[1] =	cpu_to_fdt32(start & 0xffffffff);
	dma_ranges[2] =	cpu_to_fdt32((size >> 32) & 0xffffffff);
	dma_ranges[3] =	cpu_to_fdt32(size & 0xffffffff);
	ret = fdt_setprop(blob, nodeoffset, "reg", &dma_ranges[0],
			sizeof(dma_ranges));
	if (ret < 0) {
		printf("setup reusable failed: %s\n", fdt_strerror(ret));
		return 1;
	}

	printf("Set Reserved Mem [%s] Size to 0x%016llx @0x%llx\n", name, size, start);

	return 0;
}

static int hb_get_reserved_size(void *blob, const char *name, u64 *size)
{
	int rsv_offset, nodeoffset;
	const fdt32_t *reg;
	int len;

	rsv_offset = fdt_find_or_add_subnode(blob, 0, "reserved-memory");
	if (rsv_offset < 0) {
		/*
		 * Not found or something else bad happened.
		 */
		printf("libfdt fdt_find_or_add_subnode() returned %s\n",
			fdt_strerror(rsv_offset));
		return 1;
	}

	nodeoffset = fdt_find_or_add_subnode(blob, rsv_offset, name);
	if (nodeoffset < 0) {
		/*
		 * Not found or something else bad happened.
		 */
		printf("libfdt fdt_find_or_add_subnode() returned %s\n",
			fdt_strerror(nodeoffset));
		return 1;
	}
	reg = fdt_getprop(blob, nodeoffset, "reg", &len);
	if (reg && len >= (sizeof(fdt32_t) * 4)) {
		*size = ((uint64_t)fdt32_to_cpu(reg[2]) << 32) | fdt32_to_cpu(reg[3]);
		return 0;
	} else {
		printf("Failed to get reg property for '%s'\n", name);
		return 1;
	}

	return 0;
}

static int j6_setup_cma_size(void *blob)
{
	/* TODO after memory map is fixed */
	u64 ion_pool_start = 0, ion_carveout_start = 0, ion_cma_start = 0;
	u64 ion_pool_size = 0, ion_carveout_size = 0, ion_cam_size = 0;
#ifdef CONFIG_HOBOT_J6P
	u64 ion_uncache_start = 0, ion_uncache_size = 0;
#endif

#ifdef __QNX__
	return 0; //just return if qnx boot
#endif

#ifdef CONFIG_NR_DRAM_BANKS
	int i;
	int alloc_ion_pool_flag = 0, alloc_ion_carveout_flag = 0, alloc_ion_cma_flag = 0;
	u64 reserved_size = 0;
	u64 restrict_addr = DEFAULT_BELOW_4G_MEM_BASE, restrict_size = DEFAULT_BELOW_4G_MEM_SIZE;
#ifdef CONFIG_HOBOT_J6P
	int alloc_ion_uncache_flag = 0;

	(void)hb_get_reserved_size(blob, ION_UNCACHE_RESERVED_NAME, &ion_uncache_size);
#endif
	(void)hb_get_reserved_size(blob, ION_RESERVED_NAME, &ion_pool_size);
	(void)hb_get_reserved_size(blob, ION_CARVEOUT_NAME, &ion_carveout_size);
	(void)hb_get_reserved_size(blob, ION_CMA_NAME, &ion_cam_size);
	for (i = 0; i < CONFIG_NR_DRAM_BANKS; ++i) {
		reserved_size = 0;

		if ((gd->bd->bi_dram[i].start == 0) || (gd->bd->bi_dram[i].size == 0))
			break;

		if ((gd->bd->bi_dram[i].start >= restrict_addr) &&
				(gd->bd->bi_dram[i].start < (restrict_addr + restrict_size)))
			continue;

		if (alloc_ion_pool_flag == 0) {
			if (gd->bd->bi_dram[i].size >= ion_pool_size + reserved_size) {
				ion_pool_start = gd->bd->bi_dram[i].start + reserved_size;
				reserved_size += ion_pool_size;
				alloc_ion_pool_flag = 1;
				printf("alloc_ion_pool 0x%016llx @0x%llx\n", ion_pool_size, ion_pool_start);
			}
		}

		if (alloc_ion_carveout_flag == 0) {
			if (gd->bd->bi_dram[i].size >= ion_carveout_size + reserved_size) {
				ion_carveout_start = gd->bd->bi_dram[i].start + reserved_size;
				reserved_size += ion_carveout_size;
				alloc_ion_carveout_flag = 1;
				printf("alloc_ion_carveout 0x%016llx @0x%llx\n", ion_carveout_size, ion_carveout_start);
			}
		}

		if (alloc_ion_cma_flag == 0) {
			if (gd->bd->bi_dram[i].size >= ion_cam_size + reserved_size) {
				ion_cma_start = gd->bd->bi_dram[i].start + reserved_size;
				reserved_size += ion_cam_size;
				alloc_ion_cma_flag = 1;
				printf("alloc_ion_cma 0x%016llx @0x%llx\n", ion_cam_size, ion_cma_start);
			}
		}

#ifdef CONFIG_HOBOT_J6P
		if (alloc_ion_uncache_flag == 0) {
			if (gd->bd->bi_dram[i].size >= ion_uncache_size + reserved_size) {
				ion_uncache_start = gd->bd->bi_dram[i].start + reserved_size;
				reserved_size += ion_uncache_size;
				alloc_ion_uncache_flag = 1;
				printf("alloc_ion_uncache 0x%016llx @0x%llx\n", ion_uncache_size, ion_uncache_start);
			}
		}

		if ((alloc_ion_pool_flag != 0) && (alloc_ion_carveout_flag !=0) && (alloc_ion_cma_flag != 0) && (alloc_ion_uncache_flag != 0))
#else
		if ((alloc_ion_pool_flag != 0) && (alloc_ion_carveout_flag !=0) && (alloc_ion_cma_flag != 0))
#endif
			break;
	}
#else
	ion_pool_start = DEFAULT_CARVEOUT_1_BASE_FOR_4G_NON_INTERLEAVE;
	ion_carveout_start = DEFAULT_CARVEOUT_2_BASE_FOR_4G_NON_INTERLEAVE;
	ion_cma_start = DEFAULT_CMA_BASE_FOR_4G_NON_INTERLEAVE;
	ion_pool_size = DEFAULT_CARVEOUT_1_SIZE_FOR_4G_NON_INTERLEAVE;
	ion_carveout_size = DEFAULT_CARVEOUT_2_SIZE_FOR_4G_NON_INTERLEAVE;
	ion_cam_size = DEFAULT_CMA_SIZE_FOR_4G_NON_INTERLEAVE;
#endif

	(void) hb_set_reserved_size(blob, ion_pool_size, ION_RESERVED_NAME, ION_RESERVED_COMP,
				ion_pool_start);

	(void) hb_set_reserved_size(blob, ion_carveout_size, ION_CARVEOUT_NAME, ION_CARVEOUT_COMP,
				ion_carveout_start);

	(void) hb_set_reserved_size(blob, ion_cam_size, ION_CMA_NAME, ION_CMA_COMP,
				ion_cma_start);

#ifdef CONFIG_HOBOT_J6P
	(void) hb_set_reserved_size(blob, ion_uncache_size, ION_UNCACHE_RESERVED_NAME, ION_UNCACHE_RESERVED_COMP,
				ion_uncache_start);
#endif

	return 0;
}

static int j6_fdt_get_sram_base(void *blob, int32_t *sram_node, uintptr_t *sram_base)
{
	fdt32_t *reg_prop;
	int sram_nodeoff, parent_nodeoff, addr_cells;

	sram_nodeoff = fdt_path_offset(blob, "mcu_sram");
	if (sram_nodeoff < 0) {
		sram_nodeoff = fdt_path_offset(blob, "/soc/mcu_sram");
		if (sram_nodeoff < 0) {
			pr_err("Failed to get mcu_sram node:%d\n", sram_nodeoff);
			return sram_nodeoff;
		}
	}
	*sram_node = sram_nodeoff;

	parent_nodeoff = fdt_parent_offset(blob, sram_nodeoff);
	if (parent_nodeoff < 0) {
		pr_err("Failed to get soc node:%d\n", parent_nodeoff);
		return parent_nodeoff;
	}
	fdt_support_default_count_cells(blob, parent_nodeoff, &addr_cells, NULL);


	reg_prop = (fdt32_t *)fdt_getprop(blob, sram_nodeoff, "reg", 0);
	if (reg_prop == NULL) {
		pr_err("Failed to get reg property for mcu_sram node\n");
		return -EINVAL;
	}
	*sram_base = fdt_read_number(reg_prop, addr_cells);

	return 0;
}

static int j6_fdt_setup_scmi_tx_info(void *blob, int32_t sram_node, uintptr_t sram_base,
		uint32_t scmi_shm_addr, uint32_t scmi_shm_size)
{
	int ret;
	int nodeoff;

	nodeoff = fdt_subnode_offset(blob, sram_node, "scp-shmem@0");
	if (nodeoff < 0) {
		pr_err("Failed to get SCMI TX shared memory node:%d\n",
			nodeoff);
		return nodeoff;
	}

	ret = fdt_setprop_u32(blob, nodeoff, "reg",
		scmi_shm_addr + scmi_shm_size - sram_base);
	if (ret) {
		pr_err("Failed to set SCMI TX shared memory size:%d\n", ret);
		return ret;
	}

	ret = fdt_appendprop_u32(blob, nodeoff,
						"reg", scmi_shm_size);
	if (ret)
		pr_err("Failed to set SCMI TX shared memory size:%d\n", ret);

	return ret;
}

static int j6_fdt_setup_scmi_rx_info(void *blob, int32_t sram_node, uintptr_t sram_base,
		uint32_t scmi_shm_addr, uint32_t scmi_shm_size)
{
	int ret;
	int nodeoff;

	nodeoff = fdt_subnode_offset(blob, sram_node, "scp-shmem@1");
	if (nodeoff < 0) {
		pr_err("Failed to get SCMI RX shared memory node:%d\n", nodeoff);
		return nodeoff;
	}

	ret = fdt_setprop_u32(blob, nodeoff, "reg",
		scmi_shm_addr + 2 * scmi_shm_size - sram_base);
	if (ret) {
		pr_err("Failed to set SCMI RX shared memory size:%d\n", ret);
		return ret;
	}

	ret = fdt_appendprop_u32(blob, nodeoff,
						"reg", scmi_shm_size);
	if (ret) {
		pr_err("Failed to set SCMI RX shared memory size:%d\n", ret);
	}

	return ret;
}

int j6_setup_scmi_info(void *blob)
{
	int ret;
	uint32_t scmi_shm_addr;
	uint32_t scmi_shm_size;
	uintptr_t sram_base;
	uint64_t magic;
	int32_t sram_node;

	magic = hb_regmap_read_u64(HOBOT_SCI_MAGIC);
	if (!J6X_FIELD_EXISTS(magic, HOBOT_SCI_SCMI_SHM_BASE))
		return 0;

	ret = regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
		HOBOT_SCI_SCMI_SHM_BASE, &scmi_shm_addr);
	if (ret) {
		pr_err("Failed to get SCMI shared memory base address:%d\n", ret);
		return ret;
	}
	ret = regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
		HOBOT_SCI_SCMI_SHM_SIZE, &scmi_shm_size);
	if (ret) {
		pr_err("Failed to get SCMI shared memory size:%d\n", ret);
		return ret;
	}

	ret = j6_fdt_get_sram_base(blob, &sram_node, &sram_base);
	if (ret) {
		pr_err("Failed to get SRAM base address:%d\n", ret);
		return ret;
	}

	ret = j6_fdt_setup_scmi_tx_info(blob, sram_node, sram_base, scmi_shm_addr, scmi_shm_size);
	if (ret) {
		pr_err("Failed to set SCMI tx info:%d\n", ret);
		return ret;
	}
	ret = j6_fdt_setup_scmi_rx_info(blob, sram_node, sram_base, scmi_shm_addr, scmi_shm_size);
	if (ret) {
		pr_err("Failed to set SCMI rx info:%d\n", ret);
	}

	return ret;
}

static int j6_setup_hsis_ref_info(void *blob, uint32_t refmode)
{
	int ret;
	int nodeoff;

	nodeoff = fdt_path_offset(blob, "/soc/hsis0");

	ret = fdt_setprop_u32(blob, nodeoff, "refclk-mode", refmode == 0 ? 0 : 1);
	if (ret) {
		pr_err("Failed to set hsis refclk mode:%d\n", ret);
		return ret;
	}

	return 0;
}

static int j6_setup_pcie_ref_info(void *blob, uint32_t refmode)
{
	int ret, i;
	int nodeoff;
	char *pcienode[4] = {"/soc/pcie@0x330a0000",
	                     "/soc/pcie@0x330b0000",
	                     "/soc/ep@0x330a0000",
	                     "/soc/ep@0x330b0000"};

	if (refmode > 3) {
		pr_err("invalid pcie refmode: %d\n", refmode);
		return -EINVAL;
	}
	for (i = 0; i < 4; i++) {
		nodeoff = fdt_path_offset(blob, pcienode[i]);

		ret = fdt_setprop_u32(blob, nodeoff, "refclk-mode", refmode);
		if (ret) {
			pr_err("Failed to set hsis refclk mode:%d\n", ret);
			return ret;
		}
	}
	return 0;
}

static int j6_setup_hsis_info(void *blob)
{
	char *refmode_str;
	uint32_t refmode = 0;
	int ret;

	refmode_str = env_get("hsis_refclk_mode");
	if (NULL == refmode_str) {
		return 0;
	}
	refmode = dectoul(refmode_str, NULL);

	ret = j6_setup_hsis_ref_info(blob, refmode);
	if (ret) {
		return ret;
	}

	ret = j6_setup_pcie_ref_info(blob, refmode);
	if (ret) {
		return ret;
	}
	return 0;
}

static int pcie_set_rule(void *blob, char *pcienode, int status)
{
	int ret;
	int nodeoff;
	char *status_str[2] = {"disabled", "okay"};

	nodeoff = fdt_path_offset(blob, pcienode);

	ret = fdt_setprop_string(blob, nodeoff, "status", status_str[status]);
	if (ret) {
		pr_err("Failed to set pcie rule :%d\n", ret);
		return ret;
	}
	return 0;
}

static int j6_setup_pcie_rule(void *blob)
{
	char *pcienode[4] = {"/soc/pcie@0x330a0000",
	                     "/soc/pcie@0x330b0000",
	                     "/soc/ep@0x330a0000",
	                     "/soc/ep@0x330b0000"};
	int pcie_sts[4] = {0,0,0,0};
	char *rule_str;
	uint32_t rule = 0;
	int ret, i;

	rule_str = env_get("pcie_rule");
	if (NULL == rule_str) {
		return 0;
	}
	rule = dectoul(rule_str, NULL);
	pcie_sts[0] = (rule % 10);
	pcie_sts[1] = (rule / 10);
	if (pcie_sts[0]) {
		pcie_sts[0] = 1;
		pcie_sts[2] = 0;
	} else {
		pcie_sts[0] = 0;
		pcie_sts[2] = 1;
	}
	if (pcie_sts[1]) {
		pcie_sts[1] = 1;
		pcie_sts[3] = 0;
	} else {
		pcie_sts[1] = 0;
		pcie_sts[3] = 1;
	}
	for (i = 0; i < 4; i++) {
		ret = pcie_set_rule(blob, pcienode[i], pcie_sts[i]);
		if (ret) {
			pr_err("set pcie rule failed .\n");
			return ret;
		}
	}
	return 0;
}

int j6_early_setup_scmi_info(void *blob)
{
	int ret;
	uint32_t scmi_shm_addr;
	uint32_t scmi_shm_size;
	uint64_t magic;
	uintptr_t sram_base;
	int32_t sram_node;

	magic = readq(SCI_BOOT_FLAGS_BASE + HOBOT_SCI_MAGIC);
	if (!J6X_FIELD_EXISTS(magic, HOBOT_SCI_SCMI_SHM_BASE))
		return 0;

	scmi_shm_addr = readl(SCI_BOOT_FLAGS_BASE + HOBOT_SCI_SCMI_SHM_BASE);
	scmi_shm_size = readl(SCI_BOOT_FLAGS_BASE + HOBOT_SCI_SCMI_SHM_SIZE);

	ret = j6_fdt_get_sram_base(blob, &sram_node, &sram_base);
	if (ret) {
		pr_err("Failed to get SRAM base address:%d\n", ret);
		return ret;
	}

	ret = j6_fdt_setup_scmi_tx_info(blob, sram_node, sram_base,
		scmi_shm_addr, scmi_shm_size);
	if (ret) {
		pr_err("Failed to set SCMI tx info:%d\n", ret);
	}

	return ret;
}

static void reserved_uboot_memory(void *blob)
{
	ulong bss_start, bss_end;
	ulong stack_limit;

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
#ifdef __QNX__
	struct fdt_memory console_tables;
#endif
	int ret;
	/*
	 * Add a subnode(membuff) under the soc node
	 */
#ifdef CONFIG_CONSOLE_RECORD
	membuff_setup(blob);
#ifdef __QNX__
	console_tables.start = (u64)(gd->console_out.start);
	console_tables.end = (u64)(gd->console_out.start) + CONFIG_CONSOLE_RECORD_OUT_SIZE - 1;
	fdtdec_add_reserved_memory(blob, "bootloader-recoder", &console_tables, NULL, 0, NULL, 0);
#else
	fdt_add_mem_rsv(blob, (uintptr_t) gd->console_out.start,
	                (uint64_t)CONFIG_CONSOLE_RECORD_OUT_SIZE);
#endif
#endif
#if defined(CONFIG_FDT_FIXUP_PARTITIONS)
	static struct node_info nodes[] = {
		{ "cfi-flash", MTD_DEV_TYPE_NOR, },
	};

	/* Update partition nodes using info from mtdparts env var */
	puts("   Updating MTD partitions...\n");
	fdt_fixup_mtdparts(blob, nodes, ARRAY_SIZE(nodes));
#endif
	bonding_setup(blob);
#ifdef CONFIG_CMD_SEND_ID
	hb_fdt_set_board_info(blob);
#endif
	fdt_set_status_by_env(blob);
	reserved_uboot_memory(blob);
	j6_setup_cma_size(blob);
#if CONFIG_IS_ENABLED(TARGET_FPGA)
	fdt_set_status_by_sysinfo(blob);
#endif
	ret = j6_setup_scmi_info(blob);
	if (ret) {
		pr_err("Failed to set SCMI info:%d\n", ret);
	}

	ret = j6_setup_hsis_info(blob);
	if (ret) {
		pr_err("Failed to set hsis info:%d\n", ret);
	}

	ret = j6_setup_pcie_rule(blob);
	if (ret) {
		pr_err("Failed to set pcie rule:%d\n", ret);
	}

	return 0;
}
#endif
