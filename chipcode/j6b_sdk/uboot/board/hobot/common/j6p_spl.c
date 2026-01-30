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
#include <blk.h>
#include <hb_info.h>
#include <console.h>
#include <last_log.h>


static u32 j6p_l2sram_base0[7] = {0x253c0000, 0x25350000, 0x25050000, 0x250f1000, 0x250f3000, 0x250f5000, 0x250f7000}; //l2sram0
static u32 j6p_l2sram_base1[7] = {0x257c0000, 0x25750000, 0x25450000, 0x254f1000, 0x254f3000, 0x254f5000, 0x254f7000}; //l2sram1
static u32 j6p_l2sram_base2[7] = {0x25bc0000, 0x25b50000, 0x25850000, 0x258f1000, 0x258f3000, 0x258f5000, 0x258f7000}; //l2sram2
static u32 j6p_l2sram_base3[7] = {0x25fc0000, 0x25f50000, 0x25c50000, 0x25cf1000, 0x25cf3000, 0x25cf5000, 0x25cf7000}; //l2sram3

static void hb_spl_set_l2sram_firewall(void)
{
	void __iomem *addr0 = 0;
	int i = 0;

	printf("%s\n", __func__);
	// l2sram0
	for (i = 0; i < 64; ++i) {
		writel(0, addr0 + j6p_l2sram_base0[0] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base0[1] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base0[2] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base0[3] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base0[4] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base0[5] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base0[6] + i * 0x50);
	}
	// l2sram1
	for (i = 0; i < 64; ++i) {
		writel(0, addr0 + j6p_l2sram_base1[0] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base1[1] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base1[2] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base1[3] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base1[4] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base1[5] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base1[6] + i * 0x50);
	}
	// l2sram2
	for (i = 0; i < 64; ++i) {
		writel(0, addr0 + j6p_l2sram_base2[0] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base2[1] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base2[2] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base2[3] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base2[4] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base2[5] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base2[6] + i * 0x50);
	}
	// l2sram3
	for (i = 0; i < 64; ++i) {
		writel(0, addr0 + j6p_l2sram_base3[0] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base3[1] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base3[2] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base3[3] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base3[4] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base3[5] + i * 0x50);
		writel(0, addr0 + j6p_l2sram_base3[6] + i * 0x50);
	}
	return;
}

#define DDR_BINARY_SRAM_ADDR			(0x05650000U) // ddr param in sram addr size 62k
void spl_dram_init(void)
{
	int ret;

	printf("%s\n", __func__);
	ret = RunImage_Lld_RunInitDDR(DDR_BINARY_SRAM_ADDR);
	if (ret !=0) {
		panic("RunImage_Lld_RunInitDDR failed %d\n", ret);
	}
}

void hb_spl_enable_syscnt(void)
{
	printf("%s\n", __func__);
	/* Enable SOC SYSCNT */
	writel(0x1, 0x23180000);
}

void hb_spl_set_smmu(void)
{
	/* set smmu bypass */
	printf("%s\n", __func__);
	writel(0x80002f1f, 0x3B480044); //media_top_smmu
	writel(0x80002f1f, 0x3B0C0044); //media_bottom_smmu
	writel(0x80002f1f, 0x33900044); //hsisys smmu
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
	hb_spl_set_l2sram_firewall();
	hb_spl_set_smmu();
	(void)hb_blkcache_configure();

	spl_dram_init();
	icache_enable();

#if defined(CONFIG_HOBOT_CONSOLE_RECORD)
#if defined(CONFIG_HOBOT_LAST_LOG)
	spl_uboot_last_log_save();
#endif
	console_record_init();
#endif
}


static u32 j6p_ddr_base0[5] = {0x42D00000, 0x41060000, 0x44060000, 0x42c00000, 0x42c30000}; //ddr0
static u32 j6p_ddr_base1[5] = {0x48d00000, 0x47060000, 0x4a060000, 0x48c00000, 0x48c30000}; //ddr1
static u32 j6p_ddr_base2[5] = {0x4ed00000, 0x4d060000, 0x50060000, 0x4ec00000, 0x4ec30000}; //ddr2
static u32 j6p_ddr_base3[5] = {0x54d00000, 0x53060000, 0x56060000, 0x54c00000, 0x54c30000}; //ddr3

static void hb_spl_set_dram_firewall(void)
{
	void __iomem *addr0 = 0;
	int i = 0;

	printf("%s\n", __func__);
	// ddr0
	for (i = 0; i < 64; ++i) {
		writel(0, addr0 + j6p_ddr_base0[0] + i * 0x50);
		writel(0, addr0 + j6p_ddr_base0[1] + i * 0x50);
		writel(0, addr0 + j6p_ddr_base0[2] + i * 0x50);
		writel(0, addr0 + j6p_ddr_base0[3] + i * 0x50);
		writel(0, addr0 + j6p_ddr_base0[4] + i * 0x50);
	}
	// ddr1
	for (i = 0; i < 64; ++i) {
		writel(0, addr0 + j6p_ddr_base1[0] + i * 0x50);
		writel(0, addr0 + j6p_ddr_base1[1] + i * 0x50);
		writel(0, addr0 + j6p_ddr_base1[2] + i * 0x50);
		writel(0, addr0 + j6p_ddr_base1[3] + i * 0x50);
		writel(0, addr0 + j6p_ddr_base1[4] + i * 0x50);
	}
	// ddr2
	for (i = 0; i < 64; ++i) {
		writel(0, addr0 + j6p_ddr_base2[0] + i * 0x50);
		writel(0, addr0 + j6p_ddr_base2[1] + i * 0x50);
		writel(0, addr0 + j6p_ddr_base2[2] + i * 0x50);
		writel(0, addr0 + j6p_ddr_base2[3] + i * 0x50);
		writel(0, addr0 + j6p_ddr_base2[4] + i * 0x50);
	}
	// ddr3
	if ((U32_VAL(CHIP_PG_MAP) & BIT(PGMAP_DDR)) == 0) {
		for (i = 0; i < 64; ++i) {
			writel(0, addr0 + j6p_ddr_base3[0] + i * 0x50);
			writel(0, addr0 + j6p_ddr_base3[1] + i * 0x50);
			writel(0, addr0 + j6p_ddr_base3[2] + i * 0x50);
			writel(0, addr0 + j6p_ddr_base3[3] + i * 0x50);
			writel(0, addr0 + j6p_ddr_base3[4] + i * 0x50);
		}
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
	/* cpu_mp4 (1, 77) fchm err code*/
	writel(0xffffffff, 0x32898410);
	writel(0x1, 0x32898714);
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
}
