/*
 * COPYRIGHT NOTICE
 * Copyright (C) 2020-2023 Horizon Robotics, Inc.
 * All rights reserved.
 *
 */
#define pr_fmt(fmt) "bpu-stl: " fmt
#include <linux/module.h>
#include <linux/device.h>
#include <linux/of.h>
#include <linux/fs.h>
#include <linux/slab.h>
#include <linux/platform_device.h>
#include <asm/io.h>
#include <linux/watchdog.h>
#include <linux/uaccess.h>
#include <linux/delay.h>
#include <linux/hobot_diag.h>
#include "../bpu.h"
#include "../bpu_core.h"
#include "bpu_stl.h"
/* only some soc support hw stl */

/* Use for diagnose report payload code */
#define DIAG_ID	208

#define BPU_STL_DEBUG

#define MIN_SND_MS (1)
#define MAX_SND_MS (512)

#define BIT32_MASK	(0xFFFFFFFFu)
#define BIT32_SHIFT	(32u)
#define REG_SHIFT	(2u)
#define NAME_LEN	(10)


#define FUSA_SYS_REG_GAP	(0x1000u)
static inline uint32_t bpu_stl_reg_read(const bpu_core_hw_inst_t *core, uint32_t offset)
{
	return readl((uint8_t *)core->base + FUSA_SYS_REG_GAP + offset);
}

/* compare write and expected value to guarant write success */
static inline void bpu_stl_reg_write(const bpu_core_hw_inst_t *core,
		uint32_t offset, uint32_t val)
{
	writel(val, (uint8_t *)core->base + FUSA_SYS_REG_GAP + offset);
}

static inline uint32_t bpu_stl_safe_reg_read(const bpu_core_hw_inst_t *core, uint32_t offset)
{
	uint32_t val1, val2, val3;

	val1 = bpu_stl_reg_read(core, offset);
	val2 = bpu_stl_reg_read(core, offset);

	if (val1 == val2) {
		return val1;
	}

	val3 = bpu_stl_reg_read(core, offset);
	if (val1 == val3) {
		return val1;
	}

	if (val2 == val3) {
		return val2;
	}

	/* FIXME report info to diagnose */
	return val1;
}

/* compare write and expected value to guarant write success */
static int32_t bpu_stl_safe_reg_write(const bpu_core_hw_inst_t *core,
		uint32_t offset, uint32_t val)
{
	uint32_t tmp_val;

	bpu_stl_reg_write(core, offset, val);
	tmp_val = bpu_stl_safe_reg_read(core, offset);

	if (tmp_val == val) {
		return 0;
	}
	/* may be report error to dignose*/
	return -EINVAL;
}

/* lock the stl registers to prevent unexpect write*/
static void bpu_stl_config_lock(const bpu_core_hw_inst_t *core)
{
	bpu_stl_reg_write(core, PASSWORD, 0);
}

/* unlock the stl registers for writing */
static void bpu_stl_config_unlock(const bpu_core_hw_inst_t *core)
{
	bpu_stl_reg_write(core, PASSWORD, PASSWD_KEY);
}

static int32_t bpu_stl_mission_mask(const bpu_core_hw_inst_t *core)
{
	int32_t ret = 0;

	return ret;
}

static int32_t bpu_stl_mission_unmask(const bpu_core_hw_inst_t *core)
{
	return 0;
}

/* Get the missionX int status  */
static uint32_t bpu_stl_mission_stat(const bpu_core_hw_inst_t *core,
		uint32_t index)
{
	return 0;
}

static int32_t bpu_stl_mission_stat_clear(const bpu_core_hw_inst_t *core,
		uint32_t index, uint32_t val)
{
	return 0;
}

static int32_t bpu_stl_latent_mask(const bpu_core_hw_inst_t *core)
{
	int32_t ret = 0;

	return ret;
}

static int32_t bpu_stl_latent_unmask(const bpu_core_hw_inst_t *core)
{
	int32_t ret = 0;

	return ret;
}

/* Get the latentX int status  */
static uint32_t bpu_stl_latent_stat(const bpu_core_hw_inst_t *core,
		uint32_t index)
{
	return 0;
}

static int32_t bpu_stl_latent_stat_clear(const bpu_core_hw_inst_t *core,
		uint32_t index, uint32_t val)
{
	return 0;
}

/* Get the mission x stat and clear */
static uint32_t bpu_stl_mission_info(const bpu_core_hw_inst_t *core, uint32_t index)
{

	return 0;
}

