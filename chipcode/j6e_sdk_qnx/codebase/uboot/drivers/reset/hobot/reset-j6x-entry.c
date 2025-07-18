/*
 * Copyright (C) 2020 Horizon Robotics
 *
 * Zhu Xin <xin01.zhu@horizon.ai>
 *
 * This file is licensed under the terms of the GNU General Public
 * License version 2.  This program is licensed "as is" without any
 * warranty of any kind, whether express or implied.
 *
 */

#include <linux/io.h>
#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/bug.h>

#include "reset-j6x.h"

#define J6X_IDLE_TIMEOUT 10

static void j6x_update_reg(void __iomem *reg, uint32_t mask, uint32_t val)
{
	pr_debug("%s reg:%pK, mask:0x%x, val:0x%x\n", __func__, reg, mask, val);

	writel((readl(reg) & ~mask) | (val & mask), reg);
}

static int32_t j6x_wait_reg(void __iomem *reg, uint32_t mask, uint32_t val)
{
	int32_t timeout = J6X_IDLE_TIMEOUT;

	pr_debug("%s reg:%pK, mask:0x%x, val:0x%x\n", __func__, reg, mask, val);

	while ((readl(reg) & mask) != val && timeout > 0) {
		mdelay(1);
		timeout--;
	}
	if ((readl(reg) & mask) != val)
		return -ETIMEDOUT;

	return 0;
}

static int32_t j6x_lpc_idle_enter(j6x_reset_dev *rs_dev, uint32_t index)
{
	int32_t ret;

	j6x_update_reg(rs_dev->base + rs_dev->idle[index].idle_req_off,
		       rs_dev->idle[index].idle_req_bit,
		       rs_dev->idle[index].idle_req_bit);
	ret = j6x_wait_reg(rs_dev->base + rs_dev->idle[index].idle_status_off,
			   rs_dev->idle[index].idle_status_bit,
			   rs_dev->idle[index].idle_status_bit);
	if (ret) {
		pr_err("dev %s enter idle failed, off:0x%x, val:0x%x\n",
		       rs_dev->idle[index].name,
		       rs_dev->idle[index].idle_status_off,
		       readl(rs_dev->base +
			     rs_dev->idle[index].idle_status_off));
	}

	return ret;
}

static int32_t j6x_lpc_idle_exit(j6x_reset_dev *rs_dev, uint32_t index)
{
	int32_t ret;

	j6x_update_reg(rs_dev->base + rs_dev->idle[index].idle_req_off,
		       rs_dev->idle[index].idle_req_bit, 0);
	ret = j6x_wait_reg(rs_dev->base + rs_dev->idle[index].idle_status_off,
			   rs_dev->idle[index].idle_status_bit, 0);
	if (ret) {
		WARN("dev %s exit idle failed, off:0x%x, val:0x%x\n",
		     rs_dev->idle[index].name,
		     rs_dev->idle[index].idle_status_off,
		     readl(rs_dev->base + rs_dev->idle[index].idle_req_off));
	}

	return ret;
}

static int32_t j6x_idle_enter(j6x_reset_dev *rs_dev)
{
	int32_t ret, index;

	for (index = 0; index < rs_dev->idle_num; index++) {
		ret = j6x_lpc_idle_enter(rs_dev, index);
		if (ret)
			goto exit_idle;
	}

	return ret;

exit_idle:
	for (; index >= 0; index--)
		(void)j6x_lpc_idle_exit(rs_dev, index);

	return ret;
}

static int32_t j6x_idle_exit(j6x_reset_dev *rs_dev)
{
	int32_t ret, index;
	int32_t err = 0;

	for (index = rs_dev->idle_num - 1; index >= 0; index--) {
		ret = j6x_lpc_idle_exit(rs_dev, index);
		if (ret)
			err = ret;
	}

	return err;
}

int32_t j6x_rsdev_assert(uint32_t id)
{
	j6x_reset_dev *rs_dev;
	int32_t ret;

	rs_dev = j6x_rsdev_lookup(&rs_tree, id);
	if (!rs_dev) {
		pr_err("failed to find reset id %d\n", id);
		return -ENXIO;
	}

	if (rs_dev->need_idle) {
		ret = j6x_idle_enter(rs_dev);
		if (ret) {
			WARN("dev %s enter idle failed\n", rs_dev->name);
			return ret;
		}
	}
	j6x_update_reg(rs_dev->base + rs_dev->reset_off, rs_dev->reset_bit,
		       rs_dev->reset_bit);

	return 0;
}

int32_t j6x_rsdev_deassert(uint32_t id)
{
	j6x_reset_dev *rs_dev;
	int32_t ret = 0;

	rs_dev = j6x_rsdev_lookup(&rs_tree, id);
	if (!rs_dev) {
		pr_err("failed to find reset id %d\n", id);
		return -ENXIO;
	}

	if (rs_dev->need_idle) {
		ret = j6x_idle_exit(rs_dev);
		if (ret)
			WARN("dev %s exit idle failed\n", rs_dev->name);
	}

	j6x_update_reg(rs_dev->base + rs_dev->reset_off, rs_dev->reset_bit, 0);

	return ret;
}

int32_t j6x_rsdev_init(j6x_reset_dev *rsdev)
{
	int32_t ret;
	j6x_reset_dev *tmp;

	tmp = j6x_rsdev_searchmap(rs_tree.rb_node, rsdev->regbase);
	if (tmp) {
		pr_debug("Repeat remap on 0x%x between %d and %d\n",
			 rsdev->regbase, rsdev->id, tmp->id);
		rsdev->repeat_reg = true;
		rsdev->base = tmp->base;
	} else {
		rsdev->repeat_reg = false;
		rsdev->base = ioremap(rsdev->regbase, rsdev->regsize);
		if (!rsdev->base) {
			pr_err("ioremap %s 0x%x 0x%x", "_name", rsdev->regbase,
			       rsdev->regsize);
			return -ENOMEM;
		}
		pr_debug("%s: ioremap %dK -> %pK\n", __func__, rsdev->regbase,
			 rsdev->base);
	}

	ret = j6x_reset_add(&rs_tree, rsdev);
	if (ret < 0)
		pr_err("Add %s failed\n", "_name");

	return 0;
}

void j6x_rsdev_deinit(j6x_reset_dev *rsdev)
{
	if (rsdev->base && !rsdev->repeat_reg)
		iounmap(rsdev->base);
	rsdev->base = NULL;
}
