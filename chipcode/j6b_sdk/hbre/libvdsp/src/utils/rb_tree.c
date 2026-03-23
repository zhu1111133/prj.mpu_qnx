//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/

#include "rb_tree.h"
/* PRQA S 3108,3673,4542,1841,3120,5209,0306,4532,1821,1831,2890,3219,3469,3344,3326 ++ */
/* PRQA S 0624,2755,4115,4558,1338,4116,3397,2004,2001,2752,3310,1503,4446,1505,0311,0914,4811 ++ */
static inline void vdsp_rb_set_parent(struct vdsp_rb_node *rb, struct vdsp_rb_node *p)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	rb->rb_parent_color = (rb->rb_parent_color & 3UL) | (unsigned long)p;
}
static inline void vdsp_rb_set_color(struct vdsp_rb_node *rb, int color)
{
	rb->rb_parent_color = (rb->rb_parent_color & ~1UL) | (unsigned long)color;
}

static inline void vdsp_rb_init_node(struct vdsp_rb_node *rb)
{
	rb->rb_parent_color = 0;
	rb->rb_right = NULL;
	rb->rb_left = NULL;
	RB_CLEAR_NODE(rb);
}

static void __vdsp_rb_rotate_left(struct vdsp_rb_node *rbnode, vdsp_rb_tree_root_t *root)
{
	struct vdsp_rb_node *right = rbnode->rb_right;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	struct vdsp_rb_node *parent = vdsp_rb_parent(rbnode);

	if ((rbnode->rb_right = right->rb_left) != NULL)
		vdsp_rb_set_parent(right->rb_left, rbnode);
	right->rb_left = rbnode;

	vdsp_rb_set_parent(right, parent);

	if (parent != NULL) {
		if (rbnode == parent->rb_left)
			parent->rb_left = right;
		else
			parent->rb_right = right;
	} else {
		root->vdsp_rb_root_node = right;
	}
	vdsp_rb_set_parent(rbnode, right);
}

static void __vdsp_rb_rotate_right(struct vdsp_rb_node *rbnode, vdsp_rb_tree_root_t *root)
{
	struct vdsp_rb_node *left = rbnode->rb_left;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	struct vdsp_rb_node *parent = vdsp_rb_parent(rbnode);

	if ((rbnode->rb_left = left->rb_right) != NULL)
		vdsp_rb_set_parent(left->rb_right, rbnode);
	left->rb_right = rbnode;

	vdsp_rb_set_parent(left, parent);

	if (parent != NULL) {
		if (rbnode == parent->rb_right)
			parent->rb_right = left;
		else
			parent->rb_left = left;
	} else {
		root->vdsp_rb_root_node = left;
	}
	vdsp_rb_set_parent(rbnode, left);
}

void vdsp_rb_insert_color(struct vdsp_rb_node *rbnode, vdsp_rb_tree_root_t *root)
{
	struct vdsp_rb_node *parent, *gparent;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	while (((parent = vdsp_rb_parent(rbnode)) != NULL) && vdsp_rb_is_red(parent)) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		gparent = vdsp_rb_parent(parent);

		if (parent == gparent->rb_left) {
			{
				register struct vdsp_rb_node *uncle = gparent->rb_right;
				if ((uncle != NULL) && vdsp_rb_is_red(uncle)) {
					vdsp_rb_set_black(uncle);
					vdsp_rb_set_black(parent);
					vdsp_rb_set_red(gparent);
					rbnode = gparent;
					continue;
				}
			}

			if (parent->rb_right == rbnode) {
				register struct vdsp_rb_node *tmp;
				__vdsp_rb_rotate_left(parent, root);
				tmp = parent;
				parent = rbnode;
				rbnode = tmp;
			}

			vdsp_rb_set_black(parent);
			vdsp_rb_set_red(gparent);
			__vdsp_rb_rotate_right(gparent, root);
		} else {
			{
				register struct vdsp_rb_node *uncle = gparent->rb_left;
				if ((uncle != NULL) && vdsp_rb_is_red(uncle)) {
					vdsp_rb_set_black(uncle);
					vdsp_rb_set_black(parent);
					vdsp_rb_set_red(gparent);
					rbnode = gparent;
					continue;
				}
			}

			if (parent->rb_left == rbnode) {
				register struct vdsp_rb_node *tmp;
				__vdsp_rb_rotate_right(parent, root);
				tmp = parent;
				parent = rbnode;
				rbnode = tmp;
			}

			vdsp_rb_set_black(parent);
			vdsp_rb_set_red(gparent);
			__vdsp_rb_rotate_left(gparent, root);
		}
	}

	vdsp_rb_set_black(root->vdsp_rb_root_node);
}

