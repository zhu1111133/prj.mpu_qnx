//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#ifndef HB_MEM_POOL_TREE_H
#define HB_MEM_POOL_TREE_H

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define AVL_NODE_KEY(_a, _b)        (((mem_page_key_t)(_a))<<32 | (_b))
#define AVL_NODE_KEY_TO_VALUE(_key)      ((_key)>>32)
#define AVL_HEIGHT(tree)       (((tree) == NULL) ? -1 : (tree)->height)
#define MAX(_a, _b)         ((_a) >= (_b) ? (_a) : (_b))

typedef uint64_t mem_page_key_t;			/**< the memory pool page key in rbtree.*/

/**
 * @struct mem_page_t
 * Define the descriptor of memory page.
 * @NO{S21E04C02I}
 */
typedef struct mem_page_t {
	int32_t page_no;		/**< the page number.*/
	int32_t used;			/**< the used page count.*/
	uint64_t paddr;			/**< the paddr of the page.*/
	int32_t alloc_page_cnt;	/**< the alloc page number.*/
	int32_t first_page_no;	/**< the first page number.*/
} mem_page_t;

/**
 * @struct mem_avl_tree_node_t
 * Define the descriptor of memory pool rbtree node.
 * @NO{S21E04C02I}
 */
typedef struct mem_avl_tree_node_t {
	int32_t height;						/**< the height of the rbtree.*/
	mem_page_key_t key;					/**< the key of the node.*/
	mem_page_t * page;					/**< the page @mem_page_t.*/
	struct mem_avl_tree_node_t * left;	/**< the left node.*/
	struct mem_avl_tree_node_t * right;	/**< the right node.*/
} mem_avl_tree_node_t;

mem_avl_tree_node_t * avl_tree_insert(mem_avl_tree_node_t * tree, mem_page_key_t key, mem_page_t * page);
mem_avl_tree_node_t * avl_tree_remove_approx_value(mem_avl_tree_node_t * tree,
								mem_avl_tree_node_t ** found, mem_page_key_t key);
void avl_tree_free(mem_avl_tree_node_t * tree);
mem_avl_tree_node_t * avl_tree_remove(mem_avl_tree_node_t * tree, mem_avl_tree_node_t** found_node,
								mem_page_key_t key);


#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* HB_MEM_POOL_TREE_H */