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

#include "reset-j6x.h"

int32_t j6x_reset_add(struct rb_root *root, j6x_reset_dev *rsdev)
{
	struct rb_node **new = &(root->rb_node), *parent = NULL;

	while (*new) {
		j6x_reset_dev *this = rb_entry(*new, j6x_reset_dev, node);

		parent = *new;
		if (rsdev->id < this->id)
			new = &((*new)->rb_left);
		else if (rsdev->id > this->id)
			new = &((*new)->rb_right);
		else
			return -1;
	}

	rb_link_node(&rsdev->node, parent, new);
	rb_insert_color(&rsdev->node, root);

	return 0;
}

j6x_reset_dev *j6x_rsdev_lookup(struct rb_root *root, uint32_t id)
{
	struct rb_node *node = root->rb_node;

	while (node) {
		j6x_reset_dev *this = rb_entry(node, j6x_reset_dev, node);
		if (id < this->id)
			node = node->rb_left;
		else if (id > this->id)
			node = node->rb_right;
		else
			return this;
	}

	return NULL;
}

j6x_reset_dev *j6x_rsdev_searchmap(struct rb_node *node, uint32_t regbase)
{
	j6x_reset_dev *this;
	j6x_reset_dev *rsdev = NULL;

	if (!node)
		return NULL;

	this = rb_entry(node, j6x_reset_dev, node);
	if (!this) {
		pr_err("failed to find j6x_reset_dev\n");
		return NULL;
	}
	pr_debug("%s search %d\n", __func__, this->id);
	if (this->regbase == regbase)
		return this;

	rsdev = j6x_rsdev_searchmap(node->rb_left, regbase);
	if (rsdev)
		return rsdev;

	rsdev = j6x_rsdev_searchmap(node->rb_right, regbase);

	return rsdev;
}

void j6x_rsdev_exit(void)
{
	struct rb_node *next;
	j6x_reset_dev *rs_node;

	next = rb_first(&rs_tree);
	while (next) {
		rs_node = rb_entry(next, j6x_reset_dev, node);
		next = rb_next(&rs_node->node);
		rb_erase(&rs_node->node, &rs_tree);
		kfree(rs_node);
	}
}