static void __vdsp_rb_erase_color(struct vdsp_rb_node *rbnode, struct vdsp_rb_node *parent,
			     vdsp_rb_tree_root_t *root)
{
	struct vdsp_rb_node *other;

	while (((rbnode == NULL) || vdsp_rb_is_black(rbnode)) && rbnode != root->vdsp_rb_root_node && parent != NULL) {
		if (parent->rb_left == rbnode) {
			other = parent->rb_right;
			if (vdsp_rb_is_red(other)) {
				vdsp_rb_set_black(other);
				vdsp_rb_set_red(parent);
				__vdsp_rb_rotate_left(parent, root);
				other = parent->rb_right;
			}
			if (((other->rb_left == NULL) || vdsp_rb_is_black(other->rb_left)) &&
				((other->rb_right == NULL) || vdsp_rb_is_black(other->rb_right))) {
				vdsp_rb_set_red(other);
				rbnode = parent;
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				parent = vdsp_rb_parent(rbnode);
			} else {
				if ((other->rb_right == NULL) || vdsp_rb_is_black(other->rb_right)) {
					vdsp_rb_set_black(other->rb_left);
					vdsp_rb_set_red(other);
					__vdsp_rb_rotate_right(other, root);
					other = parent->rb_right;
				}
				vdsp_rb_set_color(other, vdsp_rb_color(parent));
				vdsp_rb_set_black(parent);
				vdsp_rb_set_black(other->rb_right);
				__vdsp_rb_rotate_left(parent, root);
				rbnode = root->vdsp_rb_root_node;
				break;
			}
		} else {
			other = parent->rb_left;
			if (vdsp_rb_is_red(other)) {
				vdsp_rb_set_black(other);
				vdsp_rb_set_red(parent);
				__vdsp_rb_rotate_right(parent, root);
				other = parent->rb_left;
			}
			if (((other->rb_left == NULL) || vdsp_rb_is_black(other->rb_left)) &&
			    ((other->rb_right == NULL) || vdsp_rb_is_black(other->rb_right))) {
				vdsp_rb_set_red(other);
				rbnode = parent;
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				parent = vdsp_rb_parent(rbnode);
			} else {
				if ((other->rb_left == NULL) || vdsp_rb_is_black(other->rb_left)) {
					vdsp_rb_set_black(other->rb_right);
					vdsp_rb_set_red(other);
					__vdsp_rb_rotate_left(other, root);
					other = parent->rb_left;
				}
				vdsp_rb_set_color(other, vdsp_rb_color(parent));
				vdsp_rb_set_black(parent);
				vdsp_rb_set_black(other->rb_left);
				__vdsp_rb_rotate_right(parent, root);
				rbnode = root->vdsp_rb_root_node;
				break;
			}
		}
	}
	if (rbnode != NULL)
		vdsp_rb_set_black(rbnode);
}

void vdsp_rb_erase(struct vdsp_rb_node *rbnode, vdsp_rb_tree_root_t *root)
{
	struct vdsp_rb_node *child, *parent;
	int color;

	if (rbnode->rb_left == NULL) {
		child = rbnode->rb_right;
	} else if (rbnode->rb_right == NULL) {
		child = rbnode->rb_left;
	} else {
		struct vdsp_rb_node *old = rbnode, *left;

		rbnode = rbnode->rb_right;
		while ((left = rbnode->rb_left) != NULL)
			rbnode = left;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if (vdsp_rb_parent(old) != NULL) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			if (vdsp_rb_parent(old)->rb_left == old)
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				vdsp_rb_parent(old)->rb_left = rbnode;
			else
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				vdsp_rb_parent(old)->rb_right = rbnode;
		} else {
			root->vdsp_rb_root_node = rbnode;
		}

		child = rbnode->rb_right;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		parent = vdsp_rb_parent(rbnode);
		color = vdsp_rb_color(rbnode);

		if (parent == old) {
			parent = rbnode;
		} else {
			if (child != NULL)
				vdsp_rb_set_parent(child, parent);
			parent->rb_left = child;

			rbnode->rb_right = old->rb_right;
			vdsp_rb_set_parent(old->rb_right, rbnode);
		}

		rbnode->rb_parent_color = old->rb_parent_color;
		rbnode->rb_left = old->rb_left;
		vdsp_rb_set_parent(old->rb_left, rbnode);

		goto color;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	parent = vdsp_rb_parent(rbnode);
	color = vdsp_rb_color(rbnode);

	if (child != NULL)
		vdsp_rb_set_parent(child, parent);
	if (parent != NULL) {
		if (parent->rb_left == rbnode)
			parent->rb_left = child;
		else
			parent->rb_right = child;
	} else {
		root->vdsp_rb_root_node = child;
	}

 color:
	if (color == VDSP_RB_BLACK)
		__vdsp_rb_erase_color(child, parent, root);
}

static void vdsp_rb_augment_path(struct vdsp_rb_node *rbnode, vdsp_rb_augment_f func, void *data)
{
	struct vdsp_rb_node *parent;

uphere:
	func(rbnode, data);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	parent = vdsp_rb_parent(rbnode);
	if (parent == NULL)
		return;

	if ((rbnode == parent->rb_left) && (parent->rb_right != NULL))
		func(parent->rb_right, data);
	else if (parent->rb_left != NULL)
		func(parent->rb_left, data);
	else {
	}

	rbnode = parent;
	goto uphere;
}

