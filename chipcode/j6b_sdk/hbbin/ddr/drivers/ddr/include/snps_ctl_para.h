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
#ifndef SNPS_DDRCTL_PARA_H_
#define SNPS_DDRCTL_PARA_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include "snps_ctl_reg_union.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

struct ddrctl_common_para {
	union reg_regparcfg	regparcfg;
	union reg_occapcfg 	occapcfg;
	union reg_ocparcfg0 	ocparcfg0;
	union reg_ocsapcfg0	ocsapcfg0;
	union reg_opctrl1	opctrl1;
#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
	union reg_pctrl		pctrl;
#elif defined(CONFIG_SIGIB)
	union reg_pctrl		port0_pctrl;
	union reg_pctrl		port1_pctrl;
	union reg_pctrl		port2_pctrl;
#endif
	union reg_mstr0		mstr0;
	union reg_mstr4 	mstr4;
	union reg_clkgatectl 	clkgatectl;
	union reg_rfshmod0 	rfshmod0;
	union reg_ecccfg0	ecccfg0;
	/* this addrmap is default */
	union reg_addrmap1 	addrmap1;
	union reg_addrmap3 	addrmap3;
	union reg_addrmap4 	addrmap4;
	union reg_addrmap5 	addrmap5;
	union reg_addrmap6 	addrmap6;
	union reg_addrmap7 	addrmap7;
	union reg_addrmap8 	addrmap8;
	union reg_addrmap9 	addrmap9;
	union reg_addrmap10 	addrmap10;
	union reg_addrmap11 	addrmap11;
};

struct ddrctl_perf_para {
	union reg_schedtmg0 	schedtmg0;
	union reg_perflpr1 	perflpr1;
	union reg_perfwr1 	perfwr1;
	union reg_sched0 	sched0;
#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
 	union reg_sched3 	sched3;
	union reg_sched4 	sched4;
#elif defined(CONFIG_SIGIB)
	union reg_addrmap12	addrmap12;
	union reg_sched5 	sched5;
#endif
};

struct ddrctl_addrmap_para {
	union reg_addrmap1 	addrmap1;
	union reg_addrmap3 	addrmap3;
	union reg_addrmap4 	addrmap4;
	union reg_addrmap5 	addrmap5;
	union reg_addrmap6 	addrmap6;
	union reg_addrmap7 	addrmap7;
	union reg_addrmap8 	addrmap8;
	union reg_addrmap9 	addrmap9;
	union reg_addrmap10 	addrmap10;
	union reg_addrmap11 	addrmap11;
	union reg_addrmap12 	addrmap12;
};





#endif  // SNPS_DDRCTL_PARA_H_
