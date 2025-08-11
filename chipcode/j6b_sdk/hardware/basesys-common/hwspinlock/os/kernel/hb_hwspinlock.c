/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file hobot_hwspinlock.c
 *
 * @NO{S17E09C04U}
 * @ASIL{B}
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/delay.h>
#include <linux/types.h>
#include <linux/err.h>
#include <linux/io.h>
#include <linux/pm_runtime.h>
#include <linux/slab.h>
#include <linux/hwspinlock.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>

#include "hwspinlock_internal.h"
#include "hwspinlock_hardware.h"
#include "hb_hwspinlock_reset.h"

/*error code*/
#define HWLOCK_IS_ERR		(1)/**< errcode*/
#define HWLOCK_IS_OK		(0)/**< success*/
#define TRYLOCK_IS_ERR		(0)/**< errcode*/
#define TRYLOCK_IS_OK		(1)/**< success*/
#define HWLOCK_TIMEOUT		(50)/**< block time in ms*/
#define HWLOCK_FUSA_STL/**< FUSA STL*///FPGA no supoort fusa

/* convenience wrappers for printing errors and debug messages */
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define hwlock_err(fmt, ...) pr_err("hwlock-drv: %s() [%d] error: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define hwlock_dbg(fmt, ...) pr_debug("hwlock-drv: %s()[%d] debug: "fmt, __func__, __LINE__, ##__VA_ARGS__)

/**
 * @enum hwlock_instance_id_e
 * Define the descriptor of hwspinlock instance id.
 * @NO{S17E09C04}
 */
enum hwlock_instance_id_e {
	HWLOCK_CPU_INS0 = 0,
	HWLOCK_CPU_INS1,
	NUM_HWLOCK_INS
};

/**
 * @struct spinlock_info
 * @brief Define the descriptor of hwspinlock.
 * @NO{S17E09C04}
 */
struct spinlock_info {
	int32_t taken_call_value;/**< taken call value*/
	int32_t err_flag;/**< error flag*/
};

/**
 * @struct hb_hwlock_dev
 * @brief Define the descriptor of hwspinlock device.
 * @NO{S17E09C04}
 */
struct hb_hwlock_dev {
	atomic_t refcnt;/**< hwspinlock reference counter*/
	uint16_t fusa_module_id;/**< fusa moudle id*/
	struct hwspinlock_device *bank;/**< hwspinlock bank*/
	uint8_t *reg_dump;/**< hwspinlock register dump for suspend and resume*/
	uint64_t reg_size;/**< hwspinlock register size for suspend and resume*/
};

/*store the key value(callkey or returnkey) of holding the lock*/
static struct spinlock_info spinlock_taken[NUM_HWLOCK_TOTAL];

/**
 * note: the reset api does not support multithreading
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hb_hwspinlock_reset(struct hwspinlock *hwlock)
{
	int32_t id = 0;
	uint32_t taken_id = 0;
	int32_t key_value = 0;
	int32_t call_value = 0;
	void __iomem *lock_addr = NULL;

	if (hwlock == NULL) {
		hwlock_err("hwlock is NULL\n");
		return -EINVAL;
	}

	id = hwspin_lock_get_id(hwlock);
	taken_id = hw_get_spinlock_taken_id((uint32_t)id);
	if (taken_id == INVALID_TAKEN_ID) {
		hwlock_err("lock_id %d is invalid\n", id);
		return -EINVAL;
	}

	lock_addr = hwlock->priv;
	if (lock_addr == NULL) {
		hwlock_err("lock_addr is NULL\n");
		return -EINVAL;
	}

	/*clear err_flag*/
	if (spinlock_taken[taken_id].err_flag == HWLOCK_IS_ERR) {
		spinlock_taken[taken_id].err_flag = HWLOCK_IS_OK;
	}

	/*getkey == callkey == returnkey*/
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	key_value = (int32_t)readl((uint8_t *)lock_addr + GETKEY_OFFSET);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	call_value = (int32_t)readl((uint8_t *)lock_addr + CALLKEY_OFFSET);
	while (key_value != call_value) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		writel((uint32_t)call_value, (uint8_t *)lock_addr + RETURNKEY_OFFSET);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		call_value = (int32_t)readl((uint8_t *)lock_addr + CALLKEY_OFFSET);
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	writel((uint32_t)call_value, (uint8_t *)lock_addr + RETURNKEY_OFFSET);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	call_value = (int32_t)readl((uint8_t *)lock_addr + CALLKEY_OFFSET);
	if ((uint32_t)call_value != KEY_INIT_VAL) {
		hwlock_err("lock[%d] reset failed, callkey [%d] != KEY_INIT_VAL\n", id, call_value);
		return -EAGAIN;
	}

	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	hwlock_dbg("lock[%d] reset success\n", id);

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
EXPORT_SYMBOL(hb_hwspinlock_reset);

/**
 * @NO{S17E09C04U}
 * @brief trylock the hobot hardware spinlock.
 *
 * @param[in] lock: the hwspinlock to be locked
 * @param[out] None
 *
 * @retval "1": success
 * @retval "0": error
 *
 * @data_read None
 * @data_updated spinlock_taken:store the key value(callkey or returnkey) of holding the lock
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_hwspinlock_trylock(struct hwspinlock *lock)
{
	void __iomem *lock_addr = lock->priv;
	int32_t key_value;
	int32_t call_value;
	int32_t id = hwspin_lock_get_id(lock);
	struct hb_hwlock_dev *hwlock_pm = NULL;
	unsigned long expire = 0ul;
	uint32_t taken_id = hw_get_spinlock_taken_id((uint32_t)id);

	if (taken_id == INVALID_TAKEN_ID) {
		hwlock_err("lock_id %d is invalid\n", id);

		return TRYLOCK_IS_ERR;
	}

	if (spinlock_taken[taken_id].err_flag == HWLOCK_IS_ERR) {
		hwlock_err("lock_id %d is error: err_flag %d\n",
			id, spinlock_taken[taken_id].err_flag);

		return TRYLOCK_IS_ERR;//failed
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	key_value = (int32_t)readl((uint8_t *)lock_addr + GETKEY_OFFSET);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	call_value = (int32_t)readl((uint8_t *)lock_addr + CALLKEY_OFFSET);
	if ((uint32_t)key_value > GETKEY_OVERFLOW) {
		hwlock_err("lock_id[%d] get_key overflow, key value: %d\n", id, key_value);
		spinlock_taken[taken_id].err_flag = HWLOCK_IS_ERR;

		return TRYLOCK_IS_ERR;
	}

	/*
	 * Due to the nature of the hardware, you must wait for key_value and call_value
	 * to be exactly equal. If the lock is not equal, the lock is currently occupied
	 * by another entity.
	 */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	expire = msecs_to_jiffies((unsigned long)HWLOCK_TIMEOUT) + jiffies;
	while (key_value != call_value) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (time_after(jiffies, expire) == true) {
			hwlock_err("lock[%d] timeout: %lld\n",id, (uint64_t)HWLOCK_TIMEOUT);
			spinlock_taken[taken_id].err_flag = HWLOCK_IS_ERR;

			return TRYLOCK_IS_ERR;//failed
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		call_value = (int32_t)readl((uint8_t *)lock_addr + CALLKEY_OFFSET);
	}

	spinlock_taken[taken_id].taken_call_value = call_value;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hwlock_pm = (struct hb_hwlock_dev * )dev_get_drvdata(lock->bank->dev);

	return TRYLOCK_IS_OK;// success
}

