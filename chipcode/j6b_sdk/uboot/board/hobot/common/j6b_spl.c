/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 Horizon AI Inc.
 */
#define DEBUG
#include <common.h>
#include <spl.h>
#include <image.h>
#include <mach/hb_regmap.h>
#include <mach/hb_j6b_aon.h>
#include <spl_hb.h>
#include <asm/io.h>
#include <asm/cache.h>
#include <bootstage.h>
#include <linux/sizes.h>
#include <hb_info.h>
#include <blk.h>
#include <asm/global_data.h>
#include "include/hobot_ddr.h"
#include <linux/delay.h>
#include "include/hobot_reboot_parser.h"
#include "include/hobot_pym.h"
#include <mach/hobot_mmap.h>

DECLARE_GLOBAL_DATA_PTR;

#define ADDR_CONF_REGION_RAW   BOOTFLAG_BASE
#define ADDR_CONF_T            0x90000000

static int32_t hb_scrub_single_region_to_origin(uint64_t start, uint64_t size)
{
	int32_t ret;
	ret = pym_memcpy(start, start, size, 15000);
	if (ret) {
		printf("pym_memcpy failed ret=%d\n", ret);
		return ret;
	}
	HB_CHECK_ISR_REGISTER();

	return 0;
}

static int32_t hb_scrub_single_region_to_zero(uint64_t start, uint64_t size)
{
	memset((void __iomem *)(uintptr_t)start, 0, size);
	HB_CHECK_ISR_REGISTER();

	return 0;
}

static int32_t hb_scrub_single_region(uint64_t start, uint64_t size, bool to_zero)
{
	if (size == 0) {
		return 0;
	}

	if (to_zero == false) {
		return hb_scrub_single_region_to_origin(start, size);
	}
	else {
		return hb_scrub_single_region_to_zero(start, size);
	}
}

bool hb_ddr_is_micron(void)
{
#define DDR_INFO_VENDOR_MASK 0xFF
#define DDR_INFO_VENDOR_MICRON 0xFF
	uint32_t i;
	struct sci_boot_flags *boot_flags_p =
			(struct sci_boot_flags *)(ulong)ADDR_CONF_REGION_RAW;
	struct j6_ddr_info *p_ddr_bank = boot_flags_p->ddr_bank;
	uint32_t info;

	for (i = 0; i < J6X_CFG_MAX_DDR_BANK; i++) {
		if (p_ddr_bank[i].size == 0)
			break;

		if (p_ddr_bank[i].start < 0x80000000)
			break;

		info = p_ddr_bank[i].info;
		if (info != 0) {
			/* bit[0~7] ddr vendor */
			if ((info & DDR_INFO_VENDOR_MASK)
				== DDR_INFO_VENDOR_MICRON) {
				return true;
			} else {
				return false;
			}
		}
	}

	return false;
}

static bool ddr_should_maintain_memory(void)
{
	if (ddr_should_maintain_ramdump() == true)
		return true;

	return false;
}

static int32_t hb_ddr_scrub_asilb_memory(uint32_t boot_flags_base)
{
	struct sci_boot_flags *boot_flags_p =
			(struct sci_boot_flags *)(ulong)boot_flags_base;
	struct j6_ddr_info *p_ddr_bank = boot_flags_p->ddr_bank;
	int32_t i;
	int32_t ret;
	uint64_t start_usec;
	bool to_zero = true;

	/**
	 * If:
	 * - dram is not micron
	 * - inline ecc not enable
	 * - not need ramdump
	 * then can skip scrub
	 */
	if ((hb_ddr_is_micron() == false)
	    && (hb_ddr_is_inline_ecc_enable() == false)
	    && (ddr_should_maintain_memory() == false))
		return 0;

	if (ddr_should_maintain_memory()) {
		to_zero = false;
	}

	start_usec = get_timer_us(0);

	/*
	 * to_zero == false mean we should read & write back
	 * so should turn off ecc
	 */
	if (to_zero == false)
		hb_ddr_ecc_interrupt_control(false);

	for (i = 0; i < J6X_CFG_MAX_DDR_BANK; i++) {
		if (p_ddr_bank[i].size == 0)
			break;

		if (p_ddr_bank[i].start < 0x80000000)
			break;

		printf("scrub ddr bank %d: start=0x%llx, size=0x%llx\n",
		       i, p_ddr_bank[i].start, p_ddr_bank[i].size);

		ret = hb_scrub_single_region(p_ddr_bank[i].start,
						  p_ddr_bank[i].size,
						  to_zero);
		if (ret) {
			printf("scrub ddr bank %d failed\n", i);

			if (to_zero == false)
				hb_ddr_ecc_interrupt_control(true);
			return ret;
		}
	}

	if (to_zero == false)
		hb_ddr_ecc_interrupt_control(true);

	printf("srub ddr spend: %llu us\n", get_timer_us(start_usec));

	return 0;
}



