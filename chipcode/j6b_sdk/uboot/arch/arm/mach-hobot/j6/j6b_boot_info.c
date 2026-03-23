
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
#include <mach/hb_j6b_aon.h>
#include <linux/arm-smccc.h>

#define PIN_STRAP_BOOTSRC(x)	(((x) >> 1) & 0x3)
#define BOOTSRC_NOR     0x0
#define BOOTSRC_SERIAL  0x1
#define BOOTSRC_EMMC    0x2
#define BOOTSRC_NAND    0x3

#define PIN_STRAP_SERIALSRC(x) 	 	((x) & 0x1)
#define SERIALSRC_UART  0x0
#define SERIALSRC_CAN   0x1


static struct sci_boot_flags boot_flags;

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
	debug("boot_flags.soc_name %s\n", boot_flags_p->soc_name);
	debug("boot_flags.hw_name %s\n", boot_flags_p->hw_name);
	debug("boot_flags.version %s\n", boot_flags_p->version);
	debug("boot_flags.pcie_mode %s\n", boot_flags_p->pcie_mode);
	debug("boot_flags.bootsrc %s\n", boot_flags_p->bootsrc);
	debug("boot_flags.fdt_feat %s\n", boot_flags_p->fdt_feat);
	debug("boot_flags.pxe_label %s\n", boot_flags_p->pxe_label);

	for (i = 0; i < J6X_CFG_MAX_DDR_BANK; i++) {
		if (boot_flags_p->ddr_bank[i].size == 0)
			break;
		debug("ddr_bank[%d].start = %llx\n", i, boot_flags_p->ddr_bank[i].start);
		debug("ddr_bank[%d].size = %llx\n", i, boot_flags_p->ddr_bank[i].size);
		debug("ddr_bank[%d].info = %x\n", i, boot_flags_p->ddr_bank[i].info);
	}
}

static void hb_fetch_boardinfo(struct sci_boot_flags *boot_flags_p)
{
	int node;
	int found = 0;
	unsigned int boardid, targetid;
	const fdt32_t *bd_prop;
	const char *pxe_label, *fdt_feat, *soc_name, *hw_name, *version, *pcie_mode, *bootsrc;

	targetid = U32_VAL(ADC_CH0);
	printf("hb_fetch_boardinfo targetid[%#08x]\n", targetid);

	node = fdt_path_offset(gd->fdt_blob, "/board_cfg");
	if (node < 0) {
		panic("%s: could not get a board_cfg node\n", __func__);
	}

	for (node = fdt_first_subnode(gd->fdt_blob, node); node >= 0; node = fdt_next_subnode(gd->fdt_blob, node)) {
		bd_prop = fdt_getprop(gd->fdt_blob, node, "boardid", NULL);
		if (!bd_prop) {
			printf("could not get a boardid node\n");
			continue;
		}
		boardid = fdt32_to_cpu(*bd_prop);
		if (boardid == targetid) {
			found = 1;
			break;
		} else {
			continue;
		}
	}

	if (found) {
		soc_name = fdt_getprop(gd->fdt_blob, node, "soc_name", NULL);
		hw_name = fdt_getprop(gd->fdt_blob, node, "hw_name", NULL);
		version = fdt_getprop(gd->fdt_blob, node, "version", NULL);
		pcie_mode = fdt_getprop(gd->fdt_blob, node, "pcie_mode", NULL);
		fdt_feat = fdt_getprop(gd->fdt_blob, node, "fdt_feat", NULL);
		pxe_label = fdt_getprop(gd->fdt_blob, node, "pxe_label", NULL);
		bootsrc = fdt_getprop(gd->fdt_blob, node, "bootsrc", NULL);
		if (!soc_name || !hw_name || !version || !pcie_mode || !fdt_feat || !pxe_label || !bootsrc) {
			panic("%s: hb fetch all boardinfo failed\n", __func__);
		}

		memcpy(boot_flags_p->soc_name, soc_name, strlen(soc_name)+1);
		memcpy(boot_flags_p->pcie_mode, pcie_mode, strlen(pcie_mode)+1);
		memcpy(boot_flags_p->hw_name, hw_name, strlen(hw_name)+1);
		memcpy(boot_flags_p->version, version, strlen(version)+1);
		memcpy(boot_flags_p->bootsrc, bootsrc, strlen(bootsrc)+1);
		memcpy(boot_flags_p->fdt_feat, fdt_feat, strlen(fdt_feat)+1);
		memcpy(boot_flags_p->pxe_label, pxe_label, strlen(pxe_label)+1);
	} else {
		panic("%s: unsupported boardid[%#x]\n", __func__, targetid);
	}

	return;
}

