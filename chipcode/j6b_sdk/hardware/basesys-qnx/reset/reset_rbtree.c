#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <poll.h>
#include <unistd.h>
#include <string.h>
#include <alloca.h>

#include "reset_driver.h"

int32_t j6x_reset_add(struct rb_root *root, j6x_reset_dev *rsdev)
{
	struct rb_node **new = &(root->rb_node), *parent = NULL;

	while (*new != NULL) {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
		/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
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

int32_t j6x_reset_reg_add(struct rb_root *root, j6x_reset_dev *rsdev,
			  uint32_t regbase)
{
	struct rb_node **new = &(root->rb_node), *parent = NULL;

	while (*new != NULL) {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
		/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
		j6x_reset_dev *this = rb_entry(*new, j6x_reset_dev, reg_node);

		parent = *new;
		if (regbase < this->regbase)
			new = &((*new)->rb_left);
		else if (regbase > this->regbase)
			new = &((*new)->rb_right);
		else
			return -1;
	}

	rb_link_node(&rsdev->reg_node, parent, new);
	rb_insert_color(&rsdev->reg_node, root);

	return 0;
}

j6x_reset_dev *j6x_rsdev_lookup(struct rb_root *root, uint32_t id)
{
	struct rb_node *node = root->rb_node;

	while (node != NULL) {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
		/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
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
	j6x_reset_dev *rsdev = NULL;

	while (node != NULL) {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
		/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
		j6x_reset_dev *this = rb_entry(node, j6x_reset_dev, reg_node);

		if (this == NULL) {
			osal_pr_err("failed to find j6x_reset_dev\n");
			break;
		}

		if (this->regbase == regbase) {
			rsdev = this;
			break;
		} else if (this->regbase > regbase) {
			node = node->rb_left;
		} else {
			node = node->rb_right;
		}
	}

	return rsdev;
}

void j6x_rsdev_exit(struct j6x_reset_data *data)
{
	struct rb_node *next;
	j6x_reset_dev *rs_node;

	next = rb_first(data->rs_tree_ptr);
	while (next != NULL) {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
		/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
		rs_node = rb_entry(next, j6x_reset_dev, node);
		next = rb_next(&rs_node->node);
		rb_erase(&rs_node->node, data->rs_tree_ptr);
		/*coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]##violation reason SYSSW_V_21.3_02 */
		free(rs_node);
	}

	next = rb_first(data->rs_reg_tree_ptr);
	while (next != NULL) {
		/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02 */
		/* coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02 */
		/* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
		rs_node = rb_entry(next, j6x_reset_dev, reg_node);
		next = rb_next(&rs_node->reg_node);
		rb_erase(&rs_node->reg_node, data->rs_reg_tree_ptr);
		/*coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]##violation reason SYSSW_V_21.3_02 */
		free(rs_node);
	}
}