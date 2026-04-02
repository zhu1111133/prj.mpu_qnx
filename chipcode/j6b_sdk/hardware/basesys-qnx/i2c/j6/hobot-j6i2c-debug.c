/**
 * Driver for DesignWare J6 I2C Debug
 *
 * Copyright horizon.ai (C) 2020. All rights reserved.
 *
 * Author: Horizon Robotics, Inc.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms and conditions of the GNU General Public License,
 * version 2, as published by the Free Software Foundation.
 *
 * This program is distributed in the hope it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along with
 * this program.
 */


#include <hobot-j6i2c-debug.h>
#include <hobot-j6i2c-buslock.h>

#define I2C_REGS_BUFSIZE	       (1024UL)
#define I2C_DUMP_BUFSIZE	       (256UL)
#define I2C_MAX_ADDR_NUM	       (128UL)
#define I2C_ADDR_BUFSIZE	       (I2C_MAX_ADDR_NUM << 2U)
#define I2C_DUMP_ROWNUM		       (32UL)
#define I2C_TMPBUF_SIZE		       (256UL)
#define I2C_DEBUG_KFIFO_SIZE       (8192UL)
#define I2C_DEBUG_FORMAT_BUF_SIZE  (I2C_DEBUG_KFIFO_SIZE << 2U)
#define I2C_MSG_KFIFO_COUNT        (4U)
#define I2C_LOW_ADDR_LIMIT         (64U)
#define I2C_FIRST_MSE              (0U)
#define I2C_FLAGS_SIZE             (10U)
#define I2C_MSG_INIT_DIV           (1000LLU)
#define I2C_MSG_CAL_DIV            (1000000LLU)
#define I2C_TRANS_BASE             (16U)

/**
 * hobot_j6i2c_msgs_rel_dump - dump msgs real-time
 * @dev: the data point of hobot_j6i2c_t
 * @err_reldump_flag: set true to enable rel dump when transfers msgs error
 *
 * If reldump_en is true, we can dump i2c msgs real-time by hobot_j6i2c_msgs_rel_dump
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
void hobot_j6i2c_msgs_rel_dump(hobot_j6i2c_t *dev, uint8_t err_reldump_flag)
{
	uint16_t len, addr, flags;
	uint16_t i, j;
	uint8_t *buf;
	uint8_t tmp_buf[I2C_TMPBUF_SIZE];
	size_t tmp_len = 0;

	if (dev->reldump_en == 0)
		return;

	if (dev->whitelist_low != 0U || dev->whitelist_high != 0U) {
		if (dev->msgs[I2C_FIRST_MSE].addr < I2C_LOW_ADDR_LIMIT) {
			if (!((BIT(dev->msgs[I2C_FIRST_MSE].addr) & dev->whitelist_low) != 0U))
				return;
		} else {
			if (!((BIT(dev->msgs[I2C_FIRST_MSE].addr - I2C_LOW_ADDR_LIMIT) & dev->whitelist_high) != 0U))
				return;
		}
	}

	if (err_reldump_flag == ERR_RELDUMP_ENABLE)
		(void)printf("b[%d]-a[0x%02x]-me[%d]-ce[%d]-ae[0x%02x]\n", \
			dev->bus_num, dev->msgs[I2C_FIRST_MSE].addr, dev->msg_err, dev->cmd_err, dev->abort_source);

	for (i = 0; i < (u16)dev->msgs_num; i++) {
		addr = dev->msgs[i].addr;
		flags = dev->msgs[i].flags;
		buf = dev->msgs[i].buf;
		len = dev->msgs[i].len;

		for (j = 0; j < len && j < (u16)I2C_DUMP_ROWNUM; j++)
			tmp_len += (size_t)snprintf((char*)&tmp_buf[tmp_len], I2C_TMPBUF_SIZE - tmp_len, "0x%02x ", buf[j]);

		(void)printf("b[%d]-m[%d]-a[0x%02x]-f[0x%1x]: %s\n", dev->bus_num, i, addr, flags, tmp_buf);
	}

	return;
}

/**
 * hobot_j6i2c_debug_read -  debug regs read
 */
static uint32_t hobot_j6i2c_debug_read(hobot_j6i2c_t *dev, unsigned int reg)
{
	uint32_t val = 0;
	val = readl(dev->regbase + reg);
	return val;
}

/**
 * hobot_j6i2c_show_regs - dump regs
 */
