#include "include/RunImage_Lld_Ddr.h"
#include <hb_info.h>
#include <mach/hb_aon.h>
#include <linux/err.h>
#include <scsi.h>
#include <mmc.h>
#include <asm/io.h>
#include <hobot/hb_reboot_reason_ctrl.h>

#define NOTICE(format, ...) printf("NOTICE: " format, ##__VA_ARGS__)
#define ERROR(format, ...) printf("ERROR: " format, ##__VA_ARGS__)

static struct ddr_para_out G_Ddr_Para_Out;

typedef enum {
    HYPER_SRC_ID = 0,
    FIRMWARE_SRC_ID,
    OPTEE_SRC_ID,
    UBOOT_SRC_ID,
    HW_SRC_ID,
    MCU_SRC_ID,
    SPL_SRC_ID,
    DDR_SRC_ID,
    SCP_SRC_ID,
    SBL_SRC_ID,
    HSM_SRC_ID,
    OS_SRC_ID = 0xf,
    MAX_SRC_ID,
} ResetSrcIdType;

#define RESET_REASON_SRC_OFFSET (12U)
#define RESET_REASON_SRC(n) ((n) << RESET_REASON_SRC_OFFSET)

#define RESET_REASON_BASE           (0xdead0000U)

#define RESET_REASON_SRC_HW          RESET_REASON_SRC(HW_SRC_ID)
#define RESET_REASON_SRC_MCU         RESET_REASON_SRC(MCU_SRC_ID)
#define RESET_REASON_SRC_SPL         RESET_REASON_SRC(SPL_SRC_ID)
#define RESET_REASON_SRC_FIRMWARE    RESET_REASON_SRC(FIRMWARE_SRC_ID)
#define RESET_REASON_SRC_OPTEE       RESET_REASON_SRC(OPTEE_SRC_ID)
#define RESET_REASON_SRC_UBOOT       RESET_REASON_SRC(UBOOT_SRC_ID)
#define RESET_REASON_SRC_DDR         RESET_REASON_SRC(DDR_SRC_ID)
#define RESET_REASON_SRC_OS          RESET_REASON_SRC(OS_SRC_ID)
#define RESET_REASON_SRC_SCP         RESET_REASON_SRC(SCP_SRC_ID)
#define RESET_REASON_SRC_SBL         RESET_REASON_SRC(SBL_SRC_ID)
#define RESET_REASON_SRC_HSM         RESET_REASON_SRC(HSM_SRC_ID)


/**
* @brief            Reset Reason ID
*/
#define RESET_REASON_REBOOT         (RESET_REASON_BASE + (uint32_t)0x1)
#define RESET_REASON_PANIC          (RESET_REASON_BASE + (uint32_t)0x2)
#define RESET_REASON_WDT            (RESET_REASON_BASE + (uint32_t)0x3)
#define RESET_REASON_HEART_LOST     (RESET_REASON_BASE + (uint32_t)0x4)
#define RESET_REASON_FCHM           (RESET_REASON_BASE + (uint32_t)0x5)
#define RESET_REASON_DEEPSLEEP      (RESET_REASON_BASE + (uint32_t)0x6)
#define RESET_REASON_HWRESET        (RESET_REASON_BASE + (uint32_t)0x7)
#define RESET_REASON_TRAINFAIL      (RESET_REASON_BASE + (uint32_t)0x8)
#define RESET_REASON_BIST           (RESET_REASON_BASE + (uint32_t)0x9)
#define RESET_REASON_IMAGEERR       (RESET_REASON_BASE + (uint32_t)0xa)
#define RESET_REASON_FCHM_HARD      (RESET_REASON_BASE + (uint32_t)0xb)
#define RESET_REASON_BDISO          (RESET_REASON_BASE + (uint32_t)0xc)
#define RESET_REASON_OFFSLEEP       (RESET_REASON_BASE + (uint32_t)0xd)
#define RESET_REASON_MAINREBOOT     (RESET_REASON_BASE + (uint32_t)0xf)
#define RESET_REASON_INVALIDTEMP    (RESET_REASON_BASE + (uint32_t)0x10)
#define RESET_REASON_LIGHTSLEEP     (RESET_REASON_BASE + (uint32_t)0x11)
#define RESET_REASON_POR            (RESET_REASON_BASE + (uint32_t)0xff)

