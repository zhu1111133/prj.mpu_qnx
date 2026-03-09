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
#include <command.h>
#include <asm/arch/hb_fdt_setup.h>
#include <linux/sizes.h>
#include <hb_info.h>
#include <hobot/hb_scmi_control.h>
#include <exports.h>
#include "mach/fdt_parse_delete.h"


#define ION_CMA_NAME "ion_cma"
#define ION_RESERVED_NAME "ion_reserved"
#define ION_CARVEOUT_NAME "ion_carveout"

#define ION_CMA_COMP "ion-cma"
#define ION_RESERVED_COMP "ion-pool"
#define ION_CARVEOUT_COMP "ion-carveout"
#define ION_UNCACHE_RESERVED_NAME "ion_uncache"
#define ION_UNCACHE_RESERVED_COMP "ion-uncache"

#define ION_CMA_ENV_NAME "ion_cma_size"
#define ION_RESERVED_ENV_NAME "ion_reserved_size"
#define ION_CARVEOUT_ENV_NAME "ion_carveout_size"
#define ION_UNCACHE_RESERVED_ENV_NAME "ion_uncache_size"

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

#define ION_FLAG_GET_ENV				0x1U
#define ION_FLAG_GET_DTS				0x2U

#define DEFAULT_CLUSTER_MAX_NUM 							(4u)
#define CLUSTER_PREFIX									"cluster"
#define CLUSTER_NAME_LAST								"cluster4"
#define CLUSTER_PREFIX_LEN								(strlen(CLUSTER_PREFIX))
#define CLUSTER_STR_LEN								(strlen(CLUSTER_PREFIX) + 1u)


#ifdef CONFIG_CMD_SEND_ID
__weak int hb_fdt_set_board_info(void *fdt_blob)
{
	debug(" %s is not implemented\n", __func__);
	return 0;
}
#endif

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

static int hb_get_reserved_size_from_env(void *blob, const char *name,
		const char *dts_name, u64 *size)
{
	ulong heap_size = 0;

	heap_size = env_get_hex(name, 0);
	if (heap_size == 0U) {
		printf("miss %s, ready to get size from dts\n", name);
		(void)hb_get_reserved_size(blob, dts_name, size);
	} else {
		printf("get %s success, size:0x%lx\n", name, heap_size);
		*size = heap_size;
	}

	return 0;
}

