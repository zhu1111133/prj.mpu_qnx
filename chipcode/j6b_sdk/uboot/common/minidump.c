/*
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

#include <dm/ofnode.h>
#include <malloc.h>
#include <fs.h>
#include <memdump.h>
//#include <../../kernel/drivers/soc/hobot/minidump/minidump_def.h>
#include <minidump_def.h>
#include <cpu_func.h>
#include <part.h>
#include <env.h>
#include <command.h>
#if defined(HB_PKG_LANTINHV)
#include <lantinhv_dump.h>
#endif

u64 md_global_addr = FDT_ADDR_T_NONE;
/* Fixme:get from kernel header file*/
#define MAX_NUM_ENTRIES	100

struct md_task {
	struct desc_task *desc;
	u64 xarray_va;
	u32 task_num;
	u64 *tasks_va_array;
	u32 tasks_va_array_sz;
	u64 *current_va_array;
	u64 *idle_va_array;
};

struct md_comm {
	struct desc_common *desc;
	u64 kern_vbase;		/*kernel base virtual addr */
	u64 line_map_end;	/*the end of the linear map, where all other kernel mappings begin.*/
	u64 page_mask;
	u32 page_size;
	u32 thread_size;	/* kernel stack size */
};

struct md_modules {
	struct desc_modules *desc;
};

struct md_irq_stack {
	struct desc_irq_stack *desc;
};

struct md_kmem {
	struct desc_kmem *desc;
};

struct md_irq {
	struct desc_irq *desc;
};

struct md_kernel_info {
	struct md_comm comm;
	struct md_modules modules;
	struct md_task task;
	struct md_irq_stack irq_stack;
	struct md_kmem kmem;
	struct md_irq irq;
};

struct md_kernel_info kern;

enum mem_type {
	KVADDR,
	UVADDR,
	PHYSADDR
};

/* line map virtual to physical*/
u64 lm_vtop(u64 vaddr)
{
	struct desc_common *dcomm;

	if (kern.comm.desc == NULL)
		return -1;

	dcomm = kern.comm.desc;
	if (vaddr >= dcomm->kimage_text && vaddr < dcomm->kimage_end) {
		return vaddr - dcomm->kimage_voffset;
	} else {
		return (vaddr & ~dcomm->page_offset) + dcomm->phys_offset;
	}
}

/* Include both vmalloc'd, module and vmemmap address space as VMALLOC space. */
s32 is_vmalloc_addr(u64 vaddr)
{
	struct desc_common *dcomm;
	dcomm = kern.comm.desc;

	if (vaddr >= dcomm->kimage_text && vaddr < dcomm->kimage_end)
		return false;
	if (vaddr < kern.comm.line_map_end)
		return false;

	return true;
}

#define LINE_MAP_END(va_bits)		(-(1UL << ((va_bits) - 1)))
#define KERN_VIRT_BASE(va_bits)		(-(1UL) << va_bits)
#define IS_KERN_VADDR(vaddr)		((vaddr) >= kern.comm.kern_vbase)
#define PAGESIZE(page_shift)		(1UL << page_shift)
#define OFFSET_IN_PAGE(addr)		((addr) & (kern.comm.page_size - 1))
#define PAGEBASE(addr)     (addr & kern.comm.page_mask)
#define THREAD_SIZE(thread_shift)	(UL(1) << (thread_shift))
#define PAGESIZE_4K					(4096)
#define PAGESIZE_64K				(65536)

/* 48-bit physical address supported. */
#define PHYS_MASK_SHIFT   (48)
#define PHYS_MASK         (((1UL) << PHYS_MASK_SHIFT) - 1)
/* 3-levels / 64K pages */
#define PTRS_PER_PGD_L3_64K  (64)
#define PTRS_PER_PMD_L3_64K  (8192)
#define PTRS_PER_PTE_L3_64K  (8192)
#define PGDIR_SHIFT_L3_64K   (42)
#define PGDIR_SIZE_L3_64K    ((1UL) << PGDIR_SHIFT_L3_64K)
#define PGDIR_MASK_L3_64K    (~(PGDIR_SIZE_L3_64K-1))
#define PMD_SHIFT_L3_64K     (29)
#define PMD_SIZE_L3_64K      (1UL << PMD_SHIFT_L3_64K)
#define PMD_MASK_L3_64K      (~(PMD_SIZE_L3_64K-1))
#define PUD_TYPE_MASK   3
#define PUD_TYPE_SECT   1
#define PMD_TYPE_MASK   3
#define PMD_TYPE_SECT   1
#define PMD_TYPE_TABLE  2
#define MEGABYTES(x)  ((x) * (1048576))
#define GIGABYTES(x)  ((x) * (1073741824))
#define SECTION_PAGE_MASK_2MB    ((long)(~((MEGABYTES(2))-1)))
#define SECTION_PAGE_MASK_512MB  ((long)(~((MEGABYTES(512))-1)))
#define SECTION_PAGE_MASK_1GB    ((long)(~((GIGABYTES(1))-1)))
#define MAX_PHYS_BITS  (48)
#define PTE_ADDR_LOW   ((((1UL) << (48 - kern.comm.desc->page_shift)) - 1) << kern.comm.desc->page_shift)
#define PTE_ADDR_HIGH  ((0xfUL) << 12)
#define PTE_TO_PHYS(pteval)  (MAX_PHYS_BITS == 52 ? ((((pteval) & PTE_ADDR_LOW) \
		| (((pteval) & PTE_ADDR_HIGH) << 36))) : ((pteval) & PTE_ADDR_LOW))
/* Software defined PTE bits definition. (arch/arm64/include/asm/pgtable.h) */
#define PTE_VALID       (1UL << 0)
#define PTE_DIRTY       (1UL << 55)
#define PTE_SPECIAL     (1UL << 56)
/* 3-levels / 4K pages */
#define PTRS_PER_PGD_L3_4K   (512)
#define PTRS_PER_PMD_L3_4K   (512)
#define PTRS_PER_PTE_L3_4K   (512)
#define PGDIR_SHIFT_L3_4K    (30)
#define PGDIR_SIZE_L3_4K     ((1UL) << PGDIR_SHIFT_L3_4K)
#define PGDIR_MASK_L3_4K     (~(PGDIR_SIZE_L3_4K-1))
#define PMD_SHIFT_L3_4K      (21)
#define PMD_SIZE_L3_4K       (1UL << PMD_SHIFT_L3_4K)
#define PMD_MASK_L3_4K       (~(PMD_SIZE_L3_4K-1))
/* 4-levels / 4K pages * 48-bit VA */
#define PTRS_PER_PGD_L4_4K   ((1UL) << (48 - 39))
#define PTRS_PER_PUD_L4_4K   (512)
#define PTRS_PER_PMD_L4_4K   (512)
#define PTRS_PER_PTE_L4_4K   (512)
#define PGDIR_SHIFT_L4_4K    (39)
#define PUD_SHIFT_L4_4K      (30)
#define PMD_SHIFT_L4_4K      (21)
#define PGDIR_SIZE_48VA      (1UL << ((48 - 39) + 3))
#define PGDIR_MASK_48VA      (~(PGDIR_SIZE_48VA - 1))
#define PGDIR_OFFSET_48VA(X) (((ulong)(X)) & (PGDIR_SIZE_48VA - 1))

s32 is_uvaddr(u64 vaddr)
{
	return (vaddr < 0x1000000000000);
}

static s32 arm64_vtop_3level_64k(u64 pgd, u64 vaddr, u64 *paddr, s32 verbose)
{
	u64 *pgd_base, *pgd_ptr, pgd_val;
	u64 *pmd_base, *pmd_ptr, pmd_val;
	u64 *pte_base, *pte_ptr, pte_val;
	u32 offset;

	if (verbose)
		printf("VADDR: vaddr:0x%llx\n", vaddr);

	pgd_base = (u64 *)pgd;
	offset = (vaddr >> PGDIR_SHIFT_L3_64K) & (PTRS_PER_PGD_L3_64K - 1);
	pgd_ptr = pgd_base + offset;
	pgd_val = *pgd_ptr;
	if (verbose)
		printf("PGD: pgd_base:0x%llx pgd_offset:0x%x pgd_ptr:0x%llx pgd_val:0x%llx\n",
				(u64)pgd_base, offset, (u64)pgd_ptr, pgd_val);
	if (!pgd_val)
		goto no_page;

	pmd_base = (u64 *)PTE_TO_PHYS(pgd_val);
	offset = (vaddr >> PMD_SHIFT_L3_64K) & (PTRS_PER_PMD_L3_64K - 1);
	pmd_ptr = pmd_base + offset;
	pmd_val = *pmd_ptr;
	if (verbose)
		printf("PMD: pmd_base:0x%llx pmd_offset:0x%x pmd_ptr:0x%llx pmd_val:0x%llx\n",
				(u64)pmd_base, offset, (u64)pmd_ptr, pmd_val);
	if (!pmd_val)
		goto no_page;

	if ((pmd_val & PMD_TYPE_MASK) == PMD_TYPE_SECT) {
		u64 sectionbase = PTE_TO_PHYS(pmd_val) & SECTION_PAGE_MASK_512MB;
		*paddr = sectionbase + (vaddr & ~SECTION_PAGE_MASK_512MB);
		if (verbose)
			printf("PAGE: %llx (512MB)\n", sectionbase);
		return 0;
	}

	pte_base = (u64 *)PTE_TO_PHYS(pmd_val);
	offset = (vaddr >> kern.comm.desc->page_shift) & (PTRS_PER_PTE_L3_64K - 1);
	pte_ptr = pte_base + offset;
	pte_val = *pte_ptr;
	if (verbose)
		printf("PTE: pte_base:0x%llx pte_offset:0x%x pte_ptr:0x%llx pte_val:0x%llx\n",
				(u64)pte_base, offset, (u64)pte_ptr, pte_val);
	if (!pte_val)
		goto no_page;

	if (pte_val & PTE_VALID) {
		offset = OFFSET_IN_PAGE(vaddr);
		*paddr = PTE_TO_PHYS(pte_val) + offset;
		if (verbose)
			printf("PADDR: page_base:0x%llx page_offset:0x%x paddr:0x%llx\n",
					PTE_TO_PHYS(pte_val), offset, *paddr);
	} else {
		if (is_uvaddr(vaddr)) {
			*paddr = pte_val;
		}
		goto no_page;
	}
	return 0;
no_page:
	return -1;
}

static s32 __maybe_unused arm64_vtop_3level_4k(u64 pgd, u64 vaddr, u64 *paddr, s32 verbose)
{
	u64 *pgd_base, *pgd_ptr, pgd_val;
	u64 *pmd_base, *pmd_ptr, pmd_val;
	u64 *pte_base, *pte_ptr, pte_val;
	u32 offset;

	if (verbose)
		printf("VADDR: vaddr:0x%llx\n", vaddr);

	pgd_base = (u64 *)pgd;
	offset = (vaddr >> PGDIR_SHIFT_L3_4K) & (PTRS_PER_PGD_L3_4K - 1);
	pgd_ptr = pgd_base + offset;
	pgd_val = *pgd_ptr;
	if (verbose)
		printf("PGD: pgd_base:0x%llx pgd_offset:0x%x pgd_ptr:0x%llx pgd_val:0x%llx\n",
				(u64)pgd_base, offset, (u64)pgd_ptr, pgd_val);
	if (!pgd_val)
		goto no_page;

	if ((pgd_val & PUD_TYPE_MASK) == PUD_TYPE_SECT) {
		u64 sectionbase = (pgd_val & SECTION_PAGE_MASK_1GB) & PHYS_MASK;
		*paddr = sectionbase + (vaddr & ~SECTION_PAGE_MASK_1GB);
		if (verbose)
			printf("PAGE: %llx (1GB)\n", sectionbase);
		return 0;
	}
	pmd_base = (u64 *)(pgd_val & PHYS_MASK & (s32)kern.comm.page_mask);
	offset =  (vaddr >> PMD_SHIFT_L3_4K) & (PTRS_PER_PMD_L3_4K - 1);
	pmd_ptr = pmd_base + offset;
	pmd_val = *pmd_ptr;
	if (verbose)
		printf("PMD: pmd_base:0x%llx pmd_offset:0x%x pmd_ptr:0x%llx pmd_val:0x%llx\n",
				(u64)pmd_base, offset, (u64)pmd_ptr, pmd_val);
	if (!pmd_val)
		goto no_page;

	if ((pmd_val & PMD_TYPE_MASK) == PMD_TYPE_SECT) {
		u64 sectionbase = (pmd_val & SECTION_PAGE_MASK_2MB) & PHYS_MASK;
		*paddr = sectionbase + (vaddr & ~SECTION_PAGE_MASK_2MB);
		if (verbose)
			printf("PAGE: %llx (2MB)\n", sectionbase);
		return 0;
	}

	pte_base = (u64 *)(pmd_val & PHYS_MASK & (s32)kern.comm.page_mask);
	offset = (vaddr >> kern.comm.desc->page_shift) & (PTRS_PER_PTE_L3_4K - 1);
	pte_ptr = pte_base + offset;
	pte_val = *pte_ptr;
	if (verbose)
		printf("PTE: pte_base:0x%llx pte_offset:0x%x pte_ptr:0x%llx pte_val:0x%llx\n",
				(u64)pte_base, offset, (u64)pte_ptr, pte_val);
	if (!pte_val)
		goto no_page;

	if (pte_val & PTE_VALID) {
		offset = OFFSET_IN_PAGE(vaddr);
		*paddr = (PAGEBASE(pte_val) & PHYS_MASK) + offset;
		if (verbose)
			printf("PADDR: page_base:0x%llx page_offset:0x%x paddr:0x%llx\n",
					PAGEBASE(pte_val) & PHYS_MASK, offset, *paddr);
	} else {
		if (is_uvaddr(vaddr))
			*paddr = pte_val;
		goto no_page;
	}

	return 0;
no_page:
	return -1;
}

