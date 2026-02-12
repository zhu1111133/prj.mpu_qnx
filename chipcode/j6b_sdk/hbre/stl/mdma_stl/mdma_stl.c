/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include "logging.h"
#include "mdma_stl.h"
#include <pthread.h>

#ifndef pr_fmt
#define pr_fmt(fmt) fmt
#endif

#ifdef ARRAY_SIZE
#undef ARRAY_SIZE /*qac-9.7.0-0841*/
#endif
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP

	// COM fusa reg
	#define MDMA_FUSA_PASSWD					0x600
	#define MDMA_FUSA_CTL						0x604
	#define MDMA_FUSA_CTL1						0x608
	#define MDMA_FUSA_CTL2						0x60c
	#define MDMA_FUSA_DCLS_MASK					0x610
	#define MDMA_FUSA_ECC_MASK					0x610
	#define MDMA_FUSA_DCLS_SET					0x618
	#define MDMA_FUSA_ECC_SET					0x618
	#define MDMA_FUSA_DCLS_STATUS					0x620
	#define MDMA_FUSA_ECC_STATUS					0x620

	#define PASSWORD_KEY						0x95f2d303

	#define MDMA_FUSA_ECC_INJECT_VAL(_d, _c)	((_d) * 4 + (_c) * 2 + 4)
	#define MDMA_FUSA_ECC_INJECT_EN(_d, _c)		((_d) * 2 + (_c))

	#define MDMA_FUSA_ECC_LATENT_ERR(_d, _c)	((_d) * 9 + (_c) * 2 + 3)
	#define MDMA_FUSA_ECC_MISSION_ERR(_d, _c)	((_d) * 8 + (_c) * 2 + 2)
	#define MDMA_FUSA_ECC_TYPE_ERR(_d, _c)		((_d) * 4 + (_c) * 2 + 8)
	#define MDMA_LATENT_ERR_SET(_d, _c)		((_d))

	#define MDMA_FUSA_DCLS_INJECT_EN(_d, _c)	((_d) * 2)
	#define MDMA_FUSA_DCLS_ERR(_d, _c)			((_d) * 1)
	#define MDMA_ALL_ERR (0x1fffffU)
	#define MDMA_ALL_ERR_MASK (0x1fffffU)
	#define DCLS_MASK (0x3U)
	#define MDMAC_MAX_CHAN (4)
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	#define MDMA_FUSA_PASSWD					0x300
	#define MDMA_FUSA_CTL1						0x308
	#define MDMA_FUSA_CTL2						0x30c
	#define MDMA_FUSA_DCLS_MASK					0x318
	#define MDMA_FUSA_ECC_MASK					0x31c
	#define MDMA_FUSA_DCLS_SET					0x328
	#define MDMA_FUSA_ECC_SET					0x32c
	#define MDMA_FUSA_DCLS_STATUS				0x338
	#define MDMA_FUSA_ECC_STATUS				0x33c

	#define PASSWORD_KEY						0x95f2d303

	#define MDMA_FUSA_ECC_INJECT_VAL(_d, _c)	((_d) * 4 + (_c) * 2 + 4)
	#define MDMA_FUSA_ECC_INJECT_EN(_d, _c)		((_d) * 2 + (_c))

	#define MDMA_FUSA_ECC_LATENT_ERR(_d, _c)	((_d) * 4 + (_c) * 2 + 1)
	#define MDMA_FUSA_ECC_MISSION_ERR(_d, _c)	((_d) * 4 + (_c) * 2)
	#define MDMA_FUSA_ECC_TYPE_ERR(_d, _c)		((_d) * 4 + (_c) * 2 + 8)

	#define MDMA_FUSA_DCLS_INJECT_EN(_d, _c)	((_d) * 2)
	#define MDMA_FUSA_DCLS_ERR(_d, _c)			((_d) * 1)
	#define MDMAC_MAX_CHAN (2)
	#define MDMA_ALL_ERR (0x3FFFU)
	#define MDMA_ALL_ERR_MASK (0xFFU)
	#define DCLS_MASK (0x3U)
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	#define MDMA_FUSA_PASSWD					0x300
	#define MDMA_FUSA_CTL1						0x308
	#define MDMA_FUSA_ECC_MASK					0x318
	#define MDMA_FUSA_ECC_SET					0x338
	#define MDMA_FUSA_ECC_STATUS				0x358

	#define PASSWORD_KEY						0x95f2d303

	#define MDMA_FUSA_ECC_INJECT_VAL(_d, _c)	((_d) * 4 + (_c) * 2 + 4)
	#define MDMA_FUSA_ECC_INJECT_EN(_d, _c)		((_d) * 2 + (_c))

	#define MDMA_FUSA_ECC_LATENT_ERR(_d, _c)	((_d) * 4 + (_c) * 2 + 1)
	#define MDMA_FUSA_ECC_MISSION_ERR(_d, _c)	((_d) * 4 + (_c) * 2)
	#define MDMA_FUSA_ECC_TYPE_ERR(_d, _c)		((_d) * 4 + (_c) * 2 + 8)

	#define MDMA_FUSA_DCLS_INJECT_EN(_d, _c)	((_d) * 2)
	#define MDMA_FUSA_DCLS_ERR(_d, _c)			((_d) * 1)
	#define MDMAC_MAX_CHAN (2)
	#define MDMA_ALL_ERR (0x3FFFU)
	#define MDMA_ALL_ERR_MASK (0xFFU)
	#define DCLS_MASK (0x3U)