void hb_spl_set_sci_boot_flags(void)
{
	struct sci_boot_flags *boot_flags_p = (struct sci_boot_flags *)SCI_BOOT_FLAGS_BASE;

	boot_flags_p->magic = SCI_BOOT_FLAGS_MAGIC_LEN;
	boot_flags_p->partition_offset = 0;
	boot_flags_p->run_mode = 0;
	boot_flags_p->bl32_entry = OPTEE_IMAGE_ADDR;
	boot_flags_p->bl33_entry = UBOOT_IMAGE_ADDR;
	boot_flags_p->dtb_entry = BL31_DTB_ADDR;
	boot_flags_p->bl32_entry_alt = 0;
	boot_flags_p->scmi_shm_base = U32_VAL(SPL_INFO_SHM_BASE);
	boot_flags_p->scmi_shm_size = U32_VAL(SPL_INFO_SHM_SIZE);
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
	boot_flags_p->pg_map = U32_VAL(CHIP_PG_MAP);
	boot_flags_p->boarduid[0] = U32_VAL(CHIP_ID_BOARDUID0);
	boot_flags_p->boarduid[1] = U32_VAL(CHIP_ID_BOARDUID1);
	boot_flags_p->boarduid[2] = U32_VAL(CHIP_ID_BOARDUID2);
	boot_flags_p->boarduid[3] = U32_VAL(CHIP_ID_BOARDUID3);
	boot_flags_p->secboot_label = U32_VAL(SECURE_DEBUG_SECURE_LABLE);
	boot_flags_p->bootinfo = U32_VAL(BOOTROM_BOOTINFO_REG);
	boot_flags_p->bootcount = hb_get_boot_trycnt();
	boot_flags_p->secure_lifecycle = U32_VAL(SECURE_LIFECYCLE);
	hb_fetch_boardinfo(boot_flags_p);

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
	debug("system_slot: %x adc_boardinfo: %x\n", boot_flags.system_slot, boot_flags.boardid_adc_ch0);
	debug("strap_pin = 0x%x bootinfo = 0x%x bootcount = 0x%x\r\n", boot_flags.strap_pin, boot_flags.bootinfo, boot_flags.bootcount);
	ret = 0;
err:
	return ret;
}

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

int hb_get_boot_device(void)
{
	int32_t boot_device = PIN_KERNEL_IN_UFS;

	if(!strcmp(boot_flags.bootsrc, "strappin"))
		boot_device = hb_get_boot_device_strappin();
	else if(!strcmp(boot_flags.bootsrc, "emmc"))
		boot_device = hb_get_boot_device_emmc();
	else
		boot_device = hb_get_boot_device_ufs();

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
	return boot_flags.boardid_adc_ch0;
}

uint32_t hb_get_secure_lifecycle(void)
{
	return boot_flags.secure_lifecycle;
}

char *hb_get_soc_name(void)
{
	return boot_flags.soc_name;
}

char *hb_get_hw_name(void)
{
	return boot_flags.hw_name;
}

char *hb_get_version(void)
{
	return boot_flags.version;
}

char *hb_get_pcie_mode(void)
{
	return boot_flags.pcie_mode;
}

char *hb_get_pxe_lable(void)
{
	return boot_flags.pxe_label;
}

char *hb_get_fdt_feat(void)
{
	struct sci_boot_flags *boot_flags_tmp = (struct sci_boot_flags *)BOOT_FLAGS_ADDR;
	return boot_flags_tmp->fdt_feat;
}

int32_t hb_get_socid(char *socid)
{
	char temp[9] = {0};
	u32 bank;
	u32 test;

	for (bank = 0; bank < 4; bank++) {
		test= boot_flags.boarduid[bank];
		snprintf(temp, sizeof(temp), "%08x", test);
		strcat(socid, temp);
	}

	return 0;
}

