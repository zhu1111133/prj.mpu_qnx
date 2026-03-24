/**
 * @file        ddr_engine.h
 * @brief       header file for ddr engine
 * @details     include ddr core driver and resource info
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef DDR_PARA_H_
#define DDR_PARA_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <common/sys_common.h>
#include <hb_ddr.h>
#include <assert.h>

struct ddr_para_input{
	uint8_t ddrsys;
	uint8_t cs_num;
	uint8_t ddr_type;
	uint32_t freq;
	uint32_t channel; /* Only for ctl */
	uint32_t debug;
	uint8_t density;
	uint8_t reserve[32 - 17];
};

struct ddr_ctrl_offset_value {
	uint32_t* offset_array;
	uint32_t* value_array;
	uint32_t array_size;
	uint8_t reserve[32 - 12];
};

struct ddr_phy_offset_value {
	void		*offset_array;
	void		*value_array;
	uint32_t 	array_size;
	uint32_t 	config_offset;
	uint32_t 	total_size;
	uint8_t reserve[32 - 20];
};

struct ddr_phy_diag_test_config {
	uint32_t is_infinite: 1;
	uint32_t not_print_result: 1;
	uint32_t rank: 2;
	uint32_t test_id: 4;
	uint32_t byte: 4;
	uint32_t mr_addr: 6;
	uint32_t mr_data: 8;
	uint32_t test_sys: 8;
	uint32_t loopcount: 8;
	uint32_t repeatcount: 8;
	uint32_t lane: 9;
};

struct ddr_ctrl_para {
	int8_t (*get_common_config)(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config);
	int8_t (*get_perf_config)(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config);
	int8_t (*get_time_config)(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config);
	int8_t (*get_time2_config)(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config);
	int8_t (*get_addrmap_config)(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config);
	int8_t (*get_after_train_config)(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config);

	int8_t (*get_ioretention_reg_list)(struct ddr_para_input* input, struct ddr_ctrl_offset_value* config);
	int8_t reserved[64 - 28];
};

struct ddr_phy_para {
	int8_t (*get_phyinit_imem)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_dmem)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_str)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_debug_level)(void);
	int8_t (*get_phyinit_config_pll_fstrlock)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_config_optimal_pll)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_config_head)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_config_psloop)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_config_seq0bdly)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_dmem_head)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_pie_l)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_pie_m)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_pie_pstate_l)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_pie_pstate)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_pie_training)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_phyinit_pie)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t reserved0[128 - 64];


	int8_t (*get_quickboot_imem)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_quickboot_dmem)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_quickboot_str)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_quickboot_pub_reg_list)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	uint32_t (*get_quickboot_version)(void);
	int8_t reserved1[32 - 20];

	int8_t (*get_diags_imem)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_diags_dmem)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_diags_str)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t (*get_diags_config)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t reserved2[32 - 16];

	int8_t (*get_ioretention_save_phy_reg_list)(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
	int8_t reserved3[64 - 4];
};

#if defined(CONFIG_SIGIB)
struct ddr_config_val_t {
	uint32_t asild_region_size_low;
	uint32_t asild_region_size_high;
	uint32_t skip_inline_ecc_size_low;
	uint32_t skip_inline_ecc_size_high;
	uint32_t reserve[32 - 4];
};
#endif

struct ddr_sys_para {
	int8_t (*get_dqsel_config)(uint8_t sys, uint8_t swap_type, uint8_t** val_array, uint32_t** offset_array, uint32_t* array_size);
	uint8_t* (*get_byte_swizzle_config)(uint8_t sys, uint8_t swap_type);
	int8_t (*sys_parser_adc_func)(uint32_t adc, uint8_t *board_id, uint8_t *ddr_type,
				uint8_t *cs_num, uint8_t *swap_type, uint8_t *board_ddr_num);
	uint8_t (*sys_get_inline_ecc)(uint32_t input_inline_ecc);
	int8_t (*sys_get_ssmod)(union ddr_ssmod_cfg *ssmod_cfg_para);
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	int8_t (*sys_get_misc_config)(uint32_t *p_misc_flag);
#if defined(CONFIG_SIGIB)
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	int32_t (*sys_get_config_val)(struct ddr_config_val_t** config_val);
#endif
};

struct ddr_config_para {
	struct ddr_ctrl_para* ctrl_para_ptr;
	struct ddr_phy_para* phy_para_ptr;
	struct ddr_sys_para* sys_para_ptr;
	uint8_t reserve[32 - 12];
};

struct ddr_para_head {
	char	*version;
	/**< DDR initialization program version information*/
	void	(*p_ddr_register_ops)(const struct ddr_ops *ops);
	int32_t	(*p_get_version)(struct ddr_version_info* info);
	void	(*p_print_debug_info)(void);
	/**< Ops register interface */
	int32_t	(*p_ddr_get_para)(struct ddr_config_para** para);
	/**< The main program entry for DDR initialization */
	uint8_t reserve[64 - 20];
	/**< Reserved for future use */
} __attribute__((packed, aligned(8)));

#endif  // DDR_PARA_H_