#endif



#define HB_MDMA_LEVEL_NCF	(1)
#define HB_MDMA_LEVEL_CF	(2)

#define HB_MDMA_EVENTID_1BIT_ECC EventId_Ecc1BitErr
#define HB_MDMA_EVENTID_2BIT_ECC EventId_Ecc2BitErr
#define HB_MDMA_EVENTID_DCLS EventId_LockstepErr

#define PDMA_READ_BACK_RETRY_TIMES			(3u)

enum hobot_dmac_stl_status {
    DMAC_FUSA_IDLE = 0,
    DMAC_FUSA_READY,
};

struct hobot_dmac_stl_event;
struct hobot_dmac_stl {
	uint32_t module_id;
	uint32_t dev_id;
	int32_t (*stl_init)(struct hobot_dmac_stl *hb_dmac_stl);
	int32_t (*stl_deinit)(struct hobot_dmac_stl *hb_dmac_stl);
	int32_t (*stl_irq_check)(struct hobot_dmac_stl *hb_dmac_stl, uint32_t status);
	uint32_t event_count;
	struct hobot_dmac_stl_event *event;
	enum hobot_dmac_stl_status status;
	void *com_regs_base;
	int com_fd;
	int com_size;
	int32_t chan_num;
	void *chan_regs_base[MDMAC_MAX_CHAN];
	int chan_fd[MDMAC_MAX_CHAN];
	int chan_size[MDMAC_MAX_CHAN];
	uint32_t chan_map[(MDMAC_MAX_CHAN + 31) / 32];
};

struct hobot_dmac_stl_event {
	uint32_t event_id;
	uint32_t event_level;
	uint64_t payload;
	uint16_t fchm_id;
	uint16_t fchm_err_code;
	uint32_t fchm_fault_sequence;
	uint32_t debounce_time;
	int32_t chan;
	int32_t (*stl_inject)(struct hobot_dmac_stl *hb_dmac_stl, int32_t chan);
	int32_t (*stl_handle_cb)(struct hobot_dmac_stl *hb_dmac_stl, int32_t chan, struct hobot_dmac_stl_event *event);
	int32_t (*stl_clear_cb)(struct hobot_dmac_stl *hb_dmac_stl, int32_t chan);
	int32_t (*stl_init)(struct hobot_dmac_stl *hb_dmac_stl, int32_t chan);
	int32_t (*stl_deinit)(struct hobot_dmac_stl *hb_dmac_stl, int32_t chan);
};

struct pdma_error_payload {
  uint32_t status;
  uint32_t channel;
  uint32_t reg;
  uint32_t verif;
};

