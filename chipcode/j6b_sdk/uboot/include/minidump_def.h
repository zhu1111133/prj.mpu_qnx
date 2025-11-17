/*
 * Copyright (C) 2023 Hobot Incorporated - hobot.ai
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 */
#ifndef __MINIDUMP_PRIVATE_H
#define __MINIDUMP_PRIVATE_H

enum md_version {
	J5_LNX_5_10_59	= 0,
	J6_LNX_6_1		= 8,
	MD_VERSION_NUM
};

enum md_region_type {
	MD_COMMON_INFO,
	MD_DATA_BSS,
	MD_MODULES,
	MD_PERCPU,
	MD_LOG_BUF,
	MD_TASK,
	MD_CPU_CONTEXT,
	MD_IRQ_STACK,
	MD_TASK_KERNEL_STACK,
	MD_KERNEL_MEM,
	MD_IRQ,
	MD_BL31_RPROC_LOG,
	MD_LANTINHV_LOG,
	MD_LANTINHV_VM_VCPU_CONTEXT,

	MD_REGION_TYPE_NUM,
};

enum dump_id {
	MD_AP,
	MD_DSP0,
	MD_DSP1,
	MD_BPU0,
	MD_BPU1,
	MD_MCORE,
	MD_NUM
};

struct desc_size {
	unsigned long size;
};

struct desc_printk_rb {
	u64 prb_pa;
	u32 prb_sz;
	u64 descs_pa;
	u32 descs_sz;
	u64 infos_pa;
	u32 infos_sz;
	u64 data_pa;
	u32 data_sz;
};

struct desc_common {
	/* addr */
	u64 banner_pa;
	u64 vmalloc_test_va;

	/* misc */
	u32 nr_cpus;				/* the total number of CPUs the Linux O/S can handle.*/
	u32 nr_cpu_ids;				/* the total number of CPUs or processors in the machine */
	u64 pcpu_base_offset;
	u64 pcpu_offset;
	u64 pgd_paddr;
	u64 kimage_text;
	u64 kimage_end;
	u64 kimage_voffset;
	u64 page_offset;
	s64 phys_offset;
	u32 va_bits;
	u32 page_shift;
	u32 thread_shift;
	/*offset*/
	u32 list__next;
	u32 list__prev;
};

struct desc_modules {
	/*addr*/
	u64 modules_vaddr;
	/*size*/
	u32 module_sz;
	u32 Elf64_Sym_sz;
	/*offfset*/
	u32 module__name;	/*debug*/
	u32 module__list;
	u32 module__kallsyms;
	u32 mod_kallsyms__symtab;
	u32 mod_kallsyms__num_symtab;
	u32 mod_kallsyms__strtab;
	u32 mod_kallsyms__typetab;
};

struct desc_task {
	/*task pid root virt addr*/
	u64 root_va;
	/* rq base phys addr*/
	u64 rq_pa;
	/*size*/
	u32 task_struct_sz;
	u32 rq_sz;
	/*offset*/
	u32 task_struct__pid_links;
	u32 task_struct__stack;
	u32 task_struct__comm;
	u32 task_struct__mm;
	u32 task_struct__cpu_context;
	u32 cpu_context__sp;
	u32 xarray__xa_head;
	u32 xa_node__shift;
	u32 xa_node__slots;
	u32 xa_node__slots_sz;
	u32 pid__tasks;
	u32 rq__curr;
	u32 rq__idle;
};

struct desc_irq_stack {
	u64 stack_var_pa;
	u32 stack_sz;
};

struct desc_kmem {
	/* addr */
	u64 contig_page_data_pa;
	u64 vm_node_stat_pa;
	u64 vm_zone_stat_pa;
	u64 _totalram_pages_pa;
	u64 totalreserve_pages_pa;
	u64 nr_vmalloc_pages_pa;
	u64 totalcma_pages_pa;
	u64 num_poisoned_pages_pa;
	u64 pcpu_nr_populated_pa;
	u64 pcpu_nr_units_pa;
	/* size */
	u32 pglist_data_sz;
	u32 nr_vm_node_stat_items;
	u32 nr_vm_zone_stat_items;
	/* misc */
	u64 vmalloc_total;
};

struct desc_irq {
	/* addr */
	u64 irq_desc_tree_va;
	/* offset */
	u32 irq_desc__chip;	/* irq_desc->irq_data->chip */
	u32 irq_chip__name;
	u32 irq_desc__action;
	u32 irqaction__name;
	u32 irq_desc__kstat_irqs;
};

struct desc_bl31_rproc_log {
	/* addr */
	u64 bl31_base;
	u64 mcore_base;
	u64 dsp0_base;
	u64 dsp1_base;
	/* size */
	u32 bl31_sz;
	u32 mcore_sz;
	u32 dsp0_sz;
	u32 dsp1_sz;
};

