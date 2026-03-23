// SPDX-License-Identifier: GPL-2.0+
/*
 * (C) Copyright 2023 Horizon Robotics Co., Ltd
 */
#define DEBUG
#include <common.h>
#include <asm/io.h>
#include <dm/device.h>
#include <dm/ofnode.h>
#include <dm/uclass.h>
#include <env.h>
#include <regmap.h>
#include <mach/hb_regmap.h>
#include <hb_info.h>
#ifdef CONFIG_OPTEE
#include <asm/arch/hb_efuse_reg.h>
#include <hobot_efuse.h>
#endif
#include <mach/hb_aon.h>


struct hb_boardinfo_t g_board_info[BOARD_TYPE_NUM] = {
	/* J6E CVB */
    {0x22, "J6E", "CVB", "rc", "V1.0"},
    {0x23, "J6E", "CVB", "ep", "V1.0"},
    /* J6E/M EVM */
    {0x30, "J6M", "EVM", "ep", "V1.0"},
    {0x39, "J6M", "EVM", "rc", "V1.0"},
    {0x3A, "J6E", "EVM", "rc", "V1.0"},
    {0x3B, "J6E", "EVM", "ep", "V1.0"},
    {0x3C, "J6M", "EVM", "rc", "V1.1"},
    /* J6E Matrix */
    {0x40, "J6E", "Matrix", "rc", "V1.0"},
    {0x41, "J6E", "Matrix", "ep", "V1.0"},
    {0x42, "J6E", "Matrix", "rc", "V1.1"},
    {0x43, "J6E", "Matrix", "ep", "V1.1"},
    {0x44, "J6E", "Matrix", "rc", "V2.0"},
    {0x45, "J6E", "Matrix", "ep", "V2.0"},
    /* J6M Matrix */
    {0x48, "J6M", "Matrix", "rc", "V1.0"},
    {0x49, "J6M", "Matrix", "ep", "V1.0"},
    {0x4A, "J6M", "Matrix", "rc", "V1.1"},
    {0x4B, "J6M", "Matrix", "ep", "V1.1"},
    {0x4C, "J6M", "Matrix", "rc", "V2.0"},
    {0x4D, "J6M", "Matrix", "ep", "V2.0"},
    /* J6E/M EMC */
    {0x50, "J6E", "EMC", "", "V1.0"},
    {0x51, "J6M", "EMC", "", "V1.0"},
    /* J6M SIP Matrix */
    {0x60, "J6M", "SIP_Matrix", "rc", "V1.0"},
    {0x61, "J6M", "SIP_Matrix", "ep", "V1.0"},
    /* J6M SIPA Matrix */
    {0x62, "J6M", "SIP_Matrix", "rc", "V1.1"},
    {0x63, "J6M", "SIP_Matrix", "ep", "V1.1"},
    /* J6M SIPB Matrix */
    {0x64, "J6M", "SIP_Matrix", "rc", "V2.0"},
    {0x65, "J6M", "SIP_Matrix", "ep", "V2.0"},
    /* J6E SIPA Matrix */
    {0x68, "J6E", "SIP_Matrix", "rc", "V1.0"},
    {0x69, "J6E", "SIP_Matrix", "ep", "V1.0"},
    /* J6E SIPB Matrix */
    {0x6A, "J6E", "SIP_Matrix", "rc", "V2.0"},
    {0x6B, "J6E", "SIP_Matrix", "ep", "V2.0"},
    /* J6E SIP CVB */
    {0x70, "J6E", "SIP_CVB", "rc", "V1.0"},
    {0x71, "J6E", "SIP_CVB", "ep", "V1.0"},
    /* J6M PCA */
    {0x80, "J6M", "PCA", "", "V1.0"},
    {0x81, "J6M", "PCA", "", "V1.0"},
    /* J6E SLT */
    {0x90, "J6E", "SLT", "", "V1.0"},
    /* J6E SIP EMC */
    {0xA0, "J6E", "SIP_EMC", "", "V1.0"},
    /* Other */
    {0xC0, "J6E", "Matrix_GALAXY", "rc", "V1.1"},
    {0xC1, "J6E", "Matrix_GALAXY", "ep", "V1.1"},
    {0xC2, "J6M", "Matrix_GALAXY", "rc", "V1.1"},
    {0xC3, "J6M", "Matrix_GALAXY", "ep", "V1.1"},
    {0xD8, "J6M", "Brandy", "", "V1.0"},
    {0xDA, "J6M", "Brandy", "", "V2.0"},
    {0xDB, "J6M", "Brandy", "", "V2.0"},
    {0xE8, "J6E", "SIP_Starfish", "", "V1.0"},
    {0xE9, "J6E", "SIP_Starfish", "", "V2.0"},
    {0xEA, "J6M", "SIP_Starfish", "", "V2.0"},
    {0xEB, "J6E", "SIP_Starfish", "", "V2.0"},
    {0xF0, "J6E", "Galaxy", "", "V1.0"},
    {0xF1, "J6E", "Galaxy", "", "V1.0"},
    {0xF2, "J6E", "Galaxy", "", "V1.0"},
    {0xF3, "J6E", "Galaxy", "", "V1.0"},
    {0xB3, "J6E", "Galaxy", "", "V1.0"},
    {0x93, "J6E", "Galaxy", "", "V1.0"},
};