static void read_back_check(struct hobot_dmac_stl *hb_dmac_stl, uint32_t reg, uint32_t mask, uint32_t verif)
{
	uint32_t val, i;
	struct pdma_error_payload payload;
	for (i = 0; i < PDMA_READ_BACK_RETRY_TIMES; i++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		val = hb_regmap_read(hb_dmac_stl->module_id, reg);
		if ((val & mask) == (verif & mask))
			break;
		pr_err("read back check fail(%d), mask(0x%x) read(0x%x) val(0x%x) verif(0x%x)\n", i, mask, reg, val, verif);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		hb_regmap_write_bits(hb_dmac_stl->module_id, reg, mask, verif);
	}
	if (i == PDMA_READ_BACK_RETRY_TIMES) {
		payload.status = val;
		payload.channel = 0u;
		payload.reg = reg;
		payload.verif = verif;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		(void)hb_send_software_event_payload(hb_dmac_stl->module_id, EventId_RBackErr, CF_LEVEL, EventStaFail,
												(uint8_t *)&payload);
	}
	// pr_debug("%s mask(0x%x) verif(0x%x) val(0x%x)\n", __func__, mask, verif, val);
}

static void hb_pdma_regmap_write_bits(struct hobot_dmac_stl *hb_dmac_stl, uint32_t reg, uint32_t mask, uint32_t val)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	hb_regmap_write_bits(hb_dmac_stl->module_id, reg, mask, val);
	read_back_check(hb_dmac_stl, reg, mask, val);
}

//-------------------------ecc error start---------------------------------------
/**
 * @NO{S17E03C04U}
 * @ASIL{B}
 * @brief Hobot mdma endtoend ecc fault injection
 *
 * @param[in] hb_dmac_stl hobot dma stl handle
 *
 * @return 0 for success, < 0 for failure
 *
 * @callgraph
 * @callergraph
 * @data_read
 * @data_updated
 * @design
 */
static int32_t hb_mdmac_stl_ecc_1bit_init(struct hobot_dmac_stl *hb_dmac_stl, int32_t chan)
{
	pr_info("%s %d-%d\n", __func__, hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_PASSWD, PASSWORD_KEY);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_ECC_STATUS, 0xFFFFFFFF);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	hb_pdma_regmap_write_bits(hb_dmac_stl, MDMA_FUSA_ECC_MASK, MDMA_ALL_ERR_MASK, 0);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_DCLS_STATUS, 0xFFFFFFFF);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	hb_pdma_regmap_write_bits(hb_dmac_stl, MDMA_FUSA_DCLS_MASK, DCLS_MASK, 0);
#endif
	return 0;
}

/**
 * @NO{S17E03C04U}
 * @ASIL{B}
 * @brief Hobot mdma endtoend ecc fault injection
 *
 * @param[in] hb_dmac_stl hobot dma stl handle
 *
 * @return 0 for success, < 0 for failure
 *
 * @callgraph
 * @callergraph
 * @data_read
 * @data_updated
 * @design
 */
static int32_t hb_mdmac_stl_ecc_1bit_inject(struct hobot_dmac_stl *hb_dmac_stl, int32_t chan)
{
	uint32_t mask = 0;

	pr_info("%s %d-%d\n", __func__, hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS] ## violation reason SYSSW_V_10.6_01
	mask = 0x1u << MDMA_FUSA_ECC_LATENT_ERR(hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_PASSWD, PASSWORD_KEY);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_ECC_SET, mask);
	return 0;
}

/**
 * @NO{S17E03C04U}
 * @ASIL{B}
 * @brief Hobot mdma endtoend ecc driver clear status
 * enable endtoend ecc detection
 *
 * @param[in] hb_dmac_stl hobot dma stl handle
 *
 * @return 0 for success, < 0 for failure
 *
 * @callgraph
 * @callergraph
 * @data_read
 * @data_updated
 * @design
 */
static int32_t hb_mdmac_stl_ecc_1bit_clear(struct hobot_dmac_stl *hb_dmac_stl, int32_t chan)
{
	uint32_t mask = 0;
	int32_t val = -1;

	pr_info("%s %d-%d\n", __func__, hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	mask = 0x1u << MDMA_FUSA_ECC_LATENT_ERR(hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_PASSWD, PASSWORD_KEY);
	pr_info("1 %s clear val = %d \n", __func__, hb_regmap_read(hb_dmac_stl->module_id, MDMA_FUSA_ECC_STATUS));
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_ECC_STATUS, mask);
	pr_info("2 %s clear val = %d \n", __func__, hb_regmap_read(hb_dmac_stl->module_id, MDMA_FUSA_ECC_STATUS));
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	val = hb_regmap_read(hb_dmac_stl->module_id, MDMA_FUSA_ECC_STATUS);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((val & mask) != 0) {
		pr_err("%s clear fail, val = %d, mask = %d\n", __func__, val, mask);
		return -1;
	}
	return 0;
}