static int arm64_vtop_4level_4k(u64 pgd, u64 vaddr, u64 *paddr, s32 verbose)
{
	u64 *pgd_base, *pgd_ptr, pgd_val;
	u64 *pud_base, *pud_ptr, pud_val;
	u64 *pmd_base, *pmd_ptr, pmd_val;
	u64 *pte_base, *pte_ptr, pte_val;
	u32 offset;

	if (verbose)
		printf("VADDR: vaddr:0x%llx\n", vaddr);

	pgd_base = (u64 *)pgd;
	offset = (vaddr >> PGDIR_SHIFT_L4_4K) & (PTRS_PER_PGD_L4_4K - 1);
	pgd_ptr = pgd_base + offset;
	pgd_val = *pgd_ptr;
	if (verbose)
		printf("PGD: pgd_base:0x%llx pgd_offset:0x%x pgd_ptr:0x%llx pgd_val:0x%llx\n",
				(u64)pgd_base, offset, (u64)pgd_ptr, pgd_val);
	if (!pgd_val)
		goto no_page;

	pud_base = (u64 *)(pgd_val & PHYS_MASK & PGDIR_MASK_48VA);
	offset = (vaddr >> PUD_SHIFT_L4_4K) & (PTRS_PER_PUD_L4_4K - 1);
	pud_ptr = pud_base + offset;
	pud_val = *pud_ptr;
	if (verbose)
		printf("PGD: pud_base:0x%llx pud_offset:0x%x pud_ptr:0x%llx pud_val:0x%llx\n",
				(u64)pud_base, offset, (u64)pud_ptr, pud_val);
	if (!pud_val)
		goto no_page;

	if ((pud_val & PUD_TYPE_MASK) == PUD_TYPE_SECT) {
		u64 sectionbase = (pud_val & SECTION_PAGE_MASK_1GB) & PHYS_MASK;
		*paddr = sectionbase + (vaddr & ~SECTION_PAGE_MASK_1GB);
		if (verbose)
			printf("PAGE: %llx (1GB)\n", sectionbase);
		return 0;
	}

	pmd_base = (u64 *)(pud_val & PHYS_MASK & (s32)kern.comm.page_mask);
	offset =  (vaddr >> PMD_SHIFT_L4_4K) & (PTRS_PER_PMD_L4_4K - 1);
	pmd_ptr = pmd_base + offset;
	pmd_val = *pmd_ptr;
	if (verbose)
		printf("PMD: pmd_base:0x%llx pmd_offset:0x%x pmd_ptr:0x%llx pmd_val:0x%llx\n",
				(u64)pmd_base, offset, (u64)pmd_ptr, pmd_val);
	if (!pmd_val)
		goto no_page;

	if ((pmd_val & PMD_TYPE_MASK) == PMD_TYPE_SECT) {
		u64 sectionbase = (pmd_val & SECTION_PAGE_MASK_2MB) & PHYS_MASK;
		*paddr = sectionbase + (vaddr & ~SECTION_PAGE_MASK_2MB);
		if (verbose)
			printf("PAGE: %llx (2MB)\n", sectionbase);
		return 0;
	}

	pte_base = (u64 *)(pmd_val & PHYS_MASK & (s32)kern.comm.page_mask);
	offset = (vaddr >> kern.comm.desc->page_shift) & (PTRS_PER_PTE_L4_4K - 1);
	pte_ptr = pte_base + offset;
	pte_val = *pte_ptr;
	if (verbose)
		printf("PTE: pte_base:0x%llx pte_offset:0x%x pte_ptr:0x%llx pte_val:0x%llx\n",
				(u64)pte_base, offset, (u64)pte_ptr, pte_val);
	if (!pte_val)
		goto no_page;

	if (pte_val & PTE_VALID) {
		offset = OFFSET_IN_PAGE(vaddr);
		*paddr = (PAGEBASE(pte_val) & PHYS_MASK) + offset;
		if (verbose)
			printf("PADDR: page_base:0x%llx page_offset:0x%x paddr:0x%llx\n",
					PAGEBASE(pte_val) & PHYS_MASK, offset, *paddr);
	} else {
		if (is_uvaddr(vaddr))
			*paddr = pte_val;
		goto no_page;
	}

	return 0;
no_page:
	return -1;
}

/*Fixme:support other level and page size */
s32 kern_vtop(u64 kvaddr, u64 *paddr)
{
	u64 kernel_pgd;
	u32 page_size;
	if (kern.comm.desc == NULL)
		return -1;
	if (!IS_KERN_VADDR(kvaddr)) {
		return -1;
	}
	if (!is_vmalloc_addr(kvaddr)) {
		*paddr = lm_vtop(kvaddr);
		return 0;
	}
	kernel_pgd = kern.comm.desc->pgd_paddr;
	page_size = kern.comm.page_size;
	switch (page_size) {
	case PAGESIZE_64K:
		return arm64_vtop_3level_64k(kernel_pgd, kvaddr, paddr, 0);
	case PAGESIZE_4K:
		return arm64_vtop_4level_4k(kernel_pgd, kvaddr, paddr, 0);
	default:
		printf("page_size %d not supprot!\n", page_size);
		return -1;
	}
}

enum iter_state {
	ITER_NEXT,
	ITER_DONE,
	ITER_ERROR
};

inline enum iter_state iterate_kern_mem(u64 *va, u32 *va_len, u64 *out_pa, u32 *out_len)
{
	s32 ret;
	u32 len;
	u64 pa;

	if (*va_len == 0)
		return ITER_DONE;

	ret = kern_vtop(*va, &pa);
	if (ret) {
		printf("%s:%d kern_vtop va:0x%llx failed!\n", __FUNCTION__, __LINE__, *va);
		return ITER_ERROR;
	}
	/* Compute bytes till end of page. */
	len = kern.comm.page_size - OFFSET_IN_PAGE(pa);
	if (len > *va_len)
		len = *va_len;
	*va += len;
	*va_len -= len;
	*out_pa = pa;
	*out_len = len;

	return ITER_NEXT;
}

s32 md_read_mem(u64 addr, enum mem_type type, u8 *buf, u32 len)
{
	enum iter_state state;
	u64 out_pa = 0;
	u32 out_len = 0;
	s32 ret;

	switch (type) {
	case KVADDR:
		do {
			debug("%s: addr:0x%llx len:0x%x\n", __FUNCTION__, addr, len);
			state = iterate_kern_mem(&addr, &len, &out_pa, &out_len);
			if (state == ITER_NEXT) {
				debug("%s: out_pa:0x%llx out_len:0x%x\n", __FUNCTION__, out_pa, out_len);
				memcpy(buf, (u8*)out_pa, out_len);
				buf += out_len;
			} else if (state == ITER_DONE) {
				ret = 0;
				break;
			} else if (state == ITER_ERROR) {
				ret = -1;
				break;
			}
		} while (state == ITER_NEXT);
		break;
	case PHYSADDR:
		memcpy(buf, (u8*)addr, len);
		ret = 0;
		break;
	case UVADDR:
		/*todo*/
		printf("unsupported UVADDR type!\n");
		ret = -1;
		break;
	default:
		printf("unsupported mem type!\n");
		ret = -1;
	}

	return ret;
}

void clear_minidump_meta(void)
{
	struct md_global_toc *global;

	if (md_global_addr == FDT_ADDR_T_NONE) {
		printf("md_global_addr is NULL\n");
		return;
	}

	global = (struct md_global_toc*)md_global_addr;
	memset(&global->magic, 0, sizeof(global->magic));
}

s32 check_md_meta(struct md_global_toc *toc)
{
	if (!toc) {
		printf("toc is NULL\n");
		return -1;
	}
	if (toc->magic != MD_MAGIC) {
		printf("minidump meta header magic invalid\n");
		return -1;
	}
	if (toc->md_version >= MD_VERSION_NUM) {
		printf("toc->md_version invalid\n");
		return -1;
	}
	if (toc->md_ss_toc[0].ss_region_count > MAX_NUM_ENTRIES) {
		printf("toc->md_ss_toc[0].ss_region_count larger than %d!\n", MAX_NUM_ENTRIES);
		return -1;
	}
	/* ToDo: check toc->md_ss_toc[0].md_ss_regions_baseptr in ddr range*/

	return 0;
}

#if defined(DEBUG)
void __maybe_unused show_region(struct md_ss_region *region)
{
	printf("region->name:%s\n", region->name);
	printf("region->seq_num:%d\n", region->seq_num);
	printf("region->md_valid:0x%x\n", region->md_valid);
	printf("region->region_type:%d\n", region->region_type);
	printf("region->desc_phys_addr:0x%llx\n", region->desc_phys_addr);
}

void __maybe_unused show_md_meta(struct md_global_toc *toc)
{
	s32 i, cnt;
	struct md_ss_region *regions;

	printf("toc->md_toc_init:0x%x\n", toc->md_toc_init);
	printf("toc->md_version:%d\n", toc->md_version);
	printf("toc->md_enable_status:0x%x\n", toc->md_enable_status);
	printf("toc->md_ss_toc[MD_AP].md_ss_toc_init:0x%x\n", toc->md_ss_toc[MD_AP].md_ss_toc_init);
	printf("toc->md_ss_toc[MD_AP].md_ss_enable_status:0x%x\n", toc->md_ss_toc[MD_AP].md_ss_enable_status);
	printf("toc->md_ss_toc[MD_AP].encryption_status:0x%x\n", toc->md_ss_toc[MD_AP].encryption_status);
	printf("toc->md_ss_toc[MD_AP].encryption_required:0x%x\n", toc->md_ss_toc[MD_AP].encryption_required);
	printf("toc->md_ss_toc[MD_AP].ss_region_count:%d\n", toc->md_ss_toc[MD_AP].ss_region_count);
	printf("toc->md_ss_toc[MD_AP].md_ss_regions_baseptr:0x%llx\n", toc->md_ss_toc[MD_AP].md_ss_regions_baseptr);
	printf("\n");
	cnt = toc->md_ss_toc[0].ss_region_count > MAX_NUM_ENTRIES ? MAX_NUM_ENTRIES : toc->md_ss_toc[0].ss_region_count;
	/*ToDo: check the toc->md_ss_toc[0].md_ss_regions_baseptr */
	regions = (struct md_ss_region *)toc->md_ss_toc[0].md_ss_regions_baseptr;
	for(i = 0; i < cnt; i++) {
		show_region(regions + i);
	}
}
#endif

typedef s32 (*region_handle_ptr)(struct md_ss_region *regions);

