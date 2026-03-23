/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <asm/io.h>
#include <linux/delay.h>
#include <time.h>
#include <hobot/hb_reboot_reason_ctrl.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#if defined(CONFIG_HOBOT_J6E) || defined(CONFIG_HOBOT_J6P)
	#define RESETREASON_SAVE_ADDR 		(0x232175a0)
#else
	#define RESETREASON_SAVE_ADDR 		(0x20144044U)
#endif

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

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

typedef struct {
#if defined(CONFIG_HOBOT_J6P) || defined(CONFIG_HOBOT_J6E)
    volatile uint32_t SrcId;
#endif
    volatile uint32_t ResetReason;
    volatile uint32_t ResetRaw;
#if defined(CONFIG_HOBOT_J6P) || defined(CONFIG_HOBOT_J6E)
    volatile uint64_t TimeStamp;
    volatile uint32_t Res[2];
#endif
} ResetReasonDetailsType;


/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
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

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/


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

uint32_t ddr_should_maintain_pstore(void)
{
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

	printf("reason_raw = 0x%x, should maintain pstore\n", reason_raw);
	return 1;
}

uint32_t ddr_should_maintain_ramdump(void)
{
	ResetReasonDetailsType *ResetReasonDetails = (ResetReasonDetailsType *)RESETREASON_SAVE_ADDR;
	uint32_t ResetReason = ResetReasonDetails->ResetReason;
	uint32_t reset_reason_src = ResetReasonDetails->ResetRaw;
	uint32_t reason_raw = reset_reason_src | ResetReason;

	if (reason_raw != HB_REBOOT_REASON_KPANIC) {
		return 0;
	}

	printf("reason_raw = 0x%x, should maintain ramdump\n", reason_raw);
	return 1;
}