/**
 * @NO{S17E03C04U}
 * @ASIL{B}
 * @brief Hobot mdma endtoend ecc check error status
 *
 * @param[in] hb_dmac_stl hobot dma stl handle
 * @param[in] event hobot dma stl event descripter
 *
 * @return 0 for success, < 0 for failure
 *
 * @callgraph
 * @callergraph
 * @data_read
 * @data_updated
 * @design
 */
static int32_t hb_mdmac_stl_ecc_1bit_cb(struct hobot_dmac_stl *hb_dmac_stl, int32_t chan,
									struct hobot_dmac_stl_event *event)
{
	int32_t ret;
	uint32_t val;
	struct fchm_err fchm_info;
	fchm_info.fchm_id = event->fchm_id;
	fchm_info.fchm_err_code = event->fchm_err_code;
	fchm_info.fchm_fault_sequence = event->fchm_fault_sequence;
	pr_info("%s %d-%d\n", __func__, hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	val = hb_regmap_read(hb_dmac_stl->module_id, MDMA_FUSA_ECC_STATUS);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	if ((val & (0x1u << MDMA_FUSA_ECC_LATENT_ERR(hb_dmac_stl->dev_id, chan))) == 0) {
		pr_err("hb_mdmac_stl_ecc_cb not happend\n");
		return -1;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	(void)hb_send_hardware_event(hb_dmac_stl->module_id, event->event_id, NCF_LEVEL, EventStaFail, &fchm_info);
	ret = hb_mdmac_stl_ecc_1bit_clear(hb_dmac_stl, chan);
	if (ret == 0)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		(void)hb_send_hardware_event(hb_dmac_stl->module_id, event->event_id, NCF_LEVEL, EventStaSuccess, &fchm_info);
	return 0;
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE

/**
 * @NO{S17E03C04U}
 * @ASIL{B}
 * @brief Hobot mdma endtoend ecc fault injection
 *
 * @param[in] hb_dmac_stl hobot dma stl handle
 *
 * @return 0 for success, < 0 for failure
 *
 * @callgraph
 * @callergraph
 * @data_read
 * @data_updated
 * @design
 */
static int32_t hb_mdmac_stl_ecc_2bit_inject(struct hobot_dmac_stl *hb_dmac_stl, int32_t chan)
{
	uint32_t mask = 0;
	pr_info("%s %d-%d\n", __func__, hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	mask = 0x1u << MDMA_FUSA_ECC_MISSION_ERR(hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_PASSWD, PASSWORD_KEY);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_ECC_SET, mask);
	return 0;
}

/**
 * @NO{S17E03C04U}
 * @ASIL{B}
 * @brief Hobot mdma endtoend ecc driver clear status
 * enable endtoend ecc detection
 *
 * @param[in] hb_dmac_stl hobot dma stl handle
 *
 * @return 0 for success, < 0 for failure
 *
 * @callgraph
 * @callergraph
 * @data_read
 * @data_updated
 * @design
 */
static int32_t hb_mdmac_stl_ecc_2bit_clear(struct hobot_dmac_stl *hb_dmac_stl, int32_t chan)
{
	uint32_t mask = 0;
	int32_t val = -1;
	pr_info("%s %d-%d\n", __func__, hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	mask = 0x1u << MDMA_FUSA_ECC_MISSION_ERR(hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_PASSWD, PASSWORD_KEY);
	pr_info("1 %s clear val = %d \n", __func__, hb_regmap_read(hb_dmac_stl->module_id, MDMA_FUSA_ECC_STATUS));
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_ECC_STATUS, mask);
	pr_info("2 %s clear val = %d \n", __func__, hb_regmap_read(hb_dmac_stl->module_id, MDMA_FUSA_ECC_STATUS));
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	val = hb_regmap_read(hb_dmac_stl->module_id, MDMA_FUSA_ECC_STATUS);
	if ((val & mask) != 0) {
		pr_err("%s clear fail, val = %d, mask = %d\n", __func__, val, mask);
		return -1;
	}
	return 0;
}
//-------------------------ecc error end---------------------------------------

//-------------------------dcls error start---------------------------------------
/**
 * @NO{S17E03C04U}
 * @ASIL{B}
 * @brief Hobot mdma endtoend ecc fault injection
 *
 * @param[in] hb_dmac_stl hobot dma stl handle
 *
 * @return 0 for success, < 0 for failure
 *
 * @callgraph
 * @callergraph
 * @data_read
 * @data_updated
 * @design
 */
static int32_t hb_mdmac_stl_dcls_inject(struct hobot_dmac_stl *hb_dmac_stl, int32_t chan)
{
	uint32_t mask = 0;
	pr_info("%s %d-%d\n", __func__, hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	mask = 0x1u << MDMA_FUSA_DCLS_ERR(hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_PASSWD, PASSWORD_KEY);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_DCLS_SET, mask);
	return 0;
}

/**
 * @NO{S17E03C04U}
 * @ASIL{B}
 * @brief Hobot mdma endtoend ecc driver clear status
 * enable endtoend ecc detection
 *
 * @param[in] hb_dmac_stl hobot dma stl handle
 *
 * @return 0 for success, < 0 for failure
 *
 * @callgraph
 * @callergraph
 * @data_read
 * @data_updated
 * @design
 */
static int32_t hb_mdmac_stl_dcls_clear(struct hobot_dmac_stl *hb_dmac_stl, int32_t chan)
{
	uint32_t mask = 0;
	int32_t val = -1;
	pr_info("%s %d-%d\n", __func__, hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	mask = 0x1u << MDMA_FUSA_DCLS_ERR(hb_dmac_stl->dev_id, chan);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_PASSWD, PASSWORD_KEY);
	pr_info("1 %s clear val = %d \n", __func__, hb_regmap_read(hb_dmac_stl->module_id, MDMA_FUSA_DCLS_STATUS));
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	hb_regmap_write(hb_dmac_stl->module_id, MDMA_FUSA_DCLS_STATUS, mask);
	pr_info("2 %s clear val = %d \n", __func__, hb_regmap_read(hb_dmac_stl->module_id, MDMA_FUSA_DCLS_STATUS));
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	val = hb_regmap_read(hb_dmac_stl->module_id, MDMA_FUSA_DCLS_STATUS);
	if ((val & mask) != 0) {
		pr_err("%s clear fail, val = %d, mask = %d\n", __func__, val, mask);
		return -1;
	}
	return 0;
}
#endif /* CONFIG_ARCH_HOBOT_SOC_SIGIE */
//-------------------------dcls error end---------------------------------------

/**
 * events - the table of safety events.
 * This global variable is a table of safety events which DMA Safety Driver support.
 * And it's only read.
 */
 #ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
static struct hobot_dmac_stl_event hobot_mdma0_events[] = {
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 4,
		.fchm_err_code = 41,
		.debounce_time = 0,
		.chan = 0,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 4,
		.fchm_err_code = 43,
		.debounce_time = 0,
		.chan = 1,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_2BIT_ECC,
		.event_level = HB_MDMA_LEVEL_CF,
		.payload = 0,
		.fchm_id = 4,
		.fchm_err_code = 42,
		.debounce_time = 0,
		.chan = 0,
		.stl_inject = hb_mdmac_stl_ecc_2bit_inject,
		.stl_handle_cb = NULL,
		.stl_clear_cb = hb_mdmac_stl_ecc_2bit_clear,
		.stl_init = NULL,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_2BIT_ECC,
		.event_level = HB_MDMA_LEVEL_CF,
		.payload = 0,
		.fchm_id = 4,
		.fchm_err_code = 44,
		.debounce_time = 0,
		.chan = 1,
		.stl_inject = hb_mdmac_stl_ecc_2bit_inject,
		.stl_handle_cb = NULL,
		.stl_clear_cb = hb_mdmac_stl_ecc_2bit_clear,
		.stl_init = NULL,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_DCLS,
		.event_level = HB_MDMA_LEVEL_CF,
		.payload = 0,
		.fchm_id = 4,
		.fchm_err_code = 49,
		.debounce_time = 0,
		.chan = 0,
		.stl_inject = hb_mdmac_stl_dcls_inject,
		.stl_handle_cb = NULL,
		.stl_clear_cb = hb_mdmac_stl_dcls_clear,
		.stl_init = NULL,
		.stl_deinit = NULL,
	},
};

/**
 * events - the table of safety events.
 * This global variable is a table of safety events which DMA Safety Driver support.
 * And it's only read.
 */
static struct hobot_dmac_stl_event hobot_mdma1_events[] = {
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 4,
		.fchm_err_code = 51,
		.debounce_time = 0,
		.chan = 0,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 4,
		.fchm_err_code = 53,
		.debounce_time = 0,
		.chan = 1,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_2BIT_ECC,
		.event_level = HB_MDMA_LEVEL_CF,
		.payload = 0,
		.fchm_id = 4,
		.fchm_err_code = 52,
		.debounce_time = 0,
		.chan = 0,
		.stl_inject = hb_mdmac_stl_ecc_2bit_inject,
		.stl_handle_cb = NULL,
		.stl_clear_cb = hb_mdmac_stl_ecc_2bit_clear,
		.stl_init = NULL,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_2BIT_ECC,
		.event_level = HB_MDMA_LEVEL_CF,
		.payload = 0,
		.fchm_id = 4,
		.fchm_err_code = 54,
		.debounce_time = 0,
		.chan = 1,
		.stl_inject = hb_mdmac_stl_ecc_2bit_inject,
		.stl_handle_cb = NULL,
		.stl_clear_cb = hb_mdmac_stl_ecc_2bit_clear,
		.stl_init = NULL,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_DCLS,
		.event_level = HB_MDMA_LEVEL_CF,
		.payload = 0,
		.fchm_id = 4,
		.fchm_err_code = 59,
		.debounce_time = 0,
		.chan = 0,
		.stl_inject = hb_mdmac_stl_dcls_inject,
		.stl_handle_cb = NULL,
		.stl_clear_cb = hb_mdmac_stl_dcls_clear,
		.stl_init = NULL,
		.stl_deinit = NULL,
	},
};

#endif /* CONFIG_ARCH_HOBOT_SOC_SIGIE */

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
static struct hobot_dmac_stl_event hobot_mdma0_events[] = {
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 18,
		.fchm_err_code = 40,
		.debounce_time = 0,
		.chan = 0,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 18,
		.fchm_err_code = 42,
		.debounce_time = 0,
		.chan = 1,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 18,
		.fchm_err_code = 44,
		.debounce_time = 0,
		.chan = 2,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 18,
		.fchm_err_code = 46,
		.debounce_time = 0,
		.chan = 3,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
};

/**
 * events - the table of safety events.
 * This global variable is a table of safety events which DMA Safety Driver support.
 * And it's only read.
 */
static struct hobot_dmac_stl_event hobot_mdma1_events[] = {
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 18,
		.fchm_err_code = 49,
		.debounce_time = 0,
		.chan = 0,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 18,
		.fchm_err_code = 51,
		.debounce_time = 0,
		.chan = 1,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 18,
		.fchm_err_code = 53,
		.debounce_time = 0,
		.chan = 2,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 18,
		.fchm_err_code = 55,
		.debounce_time = 0,
		.chan = 3,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
};

#endif /* CONFIG_ARCH_HOBOT_SOC_SIGIP */

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static struct hobot_dmac_stl_event hobot_mdma0_events[] = {
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 1,
		.fchm_err_code = 15,
		.debounce_time = 0,
		.chan = 1,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_id = HB_MDMA_EVENTID_1BIT_ECC,
		.event_level = HB_MDMA_LEVEL_NCF,
		.payload = 0,
		.fchm_id = 1,
		.fchm_err_code = 17,
		.debounce_time = 0,
		.chan = 0,
		.stl_inject = hb_mdmac_stl_ecc_1bit_inject,
		.stl_handle_cb = hb_mdmac_stl_ecc_1bit_cb,
		.stl_clear_cb = hb_mdmac_stl_ecc_1bit_clear,
		.stl_init = hb_mdmac_stl_ecc_1bit_init,
		.stl_deinit = NULL,
	},
};