#define FILE_NAME_LEN	32

struct md_store_region_header {
	u32 region_type;
	u32 offset;
	u32 len;
};

struct md_store_header {
	u32 magic;
	u32 md_version;
	u32 header_size;
	u32 checksum;
	u32 region_num;
	u32 buf_len;	/*include header_size and data size*/
	struct md_store_region_header region_header[MAX_NUM_ENTRIES];
};

struct md_store {
	u8 *buf;	/*dma address range*/
	u64 buf_offset;
	u64 buf_size;

	struct md_store_header *header;
	s32 region_cnt;
	u32 curr_region_type;
	u64 total_offset;

	u32 file_cnt;
	u64 file_max_size;

	struct md_store_desc *store_desc;
};

struct md_store store;

#if defined(DEBUG)
void __maybe_unused show_store(void)
{
	s32 i;

	printf("show store info:\n");
	printf(" store.region_cnt:%d\n", store.region_cnt);
	printf(" store.curr_region_type:0x%x\n", store.curr_region_type);
	printf(" store.total_offset:0x%llx\n", store.total_offset);
	printf(" store.buf paddr:0x%llx\n", (u64)store.buf);
	printf(" store.buf_size:0x%llx\n", store.buf_size);
	printf(" store.buf_offset:0x%llx\n", store.buf_offset);
	printf(" store.file_cnt:%d\n", store.file_cnt);
	printf(" store.header->region_num:%d\n", store.header->region_num);
	printf(" store.header->header_size:%d\n", store.header->header_size);
	printf(" store.header->magic:0x%x\n", store.header->magic);
	if (store.region_cnt == -1)
		return;
	for (i = 0; i < store.region_cnt + 1; i++) {
		struct md_store_region_header *rheader;
		rheader = &store.header->region_header[i];
		printf(" store region_header[%d].region_type:0x%x\n", i, rheader->region_type);
		printf(" store region_header[%d].offset:0x%x\n", i, rheader->offset);
		printf(" store region_header[%d].len:0x%x\n", i, rheader->len);
	}
}
#endif

s32 store_init(struct md_global_toc *global)
{
	s32 i;
	struct md_store_header *header;

	store.file_cnt = 0;
	store.file_max_size = EXT4_MAX_FILE_LENGTH;

	store.buf = (u8*)UNRESERVED_MEMORY_START;
	store.buf_size = TEMP_TRANSFER_MEMORY_SIZE;
	// memset(store.buf, 0, store.buf_size);
	header = (struct md_store_header *)store.buf;
	header->md_version = global->md_version;
	header->region_num = MAX_NUM_ENTRIES;
	header->header_size = sizeof(*header);
	header->magic = MD_MAGIC;
	for (i = 0; i < header->region_num; i++)
		header->region_header[i].region_type = 0xdeadbeef;
	store.header = header;
	store.region_cnt = -1;
	store.curr_region_type = 0xdeadbeef;
	store.total_offset = 0;/*used when dump data larger than store.buf_size*/
	store.buf_offset = sizeof(*header);	/*stuff the header in store.buf */
	store.store_desc = &global->store;
#if defined(DEBUG)
	show_store();
#endif
	return 0;
}

#if defined(DEBUG)
s32 __maybe_unused store_write_fs(u8 *buf, loff_t length, char *name_prefix)
{
	s32 ret, cnt = 0;
	u64 time;
	char filename[32] = {0};
	char dev_part_str[32] = {0};
	loff_t writen, len = 0;
	s32 dev = 0;
	const char *intf = env_get("bootintf");;
	s32 part = 39;	/* userdata partition */
	const char *dir = "/";	/*store minidump.dat0.bin in /userdata */

	snprintf(dev_part_str, sizeof(dev_part_str), "%x:%x", dev, part);
	for (writen = 0; writen < length; writen += len) {
		if (fs_set_blk_dev(intf, dev_part_str, FS_TYPE_EXT)) {
			printf("fs_set_blk_dev failed!\n");
			return 1;
		}
		time = get_timer(0);
		snprintf(filename, sizeof(filename), "%s/%s%d.bin", dir, name_prefix, cnt++);
		/*fs_write ext4 Cannot support non-zero offset*/
		ret = fs_write(filename, (u64)buf, 0, length - writen, &len);
		time = get_timer(time);
		if (ret < 0) {
			printf("fs_write md failed\n");
			return 1;
		}
		printf("%s %llu bytes ext4 written in %llu ms\n", name_prefix, len, time);
	}
	return 0;
}
#endif

/*fixme:support store multiple times */
s32 store_write_reserved_mem(struct md_store_desc *store_desc, u8 *buf, loff_t length)
{
	u64 time, src_pa = (u64)buf;
	u64 dest_pa = store_desc->reserved_mem.pa;

	if (length > store_desc->reserved_mem.size) {
		printf("length %lld greater than reserved_mem size %lld\n", length, store_desc->reserved_mem.size);
		return -1;
	}
	/*check overlap of source range and dest range*/
	if ((src_pa > dest_pa && src_pa < dest_pa + length) \
		|| (src_pa + length > dest_pa && src_pa + length < dest_pa + length)) {
		printf("source range and dest range overlap\n");
		return -1;
	}
	time = get_timer(0);
	memcpy((void *)dest_pa, (void *)src_pa, length);
	flush_cache(dest_pa, length);
	time = get_timer(time);
	printf("minidump %llu bytes written in %llu ms at memory addr 0x%llx\n", length, time, dest_pa);

	return 0;
}

/*fixme:support store multiple times */
s32 store_write_mmc_part(struct md_store_desc *store_desc, u8 *buf, loff_t length)
{
	s32 ret;
	u64 time, blk_start, blk_cnt;
	char cmd[128];
	char dev_part_str[32];
	char part_name[32] = {0};
	struct blk_desc *dev_desc;
	struct disk_partition part_info;
	char *ifname = NULL;

	ifname = env_get("bootintf");
	if (!ifname) {
		pr_err("minidump device not found\n");
		return -ENODEV;
	}
	blk_start = env_get_hex("minidump_start_blk", 0);
	if (blk_start == 0) {
		strncpy(part_name, store_desc->mmc_part.name, sizeof(part_name) - 1);
		/*
		 * getting the blk_start via part_get_info_by_dev_and_name_or_num
		 * function takes 12ms, hardcode blk_start would save much time.
		 */
		snprintf(dev_part_str, sizeof(dev_part_str), "%s#%s", RAMDUMP_MMC_DEVICE_NUM, part_name);
		ret = part_get_info_by_dev_and_name_or_num(ifname, dev_part_str,
							&dev_desc, &part_info, true);
		if (ret < 0) {
			printf("get minidump part failed %d\n", ret);
			return -1;
		}
		blk_start = part_info.start;
	} else {
		dev_desc = blk_get_dev(ifname, 0);
		if (dev_desc == NULL) {
			printf("blk_get_dev %s 0 failed\n", ifname);
			return -1;
		}
	}
	blk_cnt = (length + dev_desc->blksz - 1) / dev_desc->blksz;
	snprintf(cmd, sizeof(cmd), "%s write 0x%llx 0x%llx 0x%llx", ifname, (u64)buf, blk_start, blk_cnt);
	printf("run_command:%s\n", cmd);
	time = get_timer(0);
	ret = run_command(cmd, 0);
	if (ret) {
		printf("%s write minidump failed\n", ifname);
		return 1;
	}
	time = get_timer(time);
	printf("minidump %llu bytes written in %llu ms at mmc blk 0x%llx\n", length, time, blk_start);

	return 0;
}

s32 store_flush(void)
{
	s32 ret;

	/*write buffer length before flushing out*/
	store.header->buf_len = store.buf_offset;

#if defined(DEBUG)
	store_write_fs(store.buf, store.buf_offset, "minidump");
#endif
	if (store.store_desc->temp_store_type == TS_RESERVED_MEM) {
		ret = store_write_reserved_mem(store.store_desc, store.buf, store.buf_offset);
	} else if (store.store_desc->temp_store_type == TS_MMC_PART) {
		ret = store_write_mmc_part(store.store_desc, store.buf, store.buf_offset);
	} else {
		printf("temp store type invalid\n");
		return -1;
	}
	if (ret) {
		printf("store minidump.dat failed\n");
		return ret;
	}

	store.total_offset += store.buf_offset;
	store.header->buf_len = 0; /* clear the old buffer length */
	/*
	 * store_stuff function will update the store.header zone
	 * when new region stuffed,so we must flush the store.header
	 * every time.The latest minidump.dat file include the valid store.header.
	 */
	store.buf_offset = store.header->header_size; /*stuff store.header again */
#if defined(DEBUG)
	show_store();
#endif
	return 0;
}

s32 store_stuff(u32 region_type, u8 *buf, u32 len)
{
	struct md_store_region_header *rheader;
	u8 *pos;

	if (len == 0)
		return 0;
	/* stuff a new region ?*/
	if (store.curr_region_type != region_type) {
		if (store.region_cnt + 1 >= store.header->region_num) {
			printf("stuff too many regions!\n");
			return -1;
		}
		store.curr_region_type = region_type;
		store.region_cnt++;
		rheader = &store.header->region_header[store.region_cnt];
		rheader->region_type = region_type;
		rheader->offset = store.total_offset + store.buf_offset;
		rheader->len = len;
	} else { /* continue to stuff lastest region*/
		rheader = &store.header->region_header[store.region_cnt];
		rheader->len += len;
	}
	if (store.buf_offset + len > store.buf_size) {
		store_flush();
	}
	pos = store.buf + store.buf_offset;
	memcpy(pos, buf, len);
	store.buf_offset += len;
#if defined(DEBUG)
	show_store();
#endif
	return 0;
}

s32 store_stuff_dummy_dat(u32 region_type, u32 len)
{
	const u8 dummy = 0x5a;
	u8 *buf;

	if (len <= 0) {
		printf("malloc dummy buf invalid size:%d!\n", len);
		return -1;
	}
	buf = (u8*)malloc(len);
	if (!buf) {
		printf("malloc dummy buf failed, size:%d!\n", len);
		return -ENOMEM;
	}
	memset(buf, dummy, len);
	store_stuff(region_type, buf, len);
	free(buf);

	return 0;
}

s32 store_stuff_kern_mem(u32 region_type, u64 va, u32 len)
{
	enum iter_state state;
	u64 out_pa = 0;
	u32 out_len = 0;

	if (len == 0)
		return 0;

	do {
		debug("%s: va:0x%llx len:0x%x\n", __FUNCTION__, va, len);
		state = iterate_kern_mem(&va, &len, &out_pa, &out_len);
		if (state == ITER_NEXT) {
			debug("%s: out_pa:0x%llx out_len:0x%x\n", __FUNCTION__, out_pa, out_len);
			store_stuff(region_type , (u8*)out_pa, out_len);
		} else if (state == ITER_DONE) {
			return 0;
		} else if (state == ITER_ERROR) {
			store_stuff_dummy_dat(region_type, len);
			return -1;
		}
	} while (state == ITER_NEXT);

	return -1;
}

struct store_prb_header {
	u32 prb_offset; /* offset in current region */
	u32 prb_sz;

	u32 descs_offset; /* offset in current region */
	u32 descs_sz;

	u32 infos_offset;
	u32 infos_sz;

	u32 data_offset;
	u32 data_sz;
};

s32 handle_log_buf(struct md_ss_region *regions)
{
	struct desc_printk_rb *dprb;
	struct store_prb_header sprb_hdr;

	if (regions->md_valid != MD_REGION_VALID)
		return 0;

	dprb = (struct desc_printk_rb *)regions->desc_phys_addr;

	sprb_hdr.prb_offset = 0;
	sprb_hdr.prb_sz = dprb->prb_sz;

	sprb_hdr.descs_offset = sprb_hdr.prb_sz;
	sprb_hdr.descs_sz = dprb->descs_sz;

	sprb_hdr.infos_offset = sprb_hdr.descs_offset + sprb_hdr.descs_sz;
	sprb_hdr.infos_sz = dprb->infos_sz;

	sprb_hdr.data_offset = sprb_hdr.infos_offset + sprb_hdr.infos_sz;
	sprb_hdr.data_sz = dprb->data_sz;

	store_stuff(regions->region_type, (u8*)&sprb_hdr, sizeof(sprb_hdr));

	store_stuff(regions->region_type, (u8*)dprb->prb_pa, dprb->prb_sz);
	store_stuff(regions->region_type, (u8*)dprb->descs_pa, dprb->descs_sz);
	store_stuff(regions->region_type, (u8*)dprb->infos_pa, dprb->infos_sz);
	store_stuff(regions->region_type, (u8*)dprb->data_pa, dprb->data_sz);

	return 0;
}

