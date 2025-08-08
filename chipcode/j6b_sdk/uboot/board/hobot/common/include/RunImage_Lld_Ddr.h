/*======================================================================================================================
 *  COPYRIGHT NOTICE
 *
 *  Copyright (C) 2023-2025 Horizon Robotics, Inc.
 *
 *  All rights reserved.
 *
 *  This program contains proprietary information belonging to Horizon Robotics. Passing on and copying of this
 *  document, use and communication of its contents is not permitted without prior written authorization.
========================================================================================================================
 *  Project              : J6
 *  Platform             : CORTEXR
 *  Peripheral           : Boot
 *  Dependencies         : MCU
 *
 *  SW Version           :
 *  Build Version        :
 *  Author               :
 *  Vendor               : Horizon Robotics
 *
 *  Autosar Version      : 4.4.0
 *  Autosar Revision     : ASR_REL_4_4_REV_0000
 *  Autosar Conf.Variant :
======================================================================================================================*/

/**
 * @file RunImage_Lld_Ddr.h
 *
 * @NO{S60E03C01}
 * @ASIL{D}
 * @brief run image lld ddr header
 */

#ifndef RUNIMAGE_LLD_DDR_H_
#define RUNIMAGE_LLD_DDR_H_

/*======================================================================================================================
 *                                                   INCLUDE FILES
======================================================================================================================*/
#include <stdint.h>
#include <stddef.h>
#include <common.h>
#include <mach/hb_regmap.h>


/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/
#define BOOT_VENDOR_ID                (189U)
//#define BOOT_MODULE_ID                (255U)
#define BOOT_SW_MAJOR_VERSION         (1U)
#define BOOT_SW_MINOR_VERSION         (0U)
#define BOOT_SW_PATCH_VERSION         (0U)

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/

/*======================================================================================================================
 *                                                       MACROS
======================================================================================================================*/
/**
 * Error code of ddr interface process result.
 */
#define DDR_EINVAL               0    /**<  Invalid argument */
#define DDR_EINVAFREQ            1    /**<  Invalid frequency */
#define DDR_EINVALPCB            2    /**<  Invalid pcb argument */
#define DDR_EINVAL_SDRAM         3    /**<  Sdram detect failed */
#define DDR_NOFOUND_ADDRMAP      4    /**<  Not found valid addrmap */
#define DDR_TRAINING_FAILED      5    /**<  Training failed */
#define DDR_MRFOUND_FAILED       6    /**<  Mode register found failed */
#define DDR_DIAGFAILED           7    /**<  Diagnostic execute failed */
#define DDR_INITED_FAILED        8    /**<  DDR init failed */
#define DDR_PSTATE_OUT_OF_RANGE  9    /**<  DDR pstate out of range */
#define DDR_NOFOUND_MR           10    /**<  Not found valid mr para */
#define DDR_PIE_RELOC_FAILED     11    /**<  Pie setup failed */

/*
 * Ddr param macros.
 */
#define DDRSYS_SYS_EN                 (0x7U) /**<  ddr sys enable, J6E:bit(0)|bit(1)|bit(2)*/

#ifdef CONFIG_DDR_PLL_FREQ
#define DDRSYS_FREQUENCY_MHZ          (CONFIG_DDR_PLL_FREQ)
#else
#define DDRSYS_FREQUENCY_MHZ          (6400U) /**<  ddr frequency 6400/5500/3200/677*/
#endif /*#ifdef CONFIG_DDR_PLL_FREQ*/

#ifdef CONFIG_DDRSYS_INLV_MODE
#define DDRSYS_INLV_MODE              (CONFIG_DDRSYS_INLV_MODE)
#else
#define DDRSYS_INLV_MODE              (0x7U)  /**<  ddr interleaved mode, interleaved:7 non-interleaved:0 */
#endif /*CONFIG_DDRSYS_INLV_MODE*/

#ifdef CONFIG_DDRSYS_INLV_PATTERN
#define DDRSYS_INLV_PATTERN           (CONFIG_DDRSYS_INLV_PATTERN)
#else
#define DDRSYS_INLV_PATTERN           (256U)  /**<  ddr interleaved pattern, 256 or 64 */
#endif /*CONFIG_DDRSYS_INLV_PATTERN*/

#define DDRSYS_PARAM_COUNT_MAX        (8u)