static uint32_t ddr_could_reset_micron_pstore_reboot_reason[] = {
	(RESET_REASON_SRC_SCP | RESET_REASON_MAINREBOOT), 	/* mainreboot */
	(RESET_REASON_SRC_SCP | RESET_REASON_OFFSLEEP), 	/* offsleep */
	(RESET_REASON_SRC_HW | RESET_REASON_POR), 		/* poweroff */
	(RESET_REASON_SRC_HW | RESET_REASON_HWRESET), 		/* hwreset */
	(RESET_REASON_SRC_MCU | RESET_REASON_REBOOT), 		/* mreboot */
	(RESET_REASON_SRC_SCP | RESET_REASON_LIGHTSLEEP), 	/* lightsleep */
	(RESET_REASON_SRC_SCP | RESET_REASON_DEEPSLEEP), 	/* deepsleep */
	(RESET_REASON_SRC_SCP | RESET_REASON_REBOOT), 		/* scpreboot */
	(RESET_REASON_SRC_SPL | RESET_REASON_REBOOT), 		/* splreboot */
	(RESET_REASON_SRC_FIRMWARE | RESET_REASON_REBOOT), 	/* freboot */
	(RESET_REASON_SRC_OPTEE | RESET_REASON_REBOOT), 	/* oreboot */
	(RESET_REASON_SRC_UBOOT | RESET_REASON_REBOOT), 	/* ureboot */
	(RESET_REASON_SRC_OS | RESET_REASON_REBOOT), 		/* kreboot */
};

static uint32_t known_reset_reason[] = {
	(RESET_REASON_SRC_HW | RESET_REASON_POR),		/* poweroff */
	(RESET_REASON_SRC_HW | RESET_REASON_HWRESET),		/* hwreset */
	(RESET_REASON_SRC_DDR | RESET_REASON_TRAINFAIL),	/* ddrtrainfail */
	(RESET_REASON_SRC_HW | RESET_REASON_WDT),		/* pmicwdt */
	(RESET_REASON_SRC_MCU | RESET_REASON_REBOOT),		/* mreboot */
	(RESET_REASON_SRC_MCU | RESET_REASON_PANIC),		/* mpanic */
	(RESET_REASON_SRC_MCU | RESET_REASON_WDT),		/* mwdt */
	(RESET_REASON_SRC_MCU | RESET_REASON_HEART_LOST),	/* mhlost */
	(RESET_REASON_SRC_MCU | RESET_REASON_FCHM),		/* mfchm */
	(RESET_REASON_SRC_SCP | RESET_REASON_DEEPSLEEP),	/* deepsleep */
	(RESET_REASON_SRC_SCP | RESET_REASON_LIGHTSLEEP),	/* lightsleep */
	(RESET_REASON_SRC_SCP | RESET_REASON_REBOOT),		/* scpreboot */
	(RESET_REASON_SRC_SPL | RESET_REASON_REBOOT),		/* splreboot */
	(RESET_REASON_SRC_SPL | RESET_REASON_PANIC),		/* splpanic */
	(RESET_REASON_SRC_FIRMWARE | RESET_REASON_REBOOT),	/* freboot */
	(RESET_REASON_SRC_FIRMWARE | RESET_REASON_PANIC),	/* fpanic */
	(RESET_REASON_SRC_OPTEE | RESET_REASON_REBOOT),		/* oreboot */
	(RESET_REASON_SRC_OPTEE | RESET_REASON_PANIC),		/* opanic */
	(RESET_REASON_SRC_UBOOT | RESET_REASON_REBOOT),		/* ureboot */
	(RESET_REASON_SRC_UBOOT | RESET_REASON_PANIC),		/* upanic */
	(RESET_REASON_SRC_OS | RESET_REASON_REBOOT),		/* kreboot */
	(RESET_REASON_SRC_OS | RESET_REASON_PANIC),		/* kpanic */
	(RESET_REASON_SRC_SCP | RESET_REASON_BIST),		/* lmbistfail */
	(RESET_REASON_SRC_FIRMWARE | RESET_REASON_BIST),	/* lmbistfail */
	(RESET_REASON_SRC_SBL | RESET_REASON_PANIC),		/* sblpanic */
	(RESET_REASON_SRC_SBL | RESET_REASON_IMAGEERR),		/* sblimageerr */
	(RESET_REASON_SRC_SBL | RESET_REASON_REBOOT),		/* sblreboot */
	(RESET_REASON_SRC_HW | RESET_REASON_FCHM_HARD),		/* fchmhard */
	(RESET_REASON_SRC_MCU | RESET_REASON_BDISO),		/* mbdiso */
	(RESET_REASON_SRC_SCP | RESET_REASON_OFFSLEEP),		/* offsleep */
	(RESET_REASON_SRC_SCP | RESET_REASON_MAINREBOOT),	/* mainreboot */
	(RESET_REASON_SRC_SCP | RESET_REASON_INVALIDTEMP),	/* invalidtemp */
	(RESET_REASON_SRC_HSM | RESET_REASON_PANIC),		/* hsmpanic */
	(RESET_REASON_SRC_HSM | RESET_REASON_FCHM),		/* hsmfchm */
};