/**
 * @NO{S17E09C04U}
 * @brief unlock the hobot hardware spinlock.
 *
 * @param[in] lock: the hwspinlock to be unlocked
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated spinlock_taken:store the key value(callkey or returnkey) of holding the lock
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_hwspinlock_unlock(struct hwspinlock *lock)
{
	void __iomem *lock_addr = lock->priv;
	int32_t id = hwspin_lock_get_id(lock);
	struct hb_hwlock_dev *hwlock_pm = NULL;
	uint32_t taken_id = hw_get_spinlock_taken_id((uint32_t)id);

	if (taken_id == INVALID_TAKEN_ID) {
		hwlock_err("lock id %d is invalid\n", id);
		return;
	}

	if (spinlock_taken[taken_id].err_flag == HWLOCK_IS_ERR ||
		spinlock_taken[taken_id].taken_call_value == 0) {
		hwlock_err("lock[%d] is no init or fault\n", id);
		return;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	writel((uint32_t)spinlock_taken[taken_id].taken_call_value,
		(uint8_t *)lock_addr + RETURNKEY_OFFSET);
	spinlock_taken[taken_id].taken_call_value = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hwlock_pm = (struct hb_hwlock_dev * )dev_get_drvdata(lock->bank->dev);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct hwspinlock_ops hobot_hwspinlock_ops = {
	.trylock = hobot_hwspinlock_trylock,
	.unlock = hobot_hwspinlock_unlock,
};

static ssize_t hobot_hwspinlock_reset_show
	(struct device *dev, struct device_attribute *attr, char *buf)
{
	return 0;
}

/**
 * @NO{S17E09C04U}
 * @brief Rely on SYSFS, provide the reset hardware spinlock function.
 *
 * @param[in] dev: device of hwspinlock
 * @param[in] attr: device atttribute of hwspinlock
 * @param[in] buf: buf
 * @param[in] count: count
 * @param[out] None
 *
 * @retval length of (buf,count)
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t hobot_hwspinlock_reset_store
	(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	int32_t id = 0;
	long int res = 0;
	uint32_t taken_id = 0;
	int32_t key_value = 0;
	int32_t call_value = 0;
	struct hb_hwlock_dev *hwlock_pm = NULL;
	struct hwspinlock_device *bank = NULL;
	void __iomem *lock_addr = NULL;

	if (buf == NULL || count <= 0U) {
		hwlock_err("reset cmd -- buf is NULL or count[%ld] is invlaid\n", count);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	hwlock_dbg("reset cmd -- %s\n",buf);
	if (kstrtol(buf, 0, &res) != 0) {
		hwlock_err("kstrtol failed\n");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hwlock_pm = (struct hb_hwlock_dev * )dev_get_drvdata(dev);
	if (hwlock_pm == NULL) {
		hwlock_err("lock id %d hwlock_pm is NULL\n", id);
		return -EINVAL;
	}

	id = (int32_t)res;
	bank = (struct hwspinlock_device *)hwlock_pm->bank;
	taken_id = hw_get_spinlock_taken_id((uint32_t)id);
	if (bank == NULL ||
	    taken_id == INVALID_TAKEN_ID ||
	    id < bank->base_id ||
	    id >= bank->base_id + bank->num_locks) {
		hwlock_err("lock id %d is invalid\n", id);
		return -EINVAL;
	}

	lock_addr = bank->lock[id - bank->base_id].priv;
	if (lock_addr == NULL) {
		hwlock_err("lock_addr is NULL\n");
		return -EINVAL;
	}

	/*clear err_flag*/
	if (spinlock_taken[taken_id].err_flag == HWLOCK_IS_ERR) {
		spinlock_taken[taken_id].err_flag = HWLOCK_IS_OK;
	}

	/*getkey == callkey == returnkey*/
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	key_value = (int32_t)readl((uint8_t *)lock_addr + GETKEY_OFFSET);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	call_value = (int32_t)readl((uint8_t *)lock_addr + CALLKEY_OFFSET);
	while (key_value != call_value) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		writel((uint32_t)call_value, (uint8_t *)lock_addr + RETURNKEY_OFFSET);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		call_value = (int32_t)readl((uint8_t *)lock_addr + CALLKEY_OFFSET);
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	writel((uint32_t)call_value, (uint8_t *)lock_addr + RETURNKEY_OFFSET);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	call_value = (int32_t)readl((uint8_t *)lock_addr + CALLKEY_OFFSET);
	if ((uint32_t)call_value != KEY_INIT_VAL) {
		hwlock_err("lock[%d] reset failed, callkey [%d] != KEY_INIT_VAL\n", id, call_value);
		return -EAGAIN;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	hwlock_dbg("lock[%d] reset success\n", id);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return count;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
static DEVICE_ATTR(hwlock_reset, S_IRUGO | S_IWUSR, hobot_hwspinlock_reset_show, hobot_hwspinlock_reset_store);/*PRQA S 4501,0636*/ /* Linux Macro */

/**
 * @NO{S17E09C04U}
 * @brief Get IORESOURCE_MEM from DTS.
 *
 * @param[in] pdev: platform device of hwspinlock
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __iomem * hobot_get_resource(struct platform_device *pdev)
{
	return devm_ioremap_resource(&pdev->dev, platform_get_resource(pdev, IORESOURCE_MEM, 0));
}

/**
 * @NO{S17E09C04U}
 * @brief Init spinlock hardware.
 *
 * @param[in] pdev: platform device of hwspinlock
 * @param[out] None
 *
 * @retval "0": success
 * @retval "!0": error
 *
 * @data_read None
 * @data_updated spinlock_taken: store the key value(callkey or returnkey) of holding the lock
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t _hobot_hwspinlock_hw_init(struct platform_device *pdev, void __iomem *io_base)
{
	struct hwspinlock_device *bank = NULL;
	struct hwspinlock *hwlock = NULL;
	struct hb_hwlock_dev *hwlock_pm = NULL;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct device_node *node = pdev->dev.of_node;
	uint32_t base_id = 0;
	int32_t instance_id = 0;
	uint32_t num_lock = 0;
	uint32_t i, taken_id;
	int32_t ret;
	struct device *dev = &pdev->dev;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	uint16_t module_index = (uint16_t)ModuleId_Hwspinlock0;

	ret = of_property_read_s32(node, "hwspinlock_instance_id", &instance_id);
	if (ret != 0) {
		dev_err(dev, "instance_id read failed %d\n", ret);

		return ret;
	}

	ret = of_property_read_u16(node, "fusa-module-index", &module_index);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		module_index = (uint16_t)ModuleId_Hwspinlock0;
	}

	if ((instance_id < 0) || (instance_id >= (int32_t)NUM_HWLOCK_INS)) {
		dev_err(dev, "instance_id %d out of range[0, %d]\n",
			instance_id, NUM_HWLOCK_INS);

		return -EINVAL;
	}

	switch (instance_id) {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	case HWLOCK_CPU_INS0 :
		base_id = CPU_INS0_BASE_ID;
		num_lock = NUM_HWLOCK_CPU_INS0;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	case HWLOCK_CPU_INS1:
		base_id = CPU_INS1_BASE_ID;
		num_lock = NUM_HWLOCK_CPU_INS1;
		break;
	default:
		dev_err(dev, "instance_id %d is invalid\n", instance_id);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	bank = (struct hwspinlock_device *)devm_kzalloc(dev,
		 sizeof(*bank) + ((uint64_t)num_lock * sizeof(*hwlock)),
		 GFP_KERNEL);
	if (bank == NULL) {
		dev_err(dev,"bank kzalloc fail\n");

		return -ENOMEM;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hwlock_pm = (struct hb_hwlock_dev *)devm_kzalloc(dev,
			sizeof(*hwlock_pm), GFP_KERNEL);
	if (hwlock_pm == NULL) {
		dev_err(dev,"hwlock_pm kzalloc fail\n");

		return -ENOMEM;
	}

	hwlock_pm->bank = bank;
	dev_set_drvdata(dev, (void *)hwlock_pm);
#ifdef HWLOCK_FUSA_STL // fusa
	/*cfg fusa moudle id*/
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	hwlock_pm->fusa_module_id = module_index;
	ret = diag_report_probe_sta(hwlock_pm->fusa_module_id, MODULE_STATE_BEGIN);
	if (ret < 0) {
		hwlock_err("hwspinlock diag_report_probe_sta failed: %d\n", ret);
	}
#endif
	atomic_set(&hwlock_pm->refcnt, 0);
	hwlock_pm->reg_size = ((uint64_t)num_lock * (uint64_t)SINGLE_LOCK_SIZE);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hwlock_pm->reg_dump = devm_kzalloc(dev, hwlock_pm->reg_size, GFP_KERNEL);
	if (hwlock_pm->reg_dump == NULL){
		dev_err(dev,"no memory for reg_dump\n");
		return -ENOMEM;
	}
	/*
	 * init err_flag of spinlock
	 */
	for (i = 0; i < num_lock; i++) {
		hwlock = &bank->lock[i];
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		hwlock->priv = (void *)((uint64_t)io_base + ((uint64_t)SINGLE_LOCK_SIZE * (uint64_t)i));
		taken_id = hw_get_spinlock_taken_id(i + base_id);
		if (taken_id == INVALID_TAKEN_ID) {
			hwlock_err("lock id %d is invalid\n", i + base_id);
			return -EINVAL;
		}
		spinlock_taken[taken_id].err_flag = HWLOCK_IS_OK;
		spinlock_taken[taken_id].taken_call_value = 0;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	writel(1U, (uint8_t *)io_base + RESETKEY_OFFSET);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	writel(0U, (uint8_t *)io_base + RESETKEY_OFFSET);
	msleep(1);

	//read hwspinlock register
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = devm_hwspin_lock_register(dev, bank, &hobot_hwspinlock_ops, \
						base_id, num_lock);
	if (ret != 0) {
		dev_err(dev,"hwspin_lock_register fail\n");

		return ret;
	}

	return 0;
}

/**
 * @NO{S17E09C04U}
 * @brief driver init.
 *
 * @param[in] pdev: platform device of hwspinlock
 * @param[out] None
 *
 * @retval "0": success
 * @retval "!0": error
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t _hobot_hwspinlock_probe(struct platform_device *pdev)
{
	int32_t ret;
	void __iomem *io_base = NULL;

	io_base = hobot_get_resource(pdev);
	if (io_base == NULL){
		dev_err(&pdev->dev,"hobot_get_resource fail\n");

		return -ENODEV;
	}

	ret = _hobot_hwspinlock_hw_init(pdev, io_base);
	if (ret != 0) {
		dev_err(&pdev->dev,"hw_init fail\n");

		return ret;
	}

	return 0;
}

/**
 * @NO{S17E09C04U}
 * @brief probe function, driver init.
 *
 * @param[in] pdev: platform device of hwspinlock
 * @param[out] None
 *
 * @retval "0": success
 * @retval "!0": error
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_hwspinlock_probe(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct device_node *node = pdev->dev.of_node;
	int32_t ret;
	struct hb_hwlock_dev *hwlock_pm = NULL;

	if (node == NULL) {
		dev_err(&pdev->dev,"node is null\n");

		return -ENODEV;
	}

	ret = _hobot_hwspinlock_probe(pdev);
	if (ret  < 0) {
		dev_err(&pdev->dev,"probe failed\n");

		return -EINVAL;
	}

	ret = device_create_file(&pdev->dev, &dev_attr_hwlock_reset);
	if (ret < 0) {
		dev_err(&pdev->dev,"device_create_file fail\n");
		ret = -EINVAL;

		return ret;
	}
	(void)hwlock_pm;
#ifdef HWLOCK_FUSA_STL // fusa
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hwlock_pm = (struct hb_hwlock_dev *)dev_get_drvdata(&pdev->dev);
	ret = diag_report_probe_sta(hwlock_pm->fusa_module_id, MODULE_STATE_END);
	if (ret < 0) {
		hwlock_err("hwspinlock diag_report_probe_sta failed: %d\n", ret);
	}
#endif
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	hwlock_dbg("hwspinlock register success\n");

	return 0;
}

/**
 * @NO{S17E09C04U}
 * @brief remove hwspinlock driver.
 *
 * @param[in] pdev: platform device of hwspinlock
 * @param[out] None
 *
 * @retval "0": success
 * @retval "!0": error
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_hwspinlock_remove(struct platform_device *pdev)
{
	struct hb_hwlock_dev *hwlock_pm = NULL;
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	hwlock_pm = (struct hb_hwlock_dev *)dev_get_drvdata(&pdev->dev);
#ifdef HWLOCK_FUSA_STL//fusa
	ret = diag_report_remove_sta(hwlock_pm->fusa_module_id, MODULE_STATE_BEGIN);
	if (ret < 0) {
		hwlock_err("hwspinlock diag_report_remove_sta failed: %d\n", ret);
	}
#endif
	device_remove_file(&pdev->dev, &dev_attr_hwlock_reset);
#ifdef HWLOCK_FUSA_STL//fusa
	ret = diag_report_remove_sta(hwlock_pm->fusa_module_id, MODULE_STATE_END);
	if (ret < 0) {
		hwlock_err("hwspinlock diag_report_remove_sta failed: %d\n", ret);
	}
#endif
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	hwlock_dbg("hwspinlock removed\n");

	return ret;
}

static int32_t hobot_hwspinlock_suspend(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct hb_hwlock_dev *hwlock_pm = (struct hb_hwlock_dev * )dev_get_drvdata(dev);
	int32_t ret = 0;
	int32_t key_value;
	int32_t call_value;

	if (IS_ERR_OR_NULL((void*)hwlock_pm)) {
		hwlock_err("Invalid dev, hwlock_pm is invalid or null\n");
		return -EINVAL;
	}

	if (hwlock_pm->bank == NULL) {
		hwlock_err("Invalid dev, hwlock_pm->bank is null\n");
		return -EINVAL;
	}

	if (hwlock_pm->reg_dump == NULL) {
		hwlock_err("Invalid dev, hwlock_pm->reg_dump is null\n");
		return -EINVAL;
	}
#ifdef HWLOCK_FUSA_STL//fusa
	ret = diag_obtain_execution_permissions(hwlock_pm->fusa_module_id);
	if (ret < 0) {
		hwlock_err("hwspinlock diag_obtain_execution_permissions failed: %d\n", ret);
	}

	ret = diag_report_suspend_sta(hwlock_pm->fusa_module_id, MODULE_STATE_BEGIN);
	if (ret < 0) {
		hwlock_err("hwspinlock diag_report_resume_sta failed: %d\n", ret);
	}
#endif
	for (int32_t i = 0; i < hwlock_pm->bank->num_locks; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		key_value = (int32_t)readl((uint8_t *)hwlock_pm->bank->lock[i].priv + GETKEY_OFFSET);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		call_value = (int32_t)readl((uint8_t *)hwlock_pm->bank->lock[i].priv + CALLKEY_OFFSET);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		(void)memcpy(hwlock_pm->reg_dump + (uint32_t)i * SINGLE_LOCK_SIZE,
			(uint8_t *)&key_value, sizeof(int32_t));
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		(void)memcpy(hwlock_pm->reg_dump + (uint32_t)i * SINGLE_LOCK_SIZE + sizeof(int32_t),
			(uint8_t *)&call_value, sizeof(int32_t));
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	writel(1U, (uint8_t *)hwlock_pm->bank->lock[0].priv + RESETKEY_OFFSET);
#ifdef HWLOCK_FUSA_STL//fusa
	ret = diag_report_suspend_sta(hwlock_pm->fusa_module_id, MODULE_STATE_END);
	if (ret < 0) {
		hwlock_err("hwspinlock diag_report_resume_sta failed: %d\n", ret);
	}
#endif
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	hwlock_dbg("hwspinlock suspended\n");

	return ret;
}

static int32_t hobot_hwspinlock_resume(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct hb_hwlock_dev *hwlock_pm = (struct hb_hwlock_dev * )dev_get_drvdata(dev);
	int32_t ret;
	int32_t key_value;
	int32_t call_value;
	int32_t tmp_value;

	if (IS_ERR_OR_NULL((void*)hwlock_pm)) {
		hwlock_err("Invalid dev, hwlock_pm is invalid or null\n");
		return -EINVAL;
	}

	if (hwlock_pm->bank == NULL) {
		hwlock_err("Invalid dev, hwlock_pm->bank is null\n");
		return -EINVAL;
	}

	if (hwlock_pm->reg_dump == NULL) {
		hwlock_err("Invalid dev, hwlock_pm->reg_dump is null\n");
		return -EINVAL;
	}
#ifdef HWLOCK_FUSA_STL//fusa
	ret = diag_report_resume_sta(hwlock_pm->fusa_module_id, MODULE_STATE_BEGIN);
	if (ret < 0) {
		hwlock_err("hwspinlock diag_report_resume_sta failed: %d\n", ret);
	}
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	writel(1U, (uint8_t *)hwlock_pm->bank->lock[0].priv + RESETKEY_OFFSET);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	for (int32_t i = 0; i < hwlock_pm->bank->num_locks; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		(void)memcpy((uint8_t *)&key_value, \
			hwlock_pm->reg_dump + (uint32_t)i * SINGLE_LOCK_SIZE, sizeof(int32_t));
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		(void)memcpy((uint8_t *)&call_value, \
			hwlock_pm->reg_dump + (uint32_t)i * SINGLE_LOCK_SIZE + sizeof(int32_t), sizeof(int32_t));
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		for (int32_t j = KEY_INIT_VAL; j < key_value; j++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			tmp_value = (int32_t)readl((uint8_t *)hwlock_pm->bank->lock[i].priv + GETKEY_OFFSET);
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			hwlock_dbg("hwlock resume getkey tmp_value = [%d] and j = [%d]\n", tmp_value, j);
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		for (int32_t j = KEY_INIT_VAL; j < call_value; j++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			writel((uint32_t)j, (uint8_t *)hwlock_pm->bank->lock[i].priv + RETURNKEY_OFFSET);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			tmp_value = (int32_t)readl((uint8_t *)hwlock_pm->bank->lock[i].priv + CALLKEY_OFFSET);
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			hwlock_dbg("hwlock resume callkey tmp_value = [%d] and j + 1 = [%d]\n", tmp_value, j + 1);
		}
	}
#ifdef HWLOCK_FUSA_STL//fusa
	ret = diag_report_resume_sta(hwlock_pm->fusa_module_id, MODULE_STATE_END);
	if (ret < 0) {
		hwlock_err("hwspinlock diag_report_resume_sta failed: %d\n", ret);
	}
#endif
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	hwlock_dbg("hwspinlock resumed\n");

	return 0;
}

static const struct dev_pm_ops hobot_hwspinlock_pm_ops;
static SIMPLE_DEV_PM_OPS(hobot_hwspinlock_pm_ops, hobot_hwspinlock_suspend, hobot_hwspinlock_resume);

static const struct of_device_id hobot_hwspinlock_of_match[] = {
	{ .compatible = "hobot,hobot-hwspinlock", },
	{ /* end */ },
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, hobot_hwspinlock_of_match);/*PRQA S 0605*//* Linux Macro */

static struct platform_driver hobot_hwspinlock_driver = {
	.probe		= hobot_hwspinlock_probe,
	.remove		= hobot_hwspinlock_remove,
	.driver		= {
		.name	= "hobot_hwspinlock",
		.of_match_table = hobot_hwspinlock_of_match,
		.pm  = &hobot_hwspinlock_pm_ops,
	},
};
static int32_t __init hobot_hwspinlock_init(void)
{
	return platform_driver_register(&hobot_hwspinlock_driver);
}
/* board init code might need to reserve hwspinlocks for predefined purposes */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
arch_initcall(hobot_hwspinlock_init);/*PRQA S 1006,0307,0605,3432*//* Linux Macro */


static void __exit hobot_hwspinlock_exit(void)
{
	platform_driver_unregister(&hobot_hwspinlock_driver);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
module_exit(hobot_hwspinlock_exit);/*PRQA S 0605*//* Linux Macro */

MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("Hardware spinlock driver for HOBOT");
MODULE_VERSION("0.1.0");
MODULE_AUTHOR("HOBOT");
