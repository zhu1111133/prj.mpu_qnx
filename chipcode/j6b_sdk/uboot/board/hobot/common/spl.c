/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2024 Horizon AI Inc.
 */
#define DEBUG
#include <common.h>
#include <spl.h>
#include <image.h>
//#include <configs/hobot-j6e.h>
#include <mach/hb_regmap.h>
#include <mach/hb_aon.h>
#include <spl_hb.h>
#include <asm/io.h>
#include <asm/cache.h>
#include <bootstage.h>
#include <linux/sizes.h>
#include "include/RunImage_Lld_Ddr.h"
#include <blk.h>
#include <console.h>
#include <last_log.h>
#ifdef CONFIG_HB_SEC_ENHANCE
#include <hb_sec_boot.h>
#endif

DECLARE_GLOBAL_DATA_PTR;

#define DDR_BINARY_SRAM_ADDR			(0x08040000U) // ddr param in sram addr size 62k
#define DDR_BINARY_SRAM_BACKUP_ADDR		(0xa1F00000U) // ddr param in sram addr size 62k

#define RESET_REASON_ADDR               (0x232175a4U) //suspend
#define RESET_REASON_DEEPSLEEP          (0xdead0006U) //suspend
#define RESET_REASON_LIGHTSLEEP         (0xdead0011U) //light suspend

#ifdef CONFIG_HB_SEC_ENHANCE
#ifdef __QNX__
static uint32_t spl_code_fw_region_idx = HB_FIREWALL_REGION_COUNT;

int hb_spl_early_prepare_boot(void)
{
	hb_protect_code_region_by_fw(VDSP0_TCM_FW, SPL_CODE_BASE, SPL_CODE_SIZE, &spl_code_fw_region_idx, 1);
	return 0;
}

int hb_spl_board_prep_uboot(void)
{
	hb_protect_code_region_by_fw(VDSP0_TCM_FW, SPL_CODE_BASE, SPL_CODE_SIZE, &spl_code_fw_region_idx, 0);
	return 0;
}
#endif
#endif

static void spl_jump_rvbar(void (*rvbaraddr)(void))
{
	printf("%s\n", __func__);
#ifdef CONFIG_HB_SEC_ENHANCE
	hb_spl_board_prep_uboot();
#endif
	rvbaraddr();
}

void spl_dram_init(void)
{
	int32_t ret;
	uintptr_t rvbar_entry;

	printf("%s\n", __func__);
	if (U32_VAL(RESET_REASON_ADDR) == RESET_REASON_DEEPSLEEP
		|| U32_VAL(RESET_REASON_ADDR) == RESET_REASON_LIGHTSLEEP) {
		ret = RunImage_Lld_RunResumeDDR(DDR_BINARY_SRAM_ADDR);
		if (ret == 0) {
			rvbar_entry =  U32_VAL(RVBAR_ADDR);
			spl_jump_rvbar((void *)rvbar_entry);
		}
		else
			panic("RunImage_Lld_RunResumeDDR failed\n");
	}
	ret = RunImage_Lld_RunInitDDR(DDR_BINARY_SRAM_ADDR);
	if (ret !=0) {
		panic("RunImage_Lld_RunInitDDR failed %d\n", ret);
	}
}

void spl_sram_backup(void)
{
	/* for ddr suspend */
	printf("%s\n", __func__);
	memcpy((void *)DDR_BINARY_SRAM_BACKUP_ADDR, (void *)DDR_BINARY_SRAM_ADDR, SZ_256K);
}

static void hb_spl_set_vdsp_tcm_firewall(void)
{
	writel(0, 0x35060050);
	writel(0, 0x35f00050);
	writel(0, 0x35050050);
}

static void hb_blkcache_configure(void)
{
	int32_t blk_type;

	blk_type = hb_get_aon_blk_type();
	if (blk_type == 1u)
		(void)blkcache_configure(64, 64);  /* emmc */
	else
		(void)blkcache_configure(8, 32);  /* ufs */

	return;
}