typedef struct {
    volatile uint32_t SrcId;
    volatile uint32_t ResetReason;
    volatile uint32_t ResetRaw;
    volatile uint64_t TimeStamp;
    volatile uint32_t Res[2];
} ResetReasonDetailsType;

static uint32_t reset_reason_is_unknown(uint32_t reason_raw)
{
	uint32_t i;
	for (i = 0; i < ARRAY_SIZE(known_reset_reason); i++) {
		if (reason_raw == known_reset_reason[i]) {
			return 0U;
		}
	}

	return 1U;
}

static uint32_t ddr_should_maintain_pstore(void)
{
#define RESETREASON_SAVE_ADDR (0x232175a0)

	ResetReasonDetailsType *ResetReasonDetails = (ResetReasonDetailsType *)RESETREASON_SAVE_ADDR;
	uint32_t ResetReason = ResetReasonDetails->ResetReason;
	uint32_t reset_reason_src = ResetReasonDetails->ResetRaw;
	uint32_t reason_raw = reset_reason_src | ResetReason;

	if (reason_raw == 0) {
		return 0;
	}

	if (reset_reason_is_unknown(reason_raw)) {
		return 0;
	}

	for (int i = 0; i < ARRAY_SIZE(ddr_could_reset_micron_pstore_reboot_reason); i++) {
		if (reason_raw == ddr_could_reset_micron_pstore_reboot_reason[i]) {
			return 0;
		}
	}

	NOTICE("reason_raw = 0x%x, should maintain pstore\n", reason_raw);
	return 1;
}

static uint32_t ddr_should_maintain_ramdump(void)
{
#define RESETREASON_SAVE_ADDR (0x232175a0)

	ResetReasonDetailsType *ResetReasonDetails = (ResetReasonDetailsType *)RESETREASON_SAVE_ADDR;
	uint32_t ResetReason = ResetReasonDetails->ResetReason;
	uint32_t reset_reason_src = ResetReasonDetails->ResetRaw;
	uint32_t reason_raw = reset_reason_src | ResetReason;

	if (reason_raw != HB_REBOOT_REASON_KPANIC) {
		return 0;
	}

	NOTICE("reason_raw = 0x%x, should maintain ramdump\n", reason_raw);
	return 1;
}