struct store_common_info_header {
	u64 pcpu_base_offset;
	u64 pcpu_offset;
	u32 nr_cpu_ids;
	char banner[256];
};

s32 handle_common_info(struct md_ss_region *regions)
{
	struct store_common_info_header scihdr;
#if defined(DEBUG)
	char buf[64];
	s32 ret;
#endif

	if (regions->md_valid != MD_REGION_VALID)
		return 0;
	kern.comm.desc = (struct desc_common *)regions->desc_phys_addr;
	kern.comm.line_map_end = LINE_MAP_END(kern.comm.desc->va_bits);
	kern.comm.kern_vbase = KERN_VIRT_BASE(kern.comm.desc->va_bits);
	kern.comm.page_size = PAGESIZE(kern.comm.desc->page_shift);
	kern.comm.page_mask = ~((u64)kern.comm.page_size - 1);
	kern.comm.thread_size = THREAD_SIZE(kern.comm.desc->thread_shift);
	debug("kern.comm.page_size: %d kern.comm.page_mask:0x%llx\n", kern.comm.page_size, kern.comm.page_mask);
	debug("kern.comm.desc->thread_shift: %d kern.comm.thread_size:0x%x\n", \
			kern.comm.desc->thread_shift, kern.comm.thread_size);
	debug("nr_cpu_ids:%d\n", kern.comm.desc->nr_cpu_ids);
	debug("pcpu_base_offset: 0x%llx\n", kern.comm.desc->pcpu_base_offset);
	debug("pcpu_offset: 0x%llx\n", kern.comm.desc->pcpu_offset);
	debug("pgd_paddr: 0x%llx\n", kern.comm.desc->pgd_paddr);
	debug("va_bits:%d\n", kern.comm.desc->va_bits);
	debug("kimage_text:0x%llx kimage_end:0x%llx\n", kern.comm.desc->kimage_text, kern.comm.desc->kimage_end);

	scihdr.nr_cpu_ids = kern.comm.desc->nr_cpu_ids;
	scihdr.pcpu_base_offset = kern.comm.desc->pcpu_base_offset;
	scihdr.pcpu_offset = kern.comm.desc->pcpu_offset;
	strncpy(scihdr.banner, (const char *)kern.comm.desc->banner_pa, sizeof(scihdr.banner));
	store_stuff(regions->region_type, (u8*)&scihdr, sizeof(scihdr));

#if defined(DEBUG)
	if (sizeof(buf) < sizeof(VMALLOC_TEST_STR)) {
		printf("temp buf too small!\n");
		return -1;
	}
	ret = md_read_mem(kern.comm.desc->vmalloc_test_va, KVADDR, (u8*)buf, sizeof(VMALLOC_TEST_STR));
	if (ret) {
		printf("%s:%d md_read_mem failed!\n", __FUNCTION__, __LINE__);
		return -1;
	}
	if (strcmp(buf, VMALLOC_TEST_STR)) {
		printf("vmalloc memory reading test failed!\n");
		return -1;
	}
	printf("vmalloc test ok:%s\n", buf);
#endif

	return 0;
}

#define TASK_COMM_LEN	16
void show_task_struct_comm(u64 task_struct_vaddr)
{
	s32 ret;
	char comm[TASK_COMM_LEN];

	if (kern.task.desc == NULL)
		return;
	ret = md_read_mem(task_struct_vaddr + kern.task.desc->task_struct__comm, KVADDR, (u8*)comm, sizeof(comm));
	if (ret) {
		printf("%s:%d md_read_mem failed!\n", __FUNCTION__, __LINE__);
		return;
	}
	printf("task_struct_vaddr:0x%llx comm:%s\n", task_struct_vaddr, comm);
}

struct xarray_ops {
	void (*entry)(u64 node, u64 slot, u64 index, void *private);
	void *private;
};

#define XARRAY_TAG_MASK		(3UL)
#define XARRAY_TAG_INTERNAL	(2UL)
#define UNINITIALIZED 		((u64)(-1))
static u64 XA_CHUNK_SHIFT = UNINITIALIZED;
static u64 XA_CHUNK_SIZE = UNINITIALIZED;
static u64 XA_CHUNK_MASK = UNINITIALIZED;

static void do_xarray_iter(u64 node, u32 height, u64 index, struct xarray_ops *ops)
{
	s32 off, ret;

	if (kern.task.desc == NULL)
		return;
	for (off = 0; off < XA_CHUNK_SIZE; off++) {
		u64 slot;
		u64 shift = (height - 1) * XA_CHUNK_SHIFT;
		ret = md_read_mem(node + kern.task.desc->xa_node__slots + sizeof(u64) * off, KVADDR, (u8*)&slot, sizeof(slot));
		if (ret) {
			printf("do_xarray_iter md_read_mem failed!\n");
			return;
		}
		if (!slot)
			continue;
		if ((slot & XARRAY_TAG_MASK) == XARRAY_TAG_INTERNAL)
			slot &= ~XARRAY_TAG_INTERNAL;

		if (height == 1) {
			ops->entry(node, slot, index | off, ops->private);
		} else {
			u64 child_index = index | (off << shift);
			do_xarray_iter(slot, height - 1, child_index, ops);
		}
	}
}

s32 do_xarray_traverse(u64 ptr, s32 is_root, struct xarray_ops *ops)
{
	u64 node_p;
	u32 nlen, height, is_internal;
	u8 shift;
	s32 ret;

	if (kern.task.desc == NULL)
		return -1;

	if (XA_CHUNK_SHIFT == UNINITIALIZED) {
		nlen = kern.task.desc->xa_node__slots_sz;
		nlen /= sizeof(void *);
		XA_CHUNK_SHIFT = fls_long(nlen) - 1;
		//coverity[large_shift:SUPPRESS]
		XA_CHUNK_SIZE = 1ULL << XA_CHUNK_SHIFT;
		XA_CHUNK_MASK = XA_CHUNK_SIZE - 1;
	}
	height = 0;
	if (!is_root) {
		node_p = ptr;
		if ((node_p & XARRAY_TAG_MASK) == XARRAY_TAG_INTERNAL)
			node_p &= ~XARRAY_TAG_MASK;
		ret = md_read_mem(node_p + kern.task.desc->xa_node__shift, KVADDR, (u8*)&shift, sizeof(shift));
		if (ret) {
			printf("%s:%d md read mem err!\n", __FUNCTION__, __LINE__);
			return -1;
		}
		height = (shift / XA_CHUNK_SHIFT) + 1;
	} else {
		ret = md_read_mem(ptr + kern.task.desc->xarray__xa_head, KVADDR, (u8*)&node_p, sizeof(node_p));
		if (ret) {
			printf("%s:%d md read mem err!\n", __FUNCTION__, __LINE__);
			return -1;
		}
		is_internal = ((node_p & XARRAY_TAG_MASK) == XARRAY_TAG_INTERNAL);
		if (node_p & XARRAY_TAG_MASK) {
			node_p &= ~XARRAY_TAG_MASK;
		}
		if (is_internal) {
			ret = md_read_mem(node_p + kern.task.desc->xa_node__shift, KVADDR, (u8*)&shift, sizeof(shift));
			if (ret) {
				printf("%s:%d md read mem err!\n", __FUNCTION__, __LINE__);
				return -1;
			}
			height = (shift / XA_CHUNK_SHIFT) + 1;
		}
	}
	if (height == 0)
		ops->entry(node_p, node_p, 0, ops->private);
	else
		do_xarray_iter(node_p, height, 0, ops);

	return 0;
}

/* "struct pid" to "struct task_struct" */
inline s32 pid2task_struct(u64 pid_vaddr, u64 *task_struct_va)
{
	u64 hlist_head_tasks;
	s32 ret;

	if (kern.task.desc == NULL)
		return -1;
	ret = md_read_mem(pid_vaddr + kern.task.desc->pid__tasks, KVADDR, (u8*)&hlist_head_tasks, sizeof(hlist_head_tasks));
	if (ret) {
		printf("%s:%d md read mem err!\n", __FUNCTION__, __LINE__);
		return -1;
	}
	if (!hlist_head_tasks) {	/*no task_sturct bind to the pid*/
		return -2;
	}
	*task_struct_va = hlist_head_tasks - kern.task.desc->task_struct__pid_links;
	return 0;
}

struct vaddr_array_param {
	u64 *tasks_va_array;
	s32 cnt;
};

static void xarray_count_task(u64 node, u64 slot, u64 index, void *private)
{
	u64 task_struct_va;
	s32 *task_cnt;
	s32 ret;

	ret = pid2task_struct(slot, &task_struct_va);
	if (!ret) {
		task_cnt = (s32 *)private;
		(*task_cnt)++;
	}
}

static void xarray_copy_task_vaddr(u64 node, u64 slot, u64 index, void *private)
{
	s32 ret;
	u64 task_struct_va;
	struct vaddr_array_param *param = (struct vaddr_array_param *)private;

	ret = pid2task_struct(slot, &task_struct_va);
	if (!ret) {
		param->tasks_va_array[param->cnt++] = task_struct_va;
	}
}

static void __maybe_unused xarray_show_task_comm(u64 node, u64 slot, u64 index, void *private)
{
	u64 task_struct_va;
	s32 ret;
	ret = pid2task_struct(slot, &task_struct_va);
	if (!ret) {
		show_task_struct_comm(task_struct_va);
	}
}

static int parse_task_struct_info(struct desc_task *dtask)
{
	/*must clear root_task_num value */
	s32 i, ret, array_size, total_task_num, root_task_num = 0;
	u64 rq_pa_base, rq_pa, task_va, *tasks_va_array;
	s32 nr_cpu_ids = kern.comm.desc->nr_cpu_ids;
	u64 pcpu_offset = kern.comm.desc->pcpu_offset;
	struct xarray_ops ops;
	struct vaddr_array_param param;

	kern.task.desc = dtask;
	kern.task.current_va_array = malloc(sizeof(u64) * nr_cpu_ids);
	if (kern.task.current_va_array == NULL) {
		printf("%s %d malloc failed!\n", __FUNCTION__, __LINE__);
		return -1;
	}
	memset(kern.task.current_va_array, 0, sizeof(u64) * nr_cpu_ids);
	kern.task.idle_va_array = malloc(sizeof(u64) * nr_cpu_ids);
	if (kern.task.idle_va_array == NULL) {
		printf("%s %d malloc failed!\n", __FUNCTION__, __LINE__);
		return -1;
	}
	memset(kern.task.idle_va_array, 0, sizeof(u64) * nr_cpu_ids);

	rq_pa_base = dtask->rq_pa;
	for (i = 0; i < nr_cpu_ids; i++) {
		rq_pa = rq_pa_base + i * pcpu_offset;
		ret = md_read_mem(rq_pa + dtask->rq__curr, PHYSADDR, (u8*)&task_va, sizeof(task_va));
		if (ret) {
			printf("%s:%d md_read_mem failed!\n", __FUNCTION__, __LINE__);
			return ret;
		}
		kern.task.current_va_array[i] =  task_va;

		ret = md_read_mem(rq_pa + dtask->rq__idle, PHYSADDR, (u8*)&task_va, sizeof(task_va));
		if (ret) {
			printf("%s:%d md_read_mem failed!\n", __FUNCTION__, __LINE__);
			return ret;
		}
		kern.task.idle_va_array[i] =  task_va;
	}
	kern.task.xarray_va = dtask->root_va;
#if defined(DEBUG)
	ops.entry = xarray_show_task_comm;
	ops.private = NULL;
	do_xarray_traverse(kern.task.xarray_va, 1, &ops);
#endif
	ops.private = &root_task_num;
	ops.entry = xarray_count_task;
	ret = do_xarray_traverse(kern.task.xarray_va, 1, &ops);
	if (ret) {
		printf("traverse task xarray failed!\n");
		return ret;
	}
	debug("%s: root_task_num:%d\n", __FUNCTION__, root_task_num);
	/* every rq has an idle task which not in xarray*/
	kern.task.task_num = total_task_num = root_task_num + nr_cpu_ids;

	/*init task vaddr arrray*/
	array_size = sizeof(u64) * total_task_num;
	tasks_va_array = (u64*)malloc(array_size);
	if (!tasks_va_array) {
		printf("malloc tasks_va_array failed!\n");
		return -1;
	}
	memset(tasks_va_array, 0, array_size);

	param.tasks_va_array = tasks_va_array;
	param.cnt = 0;	/*must clear param.cnt */
	ops.private = &param;
	ops.entry = xarray_copy_task_vaddr;
	ret = do_xarray_traverse(kern.task.xarray_va, 1, &ops);
	if (ret) {
		printf("traverse task xarray failed!\n");
		return ret;
	}
	/* append idle tasks vaddr to tasks_va_array*/
	for (i = 0; i < nr_cpu_ids; i++) {
		tasks_va_array[root_task_num + i] = kern.task.idle_va_array[i];
	}
	kern.task.tasks_va_array = tasks_va_array;
	kern.task.tasks_va_array_sz = array_size;

	return 0;
}