#endif /* CONFIG_ARCH_HOBOT_SOC_SIGIB */
/**
 * @NO{S17E03C04U}
 * @ASIL{B}
 * @brief Hobot mdma stl driver init
 *
 * @param[in] hb_dmac_stl hobot dma stl handle
 *
 * @return 0 for success, < 0 for failure
 *
 * @callgraph
 * @callergraph
 * @data_read
 * @data_updated
 * @design
 */
static int32_t hb_mdmac_stl_init(struct hobot_dmac_stl *hb_dmac_stl)
{
	int32_t i, ret;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < hb_dmac_stl->event_count; i++) {
		if (hb_dmac_stl->event[i].stl_init != NULL) {
			ret = hb_dmac_stl->event[i].stl_init(hb_dmac_stl, hb_dmac_stl->event[i].chan);
			if (ret != 0)
				return ret;
		}
	}
	return 0;
}

/**
 * @NO{S17E03C04U}
 * @ASIL{B}
 * @brief Hobot mdma stl driver deinit
 *
 * @param[in] hb_dmac_stl hobot dma stl handle
 *
 * @return 0 for success, < 0 for failure
 *
 * @callgraph
 * @callergraph
 * @data_read
 * @data_updated
 * @design
 */
static int32_t hb_mdmac_stl_deinit(struct hobot_dmac_stl *hb_dmac_stl)
{
	int32_t i, ret;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < hb_dmac_stl->event_count; i++) {
		if (hb_dmac_stl->event[i].stl_deinit != NULL) {
			ret = hb_dmac_stl->event[i].stl_deinit(hb_dmac_stl, hb_dmac_stl->event[i].chan);
			if (ret != 0)
				return ret;
		}
	}
	return 0;
}


