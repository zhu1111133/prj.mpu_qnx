//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#ifndef LINUX_RBTREE_H
#define LINUX_RBTREE_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#if defined(container_of)
	#undef container_of
#endif
#define container_of(ptr, type, member) ({			\
	const __typeof__( ((type *)0)->member ) *__mptr = (ptr);	\
	(type *)((char *)__mptr - offsetof(type,member));})

#if defined(offsetof)
	#undef offsetof
#endif
#define offsetof(TYPE, MEMBER) ((size_t) &((TYPE *)0)->MEMBER)

#define	HBMEM_RB_RED		0
#define	HBMEM_RB_BLACK		1

/* The alignment might seem pointless, but allegedly CRIS needs it */
struct hbmem_rb_node
{
	unsigned long  rb_parent_color;
	struct hbmem_rb_node *rb_right;
	struct hbmem_rb_node *rb_left;
} __attribute__((aligned(sizeof(long))));

typedef struct hbmem_tree_root_t {
	struct hbmem_rb_node *hbmem_rb_node;
} hbmem_tree_root_t;

#define hbmem_rb_parent(r)   ((struct hbmem_rb_node *)((r)->rb_parent_color & ~3UL))
#define hbmem_rb_color(r)   ((r)->rb_parent_color & 1UL)
#define hbmem_rb_is_red(r)   (0UL == hbmem_rb_color(r))
#define hbmem_rb_is_black(r) (0UL != hbmem_rb_color(r))
#define hbmem_rb_set_red(r)  do { (r)->rb_parent_color &= ~1UL; } while (0)
#define hbmem_rb_set_black(r)  do { (r)->rb_parent_color |= 1UL; } while (0)

#define HBMEM_RB_ROOT	(struct hbmem_tree_root_t) { NULL, }
#define	hbmem_rb_entry(ptr, type, member) container_of(ptr, type, member)

#define RB_EMPTY_ROOT(rbroot)	((rbroot)->hbmem_rb_node == NULL)
#define RB_EMPTY_NODE(rbnode)	(hbmem_rb_parent(rbnode) == rbnode)
#define RB_CLEAR_NODE(rbnode)	(hbmem_rb_set_parent(rbnode, rbnode))

void hbmem_rb_insert_color(struct hbmem_rb_node *, struct hbmem_tree_root_t *);
void hbmem_rb_erase(struct hbmem_rb_node *, struct hbmem_tree_root_t *);

typedef void (*hbmem_rb_augment_f)(struct hbmem_rb_node *rbnode, void *data);

void hbmem_rb_augment_insert(struct hbmem_rb_node *rbnode,
			      hbmem_rb_augment_f func, void *data);
struct hbmem_rb_node *hbmem_rb_augment_erase_begin(struct hbmem_rb_node *rbnode);
void hbmem_rb_augment_erase_end(struct hbmem_rb_node *rbnode,
				 hbmem_rb_augment_f func, void *data);

/* Find logical next and previous nodes in a tree */
struct hbmem_rb_node *hbmem_rb_next(const struct hbmem_rb_node *);
struct hbmem_rb_node *hbmem_rb_prev(const struct hbmem_rb_node *);
struct hbmem_rb_node *hbmem_rb_first(const struct hbmem_tree_root_t *);
struct hbmem_rb_node *hbmem_rb_last(const struct hbmem_tree_root_t *);

/* Fast replacement of a single node without remove/rebalance/add/rebalance */
void hbmem_rb_replace_node(struct hbmem_rb_node *victim, struct hbmem_rb_node *new,
				struct hbmem_tree_root_t *root);

static inline void hbmem_rb_link_node(struct hbmem_rb_node * rbnode, struct hbmem_rb_node * parent,
					struct hbmem_rb_node ** rb_link)
{
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	rbnode->rb_parent_color = (unsigned long)parent;
	rbnode->rb_left = rbnode->rb_right = NULL;

	*rb_link = rbnode;
}

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* LINUX_RBTREE_H */