struct store_task_header {
	u32 task_vaddr_offset; /* offset in current region */
	u32 task_vaddr_sz;
	u32 task_vaddr_num;

	u32 task_struct_offset; /* offset in current region */
	u32 task_struct_sz;
	u32 task_struct_num;

	u32 rq_offset; /* offset in current region */
	u32 rq_sz;
	u32 rq_num;
};

static int store_task(u32 region_type)
{
	struct md_task *task = &kern.task;
	struct desc_task *desc = task->desc;
	struct store_task_header thdr;
	s32 ret, i, nr_cpu_ids;
	u64 pa, pcpu_offset;

	if (desc == NULL)
		return -1;
	if (kern.comm.desc == NULL)
		return -1;
	nr_cpu_ids = kern.comm.desc->nr_cpu_ids;
	pcpu_offset = kern.comm.desc->pcpu_offset;

	/*init and stuff task header thdr*/
	thdr.task_vaddr_offset = 0;
	thdr.task_vaddr_sz = sizeof(u64);
	thdr.task_vaddr_num = task->task_num;

	thdr.task_struct_offset = thdr.task_vaddr_sz * thdr.task_vaddr_num;
	thdr.task_struct_sz = desc->task_struct_sz;
	thdr.task_struct_num = task->task_num;

	thdr.rq_offset = thdr.task_struct_offset + thdr.task_struct_sz + thdr.task_struct_num;
	thdr.rq_sz = desc->rq_sz;
	thdr.rq_num = nr_cpu_ids;
	store_stuff(region_type, (u8*)&thdr, sizeof(thdr));

	/*stuff tasks vaddr array*/
	store_stuff(region_type, (u8*)task->tasks_va_array, task->tasks_va_array_sz);

	/* stuff task_struct */
	for (i = 0; i < task->task_num; i++) {
		ret = kern_vtop(task->tasks_va_array[i], &pa);
		if (ret == 0) {
			store_stuff(region_type, (u8*)pa, desc->task_struct_sz);
		} else {
			show_task_struct_comm(task->tasks_va_array[i]);
			printf("%s:%d task:0x%llx kern_vtop failed\n", __FUNCTION__, __LINE__, task->tasks_va_array[i]);
			store_stuff_dummy_dat(region_type, desc->task_struct_sz);
		}
	}

	/* stuff struct rq content */
	for (i = 0; i < nr_cpu_ids; i++) {
		pa = desc->rq_pa + i * pcpu_offset;
		store_stuff(region_type, (u8*)pa, desc->rq_sz);
	}

	return 0;
}

s32 handle_task(struct md_ss_region *regions)
{
	int ret;

	if (regions->md_valid != MD_REGION_VALID)
		return 0;
	ret = parse_task_struct_info((struct desc_task *)regions->desc_phys_addr);
	if (ret) {
		printf("parse task_struct info failed!\n");
		return -1;
	}
	ret = store_task(regions->region_type);

	return ret;
}

struct store_kern_stack_header {
	u32 kern_stack_sz_offset;	/* offset in current region */
	u32 kern_stack_sz_sz;
	u32 kern_stack_sz_num;

	u32 kern_stack_data_offset;	/* offset in current region */
	u32 kern_stack_data_sz;
	u32 kern_stack_data_num;
};

inline bool is_current_task(u64 task_va)
{
	s32 i;

	if (kern.comm.desc == NULL) {
		printf("kern.comm.desc is NULL!\n");
		return false;
	}
	for (i = 0; i < kern.comm.desc->nr_cpu_ids; i++) {
		if (task_va == kern.task.current_va_array[i])
			return true;
	}
	return false;
}


s32 handle_task_kern_stack(struct md_ss_region *regions)
{
	s32 i, bufsz, ret = 0;
	u64 stack_va_base, *sp_va_array;
	struct store_kern_stack_header kshdr;
	struct desc_task *dtask = kern.task.desc;
	u64 *tasks_va_array = kern.task.tasks_va_array;
	u32 *sz_array, stack_usefull_size, size_sum = 0;
	u32 task_num = kern.task.task_num;
	u32 sp_offset = dtask->task_struct__cpu_context + dtask->cpu_context__sp;

	if (regions->md_valid != MD_REGION_VALID)
		return 0;
	if (!tasks_va_array)
		return -1;

	/*init size_array and calc totoal stack data size */
	bufsz = sizeof(u32) * task_num;
	sz_array = (u32*)malloc(bufsz);
	sp_va_array = (u64*)malloc(sizeof(u64) * task_num);

	for (i = 0; i < task_num; i++) {
		//show_task_struct_comm(tasks_va_array[i]);
		ret = md_read_mem(tasks_va_array[i] + dtask->task_struct__stack, KVADDR, (u8*)&stack_va_base, sizeof(stack_va_base));
		if (ret != 0) {
			sp_va_array[i] = 0;
			sz_array[i] = 0;
			continue;
		}
		ret = md_read_mem(tasks_va_array[i] + sp_offset, KVADDR, (u8*)&sp_va_array[i], sizeof(u64));
		if (ret != 0) {
			sp_va_array[i] = 0;
			sz_array[i] = 0;
			continue;
		}

		stack_usefull_size = stack_va_base + kern.comm.thread_size - sp_va_array[i];

		if (is_current_task(tasks_va_array[i])) {
			/*the context of current task is not in cpu_context, store full stack */
			debug("%s: task:0x%llx is current task\n", __FUNCTION__, tasks_va_array[i]);
			sz_array[i] = kern.comm.thread_size;
			sp_va_array[i] = stack_va_base;
		} else if (stack_usefull_size <= kern.comm.thread_size) {
			/*store usefull stack data from sp to stack_va_base+kern.comm.thread_size*/
			sz_array[i] = stack_usefull_size;
		} else {
			printf("task:0x%llx stack_usefull_size larger than THREAD_SIZE!\n", tasks_va_array[i]);
			sz_array[i] = 0;
		}
		size_sum += sz_array[i];
	}

	/* init and stuff header */
	memset(&kshdr, 0, sizeof(kshdr));
	kshdr.kern_stack_sz_offset = 0;
	kshdr.kern_stack_sz_sz = sizeof(u32);
	kshdr.kern_stack_sz_num = task_num;
	kshdr.kern_stack_data_offset = bufsz;
	kshdr.kern_stack_data_sz = size_sum;	/*all the task stack data total size*/
	kshdr.kern_stack_data_num = 1;	/* all the task stack data as one element*/
	store_stuff(regions->region_type , (u8*)&kshdr, sizeof(kshdr));

	/* stuff size array */
	store_stuff(regions->region_type , (u8*)sz_array, bufsz);

	/* stuff stack useful data */
	for (i = 0; i < task_num; i++) {
#if defined(DEBUG)
		show_task_struct_comm(tasks_va_array[i]);
#endif
		/* kernel stack allocated by vmalloc and non-continuous */
		store_stuff_kern_mem(regions->region_type , sp_va_array[i], sz_array[i]);
	}
	free(sz_array);
	free(sp_va_array);

	return ret;
}

struct store_irq_stack_header {
	u32 irq_stack_va_offset;	/* offset in current region */
	u32 irq_stack_va_sz;
	u32 irq_stack_va_num;

	u32 irq_stack_data_offset;	/* offset in current region */
	u32 irq_stack_data_sz;
	u32 irq_stack_data_num;
};

s32 handle_irq_stack(struct md_ss_region *regions)
{
	s32 i, ret = 0, nr_cpu_ids, pcpu_offset;
	struct store_irq_stack_header ishdr;
	u64 *stack_var_pa;
	u32 stack_sz;
	u64 *stack_va_array;
	u32 stack_va_array_sz;

	if (regions->md_valid != MD_REGION_VALID)
		return 0;
	kern.irq_stack.desc = (struct desc_irq_stack *)regions->desc_phys_addr;
	stack_sz = kern.irq_stack.desc->stack_sz;
	if (kern.comm.desc == NULL)
		return -1;
	nr_cpu_ids = kern.comm.desc->nr_cpu_ids;
	pcpu_offset = kern.comm.desc->pcpu_offset;
	stack_va_array_sz = sizeof(u64) * nr_cpu_ids;
	stack_va_array = malloc(stack_va_array_sz);
	if (stack_va_array == NULL) {
		printf("malloc failed!\n");
		return -ENOMEM;
	}

	/* parse irq stack info */
	for (i = 0; i < nr_cpu_ids; i++) {
		stack_var_pa = (u64*)(kern.irq_stack.desc->stack_var_pa + i * pcpu_offset);
		stack_va_array[i] = *stack_var_pa;
		debug("stack_va_array[%d]:0x%llx\n", i, stack_va_array[i]);
	}

	/* store irq stack data*/
	ishdr.irq_stack_va_offset = 0;
	ishdr.irq_stack_va_sz = sizeof(u64);
	ishdr.irq_stack_va_num = nr_cpu_ids;
	ishdr.irq_stack_data_offset = ishdr.irq_stack_va_sz * ishdr.irq_stack_va_num;
	ishdr.irq_stack_data_sz = stack_sz;
	ishdr.irq_stack_data_num = nr_cpu_ids;
	store_stuff(regions->region_type , (u8*)&ishdr, sizeof(ishdr));
	store_stuff(regions->region_type , (u8*)stack_va_array, stack_va_array_sz);
	for (i = 0; i < nr_cpu_ids; i++) {
		/* irq stack allocated by vmalloc and non-continuous */
		store_stuff_kern_mem(regions->region_type , stack_va_array[i], stack_sz);
	}

	free(stack_va_array);

	return ret;
}

inline s32 count_valid_kvaddr(u64 *va_array, s32 num)
{
	s32 i, cnt = 0;
	for (i = 0; i < num; i++) {
		if (IS_KERN_VADDR(va_array[i]))
			cnt++;
	}
	return cnt;
}

s32 store_nearby_data(enum md_region_type type, u64 kvaddr, s32 span_left, u32 span_right)
{
	u8 *buf;
	u64 va;
	s32 ret, sz = span_left + span_right;

	buf = (u8*)malloc(sz);
	if (!buf)
		return -ENOMEM;
	va = kvaddr - span_left;
	debug("%s: nearby: start:0x%llx end:0x%llx\n", __FUNCTION__, va, va + sz);
	ret = md_read_mem(va, KVADDR, buf, sz);
	if (ret == 0) {
		store_stuff(type, buf, sz);
	} else {
		printf("%s:%d va:0x%llx md_read_mem failed!\n", __FUNCTION__, __LINE__, va);
		store_stuff_dummy_dat(type, sz);
	}
	free(buf);

	return sz;
}

struct nearby_desc {
	u32 offset;
	u32 span_left;
	u32 span_right;
	u64 kvaddr;
};

struct store_cpu_ctx_header {
	u32 cpu_ctx_offset; /* offset in current region */
	u32 cpu_ctx_sz;
	u32 cpu_ctx_num;