int hb_get_boot_slot(void)
{
	return boot_flags.system_slot;
}

int hb_get_bootmode(void)
{
	int32_t strap_pin = boot_flags.strap_pin;
#if 0
	if (PIN_AONBOOTINFO_VAILD(boot_flags.bootinfo) == PIN_BOOTINFO_IS_VAILD) {
		strap_pin &= ~0x1Fu;
		strap_pin |= boot_flags.bootinfo & 0x1Fu;
	}
#endif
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

#define CURSLOT_IDX_BLKA      0
#define CURSLOT_IDX_BLKB      1
#define CURSLOT_IDX_BLKR      2
#define CURSLOT_IDX_SERIAL    3
#define CURSLOT_IDX_UART      4
int hb_get_boot_mode(void)
{
#ifndef CONFIG_SPL_BUILD
	uint32_t strap_pin = boot_flags.strap_pin;
#else
	uint32_t strap_pin = U32_VAL(BOOTSTRAP_REG);
#endif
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
				ret = BOOT_MODE_UNKNOWN;
				break;
		}
	}
	return ret;
}

int hb_get_bootcount(void)
{
	return boot_flags.bootcount;
}

uint64_t hb_get_low_bank_top(void)
{
	struct sci_boot_flags *boot_flags_tmp = (struct sci_boot_flags *)BOOT_FLAGS_ADDR;

	return boot_flags_tmp->ddr_bank[0].start + boot_flags_tmp->ddr_bank[0].size - 1;
}

int hb_get_boot_trylimit(void)
{
	uint32_t trylimit = (U32_VAL(BOOTROM_COUNT_REG) >> 14) & 0x7; //bit[16-14]

	return trylimit;
}

int hb_get_boot_trycnt(void)
{
	uint32_t trycnt = (U32_VAL(BOOTROM_COUNT_REG) >> 11) & 0x7; //bit[13-11]

	return trycnt;
}

void hb_check_load_retry(uint32_t trycnt)
{
	uint32_t trylimit;
	uint32_t bootinfo_reg2 = U32_VAL(BOOTROM_COUNT_REG);

	trylimit = hb_get_boot_trylimit();
	printf("hb_get_boot_trylimit=[%d], trycnt=[%d]\n", trylimit, trycnt);
	if (trycnt > trylimit) {
		/* reset old cnt */
		bootinfo_reg2 = bootinfo_reg2 & ~(BIT(11) | BIT(12) | BIT(13));
		/* Set trycnt = trylimit */
		bootinfo_reg2 = bootinfo_reg2 | (trylimit << 11);
		WRITE_U32_VAL(bootinfo_reg2, BOOTROM_COUNT_REG);
		panic("error load image after retry %d\n", trycnt);
	}
}

void hb_increase_boot_trycnt(void)
{
	uint32_t bootinfo_reg2 = U32_VAL(BOOTROM_COUNT_REG);
	uint32_t trycnt = hb_get_boot_trycnt();	//bit[13-11]

	printf("%s\n", __func__);
	trycnt += 1;
	if (trycnt >= 7) {
		trycnt = 7;	// avoid large than 3 bit
	}
	bootinfo_reg2 = bootinfo_reg2 & ~(BIT(11) | BIT(12) | BIT(13)); /* mask old cnt */
	bootinfo_reg2 = bootinfo_reg2 | (trycnt << 11);	/* load new cnt */
	WRITE_U32_VAL(bootinfo_reg2, BOOTROM_COUNT_REG);
}

int hb_clear_boot_trycnt(void)
{
	struct arm_smccc_res res;

	arm_smccc_smc(0x82000009, 0, BOOTROM_COUNT_REG, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		printf("read aon bootcnt failed, ret = %ld\n", res.a0);
		return -1;
	}

	arm_smccc_smc(0x82000009, 2, BOOTROM_COUNT_REG, 0, (BIT(11) | BIT(12) | BIT(13)), 0, 0, 0, &res);
	if (res.a0 != 0) {
		printf("write aon bootcnt failed, ret = %ld\n", res.a0);
		return -1;
	}

	arm_smccc_smc(0x82000009, 0, BOOTROM_COUNT_REG, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		printf("read aon bootcnt failed, ret = %ld\n", res.a0);
		return -1;
	}

	return 0;
}