static inline int32_t DDR_Init_Parse(hb_module_t** hb_m, struct ddr_init *init, uintptr_t boot_addr)
{
    if (!hb_m | !init) {
        return HB_MODULE_ERROR_INVAL;
    }

    ENTRY_POINT entry = (ENTRY_POINT)boot_addr;

    *hb_m = entry();
    if (!*hb_m)
        return -DDR_PIE_RELOC_FAILED;

    return (*hb_m)->init(*hb_m, init);
}

static uint32_t DDR_Read_Adc_Code(void)
{
	uint32_t ddr_code = U32_VAL(ADC_CH2);
	NOTICE("%s: %u\n", __func__, ddr_code);
	return ddr_code;
}

#ifdef CONFIG_HOBOT_J6P
static uint32_t DDR_Read_Sys_Status(void)
{
	uint32_t ddr_status = DDRSYS_SYS_EN;

	if (U32_VAL(CHIP_PG_MAP) & BIT(PGMAP_DDR))
		ddr_status = DDRSYS_SYS_PG; //ddr sys is partial good
	else
		ddr_status = DDRSYS_SYS_EN;

	NOTICE("%s: %u\n", __func__, ddr_status);
	return ddr_status;
}
#endif

static int32_t RunImage_Lld_GetDefaultDdrPara(struct ddr_para *DdrParaPtr)
{
	if (NULL == DdrParaPtr)
	{
		return -1;
	}

	DdrParaPtr->para_in.boot_freq = 6400;
#ifdef CONFIG_HOBOT_J6P
	DdrParaPtr->para_in.init_sys = DDR_Read_Sys_Status();         /* ddr sys enable, bit effective */
#else
	DdrParaPtr->para_in.init_sys = DDRSYS_SYS_EN;         /* ddr sys enable, bit effective */
#endif
	DdrParaPtr->para_in.ddr_adc = DDR_Read_Adc_Code();         /* get ddr vol from adc */
	DdrParaPtr->para_in.inline_ecc = 0;                   /* no use now */
	DdrParaPtr->para_in.inlv_mode = DDRSYS_INLV_MODE;
	DdrParaPtr->para_in.inlv_pattern = DDRSYS_INLV_PATTERN;
	DdrParaPtr->para_in.spread = 0;                       /* spread spectrum param */
	DdrParaPtr->para_in.divval = 0;                       /* spread spectrum param */
	DdrParaPtr->para_in.downspread = 0;                   /* spread spectrum param */
	DdrParaPtr->para_in.buffer_addr = DDR_PARAM_SRAM_ADDR;     /* ddr param addr, if 0 normal boot else quick boot */
	DdrParaPtr->para_in.buffer_size = DDR_QUICKBOOT_LEN;           /* ddr param len, if 0 normal boot else quick boot */
	DdrParaPtr->para_in.ioretention_buffer_addr = AON_SRAM_DDR_RESUME_PARAM;    /* ddr param addr in aonsram for ddr resume */
	DdrParaPtr->para_in.ioretention_buffer_size = AON_SRAM_DDR_RESUME_SIZE;     /* ddr param size in aonsram for ddr resume */

	if (ddr_should_maintain_pstore()) {
		DdrParaPtr->para_in.misc_flag |= BIT(DDR_MAINTAIN_PSTORE_BIT);
	} else {
		DdrParaPtr->para_in.misc_flag &= ~BIT(DDR_MAINTAIN_PSTORE_BIT);
	}

	if (ddr_should_maintain_ramdump()) {
		DdrParaPtr->para_in.misc_flag |= BIT(DDR_MAINTAIN_RAMDUMP_BIT);
	} else {
		DdrParaPtr->para_in.misc_flag &= ~BIT(DDR_MAINTAIN_RAMDUMP_BIT);
	}

	return 0;
}

static uint32_t hb_get_blk_type(void)
{
	return hb_get_aon_blk_type();
}

static int32_t hb_blk_init_scsi(void)
{
	return scsi_scan(false);
}