/* Get the latent x stat and clear */
static uint32_t bpu_stl_latent_info(const bpu_core_hw_inst_t *core, uint32_t index)
{
	return 0;
}

/* BPU stl start work after bpu powerup */
static int32_t bpu_stl_enable(bpu_core_hw_inst_t *core)
{
	uint32_t tmp_val;
	int32_t ret;
	uint32_t tmp_info;
	int32_t i;

	if (core == NULL) {
		bpu_pr_err("NO Real BPU stl to be enable!!\n");
		return -ENODEV;
	}

	bpu_stl_config_unlock(core);

	/* clear FUSACTRL to prevent last test influence*/
	bpu_stl_safe_reg_write(core, FUSACTRL, 0);
	ret = bpu_stl_mission_mask(core);
	ret += bpu_stl_latent_mask(core);

	tmp_val = bpu_stl_safe_reg_read(core, FUSACTRL);
	tmp_val |= (ECC_EN_EN | ECC_DE_EN | PARITY_EN_EN
			| PARITY_DE_EN | PATTERN_EN);

	tmp_val |= (DCLS_COMP_EN | AXI_TRAN_EN | AXI_MUX_EN);

	ret += bpu_stl_safe_reg_write(core, FUSACTRL, tmp_val);

	/* Clean up possible false positives */
	for (i = MINTSTAT0; i <= MINTSTAT_END; i += 4) {
		tmp_info = bpu_stl_safe_reg_read(core, i);
		if (tmp_info != 0u) {
			bpu_stl_reg_write(core, i, tmp_info);
			continue;
		}
	}
	for (i = LINTSTAT0; i <= LINTSTAT_END; i += 4) {
		tmp_info = bpu_stl_safe_reg_read(core, i);
		if (tmp_info != 0u) {
			bpu_stl_reg_write(core, i, tmp_info);
			continue;
		}
	}

	bpu_stl_config_lock(core);

	return ret;
}

/* BPU stl start work before bpu powerdown */
static int32_t bpu_stl_disable(bpu_core_hw_inst_t *core)
{
	uint32_t tmp_val;
	int32_t ret = 0;

	if (core == NULL) {
		bpu_pr_err("NO Real BPU stl to be stop!!\n");
		return -ENODEV;
	}

	bpu_stl_config_unlock(core);

	tmp_val = bpu_stl_safe_reg_read(core, FUSACTRL);
	tmp_val &= (~(ECC_EN_EN | ECC_DE_EN | PARITY_EN_EN | PARITY_DE_EN
			| DCLS_COMP_EN | PATTERN_EN | AXI_TRAN_EN | AXI_MUX_EN));

	ret += bpu_stl_safe_reg_write(core, FUSACTRL, tmp_val);

	ret += bpu_stl_latent_mask(core);
	ret += bpu_stl_mission_mask(core);

	bpu_stl_config_lock(core);

	return ret;
}

#ifdef BPU_STL_DEBUG
static ssize_t bpu_stl_running_inject_store(struct device *dev, struct device_attribute *attr,
				  const char *buf, size_t len)
{
	return (ssize_t)len;
}

static const char *bpu_core_fault_info[] = {
	"1 CSR Fault Inject test(core0:332 or 335 core1:376 or 379)",
	"2 ECC Fault Inject test(core0:331 or 332 core1:375 or 376)",
	"4 Datapath Parity Fault Inject test(core0:332 or 334 core1:376 or 378)",
	"8 Subsys CSR Fault Inject(core0:297 core1:341)",
	"Add value to run the corresponding tests"
};
static ssize_t bpu_stl_running_inject_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	int32_t count = 0;
	int32_t i;

	for (i = 0; i < (int32_t)(sizeof(bpu_core_fault_info) / sizeof(bpu_core_fault_info[0])); i++) {
		count += sprintf(&buf[count], "%s\n", bpu_core_fault_info[i]);
	}

	return count;
}
static DEVICE_ATTR(running_inject, S_IRUGO | S_IWUSR, /*PRQA S 0636*/ /*PRQA S 4501*/ /* Linux Macro */
		bpu_stl_running_inject_show, bpu_stl_running_inject_store);
#endif


static struct attribute *bpu_stl_attrs[] = {
#ifdef BPU_STL_DEBUG
	&dev_attr_running_inject.attr,
#endif
	NULL,
};

static struct attribute_group bpu_stl_attr_group = {
	.attrs = bpu_stl_attrs,
};

