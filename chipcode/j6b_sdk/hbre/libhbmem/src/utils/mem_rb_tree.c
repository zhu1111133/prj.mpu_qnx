//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include "mem_rb_tree.h"
/* PRQA S 3108,3673,4542,1841,3120,5209,0306,4532,1821,1831,2890,3219,3469,3344,3326 ++ */
/* PRQA S 0624,2755,4115,4558,1338,4116,3397,2004,2001,2752,3310,1503,4446,1505,0311,0914,4811 ++ */
static inline void hbmem_rb_set_parent(struct hbmem_rb_node *rb, struct hbmem_rb_node *p)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	rb->rb_parent_color = (rb->rb_parent_color & 3UL) | (unsigned long)p;
}
static inline void hbmem_rb_set_color(struct hbmem_rb_node *rb, int color)
{
	rb->rb_parent_color = (rb->rb_parent_color & ~1UL) | (unsigned long)color;
}

static inline void hbmem_rb_init_node(struct hbmem_rb_node *rb)
{
	rb->rb_parent_color = 0;
	rb->rb_right = NULL;
	rb->rb_left = NULL;
	RB_CLEAR_NODE(rb);
}

static void __hbmem_rb_rotate_left(struct hbmem_rb_node *rbnode, hbmem_tree_root_t *root)
{
	struct hbmem_rb_node *right = rbnode->rb_right;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	struct hbmem_rb_node *parent = hbmem_rb_parent(rbnode);

	if ((rbnode->rb_right = right->rb_left) != NULL)
		hbmem_rb_set_parent(right->rb_left, rbnode);
	right->rb_left = rbnode;

	hbmem_rb_set_parent(right, parent);

	if (parent != NULL) {
		if (rbnode == parent->rb_left)
			parent->rb_left = right;
		else
			parent->rb_right = right;
	} else {
		root->hbmem_rb_node = right;
	}
	hbmem_rb_set_parent(rbnode, right);
}

static void __hbmem_rb_rotate_right(struct hbmem_rb_node *rbnode, hbmem_tree_root_t *root)
{
	struct hbmem_rb_node *left = rbnode->rb_left;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	struct hbmem_rb_node *parent = hbmem_rb_parent(rbnode);

	if ((rbnode->rb_left = left->rb_right) != NULL)
		hbmem_rb_set_parent(left->rb_right, rbnode);
	left->rb_right = rbnode;

	hbmem_rb_set_parent(left, parent);

	if (parent != NULL) {
		if (rbnode == parent->rb_right)
			parent->rb_right = left;
		else
			parent->rb_left = left;
	} else {
		root->hbmem_rb_node = left;
	}
	hbmem_rb_set_parent(rbnode, left);
}

void hbmem_rb_insert_color(struct hbmem_rb_node *rbnode, hbmem_tree_root_t *root)
{
	struct hbmem_rb_node *parent, *gparent;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	while (((parent = hbmem_rb_parent(rbnode)) != NULL) && hbmem_rb_is_red(parent)) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		gparent = hbmem_rb_parent(parent);

		if (parent == gparent->rb_left) {
			{
				register struct hbmem_rb_node *uncle = gparent->rb_right;
				if ((uncle != NULL) && hbmem_rb_is_red(uncle)) {
					hbmem_rb_set_black(uncle);
					hbmem_rb_set_black(parent);
					hbmem_rb_set_red(gparent);
					rbnode = gparent;
					continue;
				}
			}

			if (parent->rb_right == rbnode) {
				register struct hbmem_rb_node *tmp;
				__hbmem_rb_rotate_left(parent, root);
				tmp = parent;
				parent = rbnode;
				rbnode = tmp;
			}

			hbmem_rb_set_black(parent);
			hbmem_rb_set_red(gparent);
			__hbmem_rb_rotate_right(gparent, root);
		} else {
			{
				register struct hbmem_rb_node *uncle = gparent->rb_left;
				if ((uncle != NULL) && hbmem_rb_is_red(uncle)) {
					hbmem_rb_set_black(uncle);
					hbmem_rb_set_black(parent);
					hbmem_rb_set_red(gparent);
					rbnode = gparent;
					continue;
				}
			}

			if (parent->rb_left == rbnode) {
				register struct hbmem_rb_node *tmp;
				__hbmem_rb_rotate_right(parent, root);
				tmp = parent;
				parent = rbnode;
				rbnode = tmp;
			}

			hbmem_rb_set_black(parent);
			hbmem_rb_set_red(gparent);
			__hbmem_rb_rotate_left(gparent, root);
		}
	}

	hbmem_rb_set_black(root->hbmem_rb_node);
}

