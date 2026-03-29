//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "mem_log.h"
#include "mem_pool_tree.h"

#define TAG "[MEM_POOL_TREE]"

typedef enum {
	AVL_ROT_LEFT,
	AVL_ROT_RIGHT
} avl_tree_rotation_dir_t;

static inline void avl_tree_destroy(mem_avl_tree_node_t * tree)
{
	if (tree == NULL) {
		return;
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(tree);/* PRQA S 2721,5118 */
}

static mem_avl_tree_node_t * avl_tree_create(mem_page_key_t key, mem_page_t * page)
{
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	mem_avl_tree_node_t * node = (mem_avl_tree_node_t*)malloc(sizeof(mem_avl_tree_node_t));/* PRQA S 2707,5118 */

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate avl tree node.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}
	node->key = key;
	node->page = page;
	node->height = 0;
	node->left = NULL;
	node->right = NULL;

	return node;
}

static int32_t avl_tree_get_balance_factor(mem_avl_tree_node_t * tree)
{
	int32_t factor = 0;

	if (tree != NULL) {
		factor = AVL_HEIGHT(tree->right) - AVL_HEIGHT(tree->left);
	} else {
		// silent log
		//MEMLOG(ERR, "%s <%s:%d> Tree should not be NULL.\n", TAG, __FUNCTION__, __LINE__);
	}

	return factor;
}