/* diagnose adapt */
static int32_t bpu_stl_polling_cb(void *dev, struct err_info error)
{
	bpu_core_hw_inst_t *core = (bpu_core_hw_inst_t *)dev;
	struct diag_event event = {0};
	uint32_t value, sys_value;

	if (core == NULL) {
		return 0;
	}

	value = bpu_stl_safe_reg_read(core, PASSWORD);
	if(value != DEFAULT_PASSWD_KEY) {
		event.module_id = (uint16_t)ModuleDiag_bpu0 + (uint16_t)core->index;
		event.event_id = (uint16_t)EventIdIntervalRBackErr;
		event.fchm_err_code = 65535;
		event.event_prio = (uint8_t)DiagMsgPrioHigh;
		event.event_sta = 1u;
		(void)diagnose_send_event(&event);
	}

	return 0;
}

static int32_t bpu_stl_err_cb(void *dev, struct err_info error)
{
	// bpu_core_hw_inst_t *core = (bpu_core_hw_inst_t *)dev;
	// struct diag_event event = {0};
	// uint32_t value;
	// uint8_t tmp_level = 0;

	// if (core == NULL) {
	// 	return 0;
	// }

	// error.errcode -= error_code_base[core->index];

	// if(core->inject_bit > 0u) {
	// 	if ((core->inject_bit & ECC_TEST_BIT) > 0u) {
	// 		(void)bpu_stl_set_ecc_test(core, 0u);
	// 		core->inject_bit &= (~ECC_TEST_BIT);
	// 	}

	// 	if ((core->inject_bit & PARITY_TEST_BIT) > 0u) {
	// 		(void)bpu_stl_set_parity_test(core, 0u);
	// 		core->inject_bit &= (~PARITY_TEST_BIT);
	// 	}

	// 	if ((core->inject_bit & CSR_TEST_BIT) > 0u) {
	// 		(void)bpu_stl_set_csr_test(core, 0u);
	// 		core->inject_bit &= (~CSR_TEST_BIT);
	// 	}

	// 	if ((core->inject_bit & SYS_CSR_TEST_BIT) > 0u) {
	// 		(void)bpu_stl_set_sys_csr_test(core, 0u);
	// 		core->inject_bit &= (~SYS_CSR_TEST_BIT);
	// 	}
	// 	up(&core->inject_sem);
	// 	return 0;
	// }

	// if((error.errcode >= MINTERR_START) && (error.errcode <= MINTERR_END)) {
	// 	value = bpu_stl_mission_info(core, error.errcode - MINTERR_START);
	// 	if (value > 0u) {
	// 		/* try to recovery bpu when real stl error occur */
	// 		if (core->core->reserved[3] == 0) {
	// 			/* real error occur not inject error */
	// 			if (bpu_sched_recover_core(core->core) != 0) {
	// 				tmp_level = DiagMsgPrioHigh;
	// 			} else {
	// 				tmp_level = DiagMsgPrioMid;
	// 			}
	// 		} else {
	// 			tmp_level = DiagMsgPrioHigh;
	// 		}
	// 		event.module_id = (uint16_t)ModuleDiag_bpu0 + (uint16_t)core->index;
	// 		event.event_id = (uint16_t)EventIdEccErr;
	// 		event.event_prio = (uint8_t)tmp_level;
	// 		event.fchm_err_code = (uint16_t)(error.errcode + error_code_base[core->index]);
	// 		event.event_sta = 1u;
	// 		event.payload[0] = (uint8_t)(error.errcode - MINTERR_START);
	// 		event.payload[1] = (uint8_t)value;
	// 		event.env_len = 4u;
	// 		(void)diagnose_send_event(&event);
	// 	}
	// } else if((error.errcode >= LINTERR_START) && (error.errcode <= LINTERR_END)) {
	// 	value = bpu_stl_latent_info(core, error.errcode - LINTERR_START);
	// 	if (value > 0u) {
	// 		event.module_id = (uint16_t)ModuleDiag_bpu0 + (uint16_t)core->index;
	// 		event.event_id = (uint16_t)EventIdEccCor;
	// 		event.event_prio = (uint8_t)DiagMsgPrioLow;
	// 		event.fchm_err_code = (uint16_t)(error.errcode + error_code_base[core->index]);
	// 		event.event_sta = 1u;
	// 		event.payload[0] = (uint8_t)(error.errcode - MINTERR_START);
	// 		event.payload[1] = (uint8_t)value;
	// 		event.env_len = 4u;
	// 		(void)diagnose_send_event(&event);
	// 	}
	// } else if(error.errcode == SYS_MINTERR) {
	// 	value = bpu_stl_safe_reg_read(core, SYS_MINTSTAT0 + FUSA_SYS_REG_GAP);
	// 	if (value != 0u) {
	// 		event.module_id = (uint16_t)ModuleDiag_bpu0 + (uint16_t)core->index;
	// 		event.event_id = (uint16_t)EventIdBPUSysParityCheckErr;
	// 		event.event_prio = (uint8_t)DiagMsgPrioHigh;
	// 		event.fchm_err_code = (uint16_t)(error.errcode + error_code_base[core->index]);
	// 		event.event_sta = 1u;
	// 		(void)diagnose_send_event(&event);
	// 		(void)bpu_stl_safe_reg_write(core,
	// 				SYS_MINTSTAT0 + FUSA_SYS_REG_GAP, value);
	// 	}
	// } else {
	// 	dev_err(core->dev, "bpu stl%d error code err :%u\n", core->index, error.errcode);
	// }

	return 0;
}