static void __hbmem_rb_erase_color(struct hbmem_rb_node *rbnode, struct hbmem_rb_node *parent,
			     hbmem_tree_root_t *root)
{
	struct hbmem_rb_node *other;

	while (((rbnode == NULL) || hbmem_rb_is_black(rbnode)) && (rbnode != root->hbmem_rb_node) && (parent != NULL)) {
		if (parent->rb_left == rbnode) {
			other = parent->rb_right;
			if (hbmem_rb_is_red(other)) {
				hbmem_rb_set_black(other);
				hbmem_rb_set_red(parent);
				__hbmem_rb_rotate_left(parent, root);
				other = parent->rb_right;
			}
			if (((other->rb_left == NULL) || hbmem_rb_is_black(other->rb_left)) &&
				((other->rb_right == NULL) || hbmem_rb_is_black(other->rb_right))) {
				hbmem_rb_set_red(other);
				rbnode = parent;
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				parent = hbmem_rb_parent(rbnode);
			} else {
				if ((other->rb_right == NULL) || hbmem_rb_is_black(other->rb_right)) {
					hbmem_rb_set_black(other->rb_left);
					hbmem_rb_set_red(other);
					__hbmem_rb_rotate_right(other, root);
					other = parent->rb_right;
				}
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				hbmem_rb_set_color(other, hbmem_rb_color(parent));
				hbmem_rb_set_black(parent);
				hbmem_rb_set_black(other->rb_right);
				__hbmem_rb_rotate_left(parent, root);
				rbnode = root->hbmem_rb_node;
				break;
			}
		} else {
			other = parent->rb_left;
			if (hbmem_rb_is_red(other)) {
				hbmem_rb_set_black(other);
				hbmem_rb_set_red(parent);
				__hbmem_rb_rotate_right(parent, root);
				other = parent->rb_left;
			}
			if (((other->rb_left == NULL) || hbmem_rb_is_black(other->rb_left)) &&
			    ((other->rb_right == NULL) || hbmem_rb_is_black(other->rb_right))) {
				hbmem_rb_set_red(other);
				rbnode = parent;
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				parent = hbmem_rb_parent(rbnode);
			} else {
				if ((other->rb_left == NULL) || hbmem_rb_is_black(other->rb_left)) {
					hbmem_rb_set_black(other->rb_right);
					hbmem_rb_set_red(other);
					__hbmem_rb_rotate_left(other, root);
					other = parent->rb_left;
				}
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				hbmem_rb_set_color(other, hbmem_rb_color(parent));
				hbmem_rb_set_black(parent);
				hbmem_rb_set_black(other->rb_left);
				__hbmem_rb_rotate_right(parent, root);
				rbnode = root->hbmem_rb_node;
				break;
			}
		}
	}
	if (rbnode != NULL)
		hbmem_rb_set_black(rbnode);
}

void hbmem_rb_erase(struct hbmem_rb_node *rbnode, hbmem_tree_root_t *root)
{
	struct hbmem_rb_node *child, *parent;
	int color;

	if (rbnode->rb_left == NULL) {
		child = rbnode->rb_right;
	} else if (rbnode->rb_right == NULL) {
		child = rbnode->rb_left;
	} else {
		struct hbmem_rb_node *old = rbnode, *left;

		rbnode = rbnode->rb_right;
		while ((left = rbnode->rb_left) != NULL)
			rbnode = left;

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if (hbmem_rb_parent(old) != NULL) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			if (hbmem_rb_parent(old)->rb_left == old)
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				hbmem_rb_parent(old)->rb_left = rbnode;
			else
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				hbmem_rb_parent(old)->rb_right = rbnode;
		} else {
			root->hbmem_rb_node = rbnode;
		}

		child = rbnode->rb_right;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		parent = hbmem_rb_parent(rbnode);
		color = hbmem_rb_color(rbnode);

		if (parent == old) {
			parent = rbnode;
		} else {
			if (child != NULL)
				hbmem_rb_set_parent(child, parent);
			parent->rb_left = child;

			rbnode->rb_right = old->rb_right;
			hbmem_rb_set_parent(old->rb_right, rbnode);
		}

		rbnode->rb_parent_color = old->rb_parent_color;
		rbnode->rb_left = old->rb_left;
		hbmem_rb_set_parent(old->rb_left, rbnode);

		goto color;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	parent = hbmem_rb_parent(rbnode);
	color = hbmem_rb_color(rbnode);

	if (child != NULL)
		hbmem_rb_set_parent(child, parent);
	if (parent != NULL) {
		if (parent->rb_left == rbnode)
			parent->rb_left = child;
		else
			parent->rb_right = child;
	} else {
		root->hbmem_rb_node = child;
	}

 color:
	if (color == HBMEM_RB_BLACK)
		__hbmem_rb_erase_color(child, parent, root);
}

static void hbmem_rb_augment_path(struct hbmem_rb_node *rbnode, hbmem_rb_augment_f func, void *data)
{
	struct hbmem_rb_node *parent;

up:
	func(rbnode, data);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	parent = hbmem_rb_parent(rbnode);
	if (parent == NULL)
		return;

	if ((rbnode == parent->rb_left) && (parent->rb_right != NULL))
		func(parent->rb_right, data);
	else if (parent->rb_left != NULL)
		func(parent->rb_left, data);
	else
		//do nothing
		;

	rbnode = parent;
	goto up;
}

/*
 * after inserting @node into the tree, update the tree to account for
 * both the new entry and any damage done by rebalance
 */