#define BOOT_BUFFER_SIZE 0x4384 /**< Size of one ddrsys needed boot buffer */

#define DDR_INIT_SUCCESS 0x68686200U
#define DDR_INIT_FAILED  0x68686100U

/*======================================================================================================================
 *                                        TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/
#define HB_MODULE_NULL_TERMINAL_SIZE 0x40

#ifndef __ASSEMBLY__
#include <stdint.h>

#define HB_MODULE_MAGIC 0xB148414D

#define HB_MODULE_OK          0
#define HB_MODULE_ERROR_INVAL -1
#define HB_MODULE_ERROR_FAULT -2

#define DDR_MAINTAIN_PSTORE_BIT (0)
#define DDR_MARCH_TEST_BIT (1)

/*======================================================================================================================
 *                                        DDR VERSION INFO
======================================================================================================================*/
#define UBOOTINFO_DDR_ADDRESS_BASE   (0xA0000000U)

/* for ddr version info */
#define DDRC_VERSION_INFO_OFFSET (0x500U)
#define DDRP_VERSION_INFO_OFFSET (0x600U)
/* ddrc version info in ddr addr, size 256B */
#define DDRC_VERSION_INFO_ADDR (UBOOTINFO_DDR_ADDRESS_BASE + DDRC_VERSION_INFO_OFFSET)
/* ddrp version info in ddr addr, size 256B */
#define DDRP_VERSION_INFO_ADDR (UBOOTINFO_DDR_ADDRESS_BASE + DDRP_VERSION_INFO_OFFSET)

#define TYPE_CHECK(type, size) _Static_assert(sizeof(type) == (size), "bad " #type " define")

TYPE_CHECK(uint16_t, 2);
TYPE_CHECK(uint32_t, 4);
TYPE_CHECK(uint64_t, 8);

typedef struct hb_module {
    uint32_t magic;
    char name[12];
    uint64_t sha_id;
    uint32_t version;
    uint32_t reserved[3];
    int32_t (*init)(struct hb_module *module, void *para);
    void *start_addr;
    int32_t inited;
} __attribute__((packed, aligned(8))) hb_module_t;

_Static_assert(
    sizeof(hb_module_t) <= HB_MODULE_NULL_TERMINAL_SIZE, \
    "HB_MODULE_NULL_TERMINAL_SIZE is smaller than hb_module_t");

#endif  // __ASSEMBLY__

/**
 * @struct ddr_boot_info
 * @brief DDR boot information struct
 * @NO{S03E04C01}
 */
struct ddr_boot_info {
    uint8_t      *sys;        /**< Specified DDR Sys array that needs to be initialized */
    uintptr_t    *base_addr;    /**< Save the starting address for per ddr sys */
    size_t       *size;        /**< Save the valid address range for per ddr sys */
    uint8_t      sys_num;    /**< DDR Sys array element number */
};

struct ddr_version_info {
    uint8_t sw_version[32];
    uint8_t build_time[32];
    uint8_t commit_info[32];
};

struct ddr_para_in {
    uint32_t    init_sys;    /**< Every bit correspond a sys to init */
    uint32_t    ddr_adc;
    uint32_t    boot_freq;    /**< Specified DDR boot frequency */
    uint32_t    inline_ecc;
    uint32_t    inlv_mode;    /**< 7: 3 ddrsys inlv */
    uint32_t    inlv_pattern;    /**< 256: 256B inlv; otherwise 64B */
    uint32_t    spread;
    uint32_t    divval;
    uint32_t    downspread;
    uint32_t    buffer_addr;              /**< for ddr quickboot */
    uint32_t    buffer_size;              /**< for ddr quickboot */
    uint32_t    ioretention_buffer_addr;  /**< for ddr resume */
    uint32_t    ioretention_buffer_size;  /**< for ddr resume */
    uint32_t    misc_flag;		/* BIT(0): maintain pstore */
    uint32_t    reserved[5];
};

struct ddr_para_out {
	uint32_t			update_quickboot_para;
	uint32_t			vendor;                 /* DDR Vendor */
	uint64_t			ddr_bank_start_addr[J6X_CFG_MAX_DDR_BANK];
	uint64_t			ddr_bank_len[J6X_CFG_MAX_DDR_BANK];
	struct ddr_version_info*	ddrc_version_info;
	struct ddr_version_info*	ddrp_version_info;
	uint32_t			reserved[8];
};