static struct diag_register_info bpu_diag_info;
static int32_t bpu_stl_diag_register(bpu_core_hw_inst_t *core)
{
	static struct diag_event_id_handle bpu_stl_id_hd[] = {
		{ (uint8_t)EventIdPoll, MIN_SND_MS, MAX_SND_MS, bpu_stl_polling_cb, NULL },
		{ (uint8_t)EventIdCheckErr, MIN_SND_MS, MAX_SND_MS, bpu_stl_err_cb, NULL },
		{ (uint8_t)EventIdParityCheckErr, MIN_SND_MS, MAX_SND_MS, NULL, NULL },
		{ (uint8_t)EventIdParityInjectErr, MIN_SND_MS, MAX_SND_MS, NULL, NULL },
		{ (uint8_t)EventIdLockstepCheckErr, MIN_SND_MS, MAX_SND_MS, NULL, NULL },
		{ (uint8_t)EventIdRBackErr, MIN_SND_MS, MAX_SND_MS, NULL, NULL },
		{ (uint8_t)EventIdIntervalRBackErr, MIN_SND_MS, MAX_SND_MS, NULL, NULL },
		{ (uint8_t)EventIdEccErr, MIN_SND_MS, MAX_SND_MS, NULL, NULL },
		{ (uint8_t)EventIdEccInjectErr, MIN_SND_MS, MAX_SND_MS, NULL, NULL },
		{ (uint8_t)EventIdEccCor, MIN_SND_MS, MAX_SND_MS, NULL, NULL },
		{ (uint8_t)EventIdIntMisinfoErr, MIN_SND_MS, MAX_SND_MS, NULL, NULL },

		{ (uint8_t)EventIdBPUSysParityCheckErr, MIN_SND_MS, MAX_SND_MS, NULL, NULL },
		{ (uint8_t)EventIdBPUSysParityInjectErr, MIN_SND_MS, MAX_SND_MS, NULL, NULL },
		{ (uint8_t)EventIdBPUDpParityCheckErr, MIN_SND_MS, MAX_SND_MS, NULL, NULL },
		{ (uint8_t)EventIdBPUDpParityInjectErr, MIN_SND_MS, MAX_SND_MS, NULL, NULL },
	};
	uint8_t i;
	int32_t ret;

	bpu_diag_info.module_id = (uint16_t)ModuleDiag_bpu0 + (uint16_t)core->index;
	bpu_diag_info.event_cnt =
		(uint8_t)(sizeof(bpu_stl_id_hd) / sizeof(bpu_stl_id_hd[0]));

	(void)memcpy((void *)bpu_diag_info.event_handle,
			(void *)bpu_stl_id_hd, sizeof(bpu_stl_id_hd));
	for (i = 0; i < bpu_diag_info.event_cnt; i++) {
		bpu_diag_info.event_handle[i].data = (void *)core;
	}

	ret = diagnose_register(&bpu_diag_info);
	if (ret != 0) {
		struct diag_event event = {0};
		event.module_id = (uint16_t)ModuleDiag_bpu0 + (uint16_t)core->index;
		event.fchm_err_code = 65535;
		event.event_prio = (uint8_t)DiagMsgPrioHigh;
		event.event_sta = 1u;
		(void)diagnose_send_event(&event);
	}

	return ret;
}

static int32_t bpu_stl_diag_unregister(const bpu_core_hw_inst_t *core)
{
	return diagnose_unregister((uint16_t)ModuleDiag_bpu0 + (uint16_t)core->index);
}