void hbmem_rb_augment_insert(struct hbmem_rb_node *rbnode, hbmem_rb_augment_f func, void *data)
{
	if (rbnode->rb_left != NULL)
		rbnode = rbnode->rb_left;
	else if (rbnode->rb_right != NULL)
		rbnode = rbnode->rb_right;
	else
		//do nothing
		;

	hbmem_rb_augment_path(rbnode, func, data);
}

/*
 * before removing the node, find the deepest node on the rebalance path
 * that will still be there after @node gets removed
 */
struct hbmem_rb_node *hbmem_rb_augment_erase_begin(struct hbmem_rb_node *rbnode)
{
	struct hbmem_rb_node *deepest;

	if ((rbnode->rb_right == NULL) && (rbnode->rb_left == NULL)) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		deepest = hbmem_rb_parent(rbnode);
	} else if (rbnode->rb_right == NULL) {
		deepest = rbnode->rb_left;
	} else if (rbnode->rb_left == NULL) {
		deepest = rbnode->rb_right;
	} else {
		deepest = hbmem_rb_next(rbnode);
		if (deepest->rb_right != NULL)
			deepest = deepest->rb_right;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		else if (hbmem_rb_parent(deepest) != rbnode)
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			deepest = hbmem_rb_parent(deepest);
		else
			//do nothing
			;
	}

	return deepest;
}

/*
 * after removal, update the tree to account for the removed entry
 * and any rebalance damage.
 */
void hbmem_rb_augment_erase_end(struct hbmem_rb_node *rbnode, hbmem_rb_augment_f func, void *data)
{
	if (rbnode != NULL)
		hbmem_rb_augment_path(rbnode, func, data);
}

/*
 * This function returns the first node (in sort order) of the tree.
 */
struct hbmem_rb_node *hbmem_rb_first(const hbmem_tree_root_t *root)
{
	struct hbmem_rb_node	*n;

	n = root->hbmem_rb_node;
	if (n == NULL)
		return NULL;
	while (n->rb_left != NULL)
		n = n->rb_left;
	return n;
}

struct hbmem_rb_node *hbmem_rb_last(const hbmem_tree_root_t *root)
{
	struct hbmem_rb_node	*n;

	n = root->hbmem_rb_node;
	if (n == NULL)
		return NULL;
	while (n->rb_right != NULL)
		n = n->rb_right;
	return n;
}

struct hbmem_rb_node *hbmem_rb_next(const struct hbmem_rb_node *rbnode)
{
	struct hbmem_rb_node *parent;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (hbmem_rb_parent(rbnode) == rbnode)
		return NULL;

	/* If we have a right-hand child, go down and then left as far
	   as we can. */
	if (rbnode->rb_right != NULL) {
		rbnode = rbnode->rb_right;
		while (rbnode->rb_left != NULL)
			rbnode = rbnode->rb_left;
		return (struct hbmem_rb_node *)rbnode;
	}

	/* No right-hand children.  Everything down and left is
	   smaller than us, so any 'next' rbnode must be in the general
	   direction of our parent. Go up the tree; any time the
	   ancestor is a right-hand child of its parent, keep going
	   up. First time it's a left-hand child of its parent, said
	   parent is our 'next' rbnode. */
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	while (((parent = hbmem_rb_parent(rbnode)) != NULL) && (rbnode == parent->rb_right))
		rbnode = parent;

	return parent;
}

struct hbmem_rb_node *hbmem_rb_prev(const struct hbmem_rb_node *rbnode)
{
	struct hbmem_rb_node *parent;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (hbmem_rb_parent(rbnode) == rbnode)
		return NULL;

	/* If we have a left-hand child, go down and then right as far
	   as we can. */
	if (rbnode->rb_left != NULL) {
		rbnode = rbnode->rb_left;
		while (rbnode->rb_right != NULL)
			rbnode = rbnode->rb_right;
		return (struct hbmem_rb_node *)rbnode;
	}

	/* No left-hand children. Go up till we find an ancestor which
	   is a right-hand child of its parent */
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	while (((parent = hbmem_rb_parent(rbnode)) != NULL) && (rbnode == parent->rb_left))
		rbnode = parent;

	return parent;
}

void hbmem_rb_replace_node(struct hbmem_rb_node *victim, struct hbmem_rb_node *new,
		     hbmem_tree_root_t *root)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	struct hbmem_rb_node *parent = hbmem_rb_parent(victim);

	/* Set the surrounding nodes to point to the replacement */
	if (parent != NULL) {
		if (victim == parent->rb_left)
			parent->rb_left = new;
		else
			parent->rb_right = new;
	} else {
		root->hbmem_rb_node = new;
	}
	if (victim->rb_left != NULL)
		hbmem_rb_set_parent(victim->rb_left, new);
	if (victim->rb_right != NULL)
		hbmem_rb_set_parent(victim->rb_right, new);

	/* Copy the pointers/colour from the victim to the replacement */
	*new = *victim;
}
/* PRQA S 3108,3673,4542,1841,3120,5209,0306,4532,1821,1831,2890,3219,3469,3469,3344,3326 -- */
/* PRQA S 0624,2755,4115,4558,1338,4116,3397,2004,2001,2752,3310,1503,4446,1505,0311,0914,4811 -- */