/*
 * after inserting @node into the tree, update the tree to account for
 * both the new entry and any damage done by rebalance
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void vdsp_rb_augment_insert(struct vdsp_rb_node *rbnode, vdsp_rb_augment_f func, void *data)
{
	if (rbnode->rb_left != NULL)
		rbnode = rbnode->rb_left;
	else if (rbnode->rb_right != NULL)
		rbnode = rbnode->rb_right;
	else {
	}

	vdsp_rb_augment_path(rbnode, func, data);
}

/*
 * before removing the node, find the deepest node on the rebalance path
 * that will still be there after @node gets removed
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct vdsp_rb_node *vdsp_rb_augment_erase_begin(struct vdsp_rb_node *rbnode)
{
	struct vdsp_rb_node *deepest;

	if ((rbnode->rb_right == NULL) && (rbnode->rb_left == NULL)) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		deepest = vdsp_rb_parent(rbnode);
	} else if (rbnode->rb_right == NULL) {
		deepest = rbnode->rb_left;
	} else if (rbnode->rb_left == NULL) {
		deepest = rbnode->rb_right;
	} else {
		deepest = vdsp_rb_next(rbnode);
		if (deepest->rb_right != NULL)
			deepest = deepest->rb_right;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		else if (vdsp_rb_parent(deepest) != rbnode)
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			deepest = vdsp_rb_parent(deepest);
		else {
		}
	}

	return deepest;
}

/*
 * after removal, update the tree to account for the removed entry
 * and any rebalance damage.
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void vdsp_rb_augment_erase_end(struct vdsp_rb_node *rbnode, vdsp_rb_augment_f func, void *data)
{
	if (rbnode != NULL)
		vdsp_rb_augment_path(rbnode, func, data);
}

/*
 * This function returns the first node (in sort order) of the tree.
 */
struct vdsp_rb_node *vdsp_rb_first(const vdsp_rb_tree_root_t *root)
{
	struct vdsp_rb_node	*n;

	n = root->vdsp_rb_root_node;
	if (n == NULL)
		return NULL;
	while (n->rb_left != NULL)
		n = n->rb_left;
	return n;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct vdsp_rb_node *vdsp_rb_last(const vdsp_rb_tree_root_t *root)
{
	struct vdsp_rb_node	*n;

	n = root->vdsp_rb_root_node;
	if (n == NULL)
		return NULL;
	while (n->rb_right != NULL)
		n = n->rb_right;
	return n;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct vdsp_rb_node *vdsp_rb_next(const struct vdsp_rb_node *rbnode)
{
	struct vdsp_rb_node *parent;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (vdsp_rb_parent(rbnode) == rbnode)
		return NULL;

	/* If we have a right-hand child, go down and then left as far
	   as we can. */
	if (rbnode->rb_right != NULL) {
		rbnode = rbnode->rb_right;
		while (rbnode->rb_left != NULL)
			rbnode = rbnode->rb_left;
		return (struct vdsp_rb_node *)rbnode;
	}

	/* No right-hand children.  Everything down and left is
	   smaller than us, so any 'next' node must be in the general
	   direction of our parent. Go up the tree; any time the
	   ancestor is a right-hand child of its parent, keep going
	   up. First time it's a left-hand child of its parent, said
	   parent is our 'next' node. */
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	while (((parent = vdsp_rb_parent(rbnode)) != NULL) && (rbnode == parent->rb_right))
		rbnode = parent;

	return parent;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct vdsp_rb_node *vdsp_rb_prev(const struct vdsp_rb_node *rbnode)
{
	struct vdsp_rb_node *parent;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (vdsp_rb_parent(rbnode) == rbnode)
		return NULL;

	/* If we have a left-hand child, go down and then right as far
	   as we can. */
	if (rbnode->rb_left != NULL) {
		rbnode = rbnode->rb_left;
		while (rbnode->rb_right != NULL)
			rbnode = rbnode->rb_right;
		return (struct vdsp_rb_node *)rbnode;
	}

	/* No left-hand children. Go up till we find an ancestor which
	   is a right-hand child of its parent */
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	while (((parent = vdsp_rb_parent(rbnode)) != NULL) && (rbnode == parent->rb_left))
		rbnode = parent;

	return parent;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void vdsp_rb_replace_node(struct vdsp_rb_node *victim, struct vdsp_rb_node *new,
		     vdsp_rb_tree_root_t *root)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	struct vdsp_rb_node *parent = vdsp_rb_parent(victim);

	/* Set the surrounding nodes to point to the replacement */
	if (parent != NULL) {
		if (victim == parent->rb_left)
			parent->rb_left = new;
		else
			parent->rb_right = new;
	} else {
		root->vdsp_rb_root_node = new;
	}
	if (victim->rb_left != NULL)
		vdsp_rb_set_parent(victim->rb_left, new);
	if (victim->rb_right != NULL)
		vdsp_rb_set_parent(victim->rb_right, new);

	/* Copy the pointers/colour from the victim to the replacement */
	*new = *victim;
}
/* PRQA S 3108,3673,4542,1841,3120,5209,0306,4532,1821,1831,2890,3219,3469,3469,3344,3326 -- */
/* PRQA S 0624,2755,4115,4558,1338,4116,3397,2004,2001,2752,3310,1503,4446,1505,0311,0914,4811 -- */