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

#ifndef _RESET_J6X_H
#define _RESET_J6X_H

#include <reset.h>
#include <linux/rbtree.h>
#include <linker_lists.h>

typedef struct {
	char *name;
	/* bit in BUS_LPC_ENABLE BUS_IDLE_REQ BUS_IDLE_STAT */
	uint32_t idle_req_off;
	uint32_t idle_req_bit;
	uint32_t idle_status_off;
	uint32_t idle_status_bit;
} j6x_reset_idle;

typedef struct {
	struct rb_node node;
	char *name;
	uint32_t id;
	uint32_t regbase;
	uint32_t regsize;
	uint32_t reset_off;
	uint32_t reset_bit;
	bool repeat_reg;
	bool need_idle;
	uint32_t idle_num;
	j6x_reset_idle *idle;
	void __iomem *base;
} j6x_reset_dev;


extern struct rb_root rs_tree;
int32_t j6x_reset_add(struct rb_root *root, j6x_reset_dev *rsdev);
j6x_reset_dev *j6x_rsdev_lookup(struct rb_root *root, uint32_t id);
j6x_reset_dev *j6x_rsdev_searchmap(struct rb_node *node, uint32_t regbase);

void j6x_rsdev_exit(void);
int32_t j6x_rsdev_assert(uint32_t id);
int32_t j6x_rsdev_deassert(uint32_t id);
int32_t j6x_rsdev_init(j6x_reset_dev *rsdev);
void j6x_rsdev_deinit(j6x_reset_dev *rsdev);

#define DECLARE_J6X_RSDEV(_name, _id, _regbase, _regsize, _reset_off,\
			_reset_bit, _need_idle, _idle_num, _idle) \
	ll_entry_declare(j6x_reset_dev, _name, \
		j6x_reset_controller_list)  = { \
		.name		= #_name,		\
		.id			= _id,			\
		.regbase	= _regbase,		\
		.regsize	= _regsize,		\
		.reset_off	= _reset_off,	\
		.reset_bit	= _reset_bit,	\
		.need_idle	= _need_idle,	\
		.idle_num	= _idle_num,	\
		.idle		= _idle,		\
	}


#endif
