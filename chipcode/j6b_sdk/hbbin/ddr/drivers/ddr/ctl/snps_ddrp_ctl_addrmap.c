/**
 * @file        snps_ddrp_ctl_ctrl.c
 * @brief       DDR parameters related to control
 * @details     Provides basic control parameters related to DDR initialization parameters
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <assert.h>
#include "drivers/ddr/ddr_para.h"
#include "drivers/interface/sys_console.h"
#include <snps_ctl_para.h>
#include "snps_ddr.h"
#include "snps_ctl_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
struct ddr_addrmap_config
{
	uint32_t col[6];
	uint32_t row[16];
	uint32_t bg[2];
	uint32_t ba[2];
	uint32_t cs[1];
};

struct ddrctl_addrmap_info {
	uint8_t cs_num;
	uint8_t nonbinary_device_density;
	uint8_t ddr_density; /* get from mr5 */
	const struct ddr_addrmap_config* none_inline_ecc_config;
	const struct ddr_addrmap_config* inline_ecc_config;
};

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
/**
 * ddrctl control register set that needs to be configured, suitable for LPDDR4/5
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t ddrctl_addrmap_reg_offset[] = {
	DDRCTL_ADDRMAP1_OFFSET,
	DDRCTL_ADDRMAP3_OFFSET,
	DDRCTL_ADDRMAP4_OFFSET,
	DDRCTL_ADDRMAP5_OFFSET,
	DDRCTL_ADDRMAP6_OFFSET,
	DDRCTL_ADDRMAP7_OFFSET,
	DDRCTL_ADDRMAP8_OFFSET,
	DDRCTL_ADDRMAP9_OFFSET,
	DDRCTL_ADDRMAP10_OFFSET,
	DDRCTL_ADDRMAP11_OFFSET,
	DDRCTL_ADDRMAP12_OFFSET,
};

static const struct ddr_addrmap_config lpddr5_addrmap_1cs_8Gb_inline_ecc = {
	.col = {0x00,0x00,0x00,0x13,0x13,0x13},
	.row = {0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x1f},
	.bg  = {0x04,0x04},
	.ba  = {0x06,0x06},
	.cs  = {0x3f},
};

static const struct ddr_addrmap_config lpddr5_addrmap_1cs_12Gb_inline_ecc = {
	.col = {0x00,0x00,0x0,0x12,0x12,0x12},
	.row = {0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x08,0x08},
	.bg  = {0x04,0x04},
	.ba  = {0x06,0x06},
	.cs  = {0x3f},
};

static const struct ddr_addrmap_config lpddr5_addrmap_2cs_12Gb_inline_ecc = {
	.col = {0x00,0x00,0x0,0x13,0x13,0x13},
	.row = {0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x09,0x09},
	.bg  = {0x04,0x04},
	.ba  = {0x06,0x06},
	.cs  = {0x5},
};

static const struct ddr_addrmap_config lpddr5_addrmap_1cs_16Gb_inline_ecc = {
	.col = {0x00,0x00,0x0,0x14,0x14,0x14},
	.row = {0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05,0x05},
	.bg  = {0x04,0x04},
	.ba  = {0x06,0x06},
	.cs  = {0x3f},
};

static const struct ddr_addrmap_config lpddr5_addrmap_2cs_16Gb_inline_ecc = {
	.col = {0x00,0x00,0x0,0x15,0x15,0x15},
	.row = {0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06,0x06},
	.bg  = {0x04,0x04},
	.ba  = {0x06,0x06},
	.cs  = {0x5},
};


static const struct ddr_addrmap_config lpddr5_addrmap_1cs_8Gb_none_inline_ecc = {
	.col = {0x00,0x00,0x04,0x04,0x04,0x04},
	.row = {0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x1f},
	.bg  = {0x03,0x03},
	.ba  = {0x05,0x05},
	.cs  = {0x3f},
};

#if defined(CONFIG_SIGIE) || defined(CONFIG_SIGIP)
static const struct ddr_addrmap_config lpddr5_addrmap_1cs_16Gb_none_inline_ecc = {
	.col = {0x00,0x00,0x0,0x4,0x4,0x4},
	.row = {0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08},
	.bg  = {0x04,0x04},
	.ba  = {0x06,0x06},
	.cs  = {0x3f},
};

static const struct ddr_addrmap_config lpddr5_addrmap_2cs_16Gb_none_inline_ecc = {
	.col = {0x00, 0x00, 0x0, 0x4, 0x4, 0x4},
	.row = {0x09,0x09,0x09,0x09,0x09,0x09,0x09,0x09,0x09,0x09,0x09,0x09,0x09,0x09,0x09,0x09},
	.bg  = {0x04,0x04},
	.ba  = {0x06,0x06},
	.cs  = {0x8},
};
#elif defined(CONFIG_SIGIB)
static const struct ddr_addrmap_config lpddr5_addrmap_1cs_16Gb_none_inline_ecc = {
	.col = {0x00,0x00,0x04,0x04,0x04,0x04},
	.row = {0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08},
	.bg  = {0x03,0x03},
	.ba  = {0x05,0x05},
	.cs  = {0x3f},
};

static const struct ddr_addrmap_config lpddr5_addrmap_2cs_16Gb_none_inline_ecc = {
	.col = {0x00,0x00,0x04,0x04,0x04,0x04},
	.row = {0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x08,0x09,0x09,0x09,0x09,0x09,0x09,0x09},
	.bg  = {0x03,0x03},
	.ba  = {0x05,0x05},
	.cs  = {0x11},
};
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ddrctl_addrmap_para ddrctl_addrmap_reg_val;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ddrctl_addrmap_info addrmap_info_array[] = {
	{
		.cs_num = (uint8_t)SINGLE_RANK,
		.ddr_density = 0x4, /* 8Gb */
		.nonbinary_device_density = 0,
		.none_inline_ecc_config = &lpddr5_addrmap_1cs_8Gb_none_inline_ecc,
		.inline_ecc_config = &lpddr5_addrmap_1cs_8Gb_inline_ecc,
	},
	{
		.cs_num = (uint8_t)SINGLE_RANK,
		.ddr_density = 0x5, /* 12Gb */
		.nonbinary_device_density = 0x3,
		.none_inline_ecc_config = &lpddr5_addrmap_1cs_16Gb_none_inline_ecc,
		.inline_ecc_config = &lpddr5_addrmap_1cs_12Gb_inline_ecc,
	},
	{
		.cs_num = (uint8_t)DUAL_RANK,
		.ddr_density = 0x5, /* 12Gb */
		.nonbinary_device_density = 0x3,
		.none_inline_ecc_config = &lpddr5_addrmap_2cs_16Gb_none_inline_ecc,
		.inline_ecc_config = &lpddr5_addrmap_2cs_12Gb_inline_ecc,
	},
	{
		.cs_num = (uint8_t)SINGLE_RANK,
		.ddr_density = 0x6, /* 16Gb */
		.nonbinary_device_density = 0,
		.none_inline_ecc_config = &lpddr5_addrmap_1cs_16Gb_none_inline_ecc,
		.inline_ecc_config = &lpddr5_addrmap_1cs_16Gb_inline_ecc,
	},
	{
		.cs_num = (uint8_t)DUAL_RANK,
		.ddr_density = 0x6, /* 16Gb */
		.nonbinary_device_density = 0,
		.none_inline_ecc_config = &lpddr5_addrmap_2cs_16Gb_none_inline_ecc,
		.inline_ecc_config = &lpddr5_addrmap_2cs_16Gb_inline_ecc,
	},
};