static int32_t hb_blk_init_mmc(void)
{
	struct mmc *mmc;

	mmc_initialize(NULL);
	mmc = find_mmc_device(0);
	if (IS_ERR_OR_NULL(mmc))
		return -ENODEV;

	return mmc_init(mmc);
}

#define BOOTINFO_LBA		0U
#define BOOTINFO_LBA_COUNT	1U
#define BOOTINFO_MAGIC		0xefbeaddeU
static lbaint_t hb_blk_get_quickboot_location(struct blk_desc *block_dev)
{
	unsigned long count;
	void *buffer = (void *)DDR_PARAM_SRAM_ADDR;
	u32 quickboot_magic, quickboot_start_lba, quickboot_end_lba;

	printf("%s\n", __func__);
	count = blk_dread(block_dev, (lbaint_t)BOOTINFO_LBA, (lbaint_t)BOOTINFO_LBA_COUNT, buffer);
	printf("%s:%d read sector: %08lx, blkcnt: %ld ret: %ld\n", __func__, __LINE__, (lbaint_t)BOOTINFO_LBA, (lbaint_t)BOOTINFO_LBA_COUNT, count);
	quickboot_magic = readl(DDR_PARAM_SRAM_ADDR);
	quickboot_start_lba = readl(DDR_PARAM_SRAM_ADDR + 4);
	quickboot_end_lba = readl(DDR_PARAM_SRAM_ADDR + 8);
	printf("bootinfo magic=%#08x\n", quickboot_magic);
	printf("bootinfo quickboot_start_lba=%#08x\n", quickboot_start_lba);
	printf("bootinfo quickboot_end_lba=%#08x\n", quickboot_end_lba);
	if (quickboot_magic == BOOTINFO_MAGIC)
		return quickboot_start_lba;
	else
		return (lbaint_t)0;
}

static int32_t hb_blk_init_for_quickboot(struct blk_desc **quickboot_block_dev, lbaint_t *quickboot_start_lba)
{
	int32_t ret = 0;
	uint32_t blk_type = 0u;
	lbaint_t sector = 0U;
	struct blk_desc *block_dev = NULL;

	blk_type = hb_get_blk_type();
	if (blk_type == 1u) {
		ret = hb_blk_init_mmc();
		if (ret) {
			printf("hb_blk_init_mmc failed\n");
			return -ENODEV;
		}
		block_dev = blk_get_devnum_by_type(IF_TYPE_MMC, 0);
		if (IS_ERR_OR_NULL(block_dev))
			return -ENODEV;
	} else {
		ret = hb_blk_init_scsi();
		if (ret) {
			printf("hb_blk_init_ufs failed\n");
			return -ENODEV;
		}
		block_dev = blk_get_devnum_by_type(IF_TYPE_SCSI, 0);
		if (IS_ERR_OR_NULL(block_dev))
			return -ENODEV;
	}
	sector = hb_blk_get_quickboot_location(block_dev);
	if (sector == 0U)
		return -EINVAL;
	else {
		*quickboot_start_lba = sector;
		*quickboot_block_dev = block_dev;
	}

	return ret;
}

static int32_t hb_blk_quickboot_io(struct blk_desc *block_dev, lbaint_t quickboot_start_lba, int io)
{
	unsigned long count;
	lbaint_t blkcnt;
	uint32_t blk_type = 0u;
	void *buffer = (void *)DDR_PARAM_SRAM_ADDR;

	blk_type = hb_get_blk_type();
	if (blk_type == 1u)
		blkcnt = MMC_QUICKBOOT_PARA_BLK; /* for mmc ddr quick boot */
	else
		blkcnt = UFS_QUICKBOOT_PARA_BLK; /* for ufs ddr quick boot */

	if (io == 0) {
		count = blk_dread(block_dev, quickboot_start_lba, blkcnt, buffer);
		printf("%s:%d read sector: %08lx, blkcnt: %ld ret: %ld\n", __func__, __LINE__, quickboot_start_lba, blkcnt, count);
	} else {
		count = blk_dwrite(block_dev, quickboot_start_lba, blkcnt, buffer);
		printf("%s:%d write sector: %08lx, blkcnt: %ld ret: %ld\n", __func__, __LINE__, quickboot_start_lba, blkcnt, count);
	}
	if (count == blkcnt)
		return 0;
	else
		return -EIO;
}