struct ddr_para {
    uint32_t version;
    struct ddr_para_in     para_in;
    struct ddr_para_out     para_out;
};

/**
 * @struct ddr_ops
 * @brief A collection of function operations required by a ddr program
 * @NO{S03E04C01}
 */
struct ddr_ops {
    __attribute__((format (printf, 1, 2))) void (*printf)(const char *format, ...);
    /**< Printf function */
    __attribute__((format (scanf, 1, 2))) int (*scanf)(const char *format, ...);
    /*< Scanf function */
};

struct ddr_misc_handle {
	uint8_t reserve0[64];

	uint32_t	(*p_ddr_sleep_buffer_require)(void);
	/**< Get the buffer size required for DDR sleep */
	int32_t		(*p_ddr_suspend)(struct ddr_para *para);
	/**< The main program entry for DDR suspend */
	int32_t		(*p_ddr_resume)(struct ddr_para *para);
	/**< The main program entry for DDR resume */
	uint8_t reserve1[64 - 12];

	uint8_t reserve2[64];
};

/**
 * @struct ddr_init
 * @brief DDR initialization interface struct
 * @NO{S03E04C01}
 */
struct ddr_init {
    char    *version;
    /**< DDR initialization program version information*/
    void    (*p_ddr_register_ops)(const struct ddr_ops *ops);
    /**< Ops register interface */
    int32_t    (*p_ddr_init)(struct ddr_para *para);
    /**< The main program entry for DDR initialization */
    int32_t (*p_get_ddr_misc_handle)(void** handle);
    /**< Reserved for future use */
} __attribute__((packed, aligned(8)));

/**
 * @struct ddr_sleep
 * @brief DDR suspend/resume interface struct
 * @NO{S03E04C01}
 */
struct ddr_sleep {
    char        *version;
    /**< DDR suspend/resume program version information*/
    void        (*p_ddr_register_ops)(const struct ddr_ops *ops);
    /**< Ops register interface */
    uint32_t    (*p_ddr_sleep_buffer_require)(void);
    /**< Get the buffer size required for DDR sleep */
    int32_t        (*p_ddr_suspend)(uint8_t sys, uint32_t adc_val, void *param_buffer, size_t len);
    /**< The main program entry for DDR suspend */
    int32_t        (*p_ddr_resume)(uint8_t sys, uint32_t adc_val, const void *param_buffer, size_t len);
    /**< The main program entry for DDR resume */
    int32_t        (*p_ddr_register_bp_pwork_switch)(uint8_t sys, uint32_t level);
    /**< The main program entry for DDR resume */
    void        *reserved;
    /**< Reserved for future use */
} __attribute__((packed, aligned(8)));

/**
 * @struct ddr_dfs
 * @brief DDR dfs interface struct
 * @NO{S03E04C01}
 */
struct ddr_dfs {
    char *version;
    /**< DDR dfs program version information*/
    void (*p_ddr_register_ops)(const struct ddr_ops *ops);
    /**< Ops register interface */
    int8_t (*p_dfs_get_freq_num)(uint32_t sys);
    /**< Get the number of frequencies supported by ddr dfs */
    void (*p_dfs_get_freq)(uint32_t sys, uint32_t *freq, int8_t num);
    /**< Get the frequencies supported by ddr dfs */
    int32_t (*p_ddr_dfs)(uint8_t sys, uint32_t ddr_adc, uint32_t freq);
    /**< The main program entry for DDR DFS */
    void *reserved;
    /**< Reserved for future use */
} __attribute__((packed, aligned(8)));

typedef struct {
    uint64_t BaseAddr;
    uint64_t Len;
    uint64_t vendor;
} CmnRegionInfoType;

typedef hb_module_t *(*ENTRY_POINT)(void);

/*======================================================================================================================
 *                                                 GLOBAL CONSTANTS
======================================================================================================================*/


/*======================================================================================================================
 *                                                 GLOBAL VARIABLES
======================================================================================================================*/


/*======================================================================================================================
 *                                                FUNCTION DEFINITIONS
======================================================================================================================*/


int32_t RunImage_Lld_RunInitDDR(uintptr_t DDR_InitFWAddr);
int32_t RunImage_Lld_RunResumeDDR(uintptr_t DDR_InitFWAddr);
#endif  /* #ifndef RUNIMAGE_LLD_DDR_H_ */