struct hb_ddrinfo_t g_ddr_info[DDR_TYPE_NUM] = {
    {0x0, "LPDDR4"},
    {0x1, "LPDDR4"},
    {0x2, "LPDDR4"},
    {0x3, "LPDDR4"},
    {0x4, "LPDDR4X"},
    {0x5, "LPDDR4X"},
    {0x6, "LPDDR4X"},
    {0x7, "LPDDR4X"},
    {0x8, "LPDDR5"},
    {0x9, "LPDDR5"},
    {0xA, "LPDDR5"},
    {0xB, "LPDDR5"}
};

static struct sci_boot_flags boot_flags;

void hb_spl_set_ddr_label(uint32_t ddr_init_status)
{
	writel(ddr_init_status, AON_SRAM_DDR_INIT);
	debug("write ddr init 0x%x\n", readl(AON_SRAM_DDR_INIT));

}

void hb_spl_set_ddr_bank(const struct ddr_para_out *ddr_para)
{
	uint32_t i = 0;
	struct sci_boot_flags *boot_flags_p = (struct sci_boot_flags *)SCI_BOOT_FLAGS_BASE;

	for (i = 0; i < J6X_CFG_MAX_DDR_BANK; i++) {
		if (ddr_para->ddr_bank_len[i] == 0)
			break;
		boot_flags_p->ddr_bank[i].start = ddr_para->ddr_bank_start_addr[i];
		boot_flags_p->ddr_bank[i].size = ddr_para->ddr_bank_len[i];
		boot_flags_p->ddr_bank[i].info = ddr_para->vendor;

		printf("ddr_bank[%d].start = %llx\n", i, boot_flags_p->ddr_bank[i].start);
		printf("ddr_bank[%d].size = %llx\n", i, boot_flags_p->ddr_bank[i].size);
		printf("ddr_bank[%d].info = %x\n", i, boot_flags_p->ddr_bank[i].info);
	}

	for (; i < J6X_CFG_MAX_DDR_BANK; i++) {
		boot_flags_p->ddr_bank[i].start = 0;
		boot_flags_p->ddr_bank[i].size = 0;
		boot_flags_p->ddr_bank[i].info = 0;
	}

}

void print_sci_boot_flags(void)
{
	uint32_t i;
	struct sci_boot_flags *boot_flags_p = (struct sci_boot_flags *)SCI_BOOT_FLAGS_BASE;
	debug("boot_flags.scmi_shm_base 0x%x\n", boot_flags_p->scmi_shm_base);
	debug("boot_flags.scmi_shm_size 0x%x\n", boot_flags_p->scmi_shm_size);
	debug("boot_flags.bl31_last_log_magic 0x%x\n", boot_flags_p->bl31_last_log_magic);
	debug("boot_flags.bl31_last_log_base 0x%x\n", boot_flags_p->bl31_last_log_base);
	debug("boot_flags.bl31_last_log_size 0x%x\n", boot_flags_p->bl31_last_log_size);
	debug("boot_flags.strap_pin 0x%x\n", boot_flags_p->strap_pin);
	debug("boot_flags.debug_mask 0x%x\n", boot_flags_p->debug_mask);
	debug("boot_flags.boardid_adc_ch0 0x%x\n", boot_flags_p->boardid_adc_ch0);
	debug("boot_flags.boardid_adc_ch1 0x%x\n", boot_flags_p->boardid_adc_ch1);
	debug("boot_flags.system_slot 0x%x\n", boot_flags_p->system_slot);
	debug("boot_flags.antirollback 0x%llx\n", boot_flags_p->antirollback_a);
	debug("boot_flags.secboot_label 0x%x\n", boot_flags_p->secboot_label);
	debug("boot_flags.bootinfo 0x%x\n", boot_flags_p->bootinfo);
	debug("boot_flags.bootcount 0x%x\n", boot_flags_p->bootcount);
	debug("boot_flags.secure_lifecycle 0x%x\n", boot_flags_p->secure_lifecycle);

	for (i = 0; i < 4; i++) {
		debug("ddr_bank[%d].start = %llx\n", i, boot_flags_p->ddr_bank[i].start);
		debug("ddr_bank[%d].size = %llx\n", i, boot_flags_p->ddr_bank[i].size);
		debug("ddr_bank[%d].info = %x\n", i, boot_flags_p->ddr_bank[i].info);
	}
}