#define VMALLOC_TEST_STR	"vmalloc test string"

#define SMEM_ENTRY_SIZE		40

/* Bootloader has 16 byte support, 4 bytes reserved for itself */
#define MAX_REGION_NAME_LENGTH	16

#define MD_MAGIC			(((u8)'P') << 24 | ((u8)'M') << 16 | ((u8)'U') << 8 | ((u8)'D') << 0)

#define MD_REGION_VALID		(((u8)'V') << 24 | ((u8)'A') << 16 | ((u8)'L') << 8 | ((u8)'I') << 0)
#define MD_REGION_INVALID	(((u8)'I') << 24 | ((u8)'N') << 16 | ((u8)'V') << 8 | ((u8)'A') << 0)
#define MD_REGION_INIT		(((u8)'I') << 24 | ((u8)'N') << 16 | ((u8)'I') << 8 | ((u8)'T') << 0)
#define MD_REGION_NOINIT	0

#define MD_SS_ENCR_REQ		(0 << 24 | ((u8)'Y') << 16 | ((u8)'E') << 8 | ((u8)'S') << 0)
#define MD_SS_ENCR_NOTREQ	(0 << 24 | 0 << 16 | ((u8)'N') << 8 | ((u8)'R') << 0)
#define MD_SS_ENCR_NONE		(((u8)'N') << 24 | ((u8)'O') << 16 | ((u8)'N') << 8 | ((u8)'E') << 0)
#define MD_SS_ENCR_DONE		(((u8)'D') << 24 | ((u8)'O') << 16 | ((u8)'N') << 8 | ((u8)'E') << 0)
#define MD_SS_ENCR_START	(((u8)'S') << 24 | ((u8)'T') << 16 | ((u8)'R') << 8 | ((u8)'T') << 0)
#define MD_SS_ENABLED		(((u8)'E') << 24 | ((u8)'N') << 16 | ((u8)'B') << 8 | ((u8)'L') << 0)
#define MD_SS_DISABLED		(((u8)'D') << 24 | ((u8)'S') << 16 | ((u8)'B') << 8 | ((u8)'L') << 0)
#define MD_SS_INIT			MD_REGION_INIT
#define MD_SS_NOINIT		MD_REGION_NOINIT

#define MD_GLOBAL_INIT		MD_REGION_INIT
#define MD_GLOBAL_NOINIT	MD_REGION_NOINIT
#define MD_GLOBAL_ENABLED	MD_SS_ENABLED
#define MD_GLOBAL_DISABLED	MD_SS_DISABLED

/**
 * md_ss_region - Minidump region
 * @name			: Name of the region to be dumped
 * @seq_num:		: Use to differentiate regions with same name.
 * @md_valid		: This entry to be dumped (if set to 1)
 * @region_type		: Memory region type
 * @phys_desc_addr		: Physical address of region description
 */
struct md_ss_region {
	char	name[MAX_REGION_NAME_LENGTH];
	u32	seq_num;
	u32	md_valid;
	u32	region_type;
	u64	desc_phys_addr;
};

/**
 * md_ss_toc: Sub system Table of content
 * @md_ss_toc_init : SS toc init status
 * @md_ss_enable_status : if set to 1, Bootloader would dump this SS regions
 * @encryption_status: Encryption status for this subsystem
 * @encryption_required : Decides to encrypt the SS regions or not
 * @ss_region_count : Number of regions added in this SS toc
 * @md_ss_regions_baseptr : regions base pointer of the Subsystem
 */
struct md_ss_toc {
	u32			md_ss_toc_init;
	u32			md_ss_enable_status;
	u32			encryption_status;
	u32			encryption_required;
	u32			ss_region_count;
	u64			md_ss_regions_baseptr;
};

enum temporary_store_type {
	TS_RESERVED_MEM,
	TS_MMC_PART,

	TS_NUM,
};

struct temp_store_reserved_mem{
	u64 pa;
	u64 size;
};

struct temp_store_mmc_part{
	char name[32];
};

struct md_store_desc {
	u32 temp_store_type;
	struct temp_store_reserved_mem reserved_mem;
	struct temp_store_mmc_part mmc_part;
};

/**
 * md_global_toc: Global Table of Content
 * @md_toc_init : Global Minidump init status
 * @md_version : Minidump revision
 * @md_enable_status : Minidump enable status
 * @md_ss_toc : Array of subsystems toc
 */
struct md_global_toc {
	u32			magic;
	u32			md_toc_init;
	u32			md_version;
	u32			md_enable_status;
	struct md_store_desc	store;
	struct md_ss_toc	md_ss_toc[MD_NUM];
};
#endif