	u32 nearby_desc_offset; /* offset in current region */
	u32 nearby_desc_sz;
	u32 nearby_desc_num;

	u32 nearby_data_offset; /* offset in current region */
	u32 nearby_data_sz;
	u32 nearby_data_num;
};

#define CTX_REG_NUM			28
#define CTX_REG_OFFSET		2
#define CTX_WORD_NUM_PERCPU	71
#define CTX_SPAN_LEFT		512
#define CTX_SPAN_RIGHT		512


/* adjust the addr span to ensure the kernel virtual addr mapped */
s32 adjust_len(u64 kvaddr, u32 len_left, u32 len_right, u32 *adju_left, u32 *adju_right)
{
	u32 page_size = kern.comm.page_size;
	u32 cnt;
	u64 paddr;

	if (kern_vtop(kvaddr, &paddr)) {
		*adju_left = 0;
		*adju_right = 0;
		return 0;
	}
	*adju_right = len_right;
	cnt = page_size - OFFSET_IN_PAGE(kvaddr);
	while (cnt < len_right) {
		debug("%s:   check kvaddr:0x%llx\n", __FUNCTION__, kvaddr + cnt);
		/*check next page mapped*/
		if (kern_vtop(kvaddr + cnt, &paddr)) {
			debug("%s:   check kvaddr:0x%llx invalid!, current cnt:0x%x\n", __FUNCTION__, kvaddr + cnt, cnt);
			/*reach the end of mapped kvaddr*/
			*adju_right = cnt;
			break;
		}
		cnt += page_size;
	}
	debug("%s: kvaddr:0x%llx len_right:0x%x adju_right:0x%x\n", __FUNCTION__, kvaddr, len_right, *adju_right);

	*adju_left = len_left;
	cnt = OFFSET_IN_PAGE(kvaddr);
	while (cnt < len_left) {
		debug("%s:   check kvaddr:0x%llx\n", __FUNCTION__, kvaddr - cnt - page_size);
		/*check previous page mapped*/
		if (kern_vtop(kvaddr - cnt - page_size, &paddr)) {
			debug("%s:   check kvaddr:0x%llx invalid!, current cnt:0x%x\n", __FUNCTION__, kvaddr - cnt - page_size, cnt);
			/*reach the end of mapped kvaddr*/
			*adju_left = cnt;
			break;
		}
		cnt += page_size;
	}
	debug("%s: kvaddr:0x%llx len_left:0x%x adju_left:0x%x\n", __FUNCTION__, kvaddr, len_left, *adju_left);
	debug("%s: kvaddr:0x%llx star:0x%llx end:0x%llx\n", __FUNCTION__, kvaddr, kvaddr - *adju_left, kvaddr + *adju_right);
	return *adju_right + *adju_left;
}

s32 handle_cpu_context_j5(struct md_ss_region *regions)
{
	u64 regval, paddr;
	ulong *cpu_context_buf;
	s32 ctx_sz, reg, cpu, idx, ret = 0, cnt = 0, offset_sum = 0;
	s32 nr_cpu_ids = kern.comm.desc->nr_cpu_ids;
	struct nearby_desc *nbdesc_array;
	struct store_cpu_ctx_header cchdr;

	ret = get_cpu_context(&cpu_context_buf, &ctx_sz);
	if (ret < 0)
		return ret;
	cchdr.cpu_ctx_offset = 0;
	cchdr.cpu_ctx_sz = ctx_sz;
	cchdr.cpu_ctx_num = 1;

	/* init nearby_desc array */
	nbdesc_array = (struct nearby_desc*)malloc(sizeof(struct nearby_desc) * CTX_REG_NUM * nr_cpu_ids);
	if (!nbdesc_array) {
		return -ENOMEM;
	}
	for (cpu = 0; cpu < nr_cpu_ids; cpu++) {
		for (reg = 0; reg < CTX_REG_NUM; reg++) {
			regval = cpu_context_buf[CTX_WORD_NUM_PERCPU * cpu + CTX_REG_OFFSET + reg];
			debug("%s: cpu%d x%02d: 0x%016llx\n", __FUNCTION__, cpu, reg, regval);
			if (!IS_KERN_VADDR(regval) || kern_vtop(regval, &paddr)) {
				continue;
			}
			debug("%s: store regval: 0x%016llx\n", __FUNCTION__, regval);
			adjust_len(regval, CTX_SPAN_LEFT, CTX_SPAN_RIGHT, &nbdesc_array[cnt].span_left, &nbdesc_array[cnt].span_right);
			nbdesc_array[cnt].kvaddr = regval;
			nbdesc_array[cnt].offset = offset_sum;
			offset_sum += nbdesc_array[cnt].span_left + nbdesc_array[cnt].span_right;
			cnt++;
		}
	}

	cchdr.nearby_desc_offset = ctx_sz;
	cchdr.nearby_desc_sz = sizeof(struct nearby_desc);
	cchdr.nearby_desc_num = cnt;

	cchdr.nearby_data_offset = cchdr.nearby_desc_offset + cchdr.nearby_desc_sz * cchdr.nearby_desc_num;
	cchdr.nearby_data_sz = offset_sum;
	cchdr.nearby_data_num = 1;
	store_stuff(regions->region_type, (u8*)&cchdr, sizeof(cchdr));

	/* stuff cpu context data */
	store_stuff(regions->region_type, (u8*)cpu_context_buf, ctx_sz);

	/* stuff nearby_desc array */
	store_stuff(regions->region_type, (u8*)nbdesc_array, cchdr.nearby_desc_sz * cchdr.nearby_desc_num);

	/* stuff the nearby data */
	for (idx = 0; idx < cnt; idx++) {
		store_nearby_data(regions->region_type, nbdesc_array[idx].kvaddr, nbdesc_array[idx].span_left, \
			nbdesc_array[idx].span_right);
	}

	free(nbdesc_array);

	return ret;
}

struct list_ops {
	s32 (*entry)(u8 *struct_buf, s32 struct_sz, void *private);
	void *private;
};

s32 list_head_traverse(u64 list_head_va, s32 list_offset_in_struct, s32 struct_sz, struct list_ops *ops)
{
	u8 *struct_buf;
	s32 ret = 0, list__next;
	u64 list_va = 0, struct_va;

	if (struct_sz == 0 || ops == NULL || ops->entry == NULL) {
		printf("%s struct_sz is 0 or ops invalid!\n", __FUNCTION__);
		return -1;
	}
	if (kern.comm.desc == NULL) {
		printf("%s kern.comm.desc is NULL\n", __FUNCTION__);
		return -1;
	}
	list__next = kern.comm.desc->list__next;
	struct_buf = malloc(struct_sz);
	if (!struct_buf) {
		printf("malloc failed!\n");
		return -ENOMEM;
	}
	memset(struct_buf, 0, struct_sz);
	ret = md_read_mem(list_head_va + list__next, KVADDR, (u8*)&list_va, sizeof(u64));
	if (ret) {
		printf("%s:%d va:0x%llx md_read_mem failed!\n", __FUNCTION__, __LINE__, list_head_va + list__next);
		goto free;
	}
	while ((void*)list_va != NULL && list_va != list_head_va) {
		struct_va = list_va - list_offset_in_struct;
		debug("list_va:0x%llx struct_va:0x%llx\n", list_va, struct_va);
		ret = md_read_mem(struct_va, KVADDR, struct_buf, struct_sz);
		if (ret) {
			printf("%s:%d struct_va:0x%llx md_read_mem failed!\n", __FUNCTION__, __LINE__, struct_va);
			goto free;
		}
		ret = ops->entry(struct_buf, struct_sz, ops->private);
		if (ret) {
			printf("%s ops->entry failed!\n", __FUNCTION__);
			goto free;
		}
		list_va = *(u64*)(struct_buf + list_offset_in_struct + list__next);
		debug("list_va:0x%llx\n", list_va);
	}

free:
	free(struct_buf);

	return ret;
}

#define MODULE_NAME_LEN 56

struct module_param {
	struct desc_modules *dmodules;
	s32 module_info_sz;
	s32 module__name;
	u8 *module_info_buf;
	s32 cnt;
};

struct module_info {
	char name[MODULE_NAME_LEN];
	u64 strtab_va;
	u64 strtab_sz;

	u64 symtab_va;
	u64 symtab_num;

	u64 typetab_va;
};

struct store_module_info {
	char name[MODULE_NAME_LEN];

	u64 mod_dat_offset;
	u64 mod_dat_sz;

	u64 strtab_offset;
	u64 strtab_sz;

	u64 symtab_offset;
	u64 sym_sz;
	u64 symtab_num;
	u64 symtab_sz;
};

struct store_modules_header {
	u32 module_info_offset; /* offset in current region */
	u32 module_info_sz;
	u32 module_info_num;

	u32 module_dat_offset; /* offset in current region */
	u32 module_dat_sz;
	u32 module_dat_num;
};

int count_ko_num(u8 *struct_buf, s32 struct_sz, void *private)
{
	struct module_param *param = (struct module_param *)private;
	param->cnt++;

	return 0;
}

int get_module_info(u8 *struct_buf, s32 struct_sz, void *private)
{
	struct module_param *param = (struct module_param *)private;
	struct desc_modules *dmodules = param->dmodules;
	struct module_info *info;
	u64 kallsyms_va;
	int ret = 0;

	info = (struct module_info *)(param->module_info_buf + param->module_info_sz * param->cnt);
	debug("module name: %s\n", struct_buf + dmodules->module__name);
	strncpy(info->name, (char*)(struct_buf + dmodules->module__name), sizeof(info->name));

	kallsyms_va = *(u64*)(struct_buf + dmodules->module__kallsyms);

	ret = md_read_mem(kallsyms_va + dmodules->mod_kallsyms__symtab, KVADDR, (u8*)&info->symtab_va, \
						sizeof(info->symtab_va));
	ret |= md_read_mem(kallsyms_va + dmodules->mod_kallsyms__num_symtab, KVADDR, (u8*)&info->symtab_num, \
						sizeof(info->symtab_num));
	ret |= md_read_mem(kallsyms_va + dmodules->mod_kallsyms__strtab, KVADDR, (u8*)&info->strtab_va, \
						sizeof(info->strtab_va));
	ret |= md_read_mem(kallsyms_va + dmodules->mod_kallsyms__typetab, KVADDR, (u8*)&info->typetab_va, \
						sizeof(info->typetab_va));
	if (ret) {
		printf("%s:%d md read mem err!\n", __FUNCTION__, __LINE__);
		return -1;
	}
	info->strtab_sz = info->typetab_va - info->strtab_va;
	param->cnt++;

	return 0;
}