void hb_spl_set_sci_boot_flags(void)
{
//	uint32_t i = 0;
	struct sci_boot_flags *boot_flags_p = (struct sci_boot_flags *)SCI_BOOT_FLAGS_BASE;
	boot_flags_p->magic = SCI_BOOT_FLAGS_MAGIC_LEN;
	boot_flags_p->partition_offset = 0;
	boot_flags_p->run_mode = 0;
	boot_flags_p->bl32_entry = OPTEE_IMAGE_ADDR;
	boot_flags_p->bl33_entry = UBOOT_IMAGE_ADDR;
	boot_flags_p->dtb_entry = BL31_DTB_ADDR;
	boot_flags_p->bl32_entry_alt = 0;
	//boot_flags_p->ddr_bank = 0;
	boot_flags_p->scmi_shm_base = U32_VAL(SPL_INFO_SHM_BASE);
	boot_flags_p->scmi_shm_size = U32_VAL(SPL_INFO_SHM_SIZE);
	boot_flags_p->bl31_last_log_magic = BL31_LAST_LOG_MAGIC;
	boot_flags_p->bl31_last_log_base = BL31_LAST_LOG_BASE;
	boot_flags_p->bl31_last_log_size = BL31_LAST_LOG_SIZE;
	boot_flags_p->strap_pin = U32_VAL(BOOTSTRAP_REG);
	boot_flags_p->debug_mask = U32_VAL(SECURE_DEBUG_MASK);
	boot_flags_p->soc_version =0;
	boot_flags_p->boot_reason = 0;
	boot_flags_p->bootaction = 0;
	boot_flags_p->boardid_adc_ch0 = U32_VAL(ADC_CH0);
	boot_flags_p->boardid_adc_ch1 = U32_VAL(ADC_CH1);
	boot_flags_p->system_slot = U32_VAL(SPL_INFO_SHM_SLOT);
	boot_flags_p->code_boot = 0;
	boot_flags_p->lock_state = 0;
	boot_flags_p->antirollback_a = U32_VAL(SECURE_DEBUG_ANTIROLLBACK);
	boot_flags_p->antirollback_b = U32_VAL(SECURE_DEBUG_ANTIROLLBACK);
	boot_flags_p->chipid = U32_VAL(CHIP_ID_CHIPID);
	boot_flags_p->boarduid[0] = U32_VAL(CHIP_ID_BOARDUID0);
	boot_flags_p->boarduid[1] = U32_VAL(CHIP_ID_BOARDUID1);
	boot_flags_p->boarduid[2] = U32_VAL(CHIP_ID_BOARDUID2);
	boot_flags_p->boarduid[3] = U32_VAL(CHIP_ID_BOARDUID3);
//	for(i = 0; i < 4; i ++) {
//		boot_flags_p->boarduid[i] = U32_VAL(CHIP_ID_BOARDUID + 4 * i);
///		debug("boot_flags_p->boarduid[%d] %x\n", i, boot_flags_p->boarduid[i]);
//	}
	boot_flags_p->secboot_label = U32_VAL(SECURE_DEBUG_SECURE_LABLE);
	boot_flags_p->bootinfo = U32_VAL(BOOTROM_BOOTINFO_REG);
	boot_flags_p->bootcount = U32_VAL(BOOTROM_COUNT_REG) & 0xff; /* only the low 8-bit is bootcount */
	boot_flags_p->secure_lifecycle = U32_VAL(SECURE_LIFECYCLE);
	boot_flags = *boot_flags_p;
	print_sci_boot_flags();
}