void board_init_f(ulong dummy)
{
#ifdef CONFIG_HB_SEC_ENHANCE
	hb_spl_early_prepare_boot();
#endif
	if (CONFIG_IS_ENABLED(OF_CONTROL)) {
		int ret;

		ret = spl_early_init();
		if (ret) {
			debug("spl_early_init() failed: %d\n", ret);
		//	hang();
		}
	}

	preloader_console_init();

	/* silent spl log when enable CONFIG_SILENT_CONSOLE */
	gd->flags |= GD_FLG_SILENT;

	printf("%s\n", __func__);
	HB_CHECK_ISR_REGISTER();

	hb_spl_set_vdsp_tcm_firewall();
	/* set blk config as 64 block and 64 entry */
	(void)hb_blkcache_configure();
	/* DDR initialization */
	HB_CHECK_ISR_REGISTER();
	spl_dram_init();
	HB_CHECK_ISR_REGISTER();

	icache_enable();
	spl_sram_backup();

#if defined(CONFIG_HOBOT_CONSOLE_RECORD)
#if defined(CONFIG_HOBOT_LAST_LOG)
	spl_uboot_last_log_save();
#endif
	console_record_init();
#endif
}

static void hb_spl_set_dram_firewall(void)
{
	writel(0, 0x3b070050);
	writel(0, 0x3d070050);
	writel(0, 0x3f070050);
	writel(0, 0x3b060050);
	writel(0, 0x3bf00050);
	writel(0, 0x3d060050);
	writel(0, 0x3df00050);
	writel(0, 0x3f060050);
	writel(0, 0x3ff00050);
}

/*
void hb_enable_mmu_cache(void)
{
	arm_reserve_mmu();
	// dcache_enable();
	icache_enable();
	bootstage_mark_name(BOOTSTAGE_ID_ALLOC, "cache_init");
}
*/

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
	uint32_t bootinfo = U32_VAL(BOOTROM_BOOTINFO_REG);
	uint32_t bootcount = U32_VAL(BOOTROM_COUNT_REG);
	uint32_t secure_lifecycle = U32_VAL(SECURE_LIFECYCLE);

	printf("aon read scmi_shm_base 0x%x\n", scmi_shm_base);
	printf("aon read scmi_shm_size 0x%x\n", scmi_shm_size);
	printf("aon read strap_pin 0x%x\n", strap_pin);
	printf("aon read debug_mask 0x%x\n", debug_mask);
	printf("aon read boardid_adc_ch0 0x%x\n", boardid_adc_ch0);
	printf("aon read boardid_adc_ch1 0x%x\n", boardid_adc_ch1);
	printf("aon read system_slot 0x%x\n", system_slot);
	printf("aon read antirollback 0x%llx\n", antirollback_a);
	printf("aon read secboot_label 0x%x\n", secboot_label);
	printf("aon read bootinfo 0x%x\n", bootinfo);
	printf("aon read bootcount 0x%x\n", bootcount);
	printf("aon read secure_lifecycle 0x%x\n", secure_lifecycle);
}

void spl_board_init(void)
{
	debug("%s \n", __func__);
	hb_spl_set_dram_firewall();
	hb_spl_print_aon_flags();
	hb_spl_set_sci_boot_flags();
	bootstage_mark_name(BOOTSTAGE_ID_ALLOC, "spl_board_init");
	HB_CHECK_ISR_REGISTER();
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
		case BOOT_MODE_USB:
			return BOOT_DEVICE_DFU;
	}
	return BOOT_DEVICE_NONE;
}

void reset_cpu(void)
{
	/* cpu_mp4 206 fchm err code*/
	writel(0x88888888, 0x300b0130);
	writel(0xffffffff, 0x300b840c);
	writel(0x40000000, 0x300b8710);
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
	//dcache_disable();
	volatile struct sci_boot_flags *sci_boot_flags = (struct sci_boot_flags *)BOOT_FLAGS_ADDR;
	sci_boot_flags->bl32_entry = OPTEE_IMAGE_ADDR;
	sci_boot_flags->bl33_entry = UBOOT_IMAGE_ADDR;
	sci_boot_flags->dtb_entry = BL31_DTB_ADDR;
	sci_boot_flags->bl32_entry_alt = 0;
	// dcache_disable();
	icache_disable();
	HB_CHECK_ISR_REGISTER();
#ifdef CONFIG_HB_SEC_ENHANCE
	hb_spl_board_prep_uboot();
#endif
}
