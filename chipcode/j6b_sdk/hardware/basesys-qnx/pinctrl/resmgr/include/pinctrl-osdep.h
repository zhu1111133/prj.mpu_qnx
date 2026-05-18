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
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern const char *of_prop_next_string(struct property *prop, const char *cur);
#define GENMASK(h, l) \
	(((~0UL) - (1UL << (l)) + 1) & (~0UL >> (BITS_PER_LONG - 1 - (h))))

#define of_property_for_each_string(np, propname, prop, s)	\
	for (prop = of_find_property(np, propname, NULL),	\
		s = of_prop_next_string(prop, NULL);		\
		s;						\
		s = of_prop_next_string(prop, s))

#define READ_ONCE(var) (*((volatile __typeof__(var) *)(&(var))))


#define RADIX_TREE_MAP_SHIFT 4U
#define RADIX_TREE_MAP_SIZE (1U << RADIX_TREE_MAP_SHIFT)
#define RADIX_TREE_MAX_HEIGHT (32U / RADIX_TREE_MAP_SHIFT)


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

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static void inline *radix_tree_lookup(struct radix_tree_root *root, unsigned int index) {
    struct radix_tree_node *node = root->rnode;
    unsigned int type_shift = RADIX_TREE_MAP_SHIFT * (RADIX_TREE_MAX_HEIGHT - 1U);
    int shift = (int)type_shift;

    while (node != NULL && shift >= 0) {
        unsigned int type_offset = (index >> (unsigned int)shift) & (RADIX_TREE_MAP_SIZE - 1U);
        int offset = (int)type_offset;
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
        //coverity[cert_str31_c_violation:SUPPRESS]
        node = node->slots[offset];
        shift -= (int)RADIX_TREE_MAP_SHIFT;
    }

    return node;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static int inline radix_tree_insert(struct radix_tree_root *root, unsigned int index, void *item) {
    struct radix_tree_node **nodep = &root->rnode;
    struct radix_tree_node *node;
    unsigned int type_shift = RADIX_TREE_MAP_SHIFT * (RADIX_TREE_MAX_HEIGHT - 1U);
    int shift = (int)type_shift;

    while (shift >= 0) {
        if (*nodep == NULL) {
            //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
            //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
            *nodep = malloc(sizeof(struct radix_tree_node));
            if (*nodep == NULL)
                return -ENOMEM;
            for (unsigned int i = 0; i < RADIX_TREE_MAP_SIZE; i++)
                (*nodep)->slots[i] = NULL;
        }

        node = *nodep;
        unsigned int type_offset = (index >> (unsigned int)shift) & (RADIX_TREE_MAP_SIZE - 1U);
        int offset = (int)type_offset;

        if (shift == 0) {
        //coverity[cert_str31_c_violation:SUPPRESS]
        if (node->slots[offset] != NULL)
                return -EEXIST;
        //coverity[cert_str31_c_violation:SUPPRESS]
            node->slots[offset] = item;
            return 0;
        }

        nodep = (struct radix_tree_node **)&node->slots[offset];
        shift -= (int)RADIX_TREE_MAP_SHIFT;
    }

    return -EINVAL;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static void inline *radix_tree_delete(struct radix_tree_root *root, unsigned int index) {
    struct radix_tree_node *node = root->rnode;
    struct radix_tree_node *parent = NULL;
    unsigned int type_shift = RADIX_TREE_MAP_SHIFT * (RADIX_TREE_MAX_HEIGHT - 1U);
    int shift = (int)type_shift;
    int parent_offset = 0;
    void *result = NULL;

    while (node != NULL && shift > 0) {
        unsigned int type_offset = (index >> (unsigned int)shift) & (RADIX_TREE_MAP_SIZE - 1U);
        int offset = (int)type_offset;

        parent = node;
        parent_offset = offset;

        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
        //coverity[cert_str31_c_violation:SUPPRESS]
        node = node->slots[offset];
        shift -= (int)RADIX_TREE_MAP_SHIFT;
    }

    if (node == NULL) {
        return NULL;
    }

	//coverity[cert_str31_c_violation:SUPPRESS]
    unsigned int type_offset = index & (RADIX_TREE_MAP_SIZE - 1U);
    int offset = (int)type_offset;
    //coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
    result = node->slots[offset];

    if (result != NULL) {

        //coverity[cert_str31_c_violation:SUPPRESS]
        node->slots[offset] = NULL;

        unsigned int type_tree = RADIX_TREE_MAP_SHIFT * (RADIX_TREE_MAX_HEIGHT - 1U);
        while (parent != NULL && shift < (int)type_tree) {
            unsigned int i;
            for (i = 0; i < RADIX_TREE_MAP_SIZE; i++) {
                if (node->slots[i] != NULL) break;
            }

            if (i == RADIX_TREE_MAP_SIZE) {
                //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
                free(node);
                //coverity[cert_str31_c_violation:SUPPRESS]
                parent->slots[parent_offset] = NULL;

                node = parent;
                shift += (int)RADIX_TREE_MAP_SHIFT;
                unsigned int type_parent = (index >> (unsigned int)shift) & (RADIX_TREE_MAP_SIZE - 1U);
                parent_offset = (int)type_parent;
                parent = shift > 0 ? root->rnode : NULL;
            } else {
                break;
            }
        }
    }

    return result;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static void inline radix_tree_iter_init(struct radix_tree_iter *iter, unsigned int start) {
    iter->index = start;
    iter->offset = 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static void inline *radix_tree_next_slot(struct radix_tree_root *root, struct radix_tree_iter *iter) {
    struct radix_tree_node *node = root->rnode;
    unsigned int type_shift = RADIX_TREE_MAP_SHIFT * (RADIX_TREE_MAX_HEIGHT - 1U);
    int shift = (int)type_shift;

    while (node != NULL && shift > 0) {
        unsigned int t_offset = (iter->index >> (unsigned int)shift) & (RADIX_TREE_MAP_SIZE - 1U);
        int offset = (int)t_offset;
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
        //coverity[cert_str31_c_violation:SUPPRESS]
        node = node->slots[offset];
        shift -= (int)RADIX_TREE_MAP_SHIFT;
    }

    unsigned int map_size = RADIX_TREE_MAP_SIZE;
    if (node == NULL || iter->offset >= (int)map_size) {
        return NULL;
    }

	//coverity[cert_str31_c_violation:SUPPRESS]
    while (iter->offset < (int)map_size && node->slots[iter->offset] == NULL) {
        iter->offset++;
    }

	//coverity[cert_str31_c_violation:SUPPRESS]
    return iter->offset < (int)map_size ? node->slots[iter->offset++] : NULL;
}

#define radix_tree_for_each_slot(slot, root, iter, start) \
    for (radix_tree_iter_init(iter, start);               \
         (slot = radix_tree_next_slot(root, iter));       \
         ((struct radix_tree_iter *)iter)->index++)

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static int inline match_string(const char * const *array, int n, const char *string)
{
    int i;

    for (i = 0; i < n; i++) {
        if (strcmp(array[i], string) == 0)
            return i;
    }
    return -EINVAL;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static void inline *kmemdup(const void *src, size_t len) {

    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    void *dest = malloc(len);
    if (dest == NULL) {
        errno = ENOMEM;
        return NULL;
    }

    memcpy(dest, src, len);
    return dest;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static bool inline device_match_of_node(struct device *dev, const void *np)
{
	return dev->of_node == np;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static void inline *
devm_platform_get_and_ioremap_resource(struct platform_device *pdev,
				unsigned int index, struct resource **res)
{
	struct resource *r;

	r = platform_get_resource(pdev, IORESOURCE_MEM, index);
	if (res != NULL)
		*res = r;
	return devm_ioremap_resource(&pdev->dev, r);
}

static inline bool of_property_read_bool(const struct device_node *np,
					 const char *propname)
{
	struct property *prop = of_find_property(np, propname, NULL);

	return (prop != NULL) ? true : false;
}
static inline bool of_node_is_root(const struct device_node *node)
{
	return (node != NULL) && (node->parent == NULL);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static inline char* strstrip(char* str) {
    if (str == NULL) return str;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    while (isspace((unsigned char)*str)) str++;

    if (*str == (char)0)
        return str;

    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    char* end = str + strlen(str) - 1;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    while (end > str && isspace((unsigned char)*end)) end--;

    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    *(end + 1) = '\0';

    return str;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static inline char* skip_spaces(const char* str)
{
    if (str == NULL) return NULL;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    while (*str && isspace((unsigned char)*str)) {
        str++;
    }

    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    return (char*)str;
}

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
char* kasprintf(const char* format, ...);

int pinctrl_cdev_create(void);
#endif