int32_t hb_set_sci_boot_flags(void)
{
	int32_t ret = 0;
	struct sci_boot_flags *boot_flags_p = (struct sci_boot_flags *)SCI_BOOT_FLAGS_BASE;
	if ((boot_flags_p->magic & SCI_BOOT_FLAGS_MASK) != SCI_BOOT_FLAGS_MAGIC) {
		printf("sci_boot_flags get failed, magic = %llx\n", boot_flags_p->magic);
		ret = -EIO;
		goto err;
	}
	memcpy(&boot_flags, boot_flags_p, sizeof(boot_flags));
	debug("system_slot: %x adc_boardinfo: %x\n",
			boot_flags.system_slot, (boot_flags.boardid_adc_ch0 << 4) | boot_flags.boardid_adc_ch1);
	debug("strap_pin = 0x%x bootinfo = 0x%x bootcount = 0x%x\r\n",
			boot_flags.strap_pin, boot_flags.bootinfo, boot_flags.bootcount);
	ret = 0;
err:
	return ret;
}
struct hb_j6x_btype_node {
	uint32_t boardid_lsb;
	uint32_t boardid_msb;
	char bootdevice[32];
};

const static struct hb_j6x_btype_node hb_j6x_btype_list[] = {
    {0x3, 0x9, "strappin"},
    {0x3, 0xA, "strappin"},
    {0x3, 0xB, "strappin"},
    {0x3, 0xC, "strappin"},
    {0x4, 0x2, "strappin"},
    {0x4, 0x3, "strappin"},
    {0x4, 0x4, "strappin"},
    {0x4, 0x5, "strappin"},
    {0x4, 0x8, "strappin"},
    {0x4, 0xA, "strappin"},
    {0x4, 0xB, "strappin"},
    {0x4, 0xC, "strappin"},
    {0x4, 0xD, "strappin"},
    {0x6, 0x0, "strappin"},
    {0x6, 0x1, "strappin"},
    {0x6, 0x2, "strappin"},
    {0x6, 0x3, "strappin"},
    {0x6, 0x4, "strappin"},
    {0x6, 0x5, "strappin"},
    {0x6, 0x8, "strappin"},
    {0x6, 0x9, "strappin"},
    {0x6, 0xA, "strappin"},
    {0x6, 0xB, "strappin"},
    {0xC, 0x0, "strappin"},
    {0xC, 0x1, "strappin"},
    {0xC, 0x2, "strappin"},
    {0xC, 0x3, "strappin"},
    {0xD, 0x8, "emmc"},
    {0xD, 0xA, "emmc"},
    {0xD, 0xB, "ufs"},
    /* starfish board 0xE8-EB */
    {0xE, 0x8, "emmc"},
    {0xE, 0x9, "emmc"},
    {0xE, 0xA, "emmc"},
    {0xE, 0xB, "emmc"},
    {0xF, 0x0, "strappin"},
    {0xF, 0x1, "strappin"},
    {0xF, 0x2, "strappin"},
    {0xF, 0x3, "strappin"},
    {0xB, 0x3, "strappin"},
    {0x9, 0x3, "strappin"},
};

int hb_boot_dev_get(void)
{
	struct udevice *dev;
	int ret;

#if CONFIG_IS_ENABLED(OF_CONTROL)
	int node;
	char *chosen_path;
	/* todo: mmc or sd */
	chosen_path = "mmc-path";
	/* Check for a chosen console */

	node = fdtdec_get_chosen_node(gd->fdt_blob, chosen_path);
    if (node < 0) {
		printf("Can't find chosen node for %s\n", chosen_path);
		return 0;
    }
	debug("node %d\n", node);
	ret = uclass_get_device_by_of_offset(UCLASS_MMC, node, &dev);
	if (ret) {
		printf("Can't find mmc device for %s \n", chosen_path);
		return 0;
	}

	return dev->seq_;
#endif
	return 0;
}


static int hb_get_boot_device_strappin(void)
{
	printf("hb_get_boot_device mode=[strappin]\n");
	return PIN_KERNEL_IN_SEL(boot_flags.strap_pin);
}

static int hb_get_boot_device_emmc(void)
{
	int32_t strap_pin;
	/*force to re-write the strap_pin[13-12] to 0x01 */
	struct sci_boot_flags *boot_flags_tmp = (struct sci_boot_flags *)BOOT_FLAGS_ADDR;
	strap_pin = boot_flags_tmp->strap_pin;
	strap_pin |= BIT(12);
	strap_pin &= ~BIT(13);
	boot_flags_tmp->strap_pin = strap_pin;
	printf("hb_get_boot_device mode=[emmc]\n");

	return PIN_KERNEL_IN_EMMC;
}