static int32_t DDR_Read_Quickbootpara_From_Fls(struct blk_desc *block_dev, lbaint_t quickboot_start_lba, int32_t quickboot_status)
{
	if (quickboot_status == 0)
		return hb_blk_quickboot_io(block_dev, quickboot_start_lba, 0);
	else
		return -EIO;
}

static int32_t DDR_Write_Param_To_Fls(struct blk_desc *block_dev, lbaint_t quickboot_start_lba, int32_t quickboot_status)
{
	if (quickboot_status == 0)
		return hb_blk_quickboot_io(block_dev, quickboot_start_lba, 1);
	else
		return -EIO;
}


static void RunImage_Lld_GetDDR_Param(void)
{
    int32_t i = 0;
    struct ddr_version_info *Ddrc_VersionInfo;
    struct ddr_version_info *Ddrp_VersionInfo;

    /* for ddrc version info */
    Ddrc_VersionInfo = (struct ddr_version_info *)DDRC_VERSION_INFO_ADDR;
    for (i = 0; i < 32; i++)
    {
        Ddrc_VersionInfo->sw_version[i] = G_Ddr_Para_Out.ddrc_version_info->sw_version[i];
        Ddrc_VersionInfo->build_time[i] = G_Ddr_Para_Out.ddrc_version_info->build_time[i];
        Ddrc_VersionInfo->commit_info[i] = G_Ddr_Para_Out.ddrc_version_info->commit_info[i];
    }
    /* for ddrp version info */
    Ddrp_VersionInfo = (struct ddr_version_info *)DDRP_VERSION_INFO_ADDR;
    for (i = 0; i < 32; i++)
    {
        Ddrp_VersionInfo->sw_version[i] = G_Ddr_Para_Out.ddrp_version_info->sw_version[i];
        Ddrp_VersionInfo->build_time[i] = G_Ddr_Para_Out.ddrp_version_info->build_time[i];
        Ddrp_VersionInfo->commit_info[i] = G_Ddr_Para_Out.ddrp_version_info->commit_info[i];
    }
	printf("spl set ddr version info done\n");
    return;
}