static int32_t bpu_stl_init_use(const bpu_core_hw_inst_t *core)
{
	struct bpu_core *host_core;
	int32_t ret;

	if (core != NULL) {
		host_core = core->host;
		ret = bpu_device_add_group(host_core->dev, &bpu_stl_attr_group);
		if (ret < 0) {
			bpu_dev_err(host_core, "Create bpu stl debug group failed\n");
			return ret;
		}

		ret = bpu_stl_diag_register(core);
		if (ret < 0) {
			bpu_device_remove_group(host_core->dev, &bpu_stl_attr_group);
			bpu_dev_err(host_core, "Regist bpu stl%d to diag failed\n", core->index);
			return ret;
		}

		ret = bpu_stl_enable(core);
		if (ret != 0) {
			(void)bpu_stl_diag_unregister(core);
			bpu_device_remove_group(host_core->dev, &bpu_stl_attr_group);
			bpu_dev_err(host_core, "BPU core%d init stl failed\n", core->index);
			return ret;
		}
	}
	return 0;
}

/* for data path inject test */
static int32_t bpu_stl_post_init_use(const bpu_core_hw_inst_t *core)
{
	struct bpu_core *host_core;
	int32_t ret;

	if (core == NULL) {
		return -EINVAL;
	}

	host_core = core->host;

	return 0;
}

static int32_t bpu_stl_report(const bpu_core_hw_inst_t *core, uint32_t info,
		uint64_t data, uint32_t error)
{
	int32_t ret = 0;
	struct diag_event event = {0};

	if (error > 0) {
		bpu_stl_config_unlock(core);
		/* clear FUSACTRL to prevent aberrant bpu status trigger critical error */
		bpu_stl_safe_reg_write(core, FUSACTRL, 0);
		bpu_stl_config_lock(core);
		event.module_id = (uint16_t)ModuleDiag_bpu0 + (uint16_t)core->index;
		if (info == 0) {
			event.event_id = (uint16_t)EventIdBPUIntRegErr;
		}
		if (error >= 3) {
			event.event_prio = (uint8_t)DiagMsgPrioHigh;
		} else if (error == 2) {
			event.event_prio = (uint8_t)DiagMsgPrioMid;
		} else {
			event.event_prio = (uint8_t)DiagMsgPrioLow;
		}
		event.fchm_err_code = 65535;
		event.event_sta = 1u;
		if (data != 0) {
			*(uint32_t *)event.payload = (uint32_t)(data >> BIT32_SHIFT);/*PRQA S 3305*/ /* which payload len is 32bit, not error */
			event.env_len = 4u;
			ret = diagnose_send_event(&event);
			*(uint32_t *)event.payload = (uint32_t)(data & BIT32_MASK);/*PRQA S 3305*/ /* which payload len is 32bit, not error */
			event.env_len = 4u;
		}
		ret = diagnose_send_event(&event);
	}

	return ret;
}

/* break E1, no need error return when use the function */
static void bpu_stl_deinit_use(const bpu_core_hw_inst_t *core)
{
	struct bpu_core *host_core;
	int32_t ret;

	if (core != NULL) {
		host_core = core->host;
		ret = bpu_stl_disable(core);
		if (ret != 0) {
			bpu_dev_err(host_core, "BPU core%d deinit stl failed\n", core->index);
		}
		(void)bpu_stl_diag_unregister(core);
		bpu_device_remove_group(host_core->dev, &bpu_stl_attr_group);
	}
}

static struct bpu_extra_ops bpu_stl_ops = {
	.init = bpu_stl_init_use,
	.post_init = bpu_stl_post_init_use,
	.report = bpu_stl_report,
	.deinit = bpu_stl_deinit_use,
};

static int __init bpu_stl_init(void)
{
	int32_t ret;

	ret = bpu_extra_ops_register(&bpu_stl_ops);
	if (ret != 0) {
		bpu_pr_err("BPU stl driver register to bpu failed!\n");
	}

	return ret;
}

static void __exit bpu_stl_exit(void)
{
	bpu_extra_ops_unregister(&bpu_stl_ops);
}

module_init(bpu_stl_init);
module_exit(bpu_stl_exit);

MODULE_DESCRIPTION("Driver for Horizon BPU stl");
MODULE_AUTHOR("Zhang Guoying <guoying.zhang@horizon.ai>");
MODULE_LICENSE("Proprietary");
