//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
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
	__typeof__( ((type *)0)->member ) *__mptr = (ptr);		\
	(type *)((char *)__mptr - offsetof(type,member));})

#if defined(offsetof)
	#undef offsetof
#endif
#define offsetof(TYPE, MEMBER) ((size_t) &((TYPE *)0)->MEMBER)

#define	VDSP_RB_RED			0
#define	VDSP_RB_BLACK			1

/* The alignment might seem pointless, but allegedly CRIS needs it */
struct vdsp_rb_node
{
	unsigned long  rb_parent_color;
	struct vdsp_rb_node *rb_right;
	struct vdsp_rb_node *rb_left;
} __attribute__((aligned(sizeof(long))));

typedef struct vdsp_rb_tree_root_t {
	struct vdsp_rb_node *vdsp_rb_root_node;
} vdsp_rb_tree_root_t;

#define vdsp_rb_parent(r)   ((struct vdsp_rb_node *)((r)->rb_parent_color & ~3UL))
#define vdsp_rb_color(r)   ((r)->rb_parent_color & 1UL)
#define vdsp_rb_is_red(r)   (0UL == vdsp_rb_color(r))
#define vdsp_rb_is_black(r) (0UL != vdsp_rb_color(r))
#define vdsp_rb_set_red(r)  do { (r)->rb_parent_color &= ~1UL; } while (0)
#define vdsp_rb_set_black(r)  do { (r)->rb_parent_color |= 1UL; } while (0)

#define VDSP_RB_ROOT	(struct vdsp_rb_tree_root_t) { NULL, }
#define	vdsp_rb_entry(ptr, type, member) container_of(ptr, type, member)

#define RB_EMPTY_ROOT(rbroot)	((rbroot)->vdsp_rb_root_node == NULL)
#define RB_EMPTY_NODE(rbnode)	(vdsp_rb_parent(rbnode) == rbnode)
#define RB_CLEAR_NODE(rbnode)	(vdsp_rb_set_parent(rbnode, rbnode))

void vdsp_rb_insert_color(struct vdsp_rb_node *, struct vdsp_rb_tree_root_t *);
void vdsp_rb_erase(struct vdsp_rb_node *, struct vdsp_rb_tree_root_t *);

typedef void (*vdsp_rb_augment_f)(struct vdsp_rb_node *rbnode, void *data);

void vdsp_rb_augment_insert(struct vdsp_rb_node *rbnode,
			      vdsp_rb_augment_f func, void *data);
struct vdsp_rb_node *vdsp_rb_augment_erase_begin(struct vdsp_rb_node *rbnode);
void vdsp_rb_augment_erase_end(struct vdsp_rb_node *rbnode,
				 vdsp_rb_augment_f func, void *data);

/* Find logical next and previous nodes in a tree */
struct vdsp_rb_node *vdsp_rb_next(const struct vdsp_rb_node *);
struct vdsp_rb_node *vdsp_rb_prev(const struct vdsp_rb_node *);
struct vdsp_rb_node *vdsp_rb_first(const struct vdsp_rb_tree_root_t *);
struct vdsp_rb_node *vdsp_rb_last(const struct vdsp_rb_tree_root_t *);

/* Fast replacement of a single node without remove/rebalance/add/rebalance */
void vdsp_rb_replace_node(struct vdsp_rb_node *victim, struct vdsp_rb_node *new,
				struct vdsp_rb_tree_root_t *root);

static inline void vdsp_rb_link_node(struct vdsp_rb_node * rbnode, struct vdsp_rb_node * parent,
					struct vdsp_rb_node ** rb_link)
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