s32 handle_modules(struct md_ss_region *regions)
{
	u64 list_head;
	s32 module__list, module_sz, ret = 0;
	s32 ko_cnt, module_info_sz, module_info_buf_sz, sinfo_sz, sinfo_buf_sz, symtab_sz, buf_sz = 0;
	u8 *module_info_buf, *sinfo_buf, *buf;
	struct module_param param;
	struct list_ops ops;
	struct store_modules_header mhdr;
	struct desc_modules *dmodules;
	struct module_info *info;
	struct store_module_info *sinfo;
	int i;
	u32 offset = 0;

	if (regions->md_valid != MD_REGION_VALID)
		return 0;

	kern.modules.desc = dmodules = (struct desc_modules *)regions->desc_phys_addr;

	debug("modules_vaddr:0x%llx module_sz:%d Elf64_Sym_sz:%d" \
		"module__name:0x%d module__list:0x%x module__kallsyms:%d mod_kallsyms__symtab:%d "
		"mod_kallsyms__num_symtab:%d mod_kallsyms__strtab:%d  \n", \
		(u64)dmodules->modules_vaddr, dmodules->module_sz, dmodules->Elf64_Sym_sz, dmodules->module__name, \
		dmodules->module__list, dmodules->module__kallsyms, dmodules->mod_kallsyms__symtab, \
		dmodules->mod_kallsyms__num_symtab, dmodules->mod_kallsyms__strtab);
	list_head = dmodules->modules_vaddr;
	module__list = dmodules->module__list;
	module_sz = dmodules->module_sz;

	param.cnt = 0;	/*must be 0*/
	ops.entry = count_ko_num;
	ops.private = &param;
	ret = list_head_traverse(list_head, module__list, module_sz, &ops);
	if (ret) {
		printf("%s %d list_head_traverse failed!\n", __FUNCTION__, __LINE__);
		return ret;
	}
	ko_cnt = param.cnt;
	debug("ko cnt:%d\n", ko_cnt);
	if (ko_cnt <= 0) {
		printf("ko_cnt:%d <= 0\n", ko_cnt);
		return 0;
	}

	module_info_sz = sizeof(struct module_info);
	module_info_buf_sz = module_info_sz * ko_cnt;
	module_info_buf = (u8 *)malloc(module_info_buf_sz);
	if (!module_info_buf) {
		printf("%s malloc failed!\n", __FUNCTION__);
		return -ENOMEM;
	}
	memset(module_info_buf, 0, module_info_buf_sz);

	param.cnt = 0;	/*must be 0*/
	param.module_info_buf = module_info_buf;
	param.module_info_sz = module_info_sz;
	param.dmodules =  dmodules;
	ops.entry = get_module_info;
	ops.private = &param;
	ret = list_head_traverse(list_head, module__list, module_sz, &ops);
	if (ret) {
		printf("%s %d list_head_traverse failed!\n", __FUNCTION__, __LINE__);
		goto free_info;
	}

	sinfo_sz = sizeof(struct store_module_info);
	sinfo_buf_sz = sinfo_sz * ko_cnt;
	sinfo_buf = (u8 *)malloc(sinfo_buf_sz);
	if (!sinfo_buf) {
		printf("%s malloc failed!\n", __FUNCTION__);
		ret = -ENOMEM;
		goto free_info;
	}
	memset(sinfo_buf, 0, sinfo_buf_sz);

	for (i = 0; i < ko_cnt; i++) {
		info = (struct module_info*)(module_info_buf + i * module_info_sz);
		sinfo = (struct store_module_info*)(sinfo_buf + i * sinfo_sz);
		strncpy(sinfo->name, info->name, sizeof(sinfo->name));

		sinfo->mod_dat_offset = offset;	/* offset in mod data region */
		symtab_sz = dmodules->Elf64_Sym_sz * info->symtab_num;
		sinfo->mod_dat_sz = info->strtab_sz + symtab_sz;

		sinfo->strtab_offset = offset;
		sinfo->strtab_sz = info->strtab_sz;

		offset += info->strtab_sz;

		sinfo->symtab_offset = offset;
		sinfo->sym_sz = dmodules->Elf64_Sym_sz;
		sinfo->symtab_num = info->symtab_num;
		sinfo->symtab_sz = symtab_sz;

		offset += symtab_sz;

		if (sinfo->strtab_sz > buf_sz)
			buf_sz = sinfo->strtab_sz;
		if (symtab_sz > buf_sz)
			buf_sz = symtab_sz;
	}
	mhdr.module_info_offset = 0;
	mhdr.module_info_sz = sinfo_sz;
	mhdr.module_info_num = ko_cnt;
	mhdr.module_dat_offset = sinfo_buf_sz;
	mhdr.module_dat_sz = offset;
	mhdr.module_dat_num = 1;
	store_stuff(regions->region_type, (u8*)&mhdr, sizeof(mhdr));
	store_stuff(regions->region_type, sinfo_buf, sinfo_buf_sz);

	buf = malloc(buf_sz);
	if (buf == NULL) {
		printf("%s malloc failed!\n", __FUNCTION__);
		ret = -ENOMEM;
		goto free_sinfo;
	}
	for (i = 0; i < ko_cnt; i++) {
		info = (struct module_info*)(module_info_buf + i * module_info_sz);
		sinfo = (struct store_module_info*)(sinfo_buf + i * sinfo_sz);
		memset(buf, 0, buf_sz);
		ret = md_read_mem(info->strtab_va, KVADDR, (u8*)buf, info->strtab_sz);
		if (ret == 0) {
			store_stuff(regions->region_type, buf, info->strtab_sz);
		} else {
			printf("%s:%d md read mem err!\n", __FUNCTION__, __LINE__);
			store_stuff_dummy_dat(regions->region_type, info->strtab_sz);
		}
		ret = md_read_mem(info->symtab_va, KVADDR, (u8*)buf, sinfo->symtab_sz);
		if (ret == 0) {
			store_stuff(regions->region_type, buf, sinfo->symtab_sz);
		} else {
			printf("%s:%d md read mem err!\n", __FUNCTION__, __LINE__);
			store_stuff_dummy_dat(regions->region_type, sinfo->symtab_sz);
		}
	}

	free(buf);
free_sinfo:
	free(sinfo_buf);
free_info:
	free(module_info_buf);

	return ret;
}

struct store_kmem_header {
	u32 contig_page_data_offset;
	u32 contig_page_data_sz;	/* offset in current region */
	u32 contig_page_data_num;

	u32 vm_node_stat_offset;	/* offset in current region */
	u32 vm_node_stat_sz;
	u32 vm_node_stat_num;

	u32 vm_zone_stat_offset;	/* offset in current region */
	u32 vm_zone_stat_sz;
	u32 vm_zone_stat_num;

	s64 _totalram_pages;
	u64 totalreserve_pages;
	u64 vmalloc_total;
	s64 nr_vmalloc_pages;
	u64 totalcma_pages;
	s64 num_poisoned_pages;
	u64 pcpu_nr_populated;
	s32 pcpu_nr_units;
};

s32 handle_kmem(struct md_ss_region *regions)
{
	struct store_kmem_header smhdr;
	struct desc_kmem *dkmem;
	u32 contig_page_data_sz;

	if (regions->md_valid != MD_REGION_VALID)
		return 0;
	kern.kmem.desc = dkmem = (struct desc_kmem *)regions->desc_phys_addr;
	contig_page_data_sz = dkmem->pglist_data_sz;
	smhdr.contig_page_data_offset = 0;
	smhdr.contig_page_data_sz = contig_page_data_sz;
	smhdr.contig_page_data_num = 1;
	smhdr.vm_node_stat_offset = smhdr.contig_page_data_sz * smhdr.contig_page_data_num;
	smhdr.vm_node_stat_sz = sizeof(s64);
	smhdr.vm_node_stat_num = dkmem->nr_vm_node_stat_items;
	smhdr.vm_zone_stat_offset = smhdr.vm_node_stat_offset + smhdr.vm_node_stat_sz * smhdr.vm_node_stat_num;
	smhdr.vm_zone_stat_sz = sizeof(s64);
	smhdr.vm_zone_stat_num = dkmem->nr_vm_zone_stat_items;
	smhdr._totalram_pages = *(s64*)(dkmem->_totalram_pages_pa);
	smhdr.totalreserve_pages = *(u64*)(dkmem->totalreserve_pages_pa);
	smhdr.vmalloc_total = dkmem->vmalloc_total;
	smhdr.nr_vmalloc_pages = *(s64*)(dkmem->nr_vmalloc_pages_pa);
	smhdr.totalcma_pages = *(u64*)(dkmem->totalcma_pages_pa);
	// smhdr.num_poisoned_pages = *(s64*)(dkmem->num_poisoned_pages_pa);
	smhdr.pcpu_nr_populated = *(u64*)(dkmem->pcpu_nr_populated_pa);
	smhdr.pcpu_nr_units = *(s32*)(dkmem->pcpu_nr_units_pa);

	store_stuff(regions->region_type , (u8*)&smhdr, sizeof(smhdr));
	store_stuff(regions->region_type , (u8*)dkmem->contig_page_data_pa, contig_page_data_sz);
	store_stuff(regions->region_type , (u8*)dkmem->vm_node_stat_pa, smhdr.vm_node_stat_sz * smhdr.vm_node_stat_num);
	store_stuff(regions->region_type , (u8*)dkmem->vm_zone_stat_pa, smhdr.vm_zone_stat_sz * smhdr.vm_zone_stat_num);

	return 0;
}

/*
 * kernel string maybe be in vmalloc memory,so read one by one.
 * function return the string lenth,exclude the '\0'.
 */
s32 __maybe_unused md_read_str(u64 addr, enum mem_type type, char *buf, u32 buf_sz)
{
	s32 ret, len = 0;
	u8 ch;

	if (buf_sz <= 0) {
		return -1;
	}
	memset(buf, 0, buf_sz);
	do {
		ret = md_read_mem(addr + len, KVADDR, &ch, sizeof(ch));
		if (ret) {
			printf("%s:%d md_read_mem failed!\n", __FUNCTION__, __LINE__);
			return -1;
		}
		buf[len] = ch;
		len++;
	} while (ch != '\0' && len < buf_sz - 1);

	return len;
}

/* read continuous string from kernel */
s32 md_read_cstr(u64 addr, enum mem_type type, char *buf, u32 buf_sz)
{
	s32 ret;
	u64 paddr;

	if (type != KVADDR && type != PHYSADDR)
		return -1;
	if (buf_sz <= 0) {
		return -1;
	}
	memset(buf, 0, buf_sz);
	if (type == KVADDR) {
		ret = kern_vtop(addr, &paddr);
		if (ret) {
			printf("%s:%d kern_vtop vaddr:0x%llx failed!\n", __FUNCTION__, __LINE__, addr);
			return -1;
		}
	} else if (type == PHYSADDR) {
		paddr = addr;
	}
	strncpy(buf, (char*)paddr, buf_sz - 1);

	return 0;
}


struct irq_info {
	u32 irq;
	char chip_name[32];
	char action_name[64];
	u32 stat[0];
};

struct irq_param {
	struct desc_irq *dirq;
	struct irq_info *info_buf;
	s32 buf_sz;
	s32 irq_cnt;
	u32 nr_cpu_ids;
	u64 pcpu_base_offset;
	u64 pcpu_offset;
	u32 region_type;
};

static void count_irq(u64 node, u64 slot, u64 index, void *private)
{
	struct irq_param *irq_p = private;
	irq_p->irq_cnt++;
}

static void store_irq_cont(u64 node, u64 slot, u64 index, void *private)
{
	struct irq_param *irq_p = private;
	struct desc_irq *dirq = irq_p->dirq;
	struct irq_info *irqinfo = irq_p->info_buf;
	u32 nr_cpu_ids = irq_p->nr_cpu_ids;
	u64 irq_desc_va, va, name_va;
	s32 i, ret;

	memset(irqinfo, 0, irq_p->buf_sz);
	irqinfo->irq = index;
	debug("irq:%d\n", irqinfo->irq);
	irq_desc_va = slot;
	/* read chip_name */
	ret = md_read_mem(irq_desc_va + dirq->irq_desc__chip, KVADDR, (u8*)&va, sizeof(va));
	if (ret) {
		printf("%s:%d md_read_mem failed!\n", __FUNCTION__, __LINE__);
		goto out;
	}
	if (!va) {
		debug("index:%lld,chip of irq_desc is NULL!\n", index);
		goto out;
	}
	ret = md_read_mem(va + dirq->irq_chip__name, KVADDR, (u8*)&name_va, sizeof(name_va));
	if (ret) {
		printf("%s:%d md_read_mem failed!\n", __FUNCTION__, __LINE__);
		goto out;
	}
	if (name_va) {
		ret = md_read_cstr(name_va, KVADDR, irqinfo->chip_name, sizeof(irqinfo->chip_name));
		if (ret < 0) {
			printf("%s:%d read str failed!\n", __FUNCTION__, __LINE__);
			goto out;
		}
		debug("chip name:%s \n", irqinfo->chip_name);
	}
	/* read action_name */
	ret = md_read_mem(irq_desc_va + dirq->irq_desc__action, KVADDR, (u8*)&va, sizeof(va));
	if (ret) {
		printf("%s:%d md_read_mem failed!\n", __FUNCTION__, __LINE__);
		goto out;
	}
	if (!va) {
		debug("index:%lld,action of irq_desc is NULL!\n", index);
		goto out;
	}
	ret = md_read_mem(va + dirq->irqaction__name, KVADDR, (u8*)&name_va, sizeof(name_va));
	if (ret) {
		printf("%s:%d md_read_mem failed!\n", __FUNCTION__, __LINE__);
		goto out;
	}
	if (name_va) {
		ret = md_read_cstr(name_va, KVADDR, irqinfo->action_name, sizeof(irqinfo->action_name));
		if (ret < 0) {
			printf("%s:%d md_read_mem_string failed!\n", __FUNCTION__, __LINE__);
			goto out;
		}
		debug("action name:%s \n", irqinfo->action_name);
	}
	/* read kstat_irqs */
	ret = md_read_mem(irq_desc_va + dirq->irq_desc__kstat_irqs, KVADDR, (u8*)&va, sizeof(va));
	if (ret) {
		printf("%s:%d md_read_mem failed!\n", __FUNCTION__, __LINE__);
		goto out;
	}
	va += irq_p->pcpu_base_offset;
	for (i = 0; i < nr_cpu_ids; i++) {
		ret = md_read_mem(va + irq_p->pcpu_offset * i, KVADDR, (u8*)&irqinfo->stat[i], sizeof(u32));
		if (ret) {
			printf("%s:%d md_read_mem failed!\n", __FUNCTION__, __LINE__);
			goto out;
		}
		debug("kstat_irqs[%d]:0x%x\n", i, irqinfo->stat[i]);
	}

out:
	store_stuff(irq_p->region_type, (u8*)irqinfo, irq_p->buf_sz);
}

