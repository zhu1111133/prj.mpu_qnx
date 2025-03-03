#ifndef __PINCTRL_OSDEP_H
#define __PINCTRL_OSDEP_H

#include "osal.h"
#include "of_fdt.h"
#include <stdio.h>
#include <stdlib.h>

#define GFP_KERNEL	OSAL_KMALLOC_KERNEL
#define ENOTSUPP	ENOTSUP

#define EXPORT_SYMBOL_GPL(a)

// #define BITS_PER_LONG 64
/*
 * Create a contiguous bitmask starting at bit position @l and ending at
 * position @h. For example
 * GENMASK_ULL(39, 21) gives us the 64bit vector 0x000000ffffe00000.
 */
extern const char *of_prop_next_string(struct property *prop, const char *cur);
#define GENMASK(h, l) \
	(((~0UL) - (1UL << (l)) + 1) & (~0UL >> (BITS_PER_LONG - 1 - (h))))

#define WARN_ON(condition) ({					\
	int __ret_warn_on = !!(condition);			\
	if (__ret_warn_on)				\
		osal_pr_warn("assertion failed at %s:%d\n",	\
				__FILE__, __LINE__);		\
	__ret_warn_on; \
})


#define of_property_for_each_string(np, propname, prop, s)	\
	for (prop = of_find_property(np, propname, NULL),	\
		s = of_prop_next_string(prop, NULL);		\
		s;						\
		s = of_prop_next_string(prop, s))

#define READ_ONCE(var) (*((volatile typeof(var) *)(&(var))))


#define RADIX_TREE_MAP_SHIFT 4
#define RADIX_TREE_MAP_SIZE (1 << RADIX_TREE_MAP_SHIFT)
#define RADIX_TREE_MAX_HEIGHT (32 / RADIX_TREE_MAP_SHIFT)


struct radix_tree_node {
    void *slots[RADIX_TREE_MAP_SIZE];
};

struct radix_tree_root {
    struct radix_tree_node *rnode;
};

struct radix_tree_iter {
    unsigned int index;
    int offset;
};

#define INIT_RADIX_TREE(root) ((root)->rnode = NULL)

void inline *radix_tree_lookup(struct radix_tree_root *root, unsigned int index) {
    struct radix_tree_node *node = root->rnode;
    int shift = RADIX_TREE_MAP_SHIFT * (RADIX_TREE_MAX_HEIGHT - 1);

    while (node && shift >= 0) {
        int offset = (index >> shift) & (RADIX_TREE_MAP_SIZE - 1);
        node = node->slots[offset];
        shift -= RADIX_TREE_MAP_SHIFT;
    }

    return node;
}

int inline radix_tree_insert(struct radix_tree_root *root, unsigned int index, void *item) {
    struct radix_tree_node **nodep = &root->rnode;
    struct radix_tree_node *node;
    int shift = RADIX_TREE_MAP_SHIFT * (RADIX_TREE_MAX_HEIGHT - 1);

    while (shift >= 0) {
        if (*nodep == NULL) {
            *nodep = malloc(sizeof(struct radix_tree_node));
            if (*nodep == NULL)
                return -ENOMEM;
            for (int i = 0; i < RADIX_TREE_MAP_SIZE; i++)
                (*nodep)->slots[i] = NULL;
        }

        node = *nodep;
        int offset = (index >> shift) & (RADIX_TREE_MAP_SIZE - 1);

        if (shift == 0) {
            if (node->slots[offset] != NULL)
                return -EEXIST;
            node->slots[offset] = item;
            return 0;
        }

        nodep = (struct radix_tree_node **)&node->slots[offset];
        shift -= RADIX_TREE_MAP_SHIFT;
    }

    return -EINVAL;
}