static struct hobot_dmac_stl hobot_mdmac_stl[] = {
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.module_id = ModuleId_Mdma2,
		.dev_id = 0,
		.stl_init = hb_mdmac_stl_init,
		.stl_deinit = hb_mdmac_stl_deinit,
		.stl_irq_check = NULL,
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_count = sizeof(hobot_mdma0_events) / sizeof(struct hobot_dmac_stl_event),
		.event = hobot_mdma0_events,
		.chan_num = MDMAC_MAX_CHAN,
		.chan_map = {(1 << MDMAC_MAX_CHAN) - 1},
	},
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	{
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.module_id = ModuleId_Mdma3,
		.dev_id = 1,
		.stl_init = hb_mdmac_stl_init,
		.stl_deinit = hb_mdmac_stl_deinit,
		.stl_irq_check = NULL,
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		.event_count = sizeof(hobot_mdma1_events) / sizeof(struct hobot_dmac_stl_event),
		.event = hobot_mdma1_events,
		.chan_num = MDMAC_MAX_CHAN,
		.chan_map = {(1 << MDMAC_MAX_CHAN) - 1},
	},
#endif
};

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t mdma_stl_init(struct user_stl_func *stl_info)
{
	int32_t i;
	struct hobot_dmac_stl *hb_dmac_stl = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < ARRAY_SIZE(hobot_mdmac_stl); i++)
		if (hobot_mdmac_stl[i].module_id == stl_info->module_id)
			hb_dmac_stl = &hobot_mdmac_stl[i];

	if (hb_dmac_stl == NULL) {
		pr_err("mdma_stl_init no matched module_id: %d\n", stl_info->module_id);
		return -1;
	}

	if (hb_dmac_stl->stl_init != NULL) {
		if (hb_dmac_stl->stl_init(hb_dmac_stl)) {
			pr_err("stl_init failed\n");
			return -1;
		}
	}
	hb_dmac_stl->status = DMAC_FUSA_READY;

	return 1;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t mdma_stl_handle(struct user_stl_func *stl_info)
{
	int32_t i, ret = 0;
	struct hobot_dmac_stl *hb_dmac_stl = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < ARRAY_SIZE(hobot_mdmac_stl); i++)
		if (hobot_mdmac_stl[i].module_id == stl_info->module_id)
			hb_dmac_stl = &hobot_mdmac_stl[i];

	if (hb_dmac_stl == NULL) {
		pr_err("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < hb_dmac_stl->event_count; i++) {
		if ((hb_dmac_stl->event[i].fchm_err_code == stl_info->fchm_info.fchm_err_code) &&
			(hb_dmac_stl->event[i].stl_handle_cb != NULL)) {
			hb_dmac_stl->event[i].fchm_fault_sequence = stl_info->fchm_info.fchm_fault_sequence;
			ret = hb_dmac_stl->event[i].stl_handle_cb(hb_dmac_stl, hb_dmac_stl->event[i].chan, &hb_dmac_stl->event[i]);
			if (ret != 0) {
				pr_err("event[%d].stl_handle_cb failed\n", i);
			}
			return ret;
		}
	}
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t mdma_stl_deinit(struct user_stl_func *stl_info)
{
	int32_t i;
	struct hobot_dmac_stl *hb_dmac_stl = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < ARRAY_SIZE(hobot_mdmac_stl); i++)
		if (hobot_mdmac_stl[i].module_id == stl_info->module_id)
			hb_dmac_stl = &hobot_mdmac_stl[i];

	if (hb_dmac_stl == NULL) {
		pr_err("mdma_stl_deinit no matched module_id: %d\n", stl_info->module_id);
		return -1;
	}

	if (hb_dmac_stl->stl_deinit != NULL) {
		if (hb_dmac_stl->stl_deinit(hb_dmac_stl)) {
			pr_err("stl_deinit failed\n");
			return -1;
		}
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (i >= ARRAY_SIZE(hobot_mdmac_stl))
		return -1;
	hobot_mdmac_stl[i].status = DMAC_FUSA_IDLE;
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t mdma_stl_inject(struct user_stl_func *stl_info)
{
	int32_t ret = 0, i;
	struct hobot_dmac_stl *hb_dmac_stl = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < ARRAY_SIZE(hobot_mdmac_stl); i++)
		if (hobot_mdmac_stl[i].module_id == stl_info->module_id)
			hb_dmac_stl = &hobot_mdmac_stl[i];

	if (hb_dmac_stl == NULL) {
		pr_err("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < hb_dmac_stl->event_count; i++) {
		if ((hb_dmac_stl->event[i].fchm_err_code == stl_info->fchm_info.fchm_err_code) &&
			(hb_dmac_stl->event[i].stl_inject != NULL)) {
			ret = hb_dmac_stl->event[i].stl_inject(hb_dmac_stl, hb_dmac_stl->event[i].chan);
			if (ret != 0) {
				pr_err("event[%d].stl_inject failed\n", hb_dmac_stl->event[i].fchm_err_code);
			}
			return ret;
		}
	}
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t mdma_stl_selfcheck(struct user_stl_func *stl_info)
{
	int32_t ret = 0, i;
	struct hobot_dmac_stl *hb_dmac_stl = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < ARRAY_SIZE(hobot_mdmac_stl); i++)
		if (hobot_mdmac_stl[i].module_id == stl_info->module_id)
			hb_dmac_stl = &hobot_mdmac_stl[i];

	if (hb_dmac_stl == NULL) {
		pr_err("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < hb_dmac_stl->event_count; i++) {
		if (hb_dmac_stl->event[i].stl_inject != NULL) {
			ret = hb_dmac_stl->event[i].stl_inject(hb_dmac_stl, hb_dmac_stl->event[i].chan);
			if (ret != 0) {
				pr_err("event[%d] selfcheck failed\n", hb_dmac_stl->event[i].fchm_err_code);
				return ret;
			}
		}
	}
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t mdma_stl_clear(struct user_stl_func *stl_info)
{
	int32_t i, ret;
	struct hobot_dmac_stl *hb_dmac_stl = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < ARRAY_SIZE(hobot_mdmac_stl); i++)
		if (hobot_mdmac_stl[i].module_id == stl_info->module_id)
			hb_dmac_stl = &hobot_mdmac_stl[i];

	if (hb_dmac_stl == NULL) {
		pr_err("unknown module id [%d]\n", stl_info->module_id);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < hb_dmac_stl->event_count; i++) {
		if ((hb_dmac_stl->event[i].fchm_err_code == stl_info->fchm_info.fchm_err_code) &&
			(hb_dmac_stl->event[i].stl_clear_cb != NULL)) {
			ret = hb_dmac_stl->event[i].stl_clear_cb(hb_dmac_stl,  hb_dmac_stl->event[i].chan);
			if (ret != 0) {
				pr_err("event[%d].stl_clear_cb failed\n", hb_dmac_stl->event[i].fchm_err_code);
			}
			return ret;
		}
	}
	return 0;
}