struct store_irq_header {
	u32 irq_cont_offset; /* offset in current region */
	u32 irq_cont_sz;
	u32 irq_cont_num;
	u32 nr_cpu_ids;
};

s32 handle_irq(struct md_ss_region *regions)
{
	struct xarray_ops ops;
	struct desc_irq *dirq;
	struct irq_param irq_p;
	struct store_irq_header ihdr;
	struct irq_info *info_buf;
	s32 ret, irq_cnt;
	u64 irq_desc_tree_va;
	u32 nr_cpu_ids, irq_cont_sz;

	if (regions->md_valid != MD_REGION_VALID)
		return 0;
	if (kern.comm.desc == NULL)
		return -1;
	kern.irq.desc = dirq = (struct desc_irq *)regions->desc_phys_addr;
	irq_desc_tree_va = dirq->irq_desc_tree_va;
	nr_cpu_ids =  kern.comm.desc->nr_cpu_ids;

	irq_p.irq_cnt = 0;
	ops.private = &irq_p;
	ops.entry = count_irq;
	ret = do_xarray_traverse(irq_desc_tree_va, 1, &ops);
	if (ret) {
		printf("%s:%d traverse irq_desc_tree_va:0x%llx failed!\n", __FUNCTION__, __LINE__, irq_desc_tree_va);
		return ret;
	}
	irq_cnt = irq_p.irq_cnt;
	debug("irq_cnt:%d\n", irq_cnt);

	irq_cont_sz = sizeof(struct irq_info) + sizeof(u32) * nr_cpu_ids;
	info_buf = malloc(irq_cont_sz);
	if (info_buf == NULL) {
		printf("%s malloc failed!\n", __FUNCTION__);
		return -ENOMEM;
	}
	/*store irq header*/
	ihdr.irq_cont_offset = 0;
	ihdr.irq_cont_sz = irq_cont_sz;
	ihdr.irq_cont_num = irq_cnt;
	ihdr.nr_cpu_ids = nr_cpu_ids;
	store_stuff(regions->region_type, (u8*)&ihdr, sizeof(ihdr));
	/* store irq content */
	irq_p.buf_sz = irq_cont_sz;
	irq_p.info_buf = info_buf;
	irq_p.dirq = dirq;
	irq_p.nr_cpu_ids = nr_cpu_ids;
	irq_p.pcpu_base_offset = kern.comm.desc->pcpu_base_offset;;
	irq_p.pcpu_offset = kern.comm.desc->pcpu_offset;
	irq_p.region_type = regions->region_type;
	ops.private = &irq_p;
	ops.entry = store_irq_cont;
	ret = do_xarray_traverse(irq_desc_tree_va, 1, &ops);
	if (ret) {
		printf("%s:%d traverse irq_desc_tree_va:0x%llx failed!\n", __FUNCTION__, __LINE__, irq_desc_tree_va);
		return ret;
	}
	free(irq_p.info_buf);

	return ret;
}

struct store_bl31_rproc_log_header {
	u32 bl31_offset; /* offset in current region */
	u32 bl31_sz;
	u32 mcore_offset; /* offset in current region */
	u32 mcore_sz;
	u32 dsp0_offset; /* offset in current region */
	u32 dsp0_sz;
	u32 dsp1_offset; /* offset in current region */
	u32 dsp1_sz;
};

s32 handle_bl31_rproc_log(struct md_ss_region *regions)
{
	struct store_bl31_rproc_log_header sloghdr;
	struct desc_bl31_rproc_log *dlog;

	if (regions->md_valid != MD_REGION_VALID)
		return 0;
	dlog = (struct desc_bl31_rproc_log *)regions->desc_phys_addr;
	if (!dlog->bl31_base || !dlog->mcore_base || !dlog->dsp0_base || !dlog->dsp1_base)
		return -1;
	sloghdr.bl31_offset = 0;
	sloghdr.bl31_sz = dlog->bl31_sz;
	sloghdr.mcore_offset = sloghdr.bl31_sz;
	sloghdr.mcore_sz = dlog->mcore_sz;
	sloghdr.dsp0_offset = sloghdr.mcore_offset + sloghdr.mcore_sz;
	sloghdr.dsp0_sz = dlog->dsp0_sz;
	sloghdr.dsp1_offset = sloghdr.dsp0_offset + sloghdr.dsp0_sz;
	sloghdr.dsp1_sz = dlog->dsp1_sz;
	store_stuff(regions->region_type, (u8*)&sloghdr, sizeof(sloghdr));
	store_stuff(regions->region_type, (u8*)dlog->bl31_base, dlog->bl31_sz);
	store_stuff(regions->region_type, (u8*)dlog->mcore_base, dlog->mcore_sz);
	store_stuff(regions->region_type, (u8*)dlog->dsp0_base, dlog->dsp0_sz);
	store_stuff(regions->region_type, (u8*)dlog->dsp1_base, dlog->dsp1_sz);

	return 0;
}

s32 handle_data_bss(struct md_ss_region *regions)
{
	return 0;
}

s32 handle_percpu(struct md_ss_region *regions)
{
	return 0;
}

#if defined(HB_PKG_LANTINHV)
s32 handle_lantinhv_vm_vcpu_context(struct md_ss_region *regions)
{
	int32_t ret;
	uint8_t *cpu_context_buf;
	uint32_t buf_len;

	if (regions->md_valid != MD_REGION_VALID)
		return 0;

	ret = lantinhv_dump_get_vcpu_context(&cpu_context_buf, &buf_len);
	if (ret < 0) {
		printf("Failed to get lantinhv vcpu context\n");
		return -1;
	}

	store_stuff(regions->region_type, cpu_context_buf, buf_len);

	printf("store lantinhv vm vcpu context success\n");

	return 0;
}

s32 handle_lantinhv_log(struct md_ss_region *regions)
{
	int32_t ret;
	uint8_t *log_buf;
	uint32_t buf_len;

	if (regions->md_valid != MD_REGION_VALID)
		return 0;

	ret = lantinhv_dump_get_log(&log_buf, &buf_len);
	if (ret < 0) {
		printf("Failed to get lantinhv log\n");
		return -1;
	}

	store_stuff(regions->region_type, log_buf, buf_len);

	printf("store lantinhv log success\n");

	return 0;
}
#endif

struct md_handle {
	enum md_version version;
	region_handle_ptr handle[MD_REGION_TYPE_NUM];
};

struct md_handle md_handle_array[MD_VERSION_NUM] = {
	[J5_LNX_5_10_59] = {
		.version = J5_LNX_5_10_59,
		.handle[MD_COMMON_INFO] = handle_common_info,
		.handle[MD_MODULES] = handle_modules,
		.handle[MD_DATA_BSS] = handle_data_bss,
		.handle[MD_PERCPU] = handle_percpu,
		.handle[MD_LOG_BUF] = handle_log_buf,
		.handle[MD_TASK] = handle_task,
		.handle[MD_CPU_CONTEXT] = handle_cpu_context_j5,
		.handle[MD_IRQ_STACK] = handle_irq_stack,
		.handle[MD_TASK_KERNEL_STACK] = handle_task_kern_stack,
		.handle[MD_KERNEL_MEM] = handle_kmem,
		.handle[MD_IRQ] = handle_irq,
		.handle[MD_BL31_RPROC_LOG] = handle_bl31_rproc_log,
	},

	[J6_LNX_6_1] = {
		.version = J6_LNX_6_1,
		.handle[MD_COMMON_INFO] = handle_common_info,
		.handle[MD_MODULES] = handle_modules,
		.handle[MD_DATA_BSS] = handle_data_bss,
		.handle[MD_PERCPU] = handle_percpu,
		.handle[MD_LOG_BUF] = handle_log_buf,
		.handle[MD_TASK] = handle_task,
		// .handle[MD_CPU_CONTEXT] = handle_cpu_context_j5,
		.handle[MD_IRQ_STACK] = handle_irq_stack,
		.handle[MD_TASK_KERNEL_STACK] = handle_task_kern_stack,
		.handle[MD_KERNEL_MEM] = handle_kmem,
		.handle[MD_IRQ] = handle_irq,
#if defined(HB_PKG_LANTINHV)
		.handle[MD_LANTINHV_LOG] = handle_lantinhv_log,
		.handle[MD_LANTINHV_VM_VCPU_CONTEXT] = handle_lantinhv_vm_vcpu_context,
#endif
	},
};

static struct md_handle *md_handle;
static region_handle_ptr *region_handles;

s32 setup_md_handler(enum md_version version)
{
	if (version >= MD_VERSION_NUM || version != md_handle_array[version].version) {
		printf("md version %d invalid\n", version);
		return -1;
	}
	printf("minidump version %d handler found\n", version);
	md_handle = &md_handle_array[version];
	region_handles = md_handle_array[version].handle;

	return 0;
}

inline s32 is_valid_ddr_addr(u64 phys_addr)
{
	return 1;
}

s32 process_md_ap(struct md_ss_toc *toc)
{
	s32 i, region_type, ret, cnt = 0;
	struct md_ss_region *regions;
	region_handle_ptr handle;

	if (!toc) {
		printf("toc invalid\n");
		return -1;
	}
	if (!is_valid_ddr_addr(toc->md_ss_regions_baseptr)) {
		printf("toc->md_ss_regions_baseptr invalid ddr addr\n");
		return -1;
	}
	regions = (struct md_ss_region *)toc->md_ss_regions_baseptr;
	for(i = 0; i < toc->ss_region_count; i++) {
		debug("process regions[%d]\n", i);
#if defined(DEBUG)
		show_region(&regions[i]);
#endif
		region_type = regions[i].region_type;
		if (region_type >= MD_REGION_TYPE_NUM) {
			printf("region_type %d invalid\n", region_type);
			continue;
		}
		handle = region_handles[region_type];
		if (handle == NULL) {
			printf("region_type %d not support\n", region_type);
			continue;
		}
		ret = handle(&regions[i]);
		if (ret) {
			printf("handle region_type %d failed\n", region_type);
		}
		cnt++;
	}
	printf("handled %d region\n", cnt);
	store_flush();

	return 0;
}

s32 memdump_mini(void)
{
	struct md_global_toc *global;
	s32 ret;
	u64 time;
	ofnode np = ofnode_by_compatible(ofnode_null(), "minidump-share");

	time = get_timer(0);

	if (ofnode_valid(np)) {
		md_global_addr = ofnode_get_addr(np);
		if (md_global_addr == FDT_ADDR_T_NONE) {
			printf("dts parse md_global_addr failed\n");
			return -EINVAL;
		}
	}

	global = (struct md_global_toc*)md_global_addr;
	ret = check_md_meta(global);
	if (ret)
		return -1;
#if defined(DEBUG)
	show_md_meta(global);
#endif
	ret = store_init(global);
	if (ret)
		return -1;
	ret = setup_md_handler(global->md_version);
	if (ret)
		return -1;
	ret = process_md_ap(&global->md_ss_toc[MD_AP]);
	if (ret)
		return -1;
	time = get_timer(time);
	printf("minidump took %llu ms\n", time);

	return 0;
}