static ssize_t hobot_j6i2c_show_regs(struct file *file_, char __user *user_buf, size_t count, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hobot_j6i2c_t *dev = (hobot_j6i2c_t *)file_->private_data;
	char *buf;
	size_t len = 0;
	ssize_t ret;

	typedef struct {
		const char *name;
		uint32_t address;
	} RegisterInfo;

	RegisterInfo registers[] = {
		{"CON: \t\t0x%08x\n", DW_IC_CON},
		{"SAR: \t\t0x%08x\n", DW_IC_SAR},
		{"DATA_CMD: \t0x%08x\n", DW_IC_DATA_CMD},
		{"INTR_STAT: \t0x%08x\n", DW_IC_INTR_STAT},
		{"INTR_MASK: \t0x%08x\n", DW_IC_INTR_MASK},
		{"RX_TL: \t\t0x%08x\n", DW_IC_RX_TL},
		{"TX_TL: \t\t0x%08x\n", DW_IC_TX_TL},
		{"STATUS: \t0x%08x\n", DW_IC_STATUS},
		{"TXFLR: \t\t0x%08x\n", DW_IC_TXFLR},
		{"RXFLR: \t\t0x%08x\n", DW_IC_RXFLR},
		{"SDA_HOLD: \t0x%08x\n", DW_IC_SDA_HOLD},
		{"TX_ABRT: \t0x%08x\n", DW_IC_TX_ABRT_SOURCE},
		{"EN_STATUS: \t0x%08x\n", DW_IC_ENABLE_STATUS},
		{"CLR_RESTA: \t0x%08x\n", DW_IC_CLR_RESTART_DET},
		{"PARAM: \t\t0x%08x\n", DW_IC_COMP_PARAM_1},
		{"VERSION: \t0x%08x\n", DW_IC_COMP_VERSION},
		{"TYPE: \t\t0x%08x\n", DW_IC_COMP_TYPE}
	};

	size_t num_registers = (sizeof(registers) / sizeof(registers[0]));

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_calloc(I2C_REGS_BUFSIZE, 1);
	if (buf == NULL) {
		dev_err(dev, "kzalloc failed\n");
		return 0;
	}

	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	len += (size_t)snprintf(&buf[len], I2C_REGS_BUFSIZE - len, "i2c%d registers:\n", dev->bus_num);
	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	len += (size_t)snprintf(&buf[len], I2C_REGS_BUFSIZE - len, "=================================\n");

	for (size_t i = 0; i < num_registers; i++)
	{
		//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
		len += (size_t)snprintf(&buf[len], I2C_REGS_BUFSIZE - len,
		registers[i].name, hobot_j6i2c_debug_read(dev, registers[i].address));
	}

	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	len += (size_t)snprintf(&buf[len], I2C_REGS_BUFSIZE - len, "=================================\n");
	pr_info("final len: %d\n", (unsigned int)len);

	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_free((void *)buf);

	return ret;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations hobot_j6i2c_regs_ops = {
	.owner		= THIS_MODULE,
	.open		= simple_open,
	.read		= hobot_j6i2c_show_regs,
	//.llseek		= default_llseek,
};

/**
 * hobot_j6i2c_get_reldump_en - get reldump flag
 *
 * If reldump_en is true, reldump is enable
 */
static ssize_t hobot_j6i2c_get_reldump_en(struct file *file_,
		char __user *user_buf, size_t count, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hobot_j6i2c_t *dev = (hobot_j6i2c_t *)file_->private_data;
	char *buf;
	size_t len = 0;
	ssize_t ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_calloc(I2C_DUMP_BUFSIZE, 1);
	if (buf == NULL) {
		dev_err(dev, "kzalloc failed\n");
		return 0;
	}

	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	len = (size_t)snprintf(&buf[len], I2C_DUMP_BUFSIZE - len, "reldump_en: %d\n", dev->reldump_en);
	pr_info("reldump use len :%d\n", (unsigned int )len);

	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_free((void *)buf);

	return ret;
}

/**
 * hobot_j6i2c_set_reldump_en - set reldump flag
 *
 * If reldump_en is true, reldump is enable
 */
static ssize_t hobot_j6i2c_set_reldump_en(struct file *file_,
		const char __user *buf, size_t len, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hobot_j6i2c_t *dev = (hobot_j6i2c_t *)file_->private_data;
	int32_t ret;

	//ret = kstrtouint_from_user(buf, len, I2C_FLAGS_SIZE, (unsigned int *)&dev->reldump_en);
	ret = kstrtouint(buf, 0, (unsigned int *) &dev->reldump_en);
	if (ret != 0) {
		dev_err(dev, "prase event id failed\n");
		return -EINVAL;
	}

	return (ssize_t)len;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations hobot_j6i2c_reldump_en_ops = {
	.owner		= THIS_MODULE,
	.open		= simple_open,
	.read		= hobot_j6i2c_get_reldump_en,
	.write		= hobot_j6i2c_set_reldump_en,
	//.llseek		= default_llseek,
};

/**
 * hobot_j6i2c_get_fifodump_en - get fifodump flag
 *
 * If fifodump_en is true, fifodump is enable
 */
static ssize_t hobot_j6i2c_get_fifodump_en(struct file *file_,
		char __user *user_buf, size_t count, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    hobot_j6i2c_t *dev = (hobot_j6i2c_t *)file_->private_data;
    char *buf;
    size_t len = 0;
    ssize_t ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
    buf = (char *)osal_calloc(I2C_DUMP_BUFSIZE, 1);
    if (buf == NULL) {
        dev_err(dev, "kzalloc failed\n");
        return 0;
    }
	memset(buf, 0, I2C_DUMP_BUFSIZE);

	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
    len = (size_t)snprintf(&buf[len], I2C_DUMP_BUFSIZE - len, "fifodump_en: %d\n", dev->fifodump_en);
	pr_info("fifodump use len :%d\n", (unsigned int )len);

    ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
    osal_free((void *)buf);

    return ret;
}

/**
 * hobot_j6i2c_set_fifodump_en - set fifodump flag
 *
 * If fifodump_en is true, fifodump is enable
 */
static ssize_t hobot_j6i2c_set_fifodump_en(struct file *file_,
        const char __user *buf, size_t len, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    hobot_j6i2c_t *dev = (hobot_j6i2c_t *)file_->private_data;
    int32_t ret;
	int32_t tmp_fifodump_flag = 0;
    //ret = kstrtouint_from_user(buf, len, I2C_FLAGS_SIZE, (unsigned int *)&tmp_fifodump_flag);
	ret = kstrtouint(buf, 0, (unsigned int *) &tmp_fifodump_flag);
    if (ret != 0) {
        dev_err(dev, "prase event id failed\n");
        return -EINVAL;
    }

	if (tmp_fifodump_flag == 0) {
		dev->fifodump_en = 0;
		(void)mtx_lock(&dev->kfifo_mutex);
		osal_fifo_free(&dev->msgs_kfifo);
		(void)mtx_unlock(&dev->kfifo_mutex);
	} else {
		if (dev->fifodump_en == 0) {
			ret = osal_fifo_alloc(&dev->msgs_kfifo, (uint32_t)I2C_DEBUG_KFIFO_SIZE, OSAL_KMALLOC_KERNEL);
			//smp_mb();
			if (ret != 0) {
				dev_err(dev, "fifodump enable failed! nomem for fifo\n");
				return -EINVAL;
			}
			dev->fifodump_en = 1;
		}
	}

    return (ssize_t)len;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations hobot_j6i2c_fifodump_en_ops = {
    .owner      = THIS_MODULE,
    .open       = simple_open,
    .read       = hobot_j6i2c_get_fifodump_en,
    .write      = hobot_j6i2c_set_fifodump_en,
   //.llseek     = default_llseek,
};


static bool hobot_j6i2c_msgs_fifo_in_check(hobot_j6i2c_t *dev){

	if (dev->fifodump_en == 0 || dev->msgs[I2C_FIRST_MSE].addr >= I2C_MAX_ADDR_NUM)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;

	if (dev->whitelist_low != 0U || dev->whitelist_high != 0U) {
		if (dev->msgs[I2C_FIRST_MSE].addr < I2C_LOW_ADDR_LIMIT
		&& !((BIT(dev->msgs[I2C_FIRST_MSE].addr) & dev->whitelist_low) != 0ul)) {
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto out;
		}
		if (dev->msgs[I2C_FIRST_MSE].addr >= I2C_LOW_ADDR_LIMIT
			&& !((BIT(dev->msgs[I2C_FIRST_MSE].addr - I2C_LOW_ADDR_LIMIT) & dev->whitelist_high) != 0ul)) {
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto out;
		}
	}
	return true;
out:
	return false;
}

static bool hobot_j6i2c_msgs_fifo_in_deal_msg(hobot_j6i2c_t *dev,struct i2c_debug_msgs_head *msgs_head,uint32_t *msgs_len) {
	uint16_t ret = 0;

	/* overwrite */
	while (osal_fifo_avail(&dev->msgs_kfifo) < msgs_head->msgs_len) {
		ret = (uint16_t)osal_fifo_out_peek(&dev->msgs_kfifo, msgs_len, I2C_MSG_KFIFO_COUNT);
		if (ret == (uint16_t)0) {
			dev_err(dev, "msgs out peek error!\n");/*  */
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto fifo_err;
		}

		osal_fifo_skip_n(&dev->msgs_kfifo, *msgs_len);
	}
	if (osal_fifo_in(&dev->msgs_kfifo,  msgs_head, (uint32_t)sizeof(struct i2c_debug_msgs_head)) == (uint32_t)0){
			dev_err(dev, "msgs fifo in error!\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto fifo_err;
	}


	/* msgs fifo in */
	for (int i = 0; i < dev->msgs_num; i++) {
		if (osal_fifo_in(&dev->msgs_kfifo, &(dev->msgs[i]), (uint32_t)sizeof(struct i2c_msg)) == (uint32_t)0
		|| osal_fifo_in(&dev->msgs_kfifo, dev->msgs[i].buf, dev->msgs[i].len) == (uint32_t)0) {
			dev_err(dev, "msgs fifo in error!\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto fifo_err;
		}
	}
	return false;
fifo_err:
	return true;
}

/**
 * hobot_j6i2c_msgs_fifo_in - msgs fifo in
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
void hobot_j6i2c_msgs_fifo_in(hobot_j6i2c_t *dev)
{
	int32_t i;
	uint32_t msgs_len;
	struct i2c_debug_msgs_head msgs_head = {0};


	if(!hobot_j6i2c_msgs_fifo_in_check(dev)){
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	msgs_head.msgs_len = (uint32_t)sizeof(struct i2c_debug_msgs_head) + (uint32_t)sizeof(struct i2c_msg) * (uint32_t)dev->msgs_num;
	for (i = 0; i < dev->msgs_num; i++)
		msgs_head.msgs_len += dev->msgs[i].len;

	if (msgs_head.msgs_len > I2C_DEBUG_KFIFO_SIZE) {
		dev_warn(dev, "msgs frame len exceeds debug fifo size!\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	/* msgs head init */
	msgs_head.timestamp = (ktime_t)osal_time_get_ns()/(ktime_t)I2C_MSG_INIT_DIV;
	msgs_head.msgs_num = dev->msgs_num;
	msgs_head.msg_err = dev->msg_err;
	msgs_head.cmd_err = dev->cmd_err;
	msgs_head.abort_source = dev->abort_source;

	(void)mtx_lock(&dev->kfifo_mutex);
	if (osal_fifo_initialized(&dev->msgs_kfifo) == false) {
		dev_dbg(dev, "kfifo no init!\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fifo_no_init;
	}

	if (hobot_j6i2c_msgs_fifo_in_deal_msg(dev,&msgs_head,&msgs_len))
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fifo_err;

	(void)mtx_unlock(&dev->kfifo_mutex);
	return;

fifo_err:
	osal_fifo_reset(&dev->msgs_kfifo);
fifo_no_init:
	(void)mtx_unlock(&dev->kfifo_mutex);
out:
	return;
}

static void hobot_j6i2c_msgs_fifo_dump_dealmsgs(hobot_j6i2c_t *dev, struct i2c_debug_msgs_head *msgs_head,
		char *tmp_format_buf,size_t *tmp_format_buf_len)
{
	if (msgs_head->abort_source != 0U || msgs_head->msg_err != 0 || msgs_head->cmd_err != 0U) {
			*tmp_format_buf_len += (size_t)snprintf(&tmp_format_buf[*tmp_format_buf_len], \
				I2C_DEBUG_FORMAT_BUF_SIZE - *tmp_format_buf_len, \
				"=b[%d]-t[%lu.%06lu]-n[%d]-me[%d]-ce[%d]-ae[0x%02x]=\n", \
				dev->bus_num, msgs_head->timestamp/(int64_t)I2C_MSG_CAL_DIV, msgs_head->timestamp%(int64_t)I2C_MSG_CAL_DIV, \
				msgs_head->msgs_num, msgs_head->msg_err, msgs_head->cmd_err, msgs_head->abort_source);
		} else {
			*tmp_format_buf_len += (size_t)snprintf(&tmp_format_buf[*tmp_format_buf_len], \
				I2C_DEBUG_FORMAT_BUF_SIZE - *tmp_format_buf_len, \
				"=b[%d]-t[%lu.%06lu]-n[%d]=\n", \
				dev->bus_num, msgs_head->timestamp/(int64_t)I2C_MSG_CAL_DIV, msgs_head->timestamp%(int64_t)I2C_MSG_CAL_DIV, \
				msgs_head->msgs_num);
		}
}

static void hobot_j6i2c_msgs_fifo_dump_dealmsgslen(struct i2c_msg *msg,
			char *tmp_msg_buf, char *tmp_format_buf, size_t *tmp_format_buf_len, size_t i)
{
	*tmp_format_buf_len += (size_t)snprintf(&tmp_format_buf[*tmp_format_buf_len], \
				I2C_DEBUG_FORMAT_BUF_SIZE - *tmp_format_buf_len, \
				"m[%ld]-a[0x%02x]-f[0x%1x]:", i, msg->addr, msg->flags);

	for (uint16_t j = 0; j < msg->len && j < (u16)I2C_DUMP_ROWNUM; j++) {
		*tmp_format_buf_len += (size_t)snprintf(&tmp_format_buf[*tmp_format_buf_len], \
			I2C_DEBUG_FORMAT_BUF_SIZE - *tmp_format_buf_len, "0x%02x ", tmp_msg_buf[j]);
	}

	*tmp_format_buf_len += (size_t)snprintf(&tmp_format_buf[*tmp_format_buf_len], \
		I2C_DEBUG_FORMAT_BUF_SIZE - *tmp_format_buf_len, "\n");

}

/**
 * hobot_j6i2c_msgs_fifo_dump - dump msgs fifo
 */
static ssize_t hobot_j6i2c_msgs_fifo_dump(struct file *file_,
		char __user *user_buf, size_t count, loff_t *ppos)
{
#define FIFODUMP_DISABLE_INFO "fifodump is disable"

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    hobot_j6i2c_t *dev = (hobot_j6i2c_t *)file_->private_data;
	ssize_t ret = 0;
	size_t i;

	char *tmp_fifo_buf;
    size_t tmp_fifo_len = 0;
	size_t cur_fifo_ptr = 0;

	char *tmp_format_buf;
	size_t tmp_format_buf_len = 0;

	struct i2c_debug_msgs_head *msgs_head;
	struct i2c_msg *msg;
	char *tmp_msg_buf;

	if (dev->fifodump_en == 0) {
		ret = simple_read_from_buffer((void *)user_buf, count, ppos,
			FIFODUMP_DISABLE_INFO "\n", sizeof(FIFODUMP_DISABLE_INFO) + 1ul);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	tmp_fifo_len = osal_fifo_len(&dev->msgs_kfifo);
	if (tmp_fifo_len == 0U) {
		dev_dbg(dev, "debug fifo is empty\n");
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
    tmp_fifo_buf = (char *)osal_calloc(I2C_DEBUG_KFIFO_SIZE, 1);
    if (tmp_fifo_buf == NULL) {
        dev_err(dev, "failed to allocate memory\n");
		ret = -ENOMEM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto tmp_fifo_buf_nomem;
    }
	memset(tmp_fifo_buf, 0, I2C_DEBUG_KFIFO_SIZE);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	tmp_format_buf = (char *)osal_calloc(I2C_DEBUG_FORMAT_BUF_SIZE, 1);
    if (tmp_format_buf == NULL) {
        dev_err(dev, "failed to allocate memory\n");
        ret = -ENOMEM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto tmp_format_buf_nomem;
    }
	memset(tmp_format_buf, 0, I2C_DEBUG_FORMAT_BUF_SIZE);

	/* get msgs from fifo */
	(void)mtx_lock(&dev->kfifo_mutex);
	ssize_t ret1 = (ssize_t)osal_fifo_out_peek(&dev->msgs_kfifo, tmp_fifo_buf, (uint32_t)tmp_fifo_len);
	(void)mtx_unlock(&dev->kfifo_mutex);
	if (ret1 == 0) {
		dev_err(dev, "debug fifo out failed\n");
		ret = -EPERM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto fifo_out_failed;
	}

	/* dump and format msgs */
	while (cur_fifo_ptr < tmp_fifo_len) {
		/* get msgs head */
		msgs_head = (struct i2c_debug_msgs_head *)&tmp_fifo_buf[cur_fifo_ptr];

		/* if msgs is incomplete, this msgs will be ignored */
		if (msgs_head->msgs_len > tmp_fifo_len - cur_fifo_ptr) {
			break;
		}

		/* format msgs head */
		cur_fifo_ptr += sizeof(struct i2c_debug_msgs_head);
		hobot_j6i2c_msgs_fifo_dump_dealmsgs(dev, msgs_head, tmp_format_buf,
								&tmp_format_buf_len);

		/* format msgs */
		for (i = 0; i < (size_t)msgs_head->msgs_num; i++) {
			msg = (struct i2c_msg *)&tmp_fifo_buf[cur_fifo_ptr];
			cur_fifo_ptr += sizeof(struct i2c_msg);
			tmp_msg_buf = (char *)&tmp_fifo_buf[cur_fifo_ptr];
			cur_fifo_ptr += msg->len;
			hobot_j6i2c_msgs_fifo_dump_dealmsgslen(msg, tmp_msg_buf, tmp_format_buf,
								&tmp_format_buf_len, i);
		}
	}

	ret = simple_read_from_buffer((void *)user_buf,
			count, ppos, (const void *)tmp_format_buf, tmp_format_buf_len);

fifo_out_failed:
	osal_free((void *)tmp_format_buf);
tmp_format_buf_nomem:
	osal_free((void *)tmp_fifo_buf);
tmp_fifo_buf_nomem:
	return ret;
out:

    return ret;
}

/**
 * hobot_j6i2c_fifo_dump_test - useless
 */
static ssize_t hobot_j6i2c_fifo_dump_test(struct file *file_,
        const char __user *buf, size_t len, loff_t *ppos)
{
    return (ssize_t)len;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations hobot_j6i2c_fifodump_ops = {
    .owner      = THIS_MODULE,
    .open       = simple_open,
    .read       = hobot_j6i2c_msgs_fifo_dump,
    .write      = hobot_j6i2c_fifo_dump_test,
   //.llseek     = default_llseek,
};

/**
 * hobot_j6i2c_get_whitelist
 */
static ssize_t hobot_j6i2c_get_whitelist(struct file *file_,
		char __user *user_buf, size_t count, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    hobot_j6i2c_t *dev = (hobot_j6i2c_t *)file_->private_data;
    char *buf;
    uint16_t i;
	size_t len = 0;
    ssize_t ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
    buf = (char *)osal_calloc(I2C_ADDR_BUFSIZE, 1);
    if (buf == NULL) {
        dev_err(dev, "failed to allocate memory\n");
        return 0;
    }

	if (dev->whitelist_low == 0ul && dev->whitelist_high == 0ul) {
		//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
		len = (size_t)snprintf(&buf[len], I2C_ADDR_BUFSIZE - len, "whitelist is disable!");
	} else {
		len += (size_t)snprintf(&buf[len], I2C_ADDR_BUFSIZE - len, "whitelist: ");
		if (dev->whitelist_low != 0ul ) {
			for (i = 0; i < I2C_LOW_ADDR_LIMIT; i++) {
				if (BIT(i) & dev->whitelist_low)
					len += (size_t)snprintf(&buf[len], I2C_ADDR_BUFSIZE - len, "%02x ", i);
			}
		}

		if (dev->whitelist_high != 0ul ) {
			for (i = 0; i < I2C_LOW_ADDR_LIMIT; i++) {
				if (BIT(i) & dev->whitelist_high)
					len += (size_t)snprintf(&buf[len], I2C_ADDR_BUFSIZE - len, "%02x ", i + I2C_LOW_ADDR_LIMIT);
			}
		}
	}

	len += (size_t)snprintf(&buf[len], I2C_ADDR_BUFSIZE - len, "\n");

    ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
    osal_free((void *)buf);

    return ret;
}

static void hobot_j6i2c_set_whitelist_set(hobot_j6i2c_t *dev,uint8_t *whitelist_addr_array,
		uint16_t addr_count,uint16_t addr_max_count){

	dev->whitelist_low = 0;
	dev->whitelist_high = 0;

	for (addr_count = 0; addr_count < addr_max_count; addr_count++) {
		if (whitelist_addr_array[addr_count] < I2C_LOW_ADDR_LIMIT) {
			dev->whitelist_low |= BIT(whitelist_addr_array[addr_count]);
		} else {
			dev->whitelist_high |= BIT(whitelist_addr_array[addr_count] - I2C_LOW_ADDR_LIMIT);
		}
	}

}

/**
 * hobot_j6i2c_set_whitelist
 */
static ssize_t hobot_j6i2c_set_whitelist(struct file *file_,
        const char __user *buf, size_t len, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    hobot_j6i2c_t *dev = (hobot_j6i2c_t *)file_->private_data;
    int32_t ret = (int32_t)len;
	uint16_t addr_count = 0;
	uint16_t addr_max_count;
	char *whitelist_str;
	uint8_t *whitelist_addr_array;
	uint8_t *token;
	char *whitelist_str_tmp;

	addr_max_count = (uint16_t)len / (uint16_t)3;

	if (addr_max_count > (I2C_MAX_ADDR_NUM - 1ul)) {
		dev_err(dev, "whitelist address error!\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto whitelist_addr_err;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	whitelist_str = osal_calloc(len, 1);
	if (whitelist_str == NULL) {
		dev_err(dev, "failed to allocate memory!\n");
		ret = -ENOMEM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto whitelist_str_nomem;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	whitelist_addr_array = osal_calloc(addr_max_count, 1);
	if (whitelist_addr_array == NULL) {
		dev_err(dev, "failed to allocate memory!\n");
		ret = -ENOMEM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto whitelist_addr_array_nomem;
	}

	if (osal_copy_to_app(whitelist_str, buf, len)) {
		ret = -EFAULT;
		dev_err(dev, "failed to copy whitelist from user space!\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}
	whitelist_str_tmp = whitelist_str;
	whitelist_str_tmp[len - 1ul] = '\0';
	token = (uint8_t *)strsep(&whitelist_str_tmp, " ");

	if (token != NULL && len == 2ul && token[0] == (uint8_t)'0') {
		dev->whitelist_low = 0;
		dev->whitelist_high = 0;
		ret = (int32_t)len;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	while (token != NULL && addr_count < addr_max_count) {
		if (kstrtou8((char *)token, I2C_TRANS_BASE, &whitelist_addr_array[addr_count]) != 0
		|| whitelist_addr_array[addr_count] >= I2C_MAX_ADDR_NUM) {
			dev_err(dev, "whitelist address error!\n");
			ret = -EINVAL;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto out;
		}
		token = (uint8_t *)strsep(&whitelist_str_tmp, " ");
		addr_count++;
	}

	if (token != NULL || addr_count != addr_max_count) {
		dev_err(dev, "whitelist address error\n");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out;
	}

	hobot_j6i2c_set_whitelist_set(dev,whitelist_addr_array,addr_count,addr_max_count);

	ret = (int32_t)len;

out:
	osal_free((void *)whitelist_addr_array);
whitelist_addr_array_nomem:
	osal_free((void* )whitelist_str);
whitelist_str_nomem:
	return ret;
whitelist_addr_err:
    return ret;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations hobot_j6i2c_whitelist_ops = {
    .owner      = THIS_MODULE,
    .open       = simple_open,
    .read       = hobot_j6i2c_get_whitelist,
    .write      = hobot_j6i2c_set_whitelist,
    //.llseek     = default_llseek,
};

#ifdef CONFIG_I2C_BUSLOCK

/**
 * hobot_j6i2c_get_buslock
 */
static ssize_t hobot_j6i2c_get_buslock(struct file *file_,
		char __user *user_buf, size_t count, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hobot_j6i2c_t *dev = (hobot_j6i2c_t *)file_->private_data;
	struct i2clock_cdev * lock_cdev = dev->lock_cdev;
	FILE* fp;
	char *buf;
	char *pname = NULL;
	char proc_file_path[50];
	char line[50];
	size_t len = 0;
	ssize_t ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	buf = (char *)osal_calloc(I2C_TMPBUF_SIZE, 1);
	if (buf == NULL) {
		dev_err(dev, "failed to allocate memory\n");
		return 0;
	}
	memset(buf, 0, I2C_TMPBUF_SIZE);

	if(lock_cdev->client_pid == 0 && lock_cdev->client_tid == 0) {
		//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
		len = (size_t)snprintf(&buf[len], I2C_TMPBUF_SIZE, "NO thread lock i2c bus%d\n",
				dev->bus_num);
	} else {
		(void)sprintf(proc_file_path, "/proc/%d/exefile", lock_cdev->client_pid);
		fp = fopen(proc_file_path, "r");
		if (fp == NULL) {
			//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
			len = (size_t)snprintf(&buf[len], I2C_TMPBUF_SIZE, "i2cbuslock by process pid %d tid %d\n",
					lock_cdev->client_pid, lock_cdev->client_tid);
		} else {
			if (fgets(line, (int32_t)sizeof(line), fp) != NULL) {
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
				pname = strrchr(line, (int32_t)'/') + 1;
				//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
				len = (size_t)snprintf(&buf[len], I2C_TMPBUF_SIZE, "i2cbuslock by %s, pid %d tid %d\n",
						pname, lock_cdev->client_pid, lock_cdev->client_tid);
			} else {
				//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
				len = (size_t)snprintf(&buf[len], I2C_TMPBUF_SIZE, "i2cbuslock by process pid %d tid %d\n",
						lock_cdev->client_pid, lock_cdev->client_tid);
			}
			(void)fclose(fp);
		}
	}
	ret = simple_read_from_buffer((void *)user_buf, count, ppos, (const void *)buf, len);
	osal_free((void *)buf);
	return ret;
}
/**
 * hobot_j6i2c_set_buslock
 */
static ssize_t hobot_j6i2c_set_buslock(struct file *file_,
		const char __user *user_buf, size_t len, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	hobot_j6i2c_t *dev = (hobot_j6i2c_t *)file_->private_data;
	struct i2clock_cdev * lock_cdev = dev->lock_cdev;
	int32_t ret = (int32_t)len;
	char *lock_opt;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	lock_opt = osal_calloc(len, 1);
	if (lock_opt == NULL) {
		dev_err(dev, "failed to allocate memory!\n");
		ret = -ENOMEM;
		return ret;
	}
	if (osal_copy_to_app(lock_opt, user_buf, len)) {
		ret = -EFAULT;
		osal_free(lock_opt);
		return ret;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	*(lock_opt + len-(size_t)1) = '\0';
	if ((strncmp(lock_opt, "unlock", len-(size_t)1) == 0) && (*lock_opt != '\0')) {
		lock_cdev->client_pid = 0;
		lock_cdev->client_tid = 0;
		pr_info("unlock i2c bus%d\n",dev->bus_num);
	} else {
		//coverity[cert_str32_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str32_01
		pr_info("not support option :%s\n", lock_opt);
	}
	osal_free(lock_opt);
	return ret;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations hobot_j6i2c_buslock_ops = {
	.owner      = THIS_MODULE,
	.open       = simple_open,
	.read       = hobot_j6i2c_get_buslock,
	.write      = hobot_j6i2c_set_buslock,
	//.llseek     = default_llseek,
};
#endif

static bool hobot_j6i2c_debugfs_init_check(struct dentry  **file_,hobot_j6i2c_t *dev,const char * format,
		const struct file_operations *fops,int32_t *ret){
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_1
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_1
	*file_ = debugfs_create_file(format, (unsigned short)S_IFREG | S_IRUGO,
			dev->debugfs, (void *)dev,fops);
	if (IS_ERR((const void *)file_)) {
		dev_err(dev, "create file[%s] failed\n",format);
		*ret = (s32)PTR_ERR((const void *)file_);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		return true;
	}
	return false;
}


/**
 * hobot_j6i2c_debugfs_init
 * @dev: the data point of hobot_j6i2c_t
 */
int32_t hobot_j6i2c_debugfs_init(hobot_j6i2c_t *dev)
{
#define NAME_LEN	(32u)

	struct dentry  *file_;
	char name[NAME_LEN];
	int32_t ret;

	(void)snprintf(name, sizeof(name), "i2c%d", dev->bus_num);
	dev->debugfs = debugfs_create_dir(name, NULL);

	if (IS_ERR((const void *)dev->debugfs)) {
		dev_err(dev, "create dir[%s] failed\n", name);
		return (s32)PTR_ERR((const void *)dev->debugfs);
	}


	if(hobot_j6i2c_debugfs_init_check(&file_,dev,"registers",&hobot_j6i2c_regs_ops,&ret)){
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	dev->reldump_en = 0;

	if(hobot_j6i2c_debugfs_init_check(&file_,dev,"reldump_en",&hobot_j6i2c_reldump_en_ops,&ret)){
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

    dev->fifodump_en = 0;
	(void)mtx_init(&dev->kfifo_mutex, mtx_plain);


	if(hobot_j6i2c_debugfs_init_check(&file_,dev,"fifodump_en",&hobot_j6i2c_fifodump_en_ops,&ret)){
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	if(hobot_j6i2c_debugfs_init_check(&file_,dev,"fifodump",&hobot_j6i2c_fifodump_ops,&ret)){
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	dev->whitelist_low = 0U;
	dev->whitelist_high = 0U;
	if(hobot_j6i2c_debugfs_init_check(&file_,dev,"whitelist",&hobot_j6i2c_whitelist_ops,&ret)){
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

#ifdef CONFIG_I2C_BUSLOCK
	if(hobot_j6i2c_debugfs_init_check(&file_,dev,"buslock",&hobot_j6i2c_buslock_ops,&ret)){
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
#endif

	return 0;

err:
	//coverity[cert_str32_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str32_01
	debugfs_remove_recursive(dev->debugfs);

	return ret;
}

/**
 * hobot_j6i2c_debugfs_remove - debugfs remove
 * @dev: the data point of hobot_j6i2c_t
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
void hobot_j6i2c_debugfs_remove(hobot_j6i2c_t *dev)
{
	debugfs_remove_recursive(dev->debugfs);
	if (osal_fifo_initialized(&dev->msgs_kfifo) != false) {
		osal_fifo_free(&dev->msgs_kfifo);
	}
}