void spl_dram_init(void)
{
	printf("%s\n", __func__);

	if (spl_boot_device() == BOOT_DEVICE_HB_CAN) {
		printf("CAN boot, not write all ddr\n");
	} else {
		(void)hb_ddr_scrub_asilb_memory(ADDR_CONF_REGION_RAW);
	}

	/*get conf region info */
	memcpy((void *)ADDR_CONF_T, (void *)ADDR_CONF_REGION_RAW, SZ_4K);
	memcpy((void *)SCI_BOOT_FLAGS_BASE, (void *)ADDR_CONF_T, SZ_4K);

	return;
}

void hb_spl_enable_syscnt(void)
{
	return;
}

static void hb_reserved_mmu(void)
{
	/* reserve TLB table */
	gd->arch.tlb_addr = CONFIG_SPL_TLB_ADDR;
	gd->arch.tlb_size = PGTABLE_SIZE;
	debug("TLB table from %08lx to %08lx\n", gd->arch.tlb_addr, gd->arch.tlb_addr + gd->arch.tlb_size);
}

#define PIN_STRAP_BOOTSRC(x)	(((x) >> 1) & 0x3)
#define BOOTSRC_NOR     0x0
#define BOOTSRC_SERIAL  0x1
#define BOOTSRC_EMMC    0x2
#define BOOTSRC_NAND    0x3

#define PIN_STRAP_SERIALSRC(x) 	 	((x) & 0x1)
#define SERIALSRC_UART  0x0
#define SERIALSRC_CAN   0x1

#define CURSLOT_IDX_BLKA      0
#define CURSLOT_IDX_BLKB      1
#define CURSLOT_IDX_BLKR      2
#define CURSLOT_IDX_SERIAL    3
#define CURSLOT_IDX_UART      4
u32 hb_spl_get_bootmode(void)
{
	uint32_t strap_pin = U32_VAL(BOOTSTRAP_REG);
	uint32_t ret = BOOT_MODE_FLASH;
	u32 bootsrc = PIN_STRAP_BOOTSRC(strap_pin);
	u32 curslot_idx = U32_VAL(SPL_INFO_CURSLOT_IDX);


	if (curslot_idx == CURSLOT_IDX_UART)
		return BOOT_MODE_UART;

	if (curslot_idx == CURSLOT_IDX_SERIAL)
		bootsrc = BOOTSRC_SERIAL;

	if (bootsrc == BOOTSRC_SERIAL) {
		switch (PIN_STRAP_SERIALSRC(strap_pin)) {
			case SERIALSRC_UART:
				ret = BOOT_MODE_UART;
				break;
			case SERIALSRC_CAN:
				ret = BOOT_MODE_CAN;
				break;
			default:
				ret = BOOT_MODE_UART;
				break;
		}
	}
	return ret;
}

void hb_enable_mmu_cache(void)
{
	printf("%s\n", __func__);

	icache_enable();
	dcache_enable();
}

static void hb_blkcache_configure(void)
{
	(void)blkcache_configure(64, 64);  /* emmc */

	return;
}

void board_init_f(ulong dummy)
{
	if (CONFIG_IS_ENABLED(OF_CONTROL)) {
		int ret;

		ret = spl_early_init();
		if (ret) {
			debug("spl_early_init() failed: %d\n", ret);
		//	hang();
		}
	}

	preloader_console_init();
#if defined(CONFIG_SILENT_CONSOLE)
	gd->flags |= GD_FLG_SILENT;
#endif
	printf("%s\n", __func__);
	hb_spl_enable_syscnt();

	build_mem_map();

	hb_reserved_mmu();
}

static u32 j6b_ddr_fw_base[] = {0x25FF0000, 0x27870000, 0x27850000, 0x27890000};

static void hb_spl_set_dram_firewall(void)
{
	u32 i;

	printf("%s\n", __func__);
	for (i = 0; i < ARRAY_SIZE(j6b_ddr_fw_base); ++i) {
		memset_io((void __iomem *)(uintptr_t)j6b_ddr_fw_base[i], 0, 0x1800);
		memset_io((void __iomem *)(uintptr_t)j6b_ddr_fw_base[i] + 0x1E8C, 0, 0x20);
		writel(0xfffff000, (void __iomem *)(uintptr_t)(j6b_ddr_fw_base[i] + 0x8));
		writel(0xfff, (void __iomem *)(uintptr_t)(j6b_ddr_fw_base[i] + 0xC));
	}

	return;
}

