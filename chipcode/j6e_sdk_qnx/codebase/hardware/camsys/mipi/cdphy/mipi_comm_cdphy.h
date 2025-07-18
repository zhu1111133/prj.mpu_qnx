/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef __MIPI_COMM_CDPHY_H__
#define __MIPI_COMM_CDPHY_H__

#include "mipi_common.h"
#include "mipi_phy_wrap.h"

#define MAX_WORK_PARAM_SIZE	(1000)	/*MAX WORK PARAM BUFFER SIZE*/
#define ADDR8TO32(addr) ((addr) << 2U)   /*SNPS spec to BUS address space calculate */
#define VAL_NA          (0xffff) /*define for not avalible value*/
#define ROUND_UP(x, y)  (((x) % (y) != 0U) ? (x) / (y) + 1U : (x) / (y))

#define COMBOPHY_DPHY           (0x0)
#define COMBOPHY_CPHY           (0x1)

#define CPHY_LP0_ITIMINRX_FILTER_WIDTH_DEFAULT	3	/* the default reg value of cphy LP_0_ITMINRX_REG */

enum cfg_clk_freq_e {
	CFG_CLK_19_2_MHZ, /* 19.2MHz*/
	CFG_CLK_20_0_MHZ, /* 20.0MHz*/
	CFG_CLK_24_0_MHZ, /* 24.0MHz*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	CFG_CLK_25_0_MHZ, /* 25.0MHz*/
#endif
	CFG_CLK_26_0_MHZ, /* 26.0MHz*/
	CFG_CLK_27_0_MHZ, /* 27.0MHz*/
	CFG_CLK_38_4_MHZ, /* 38.4MHz*/
	CFG_CLK_52_0_MHZ, /* 52.0MHz*/
	CFG_CLK_MAX_MHZ,
};

struct cdphy_param_t {
	uint32_t reg;		/*register enum */
	uint32_t val;		/*regiset value */
};

struct fixed_param_t { /*parameter which is fixed for some specified bitrate*/
	uint32_t bitrate;          /*specified bitrate*/
	struct cdphy_param_t *tbl; /*parameter for specified bitrate*/
	uint32_t size;             /*size of parameter*/
};

struct cdphy_cfg_clk_param_t {
	uint32_t name;    /*field enum*/
	uint32_t val[CFG_CLK_MAX_MHZ];           /*field value*/
};

/*bitrate parameter table*/
struct brate_table_t {
	uint32_t lower;	/*lowe boundary of birate range*/
	uint32_t upper;	/*upper boundary of birate range*/
	uint32_t val;	/*value of field*/
};
#endif //_MIPI_COMM_CDPHY_H__