/*
* Left Rotation
*
*      A                      B
*       \                    / \
*        B         =>       A   C
*       /  \                 \
*      D    C                 D
*
*/
static mem_avl_tree_node_t* avl_tree_left_rotate(mem_avl_tree_node_t * tree)
{
	mem_avl_tree_node_t * rchild;
	mem_avl_tree_node_t * lchild;

	if (tree == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL tree.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	rchild = tree->right;
	if (rchild == NULL) {
		return tree;
	}

	lchild = rchild->left;
	rchild->left = tree;
	tree->right = lchild;

	tree->height   = MAX(AVL_HEIGHT(tree->left), AVL_HEIGHT(tree->right)) + 1;
	rchild->height = MAX(AVL_HEIGHT(rchild->left), AVL_HEIGHT(rchild->right)) + 1;

	return rchild;
}

/*
* Reft Rotation
*
*         A                  B
*       \                  /  \
*      B         =>       D    A
*    /  \                     /
*   D    C                   C
*
*/
static mem_avl_tree_node_t * avl_tree_right_rotate(mem_avl_tree_node_t* tree)
{
	mem_avl_tree_node_t * rchild;
	mem_avl_tree_node_t * lchild;

	if (tree == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL tree.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	lchild = tree->left;
	if (lchild == NULL) {
		return NULL;
	}

	rchild = lchild->right;
	lchild->right = tree;
	tree->left = rchild;

	tree->height   = MAX(AVL_HEIGHT(tree->left), AVL_HEIGHT(tree->right)) + 1;
	lchild->height = MAX(AVL_HEIGHT(lchild->left), AVL_HEIGHT(lchild->right)) + 1;

	return lchild;
}

static mem_avl_tree_node_t * avl_tree_balance(mem_avl_tree_node_t * tree)
{
	int32_t bfactor = 0, child_bfactor; /* balancing factor */

	bfactor = avl_tree_get_balance_factor(tree);

	if (bfactor >= 2) {
		child_bfactor = avl_tree_get_balance_factor(tree->right);
		if (child_bfactor == 1 || child_bfactor == 0) {
			tree = avl_tree_left_rotate(tree);
		} else if (child_bfactor == -1) {
			tree->right = avl_tree_right_rotate(tree->right);
			tree        = avl_tree_left_rotate(tree);
		} else {
			MEMLOG(ERR, "%s <%s:%d> Invalid balancing factor: %d.\n",
				TAG, __FUNCTION__, __LINE__, child_bfactor);
			return NULL;
		}
	} else if (bfactor <= -2) {
		child_bfactor = avl_tree_get_balance_factor(tree->left);
		if (child_bfactor == -1 || child_bfactor == 0) {
			tree = avl_tree_right_rotate(tree);
		} else if (child_bfactor == 1) {
			tree->left = avl_tree_left_rotate(tree->left);
			tree       = avl_tree_right_rotate(tree);
		} else {
			MEMLOG(ERR, "%s <%s:%d> Invalid balancing factor: %d.\n",
				TAG, __FUNCTION__, __LINE__, child_bfactor);
			return NULL;
		}
	} else {
		//do nothing
		;
	}

	return tree;
}
static mem_avl_tree_node_t * avl_tree_unlink_end_node(mem_avl_tree_node_t * tree,
								avl_tree_rotation_dir_t rot_dir, mem_avl_tree_node_t ** found_node)
{
	*found_node = NULL;

	if (tree == NULL) {
		return NULL;
	}

	if (rot_dir == AVL_ROT_LEFT) {
		if (tree->left == NULL) {
			*found_node = tree;
			return NULL;
		}
	} else {
		if (tree->right == NULL) {
			*found_node = tree;
			return NULL;
		}
	}

	if (rot_dir == AVL_ROT_LEFT) {
		tree->left = avl_tree_unlink_end_node(tree->left, AVL_ROT_LEFT, found_node);/* PRQA S 3670 */
		if (tree->left == NULL) {
			tree->left = (*found_node)->right;
			(*found_node)->left  = NULL;
			(*found_node)->right = NULL;
		}
	} else {
		tree->right = avl_tree_unlink_end_node(tree->right, AVL_ROT_RIGHT, found_node);/* PRQA S 3670 */
		if (tree->right == NULL) {
			tree->right = (*found_node)->left;
			(*found_node)->left  = NULL;
			(*found_node)->right = NULL;
		}
	}

	tree->height = MAX(AVL_HEIGHT(tree->left), AVL_HEIGHT(tree->right)) + 1;

	return avl_tree_balance(tree);
}

mem_avl_tree_node_t * avl_tree_insert(mem_avl_tree_node_t * tree, mem_page_key_t key, mem_page_t * page)
{
	if (tree == NULL) {
		tree = avl_tree_create(key, page);
		if (tree == NULL) {
			return NULL;
		}
	} else {
		if (key >= tree->key) {
			tree->right = avl_tree_insert(tree->right, key, page);/* PRQA S 3670 */
			if (tree->right == NULL) {
				return NULL;
			}
		} else {
			tree->left  = avl_tree_insert(tree->left, key, page);/* PRQA S 3670 */
			if (tree->left == NULL) {
				return NULL;
			}
		}
	}

	tree = avl_tree_balance(tree);
	if (tree == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do avl tree balance.\n",
			TAG, __FUNCTION__, __LINE__);
		return tree;
	}

	tree->height = MAX(AVL_HEIGHT(tree->left), AVL_HEIGHT(tree->right)) + 1;

	return tree;
}

static mem_avl_tree_node_t * avl_tree_do_unlink(mem_avl_tree_node_t * tree)
{
	mem_avl_tree_node_t * node;
	mem_avl_tree_node_t * end_node;

	node = avl_tree_unlink_end_node(tree->right, AVL_ROT_LEFT, &end_node);
	if (node != NULL) {
		tree->right = node;
	} else {
		node = avl_tree_unlink_end_node(tree->left, AVL_ROT_RIGHT, &end_node);
		if (node != NULL) {
			tree->left = node;
		}
	}

	if (node == NULL) {
		node = (tree->right != NULL) ? tree->right : tree->left;
		end_node = node;
	}

	if (end_node != NULL) {
		end_node->left  = (tree->left != end_node) ? tree->left : end_node->left;
		end_node->right = (tree->right != end_node) ? tree->right : end_node->right;
		end_node->height = MAX(AVL_HEIGHT(end_node->left), AVL_HEIGHT(end_node->right)) + 1;
	}

	tree = end_node;

	return tree;
}

mem_avl_tree_node_t * avl_tree_remove(mem_avl_tree_node_t * tree, mem_avl_tree_node_t** found_node,
								mem_page_key_t key)
{
	*found_node = NULL;

	if (tree == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL tree.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	if (key == tree->key) {
		*found_node = tree;
		tree = avl_tree_do_unlink(tree);
	} else if (key > tree->key) {
		tree->right = avl_tree_remove(tree->right, found_node, key);/* PRQA S 3670 */
	} else {
		tree->left  = avl_tree_remove(tree->left, found_node, key);/* PRQA S 3670 */
	}

	if (tree != NULL) {
		tree->height = MAX(AVL_HEIGHT(tree->left), AVL_HEIGHT(tree->right)) + 1;
	}

	tree = avl_tree_balance(tree);

	return tree;
}

void avl_tree_free(mem_avl_tree_node_t * tree)
{
	if (tree == NULL) {
		return;
	}
	if ((tree->left == NULL) && (tree->right == NULL)) {
		avl_tree_destroy(tree);
		return;
	}

	avl_tree_free(tree->left);/* PRQA S 3670 */
	tree->left = NULL;
	avl_tree_free(tree->right);/* PRQA S 3670 */
	tree->right = NULL;
	avl_tree_destroy(tree);
}

mem_avl_tree_node_t * avl_tree_remove_approx_value(mem_avl_tree_node_t * tree,
								mem_avl_tree_node_t ** found, mem_page_key_t key)
{
	*found = NULL;

	if (tree == NULL) {
		// silent log
		//MEMLOG(ERR, "%s <%s:%d> Invalid NULL tree.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	if (key == tree->key) {
		*found = tree;
		tree = avl_tree_do_unlink(tree);
	} else if (key > tree->key) {
		tree->right = avl_tree_remove_approx_value(tree->right, found, key);/* PRQA S 3670 */
	} else {
		tree->left  = avl_tree_remove_approx_value(tree->left, found, key);/* PRQA S 3670 */
		if (*found == NULL) {
			*found = tree;
			tree = avl_tree_do_unlink(tree);
		}
	}
	if (tree != NULL) {
		tree->height = MAX(AVL_HEIGHT(tree->left), AVL_HEIGHT(tree->right)) + 1;
	}
	tree = avl_tree_balance(tree);

	return tree;
}