void inline *radix_tree_delete(struct radix_tree_root *root, unsigned int index) {
    struct radix_tree_node *node = root->rnode;
    struct radix_tree_node *parent = NULL;
    int shift = RADIX_TREE_MAP_SHIFT * (RADIX_TREE_MAX_HEIGHT - 1);
    int parent_offset = 0;
    void *result = NULL;


    while (node && shift > 0) {
        int offset = (index >> shift) & (RADIX_TREE_MAP_SIZE - 1);


        parent = node;
        parent_offset = offset;

        node = node->slots[offset];
        shift -= RADIX_TREE_MAP_SHIFT;
    }

    if (!node) {
        return NULL;
    }


    int offset = index & (RADIX_TREE_MAP_SIZE - 1);
    result = node->slots[offset];

    if (result) {

        node->slots[offset] = NULL;


        while (parent && shift < RADIX_TREE_MAP_SHIFT * (RADIX_TREE_MAX_HEIGHT - 1)) {
            int i;
            for (i = 0; i < RADIX_TREE_MAP_SIZE; i++) {
                if (node->slots[i] != NULL) break;
            }

            if (i == RADIX_TREE_MAP_SIZE) {
                free(node);
                parent->slots[parent_offset] = NULL;

                node = parent;
                shift += RADIX_TREE_MAP_SHIFT;
                parent_offset = (index >> shift) & (RADIX_TREE_MAP_SIZE - 1);
                parent = shift > 0 ? root->rnode : NULL;
            } else {
                break;
            }
        }
    }

    return result;
}

void inline radix_tree_iter_init(struct radix_tree_iter *iter, unsigned int start) {
    iter->index = start;
    iter->offset = 0;
}

void inline *radix_tree_next_slot(struct radix_tree_root *root, struct radix_tree_iter *iter) {
    struct radix_tree_node *node = root->rnode;
    int shift = RADIX_TREE_MAP_SHIFT * (RADIX_TREE_MAX_HEIGHT - 1);

    while (node && shift > 0) {
        int offset = (iter->index >> shift) & (RADIX_TREE_MAP_SIZE - 1);
        node = node->slots[offset];
        shift -= RADIX_TREE_MAP_SHIFT;
    }

    if (!node || iter->offset >= RADIX_TREE_MAP_SIZE) {
        return NULL;
    }

    while (iter->offset < RADIX_TREE_MAP_SIZE && !node->slots[iter->offset]) {
        iter->offset++;
    }

    return iter->offset < RADIX_TREE_MAP_SIZE ? node->slots[iter->offset++] : NULL;
}

#define radix_tree_for_each_slot(slot, root, iter, start) \
    for (radix_tree_iter_init(iter, start);               \
         (slot = radix_tree_next_slot(root, iter));       \
         ((struct radix_tree_iter *)iter)->index++)

int inline match_string(const char * const *array, int n, const char *string)
{
    int i;

    for (i = 0; i < n; i++) {
        if (!strcmp(array[i], string))
            return i;
    }
    return -EINVAL;
}

void inline *kmemdup(const void *src, size_t len) {

    void *dest = malloc(len);
    if (!dest) {
        errno = ENOMEM;
        return NULL;
    }

    memcpy(dest, src, len);
    return dest;
}

int inline device_match_of_node(struct device *dev, const void *np)
{
	return dev->of_node == np;
}


void inline *
devm_platform_get_and_ioremap_resource(struct platform_device *pdev,
				unsigned int index, struct resource **res)
{
	struct resource *r;

	r = platform_get_resource(pdev, IORESOURCE_MEM, index);
	if (res)
		*res = r;
	return devm_ioremap_resource(&pdev->dev, r);
}

static inline bool of_property_read_bool(const struct device_node *np,
					 const char *propname)
{
	struct property *prop = of_find_property(np, propname, NULL);

	return prop ? true : false;
}
static inline bool of_node_is_root(const struct device_node *node)
{
	return node && (node->parent == NULL);
}

inline char* strstrip(char* str) {
    if (str == NULL) return str;

    while (isspace((unsigned char)*str)) str++;

    if (*str == 0)
        return str;

    char* end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    *(end + 1) = '\0';

    return str;
}

inline char* skip_spaces(const char* str)
{
    if (str == NULL) return NULL;

    while (*str && isspace((unsigned char)*str)) {
        str++;
    }

    return (char*)str;
}

char* kasprintf(const char* format, ...);

int pinctrl_cdev_create(void);
#endif