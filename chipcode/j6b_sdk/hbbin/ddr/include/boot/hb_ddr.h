/**
 * @file        hb_ddr.h
 * @brief       header file for hobot ddr
 * @details     include ddr external interface, error code and so on
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef HB_DDR_H_
#define HB_DDR_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stddef.h>
#include <hb_module.h>

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
/**
 * Error code of ddr interface process result.
 */
#define DDR_EINVAL               0	/**<  Invalid argument */
#define DDR_EINVAFREQ            1	/**<  Invalid frequency */
#define DDR_EINVALPCB            2	/**<  Invalid pcb argument */
#define DDR_EINVAL_SDRAM         3	/**<  Sdram detect failed */
#define DDR_NOFOUND_ADDRMAP      4	/**<  Not found valid addrmap */
#define DDR_TRAINING_FAILED      5	/**<  Training failed */
#define DDR_MRFOUND_FAILED       6	/**<  Mode register found failed */
#define DDR_DIAGFAILED           7	/**<  Diagnostic execute failed */
#define DDR_INITED_FAILED        8	/**<  DDR init failed */
#define DDR_PSTATE_OUT_OF_RANGE  9	/**<  DDR pstate out of range */
#define DDR_NOFOUND_MR           10	/**<  Not found valid mr para */
#define DDR_PIE_RELOC_FAILED     11	/**<  Pie setup failed */

#define DDR_USER_CONFIG_MISC_CFG_REWRITE_MICRON_DRAM_MEM_SPACE_BIT (1 << 0)

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
/**
 * @struct ddr_boot_info
 * @brief DDR boot information struct
 * @NO{S03E04C02}
 */
struct ddr_boot_info {
	uint8_t		*sys;		/**< Specified DDR Sys array that needs to be initialized */
	uintptr_t	*base_addr;	/**< Save the starting address for per ddr sys */
	size_t		*size;		/**< Save the valid address range for per ddr sys */
	uint8_t		sys_num;	/**< DDR Sys array element number */
};

enum ddr_ssmod_cfg_status {
	DDR_SSMOD_CFG_INVALID 	= 0,
	DDR_SSMOD_CFG_OFF 	= 1,
	DDR_SSMOD_CFG_ON 	= 2,

};

union ddr_ssmod_cfg {
	uint32_t config;
	struct {
		uint32_t status: 	2;	/* 0: ssmod invalid, 1: ssmod on, 3: ssmod off */
		uint32_t downspread: 	1; /* 0: central spread; 1: down spread */
		uint32_t divval: 	6;
		uint32_t spread: 	5;
		uint32_t reserved: 	18;
	} bits;
};

struct ddr_para_in {
	uint32_t	init_sys;	/**< Every bit correspond a sys to init */
	uint32_t	ddr_adc;
	uint32_t	boot_freq;	/**< Specified DDR boot frequency */
	uint32_t	inline_ecc;
	uint32_t	inlv_mode;	/**< 7: 3 ddrsys inlv */
	uint32_t	inlv_pattern;	/**< 256: 256B inlv; otherwise 64B */
	uint32_t	spread;
	uint32_t	divval;
	uint32_t	downspread;
	uint32_t	buffer_addr;
	uint32_t	buffer_size;
	uint32_t	reserved[8];
};

struct ddr_version_info {
	uint8_t sw_version[32];
	uint8_t build_time[32];
	uint8_t commit_info[32];
};

#define J6X_CFG_MAX_DDR_BANK            16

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
	struct ddr_para_in 	para_in;
	struct ddr_para_out 	para_out;
};

/**
 * @struct ddr_ops
 * @brief A collection of function operations required by a ddr program
 * @NO{S03E04C02}
 */
struct ddr_ops {
	__attribute__((format (printf, 1, 2))) int (*printf_func)(const char *format, ...);
	/**< Printf function */
	__attribute__((format (scanf, 1, 2))) int (*scanf_func)(const char *format, ...);
	/*< Scanf function */
};

/**
 * @struct ddr_init
 * @brief DDR initialization interface struct
 * @NO{S03E04C02}
 */
struct ddr_init {
	char	*version;
	/**< DDR initialization program version information*/
	void	(*p_ddr_register_ops)(const struct ddr_ops *ops);
	/**< Ops register interface */
	int32_t	(*p_ddr_init)(struct ddr_para *para);
	/**< The main program entry for DDR initialization */
	void	*reserved;
	/**< Reserved for future use */
} __attribute__((packed, aligned(8)));


typedef hb_module_t *(*ENTRY_POINT)(void);

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/


#ifdef __cplusplus
}
#endif // __cplusplus

#endif  // HB_DDR_H_