int32_t RunImage_Lld_RunInitDDR(uintptr_t DDR_InitFWAddr)
{
	int32_t RetVal = 0;
	hb_module_t *hb_m;
	static struct ddr_ops ops = {(void *)printf, NULL};
	static struct ddr_init init;
	static struct ddr_para para = {0};
	int32_t ret = 0;
	lbaint_t quickboot_start_lba = 0U;
	struct blk_desc *block_dev = NULL;
	int32_t quickboot_status = -1;

	NOTICE("%s\n", __func__);

    // add ddr bin check, read DDR_InitFWAddr = id
    RunImage_Lld_GetDefaultDdrPara(&para);

	quickboot_status = hb_blk_init_for_quickboot(&block_dev, &quickboot_start_lba);
    // RetVal = DDR_Read_Param_From_Fls();
    if (0 != DDR_Read_Quickbootpara_From_Fls(block_dev, quickboot_start_lba, quickboot_status))
    {
        para.para_in.buffer_addr = 0;
        para.para_in.buffer_size = 0;
        NOTICE("load ddr para from fls failed, use ddr normal mode\r\n");
    }
    NOTICE("begin parser hobot ddr\r\n");
    ret = DDR_Init_Parse(&hb_m, &init, DDR_InitFWAddr);
    if (ret) {
            ERROR("parser ddr sleep failed, ret is %d\r\n", ret);
            return -1;
    }

    NOTICE("begin register ops into ddr\r\n");
    init.p_ddr_register_ops(&ops);

    NOTICE("begin init ddr, freq:%d mode:%d\r\n", para.para_in.boot_freq, para.para_in.inlv_mode);
    ret = init.p_ddr_init(&para);
    if (ret)
    {
        ERROR("init ddr failed\r\n");
		hb_spl_set_ddr_label(DDR_INIT_FAILED);
        return -1;
	} else {
		hb_spl_set_ddr_label(DDR_INIT_SUCCESS);
	}
    NOTICE("update_quickboot_para %d\r\n", para.para_out.update_quickboot_para);
    if (para.para_out.update_quickboot_para)
    {
        // RetVal = DDR_Write_Param_To_Fls();
        if (0 != DDR_Write_Param_To_Fls(block_dev, quickboot_start_lba, quickboot_status))
        {
            ERROR("update ddr para failed\r\n");
        }
    }
    G_Ddr_Para_Out = para.para_out;

    hb_spl_set_ddr_bank(&G_Ddr_Para_Out);
    NOTICE("ddrc sw_version: %s\r\n", G_Ddr_Para_Out.ddrc_version_info->sw_version);
    NOTICE("ddrc build_time: %s\r\n", G_Ddr_Para_Out.ddrc_version_info->build_time);
    NOTICE("ddrc commit_info: %s\r\n", G_Ddr_Para_Out.ddrc_version_info->commit_info);
    NOTICE("ddrp sw_version: %s\r\n", G_Ddr_Para_Out.ddrp_version_info->sw_version);
    NOTICE("ddrp build_time: %s\r\n", G_Ddr_Para_Out.ddrp_version_info->build_time);
    NOTICE("ddrp commit_info: %s\r\n", G_Ddr_Para_Out.ddrp_version_info->commit_info);
    NOTICE("init ddr done\r\n");

	(void)RunImage_Lld_GetDDR_Param();

    return RetVal;
}


int32_t RunImage_Lld_RunResumeDDR(uintptr_t DDR_InitFWAddr)
{
    int32_t RetVal = 0;
    hb_module_t *hb_m;
    static struct ddr_ops ops = {(void *)printf, NULL};
    static struct ddr_init init;
    static struct ddr_para para = {0};
    struct ddr_misc_handle* misc_handle = NULL;
    int32_t ret = 0;

	NOTICE("%s\n", __func__);
    // add ddr bin check, read DDR_InitFWAddr = id
    RunImage_Lld_GetDefaultDdrPara(&para);

    NOTICE("begin parser hobot ddr\r\n");
    ret = DDR_Init_Parse(&hb_m, &init, DDR_InitFWAddr);
    if (ret) {
            ERROR("parser ddr sleep failed, ret is %d\r\n", ret);
            return -1;
    }
    NOTICE("begin register ops into ddr\r\n");
    init.p_ddr_register_ops(&ops);

    NOTICE("begin get misc handle ddr, freq:%d mode:%d\r\n", para.para_in.boot_freq, para.para_in.inlv_mode);
    if (init.p_get_ddr_misc_handle == NULL) {
        ERROR("p_get_ddr_misc_handle null\r\n");
        return ret;
    }

    ret = init.p_get_ddr_misc_handle((void **)&misc_handle);
    if (ret) {
            ERROR("p_get_ddr_misc_handle failed\r\n");
            return ret;
    }

    if (misc_handle == NULL ||
        misc_handle->p_ddr_resume == NULL) {
         ERROR("ddr misc handle is not support ddr resume\r\n");
        return ret;
    }

    ret = misc_handle->p_ddr_resume(&para);
    if (ret) {
        ERROR("p_ddr_resume failed\r\n");
		hb_spl_set_ddr_label(DDR_INIT_FAILED);
        return ret;
	} else {
		hb_spl_set_ddr_label(DDR_INIT_SUCCESS);
	}

    NOTICE("resume ddr done\r\n");

    return RetVal;
}