static int hb_get_boot_device_ufs(void)
{
	int32_t strap_pin;
	/*force to re-write the strap_pin[13-12] to 0x00 */
	struct sci_boot_flags *boot_flags_tmp = (struct sci_boot_flags *)BOOT_FLAGS_ADDR;
	strap_pin = boot_flags_tmp->strap_pin;
	strap_pin &= ~BIT(12);
	strap_pin &= ~BIT(13);
	boot_flags_tmp->strap_pin = strap_pin;
	printf("hb_get_boot_device mode=[ufs]\n");

	return PIN_KERNEL_IN_UFS;
}

int hb_get_aon_blk_type(void)
{
	int32_t i;
	bool board_detect = false;
	uint32_t strap_pin = U32_VAL(BOOTSTRAP_REG);
	uint32_t btype_lsb = U32_VAL(ADC_CH0);
	uint32_t btype_msb = U32_VAL(ADC_CH1);

	for(i = 0; i < (sizeof(hb_j6x_btype_list) / sizeof(struct hb_j6x_btype_node)); i++) {
		if ((btype_lsb == hb_j6x_btype_list[i].boardid_lsb) && (btype_msb == hb_j6x_btype_list[i].boardid_msb)) {
			board_detect = true;
			break;
		}
	}

	if (board_detect) {
		if(!strcmp(hb_j6x_btype_list[i].bootdevice, "strappin"))
			return PIN_KERNEL_IN_SEL(strap_pin);
		else if(!strcmp(hb_j6x_btype_list[i].bootdevice, "ufs"))
			return PIN_KERNEL_IN_UFS;
		else
			return PIN_KERNEL_IN_EMMC;
	} else {
			return PIN_KERNEL_IN_EMMC;
	}
}

int hb_get_boot_device(void)
{
	int32_t i;
	uint32_t btype_lsb, btype_msb;
	int32_t boot_device = PIN_KERNEL_IN_EMMC;
	bool board_detect = false;

	btype_lsb = boot_flags.boardid_adc_ch0;
	btype_msb = boot_flags.boardid_adc_ch1;
	for(i = 0; i < (sizeof(hb_j6x_btype_list) / sizeof(struct hb_j6x_btype_node)); i++) {
		if ((btype_lsb == hb_j6x_btype_list[i].boardid_lsb) && (btype_msb == hb_j6x_btype_list[i].boardid_msb)) {
			board_detect = true;
			break;
		}
	}
	if (board_detect) {
		if(!strcmp(hb_j6x_btype_list[i].bootdevice, "strappin"))
			boot_device = hb_get_boot_device_strappin();
		else if(!strcmp(hb_j6x_btype_list[i].bootdevice, "ufs"))
			boot_device = hb_get_boot_device_ufs();
		else
			boot_device = hb_get_boot_device_emmc();
	} else {
		boot_device = hb_get_boot_device_emmc();
	}

	return boot_device;
}

int hb_get_slot(void)
{
	if(boot_flags.system_slot > SLOT_MAX) {
		printf("error slot %d \n", boot_flags.system_slot);
		return -EIO;
	}
	return boot_flags.system_slot;
}


int hb_antirollbackversion_get(void)
{
	if (boot_flags.antirollback_a == boot_flags.antirollback_b)
		return boot_flags.antirollback_a;
	else if (boot_flags.system_slot == 0)
		return boot_flags.antirollback_a;
	else if (boot_flags.system_slot == 1)
		return boot_flags.antirollback_b;
	printf("error antirollback a: %lld b: %lld\n",
			boot_flags.antirollback_a, boot_flags.antirollback_b);
	return -1;
}


uint32_t hb_get_chipid(void)
{
	return boot_flags.chipid;
}

uint32_t hb_get_adc_code(void)
{
	return boot_flags.boardid_adc_ch0 << 4 | boot_flags.boardid_adc_ch1;
}

uint32_t hb_get_secure_lifecycle(void)
{
	return boot_flags.secure_lifecycle;
}

char *hb_get_soc_name(void)
{
	uint32_t i;
	for(i = 0; i < BOARD_TYPE_NUM; i++) {
		if (g_board_info[i].board_id == hb_get_adc_code()) {
			return g_board_info[i].soc_name;
		}
	}
	return "NONE";
}

char *hb_get_hw_name(void)
{
	uint32_t i;
	for(i = 0; i < BOARD_TYPE_NUM; i++) {
		if (g_board_info[i].board_id == hb_get_adc_code()) {
			return g_board_info[i].hw_name;
		}
	}
	return "NONE";
}