static int j6_setup_cma_dts_size(void *blob, u32 flags)
{
	/* TODO after memory map is fixed */
	u64 ion_pool_start = 0, ion_carveout_start = 0, ion_cma_start = 0;
	u64 ion_pool_size = 0, ion_carveout_size = 0, ion_cam_size = 0;
	u64 ion_uncache_start = 0, ion_uncache_size = 0;

#ifdef CONFIG_NR_DRAM_BANKS
	int i;
	int alloc_ion_pool_flag = 0, alloc_ion_carveout_flag = 0, alloc_ion_cma_flag = 0;
	u64 reserved_size = 0;
	u64 restrict_addr = DEFAULT_BELOW_4G_MEM_BASE, restrict_size = DEFAULT_BELOW_4G_MEM_SIZE;
	int alloc_ion_uncache_flag = 0;
	int pre_reserved_flag = 0;

	if ((flags & ION_FLAG_GET_ENV) != 0U) {
		(void)hb_get_reserved_size_from_env(blob, ION_UNCACHE_RESERVED_ENV_NAME,
					ION_UNCACHE_RESERVED_NAME, &ion_uncache_size);
		(void)hb_get_reserved_size_from_env(blob, ION_RESERVED_ENV_NAME,
					ION_RESERVED_NAME, &ion_pool_size);
		(void)hb_get_reserved_size_from_env(blob, ION_CARVEOUT_ENV_NAME,
					ION_CARVEOUT_NAME, &ion_carveout_size);
		(void)hb_get_reserved_size_from_env(blob, ION_CMA_ENV_NAME,
					ION_CMA_NAME, &ion_cam_size);
	} else if ((flags & ION_FLAG_GET_DTS) != 0U) {
		(void)hb_get_reserved_size(blob, ION_UNCACHE_RESERVED_NAME, &ion_uncache_size);
		(void)hb_get_reserved_size(blob, ION_RESERVED_NAME, &ion_pool_size);
		(void)hb_get_reserved_size(blob, ION_CARVEOUT_NAME, &ion_carveout_size);
		(void)hb_get_reserved_size(blob, ION_CMA_NAME, &ion_cam_size);
	} else {
		return 1;
	}
	for (i = 0; i < CONFIG_NR_DRAM_BANKS; ++i) {
		reserved_size = 0;

		if ((gd->bd->bi_dram[i].start == 0) || (gd->bd->bi_dram[i].size == 0))
			break;

		if ((gd->bd->bi_dram[i].start >= restrict_addr) &&
				(gd->bd->bi_dram[i].start < (restrict_addr + restrict_size)))
			continue;

		if ((pre_reserved_flag == 0) && (gd->bd->bi_dram[i].size >= DEFAULT_PRE_RESERVED_SIZE)) {
			pre_reserved_flag = 1;
			reserved_size = DEFAULT_PRE_RESERVED_SIZE;
		}

		if (alloc_ion_pool_flag == 0) {
			if (gd->bd->bi_dram[i].size >= ion_pool_size + reserved_size) {
				ion_pool_start = gd->bd->bi_dram[i].start + reserved_size;
				reserved_size += ion_pool_size;
				alloc_ion_pool_flag = 1;
				// printf("alloc_ion_pool 0x%016llx @0x%llx\n", ion_pool_size, ion_pool_start);
			}
		}

		if (alloc_ion_carveout_flag == 0) {
			if (gd->bd->bi_dram[i].size >= ion_carveout_size + reserved_size) {
				ion_carveout_start = gd->bd->bi_dram[i].start + reserved_size;
				reserved_size += ion_carveout_size;
				alloc_ion_carveout_flag = 1;
				// printf("alloc_ion_carveout 0x%016llx @0x%llx\n", ion_carveout_size, ion_carveout_start);
			}
		}

		if (alloc_ion_cma_flag == 0) {
			if (gd->bd->bi_dram[i].size >= ion_cam_size + reserved_size) {
				ion_cma_start = gd->bd->bi_dram[i].start + reserved_size;
				reserved_size += ion_cam_size;
				alloc_ion_cma_flag = 1;
				// printf("alloc_ion_cma 0x%016llx @0x%llx\n", ion_cam_size, ion_cma_start);
			}
		}


		if (alloc_ion_uncache_flag == 0) {
			if (gd->bd->bi_dram[i].size >= ion_uncache_size + reserved_size) {
				ion_uncache_start = gd->bd->bi_dram[i].start + reserved_size;
				reserved_size += ion_uncache_size;
				alloc_ion_uncache_flag = 1;
				// printf("alloc_ion_uncache 0x%016llx @0x%llx\n", ion_uncache_size, ion_uncache_start);
			}
		}

		if ((alloc_ion_pool_flag != 0) && (alloc_ion_carveout_flag !=0) && (alloc_ion_cma_flag != 0) && (alloc_ion_uncache_flag != 0))
			break;
	}

	if ((alloc_ion_pool_flag == 0) || (alloc_ion_carveout_flag ==0) || (alloc_ion_cma_flag == 0) || (alloc_ion_uncache_flag == 0)) {

		return 1;
	}
#else
	ion_pool_start = DEFAULT_CARVEOUT_1_BASE_FOR_4G_NON_INTERLEAVE;
	ion_carveout_start = DEFAULT_CARVEOUT_2_BASE_FOR_4G_NON_INTERLEAVE;
	ion_cma_start = DEFAULT_CMA_BASE_FOR_4G_NON_INTERLEAVE;
	ion_pool_size = DEFAULT_CARVEOUT_1_SIZE_FOR_4G_NON_INTERLEAVE;
	ion_carveout_size = DEFAULT_CARVEOUT_2_SIZE_FOR_4G_NON_INTERLEAVE;
	ion_cam_size = DEFAULT_CMA_SIZE_FOR_4G_NON_INTERLEAVE;
	ion_uncache_start = DEFAULT_UNCACHE_BASE_FOR_4G_NON_INTERLEAVE;
	ion_uncache_size = DEFAULT_UNCACHE_SIZE_FOR_4G_NON_INTERLEAVE;
#endif

	(void) hb_set_reserved_size(blob, ion_pool_size, ION_RESERVED_NAME, ION_RESERVED_COMP,
				ion_pool_start);

	(void) hb_set_reserved_size(blob, ion_carveout_size, ION_CARVEOUT_NAME, ION_CARVEOUT_COMP,
				ion_carveout_start);

	(void) hb_set_reserved_size(blob, ion_cam_size, ION_CMA_NAME, ION_CMA_COMP,
				ion_cma_start);

	(void) hb_set_reserved_size(blob, ion_uncache_size, ION_UNCACHE_RESERVED_NAME, ION_UNCACHE_RESERVED_COMP,
				ion_uncache_start);

	return 0;
}

