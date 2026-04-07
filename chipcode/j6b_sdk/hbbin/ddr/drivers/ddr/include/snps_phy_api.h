/**
 * @file        snps_ddrctl_para.h
 * @brief       Provide ddrctl parameter structure definition
 * @details     Provide ddrctl parameter structure definition, include control, pstate, port and addrmap
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0 : base in DWC LPDDR5/4/4X Controller Version: 1.20a-lca00
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef SNPS_DDRPHY_API_H_
#define SNPS_DDRPHY_API_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include "snps_ctl_reg_union.h"
#include "drivers/ddr/ddr_para.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
#if defined(CONFIG_IORETENTION)
int8_t ddrphy_get_ioretention_phy_reg_list(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
#endif

int8_t ddrphy_get_phyinit_imem(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_dmem(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_string(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_debug_level(void);

int8_t ddrphy_get_phyinit_config_head(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_config_psloop(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_config_seq0bdly(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_dmem_head(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_pie_l(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_pie_m(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_pie_pstate_l(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_pie_pstate(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_pie_training(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_pie(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_config_pll_fstrlock(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_phyinit_config_optimal_pll(struct ddr_para_input* input, struct ddr_phy_offset_value* config);

#if defined(CONFIG_QUICKBOOT)
#if !(defined(CONFIG_SIGIB) && !defined(CONFIG_DIAGNOSTIC))
int8_t ddrphy_get_quickboot_imem(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
#endif
int8_t ddrphy_get_quickboot_dmem(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_quickboot_str(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_quickboot_pub_reg_list(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
uint32_t ddrphy_get_quickboot_version(void);
#endif

#if defined(CONFIG_DIAGNOSTIC)
int8_t ddrphy_get_diags_imem(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_diags_dmem(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_diags_str(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
int8_t ddrphy_get_diags_config(struct ddr_para_input* input, struct ddr_phy_offset_value* config);
#endif

extern const struct ddr_phy_offset_value init_5_6400_dual_config_head;
extern const struct ddr_phy_offset_value init_5_6400_dual_config_psloop;
extern const struct ddr_phy_offset_value init_5_6400_dual_config_seq0bdly;
extern const struct ddr_phy_offset_value init_5_6400_dual_dmem_head;
extern const struct ddr_phy_offset_value init_5_6400_dual_pie_l;
extern const struct ddr_phy_offset_value init_5_6400_dual_pie_m;
extern const struct ddr_phy_offset_value init_5_6400_dual_pie_pstate_l;
extern const struct ddr_phy_offset_value init_5_6400_dual_pie_pstate;
extern const struct ddr_phy_offset_value init_5_6400_dual_pie_training;
extern const struct ddr_phy_offset_value init_5_6400_dual_pie;

extern const struct ddr_phy_offset_value init_5_6400_single_config_head;
extern const struct ddr_phy_offset_value init_5_6400_single_config_psloop;
extern const struct ddr_phy_offset_value init_5_6400_single_config_seq0bdly;
extern const struct ddr_phy_offset_value init_5_6400_single_dmem_head;
extern const struct ddr_phy_offset_value init_5_6400_single_pie_l;
extern const struct ddr_phy_offset_value init_5_6400_single_pie_m;
extern const struct ddr_phy_offset_value init_5_6400_single_pie_pstate_l;
extern const struct ddr_phy_offset_value init_5_6400_single_pie_pstate;
extern const struct ddr_phy_offset_value init_5_6400_single_pie_training;
extern const struct ddr_phy_offset_value init_5_6400_single_pie;

extern const struct ddr_phy_offset_value phyinit_config_pll_fstrlock_lpddr5;
extern const struct ddr_phy_offset_value phyinit_config_optimal_pll_lpddr5;

#if defined(CONFIG_IORETENTION)
extern const struct ddr_phy_offset_value ioretention_save_reg_list_dual_5_pair;
extern const struct ddr_phy_offset_value ioretention_save_reg_list_single_5_pair;
#endif

extern const struct ddr_phy_offset_value phyinit_dmem_lpddr5_pair;
extern const struct ddr_phy_offset_value phyinit_imem_lpddr5_pair;
extern const struct ddr_phy_offset_value phyinit_str_lpddr5_pair;

#if !(defined(CONFIG_SIGIB) && !defined(CONFIG_DIAGNOSTIC))
extern const struct ddr_phy_offset_value quickboot_imem_lpddr5_pair;
#endif
extern const struct ddr_phy_offset_value quickboot_pub_reg_list_lpddr5_pair;
extern const struct ddr_phy_offset_value quickboot_str_lpddr5_pair;
extern const struct ddr_phy_offset_value quickboot_dmem_lpddr5_pair;
extern struct ddr_phy_para phy_para;


#endif  // SNPS_DDRPHY_API_H_