static void hb_spl_print_aon_flags(void)
{
	uint32_t scmi_shm_base = U32_VAL(SPL_INFO_SHM_BASE);
	uint32_t scmi_shm_size = U32_VAL(SPL_INFO_SHM_SIZE);
	uint32_t strap_pin = U32_VAL(BOOTSTRAP_REG);           /**< strap pin information */
	uint32_t debug_mask = U32_VAL(SECURE_DEBUG_MASK);          /**< debug mask */
	uint32_t boardid_adc_ch0 = U32_VAL(ADC_CH0);     /**< board id channel 0 adc */
	uint32_t boardid_adc_ch1 = U32_VAL(ADC_CH1);     /**< board id channel 1 adc */
	uint32_t system_slot = U32_VAL(SPL_INFO_SHM_SLOT);         /**< system slot information */
	uint64_t antirollback_a = U32_VAL(SECURE_DEBUG_ANTIROLLBACK);
	uint32_t secboot_label = U32_VAL(SECURE_DEBUG_SECURE_LABLE);
	uint32_t bootcount = U32_VAL(BOOTROM_COUNT_REG);
	uint32_t secure_lifecycle = U32_VAL(SECURE_LIFECYCLE);
	uint32_t curslot_idx = U32_VAL(SPL_INFO_CURSLOT_IDX);

	printf("aon read scmi_shm_base 0x%x\n", scmi_shm_base);
	printf("aon read scmi_shm_size 0x%x\n", scmi_shm_size);
	printf("aon read strap_pin 0x%x\n", strap_pin);
	printf("aon read debug_mask 0x%x\n", debug_mask);
	printf("aon read boardid_adc_ch0 0x%x\n", boardid_adc_ch0);
	printf("aon read boardid_adc_ch1 0x%x\n", boardid_adc_ch1);
	printf("aon read system_slot 0x%x\n", system_slot);
	printf("aon read antirollback 0x%llx\n", antirollback_a);
	printf("aon read secboot_label 0x%x\n", secboot_label);
	printf("aon read rom bootcount info 0x%x\n", bootcount);
	printf("aon read secure_lifecycle 0x%x\n", secure_lifecycle);
	printf("aon read curslot_idx 0x%x\n", curslot_idx);
}

void spl_board_init(void)
{
	debug("%s \n", __func__);
	hb_spl_set_dram_firewall();

	spl_dram_init();

	hb_spl_print_aon_flags();
	hb_spl_set_sci_boot_flags();
	(void)hb_blkcache_configure();
}

u32 spl_boot_device(void)
{
	uint32_t boot_mode;
	boot_mode = hb_get_boot_mode();
	switch(boot_mode) {
		case BOOT_MODE_FLASH:
			return BOOT_DEVICE_HB_BLK;
		case BOOT_MODE_CAN:
			return BOOT_DEVICE_HB_CAN;
		case BOOT_MODE_UART:
			return BOOT_DEVICE_UART;
	}
	return BOOT_DEVICE_UART;
}

void reset_cpu(void)
{
	/* cpu_mp4 (11, 151) fchm err */
	writel(0xffffffff, 0x21048418);
	writel(0x80, 0x21048710);
}

void spl_perform_fixups(struct spl_image_info *spl_image)
{
#ifdef CONFIG_SPL_HB_LOAD_ATF
	/*Threr is no need to pass parameters, so use IH_OS_U_BOOT.*/
	spl_image->os = IH_OS_U_BOOT;
	spl_image->load_addr   = BL31_IMAGE_ADDR;
	spl_image->entry_point = BL31_IMAGE_ADDR;
#else
	spl_image->os = IH_OS_U_BOOT;
	spl_image->load_addr   = UBOOT_IMAGE_ADDR;
	spl_image->entry_point = UBOOT_IMAGE_ADDR;
#endif
}

void spl_board_prepare_for_boot(void)
{
	volatile struct sci_boot_flags *sci_boot_flags = (struct sci_boot_flags *)BOOT_FLAGS_ADDR;
	sci_boot_flags->bl32_entry = OPTEE_IMAGE_ADDR;
	sci_boot_flags->bl33_entry = UBOOT_IMAGE_ADDR;
	sci_boot_flags->dtb_entry = BL31_DTB_ADDR;
	sci_boot_flags->bl32_entry_alt = 0;
	icache_disable();
	if (dcache_status())
		dcache_disable();
}