static int j6_setup_cma_size(void *blob)
{
	int ret = 0;

	ret = j6_setup_cma_dts_size(blob, ION_FLAG_GET_ENV);
	if (ret != 0) {
		ret = j6_setup_cma_dts_size(blob, ION_FLAG_GET_DTS);
	}

	return ret;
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

struct pgmap_cfg {
	u32 pgmap_node;
	const char *alias_node;
};

#define PGMAP_ALIAS_NUM 13
static struct pgmap_cfg j6p_pgmap[PGMAP_ALIAS_NUM] = {
	{PGMAP_BPU0, "bpu_stl0;bpu_hp0;bpu0;bpu_smmu_pm0;bpu0_smmu;pvt_bpu_pm0;bpu0_l2_fchm;bpu0_hyp_l2_fchm;bpu0_vm1_l2_fchm;bpu0_vm0_l2_fchm;bpu0_pwr_l2_fchm;pwrr_bpu0"},
	{PGMAP_BPU1, "bpu_stl1;bpu_hp1;bpu1;bpu_smmu_pm1;bpu1_smmu;pvt_bpu_pm1;bpu1_l2_fchm;bpu1_hyp_l2_fchm;bpu1_vm1_l2_fchm;bpu1_vm0_l2_fchm;bpu1_pwr_l2_fchm;pwrr_bpu1"},
	{PGMAP_BPU2, "bpu_stl2;bpu_hp2;bpu2;bpu_smmu_pm2;bpu2_smmu;pvt_bpu_pm2;bpu2_l2_fchm;bpu2_hyp_l2_fchm;bpu2_vm1_l2_fchm;bpu2_vm0_l2_fchm;bpu2_pwr_l2_fchm;pwrr_bpu2"},
	{PGMAP_BPU3, "bpu_stl3;bpu_hp3;bpu3;bpu_smmu_pm3;bpu3_smmu;pvt_bpu_pm3;bpu3_l2_fchm;bpu3_hyp_l2_fchm;bpu3_vm1_l2_fchm;bpu3_vm0_l2_fchm;bpu3_pwr_l2_fchm;pwrr_bpu3"},
	{PGMAP_MP4_0, "cpu2;cpu3;cpu4;cpu5;mp4_sys0_l2_fchm;mp4_sys0_pwr_l2_fchm;cluster1"},
	{PGMAP_MP4_1, "cpu6;cpu7;cpu8;cpu9;mp4_sys1_l2_fchm;mp4_sys1_pwr_l2_fchm;cluster2"},
	{PGMAP_MP4_2, "cpu10;cpu11;cpu12;cpu13;mp4_sys2_l2_fchm;mp4_sys2_pwr_l2_fchm;cluster3"},
	{PGMAP_MP4_3, "cpu14;cpu15;cpu16;cpu17;mp4_sys3_l2_fchm;mp4_sys3_pwr_l2_fchm;cluster4"},
//	{PGMAP_MIPI_CPHY2, "mipihost2"},
	{PGMAP_MIPI_CPHY5, "mipihost5"},
	{PGMAP_CPE0, "mipihost0;vin_node0;cim0;isp;ynr0;pym0;cpe0_l2_fchm;pwrr_cam_cpe0"},
	{PGMAP_CPE1, "mipihost1;vin_node1;cim1;isp_hw1;ynr1;pym1;cpe1_l2_fchm;pwrr_cam_cpe1"},
	{PGMAP_CPE2, "mipihost2;vin_node2;cim2;isp_hw2;ynr2;pym2;cpe2_l2_fchm;pwrr_cam_cpe2"},
	{PGMAP_DDR, "pvtcddr3;pvt_ddr_pvtc4_t1;ddr3_pwr_l2_fchm;ddr3_main_l2_fchm;ddr3_top0_l2_fchm;ddr3_top1_l2_fchm"},
};

static void fdt_cluster_node_remove(void *blob,char * current,int unused_cluster){
	int index, offset,ret;
	char old_name[CLUSTER_STR_LEN],new_name[CLUSTER_STR_LEN];

	ret = fdt_del_node(blob, unused_cluster);
	if (ret) {
		printf("err remove cluster node\n");
		return;
	}

	current += CLUSTER_PREFIX_LEN;
	index = simple_strtol(current,NULL, 10);

	for (;index < DEFAULT_CLUSTER_MAX_NUM;index++) {
		sprintf(old_name,"cluster%d",index+1);
		sprintf(new_name,"cluster%d", index);

		offset = fdt_path_offset(blob,old_name);
		if(offset < 0)
			printf("err find [%s] offset\n",old_name);

		ret = fdt_set_name(blob, offset, new_name);
		if(ret)
			printf("err set name = [%s]\n",new_name);
	}

	offset = fdt_path_offset(blob, "/aliases");
	ret = fdt_delprop(blob, offset, CLUSTER_NAME_LAST);
	if (ret != 0)
		printf("%s: delete node [%s] alias failed\n", __func__, CLUSTER_NAME_LAST);
}

static void j6_setup_arch_platform(void *blob)
{
	int ret, i;
	u32 pg_map = hb_get_pg_map();

	printf("%s: get pg_map cfg: %#x\n", __func__, pg_map);

	for (i = 0; i < PGMAP_ALIAS_NUM; i++) {
		char *current, *temp;
		const char *listname = j6p_pgmap[i].alias_node;

		if ((pg_map & BIT(j6p_pgmap[i].pgmap_node)) == 0)
			continue;

		temp = strdup(listname);
		current = temp;

		current = strtok(temp, ";");
		while (current) {
			int offset = fdt_path_offset(blob, current);
			if (offset < 0) {
				printf("%s: get node [%s] offset failed\n", __func__, current);
				current = strtok(NULL, ";");
				continue;
			} else {
				debug("%s: get node [%s] offset succeed\n", __func__, current);
			}
			if (strncmp(current, "cluster", 7) == 0) {
				fdt_cluster_node_remove(blob,current,offset);
			}
			else if (strncmp(current, "cpu",3) == 0) {
				ret = fdt_del_node(blob, offset);
				if (ret == 0) {
					offset = fdt_path_offset(blob, "/aliases");
					ret = fdt_delprop(blob, offset, current);
					if (ret != 0)
						printf("%s: delete node [%s] alias failed\n", __func__, current);
				}
			} else {
				ret = fdt_set_node_status(blob, offset, FDT_STATUS_DISABLED);
			}
			if (ret == 0)
				debug("%s: set node [%s] to disabled success\n", __func__, current);
			else
				printf("%s: set node [%s] to disabled failed\n", __func__, current);

			current = strtok(NULL, ";");
		}
		free(temp);
	}
}

int ft_board_setup(void *blob, struct bd_info *bd)
{
	/*
	 * Add a subnode(membuff) under the soc node
	 */
#ifdef CONFIG_CONSOLE_RECORD
	membuff_setup(blob);
#if defined(CONFIG_HOBOT_CONSOLE_RECORD) && (CONFIG_CONSOLE_RECORD_OUT_ADDR > 0)
	debug("Kernel dts to reserve this region\n");
#else
	fdt_add_mem_rsv(blob, (uintptr_t) gd->console_out.start, (uint64_t)CONFIG_CONSOLE_RECORD_OUT_SIZE);
#endif
#endif
	bonding_setup(blob);
#ifdef CONFIG_CMD_SEND_ID
	hb_fdt_set_board_info(blob);
#endif
	fdt_set_status_by_env(blob);
	reserved_uboot_memory(blob);
	j6_setup_cma_size(blob);

	j6_setup_pcie_rule(blob);

	j6_setup_arch_platform(blob);
#ifdef CONFIG_HOBOT_LOCKSTEP
	{
		uint32_t lockstep_conf = 0;
		int ret;
		ret = hb_scmi_variable_get("hb_lockstep_conf", &lockstep_conf);
		if (ret) {
			printf("get hb_lockstep_conf failed with status %d\n", ret);
		} else {
			process_autoremove_map(blob, "lockstep_map", lockstep_conf);
		}
	}
#endif	

	if (env_get_yesno("dump_fixup_dtbs") == 1U) {
		set_working_fdt_addr((ulong)blob);
		(void) run_command("fdt print", 0);
	}

	return 0;
}