char *hb_get_version(void)
{
	uint32_t i;
	for(i = 0; i < BOARD_TYPE_NUM; i++) {
		if (g_board_info[i].board_id == hb_get_adc_code()) {
			return g_board_info[i].version;
		}
	}
	return "NONE";
}

char *hb_get_pcie_mode(void)
{
	uint32_t i;
	for(i = 0; i < BOARD_TYPE_NUM; i++) {
		if (g_board_info[i].board_id == hb_get_adc_code()) {
			return g_board_info[i].pcie_mode;
		}
	}
	return "NONE";
}

int32_t hb_get_socid(char *socid)
{
	char temp[9] = {0};
	u32 bank;
	u32 test;

	for (bank = 0; bank < 4; bank++) {
		regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
			HOBOT_SCI_BOARDUID + 4 * bank, &test);
			snprintf(temp, sizeof(temp), "%08x", test);
			strcat(socid, temp);
	}

	return 0;
}

int hb_get_boot_slot(void)
{
	int slot = -1;
#ifndef RELEASE_CODE_AFTER_BL31_REGMAP
	char *slot_str = NULL;
	slot_str = env_get("slot_ym");
	if (slot_str) {
		slot = hextoul(slot_str, NULL);
	} else {
		printf("get env slot_ym failed\n");
		slot = 0;
	}
#else
	regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
			HOBOT_SCI_SYSTEM_SLOT, &slot);
#endif
	return slot;
}

int hb_get_bootmode(void)
{
	int32_t strap_pin = boot_flags.strap_pin;
	if (PIN_AONBOOTINFO_VAILD(boot_flags.bootinfo) == PIN_BOOTINFO_IS_VAILD) {
		strap_pin &= ~0x1Fu;
		strap_pin |= boot_flags.bootinfo & 0x1Fu;
	}
	return PIN_BOOTMODE_IS_N(strap_pin);
}

int hb_check_secure_flags(void)
{
	int32_t bootmode = hb_get_bootmode();

	if ((bootmode == PIN_BOOTMODE_IS_1X) || (bootmode == PIN_BOOTMODE_IS_2X))
		return 1;
	else
		return 0;
}

int hb_get_boot_mode(void)
{
	uint32_t strap_pin = boot_flags.strap_pin;
	uint32_t bootcount = ROMBOOTCOUNT(boot_flags.bootcount);
	uint32_t ret = BOOT_MODE_FLASH;
	if (PIN_AONBOOTINFO_VAILD(boot_flags.bootinfo) == PIN_BOOTINFO_IS_VAILD) {
		strap_pin &= ~0x1Fu;
		strap_pin |= boot_flags.bootinfo & 0x1Fu;
	}
	if(bootcount > BOOTROM_BOOTCOUNT_FAILCOUNT_UART) {
		/* bootcount > 9 force uart boot*/
		ret = BOOT_MODE_UART;
		goto exit;
	} else if(bootcount > BOOTROM_BOOTCOUNT_FAILCOUNT_SERIAL) {
		/* bootcount > 8 force serial boot*/
		strap_pin |= (1 << 2);
	}

	if (PIN_BOOTSEC_IS_SERIAL(strap_pin)) {
		switch (PIN_2ND_SERIALSRC(strap_pin)) {
			case PIN_2ND_UART:
				ret = BOOT_MODE_UART;
				break;
			case PIN_2ND_CAN:
				ret = BOOT_MODE_CAN;
				break;
			case PIN_2ND_USB0:
			case PIN_2ND_USB1:
				ret = BOOT_MODE_USB;
				break;
			default:
				ret = BOOT_MODE_UNKNOWN;
				break;
		}
	}
exit:
	return ret;
}

int hb_get_bootcount(void)
{
	return boot_flags.bootcount;
}

uint32_t hb_get_boardidinfo(void)
{
	uint32_t boardid_t = 0;

#ifndef CONFIG_SPL_BUILD
	struct sci_boot_flags *boot_flags_p = (struct sci_boot_flags *)SCI_BOOT_FLAGS_BASE;
	boardid_t = boot_flags_p->boardid_adc_ch0 << 4 | boot_flags_p->boardid_adc_ch1;
#else
	boardid_t = U32_VAL(ADC_CH0) << 4 | U32_VAL(ADC_CH1);
#endif
	return boardid_t;
}
