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

DECLARE_GLOBAL_DATA_PTR;

#define ADDR_DDRC_RAW_INFO 0x50000280
#define ADDR_DDRP_RAW_INFO 0x50000300
#define ADDR_DDRINFO_T     0x90000000
void spl_dram_init(void)
{
	printf("%s\n", __func__);
	/*get ddrc info */
	memcpy((void *)ADDR_DDRINFO_T, (void *)ADDR_DDRC_RAW_INFO, SZ_256);
	memcpy((void *)DDRC_VERSION_INFO_ADDR, (void *)ADDR_DDRINFO_T, SZ_256);
	/*get ddrp info */
	memcpy((void *)ADDR_DDRINFO_T, (void *)ADDR_DDRP_RAW_INFO, SZ_256);
	memcpy((void *)DDRP_VERSION_INFO_ADDR, (void *)ADDR_DDRINFO_T, SZ_256);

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
	printf("%s\n", __func__);
	hb_spl_enable_syscnt();

	spl_dram_init();
	hb_reserved_mmu();
}

static void hb_spl_set_dram_firewall(void)
{
	printf("%s\n", __func__);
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
		case BOOT_MODE_UART:
			return BOOT_DEVICE_UART;
	}
	return BOOT_DEVICE_UART;
}

void reset_cpu(void)
{
	/* cpu_mp4 (1, 77) fchm err code*/
//	writel(0xffffffff, 0x32898410);
//	writel(0x1, 0x32898714);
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