/* Static Check:
 * We need to ensure that the number of offset data elements and para data elements is consistent,
 * and that they correspond one-to-one.
 */
static_assert((sizeof(ddrctl_addrmap_reg_val)/sizeof(uint32_t))== (sizeof(ddrctl_addrmap_reg_offset)/sizeof(uint32_t)), \
				"Please revise the definition of ddrctl control related parameters!!");

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

/*********************************************************************
 ************************* Function Definition  **********************
 *********************************************************************/
/**
 * @NO{S03E04C02U0172}
 * @ASIL{D}
 * @brief Get ddrctl control parameter
 * @return A pointer for ddrctl control parameter
 * @data_read None
 * @data_updated None
 * @callgraph
 * @callergraph
 * @design
 */
/* coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01 */
/* coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01 */
int8_t ddrc_get_addrmap_config(struct ddr_para_input* input, struct ddr_ctrl_offset_value* pair)
{
	const struct ddr_addrmap_config* config;
	uint8_t i;
	uint8_t inline_ecc_enable = sys_get_inline_ecc_statue();

	/* FIXME: add lpddr4 */
	if (input->ddr_type != (uint8_t)LPDDR5) {
		DDR_LOG(DDR_LOG_ERR, "only support LPDDR5\n");
		return -1;
	}

	for (i = 0; i < ARRAY_SIZE(addrmap_info_array); i++) {
		if (addrmap_info_array[i].cs_num == input->cs_num &&
			addrmap_info_array[i].ddr_density == input->density) {
			break;
		}
	}

	if (i == ARRAY_SIZE(addrmap_info_array)) {
		DDR_LOG(DDR_LOG_ERR, "Can't find the addrmap config for cs_num %u, density 0x%x\n",
			input->cs_num, input->density);
		return -1;
	}

	config = (inline_ecc_enable != 0U) ? addrmap_info_array[i].inline_ecc_config : addrmap_info_array[i].none_inline_ecc_config;

	ddrctl_addrmap_reg_val.addrmap1.configs = (union reg_addrmap1)
	{
		.bits =
		{
			.addrmap_cs_bit0 = config->cs[0],
		}
	}.configs;

	ddrctl_addrmap_reg_val.addrmap3.configs = (union reg_addrmap3)
	{
		.bits =
		{
			.addrmap_bank_b0 = config->ba[0],
			.addrmap_bank_b1 = config->ba[1],
			.addrmap_bank_b2 = 0x3f,
		}
	}.configs;

	ddrctl_addrmap_reg_val.addrmap4.configs = (union reg_addrmap4)
	{
		.bits =
		{
			.addrmap_bg_b0 = config->bg[0],
			.addrmap_bg_b1 = config->bg[1],
		}
	}.configs;

	ddrctl_addrmap_reg_val.addrmap5.configs = (union reg_addrmap5)
	{
		.bits =
		{
			.addrmap_col_b7 = config->col[3],
			.addrmap_col_b8 = config->col[4],
			.addrmap_col_b9 = config->col[5],
			.addrmap_col_b10 = 0x1f,
		}
	}.configs;

	ddrctl_addrmap_reg_val.addrmap6.configs = (union reg_addrmap6)
	{
		.bits =
		{
			.addrmap_col_b3 = 0x0,
			.addrmap_col_b4 = config->col[0],
			.addrmap_col_b5 = config->col[1],
			.addrmap_col_b6 = config->col[2],
		}
	}.configs;

	ddrctl_addrmap_reg_val.addrmap7.configs = (union reg_addrmap7)
	{
		.bits =
		{
			.addrmap_row_b14 = config->row[14],
			.addrmap_row_b15 = config->row[15],
			.addrmap_row_b16 = 0x1f,
			.addrmap_row_b17 = 0x1f,
		}
	}.configs;

	ddrctl_addrmap_reg_val.addrmap8.configs = (union reg_addrmap8)
	{
		.bits =
		{
			.addrmap_row_b10 = config->row[10],
			.addrmap_row_b11 = config->row[11],
			.addrmap_row_b12 = config->row[12],
			.addrmap_row_b13 = config->row[13],
		}
	}.configs;

	ddrctl_addrmap_reg_val.addrmap9.configs = (union reg_addrmap9)
	{
		.bits =
		{
			.addrmap_row_b6 = config->row[6],
			.addrmap_row_b7 = config->row[7],
			.addrmap_row_b8 = config->row[8],
			.addrmap_row_b9 = config->row[9],
		}
	}.configs;

	ddrctl_addrmap_reg_val.addrmap10.configs = (union reg_addrmap10)
	{
		.bits =
		{
			.addrmap_row_b2 = config->row[2],
			.addrmap_row_b3 = config->row[3],
			.addrmap_row_b4 = config->row[4],
			.addrmap_row_b5 = config->row[5],
		}
	}.configs;

	ddrctl_addrmap_reg_val.addrmap11.configs = (union reg_addrmap11)
	{
		.bits =
		{
			.addrmap_row_b0 = config->row[0],
			.addrmap_row_b1 = config->row[1],
		}
	}.configs;

	ddrctl_addrmap_reg_val.addrmap12.configs = (union reg_addrmap12)
	{
		.bits =
		{
			.bank_hash_en = 1,
			.nonbinary_device_density = addrmap_info_array[i].nonbinary_device_density,
		}
	}.configs;

	pair->offset_array = ddrctl_addrmap_reg_offset;
	pair->value_array = (uint32_t*)&ddrctl_addrmap_reg_val;
	pair->array_size = (uint32_t)ARRAY_SIZE(ddrctl_addrmap_reg_offset);

	return 0;
}
