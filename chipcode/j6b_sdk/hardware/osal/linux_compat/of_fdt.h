/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file of_fdt.h
 *
 * @NO{S17E09C01I}
 * @ASIL{B}
 */

#ifndef _OSAL_LINUX_COMPAT_OF_FDT_H
#define _OSAL_LINUX_COMPAT_OF_FDT_H

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "types.h"
#include "device.h"
#include "unaligned.h"
/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/

#define IORESOURCE_DISABLED	0x10000000
#define IORESOURCE_TYPE_BITS	0x00001f00	/* Resource type */
#define IORESOURCE_IO		0x00000100	/* PCI/ISA I/O ports */
#define IORESOURCE_MEM		0x00000200
#define IORESOURCE_REG		0x00000300	/* Register offsets */
#define IORESOURCE_IRQ		0x00000400
#define IORESOURCE_DMA		0x00000800
#define IORESOURCE_BUS		0x00001000
#define IORESOURCE_MEM_64	0x00100000
#define IORESOURCE_PREFETCH	0x00002000	/* No side effects */

#define of_property_for_each_u32(np, propname, prop, p, u)	\
	for (prop = of_find_property(np, propname, NULL),	\
		p = of_prop_next_u32(prop, NULL, &u);		\
		p;						\
		p = of_prop_next_u32(prop, p, &u))

#define for_each_available_child_of_node(parent, child) \
	for ((child) = of_get_next_available_child(parent, NULL); (child) != NULL; \
	     (child) = of_get_next_available_child(parent, child))

#define MAX_PHANDLE_ARGS 16

#define EPROBE_DEFER	517	/* Driver requests probe retry */

#if 0
#define bswap_16(x) ((__u16)(				\
	(((__u16)(x) & (__u16)0x00ffU) << 8) |			\
	(((__u16)(x) & (__u16)0xff00U) >> 8)))

#define bswap_32(x) ((u32)(              \
    (((u32)(x) & (u32)0x000000FFUL) << 24) |    \
    (((u32)(x) & (u32)0x0000FF00UL) <<  8) |    \
    (((u32)(x) & (u32)0x00FF0000UL) >>  8) |    \
    (((u32)(x) & (u32)0xFF000000UL) >> 24)))

#define bswap_64(x) ((u64)( \
	(u64)(((u64)(x) & (u64)0x00000000000000ffULL) << 56) | \
	(u64)(((u64)(x) & (u64)0x000000000000ff00ULL) << 40) | \
	(u64)(((u64)(x) & (u64)0x0000000000ff0000ULL) << 24) | \
	(u64)(((u64)(x) & (u64)0x00000000ff000000ULL) <<  8) | \
	(u64)(((u64)(x) & (u64)0x000000ff00000000ULL) >>  8) | \
	(u64)(((u64)(x) & (u64)0x0000ff0000000000ULL) >> 24) | \
	(u64)(((u64)(x) & (u64)0x00ff000000000000ULL) >> 40) | \
	(u64)(((u64)(x) & (u64)0xff00000000000000ULL) >> 56) ))

#define __swab16(x) bswap_16(x)
#define __swab32(x) bswap_32(x)
#define __swab64(x) bswap_64(x)
#define cpu_to_be32(x) (__swab32((x)))
#define be32_to_cpu(val) bswap_32(val)
#endif

#define be64_to_cpup __be64_to_cpup

/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct of_phandle_args {
	struct device_node *np;
	int args_count;
	uint32_t args[MAX_PHANDLE_ARGS];
};

struct of_device_id {
	char	name[32];
	char	type[32];
	char	compatible[128];
	const void *data;
};

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
struct device_node *of_find_node_opts_by_path(const char *path, const char **opts);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
struct device_node *of_find_node_by_name(struct device_node *from,
	const char *name);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
struct device_node *of_find_node_by_index(struct device_node *from, int index);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
struct property *of_find_property(const struct device_node *np,
				const char *name,
				int *lenp);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
struct device_node *of_find_compatible_node(struct device_node *from,
	const char *type, const char *compatible);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
const __be32 *of_prop_next_u32(struct property *prop, const __be32 *cur,
				u32 *pu);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_address_to_resource(struct device_node *dev, int index,
			   struct resource *r);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_device_is_compatible(const struct device_node *device,
		const char *compat);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_alias_get_id(struct device_node *np, const char *stem);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_read_u32(const struct device_node *np,
			       const char *propname,
			       u32 *out_value);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_read_u32_array(const struct device_node *np,
				const char *propname,
				u32 *out_values, size_t sz);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_read_u64_index(const struct device_node *np,
				       const char *propname,
				       u32 index, u64 *out_value);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_read_variable_u64_array(const struct device_node *np,
			       const char *propname, u64 *out_values,
			       size_t sz_min, size_t sz_max);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_read_u64_array(const struct device_node *np,
					     const char *propname,
					     u64 *out_values, size_t sz);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int of_property_read_u32_index(const struct device_node *np,
						const char *propname,
						u32 index, u32 *out_value);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_read_variable_u16_array(const struct device_node *np,
					const char *propname, u16 *out_values,
					size_t sz_min, size_t sz_max);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_read_variable_u32_array(const struct device_node *np,
			       const char *propname, u32 *out_values,
			       size_t sz_min, size_t sz_max);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_read_variable_u8_array(const struct device_node *np,
					const char *propname, u8 *out_values,
					size_t sz_min, size_t sz_max);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_read_string_array(const struct device_node *np,
				const char *propname, const char **out_strs,
				size_t sz);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_read_string(const struct device_node *np, const char *propname,
				const char **out_string);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_match_string(const struct device_node *np,
				const char *propname, const char *string);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_count_strings(const struct device_node *np,
				const char *propname);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_read_u64(const struct device_node *np, const char *propname,
			 u64 *out_value);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
struct resource *platform_get_resource(struct platform_device *dev,
				unsigned int type, unsigned int num);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
struct resource *platform_get_resource_byname(struct platform_device *dev,
				unsigned int type,
				const char *name);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int platform_get_irq(struct platform_device *dev, unsigned int num);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
struct platform_device *qnx_drv_register_device(const char *match_name,
			const char *compatible, int (*probe)(struct platform_device *pdev));
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
struct platform_device *qnx_drv_register_device_sysfs(const char *match_name,
				const char *compatible, int (*probe)(struct platform_device *pdev), char* path);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int qnx_drv_release_device(struct platform_device *pdev);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int __of_parse_phandle_with_args(const struct device_node *np,
				 const char *list_name,
				 const char *cells_name,
				 int cell_count, int index,
				 struct of_phandle_args *out_args);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
void *of_iomap(struct device_node *np, int index);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
unsigned int irq_of_parse_and_map(struct device_node *dev, int index);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_count_elems_of_size(const struct device_node *np,
				const char *propname, int elem_size);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_read_string_helper(const struct device_node *np,
				   const char *propname, const char **out_strs,
				   size_t sz, int skip);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
const struct of_device_id *of_match_device(const struct of_device_id *matches,
					   const struct device *dev);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
struct device_node *of_get_next_available_child(const struct device_node *node,
	struct device_node *prev);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
struct property *of_find_property(const struct device_node *np,
				  const char *name,
				  int *lenp);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
struct device_node *of_get_parent(const struct device_node *node);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
struct device_node *of_get_next_parent(struct device_node *node);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
struct device_node *of_find_node_by_phandle(phandle handle);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
const void *of_get_property(const struct device_node *np, const char *name, int *lenp);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
bool of_device_is_available(const struct device_node *device);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_parse_phandle_with_args(const struct device_node *np,
					     const char *list_name,
					     const char *cells_name,
					     int index,
					     struct of_phandle_args *out_args);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_property_read_u32_index(const struct device_node *np,
				       const char *propname,
				       u32 index, u32 *out_value);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_n_addr_cells(struct device_node *np);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_n_size_cells(struct device_node *np);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
const char *of_get_cmdline(void);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
bool of_have_populated_dt(void);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
bool of_node_name_eq(const struct device_node *np, const char *name);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int libfdt_init_once(void);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int of_irq_get(struct device_node *dev, int index);

static inline __u16 __swab16p(const __u16 *p)
{
	return __swab16(*p);
}

static inline __u32 __swab32p(const __u32 *p)
{
	return __swab32(*p);
}

static inline __u64 __swab64p(const __u64 *p)
{
	return __swab64(*p);
}

static inline __u16 be16_to_cpup(const __be16 *p)
{
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	return __swab16p((__u16 *)p);
}

static inline __u32 be32_to_cpup(const __be32 *p)
{
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	return __swab32p((__u32 *)p);
}

static inline __u64 __be64_to_cpup(const __be64 *p)
{
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	return __swab64p((__u64 *)p);
}

static inline struct device_node *of_node_get(struct device_node *node)
{
	// if (node)
	// 	kobject_get(&node->kobj);
	return node;
}

static inline void of_node_put(struct device_node *node)
{
	// if (node)
	// 	kobject_put(&node->kobj);
}

static inline const char *of_node_full_name(const struct device_node *np)
{
	return (np != NULL) ? np->full_name : "<no-node>";
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_17_2_violation:SUPPRESS], ## violation reason SYSSW_V_17.2_01
//coverity[HIS_CYCLE:SUPPRESS],  ## violation reason SYSSW_V_CYCLE_01
static inline struct device_node *of_find_node_by_path(const char *path)
{
	return of_find_node_opts_by_path(path, NULL);
}

static inline int of_property_read_u8_array(const struct device_node *np,
					    const char *propname,
					    u8 *out_values, size_t sz)
{
	int ret = of_property_read_variable_u8_array(np, propname, out_values,
						     sz, 0);
	if (ret >= 0)
		return 0;
	else
		return ret;
}

static inline int of_property_read_u8(const struct device_node *np,
				       const char *propname,
				       u8 *out_value)
{
	return of_property_read_u8_array(np, propname, out_value, 1);
}

static inline int of_property_read_u16_array(const struct device_node *np,
					     const char *propname,
					     u16 *out_values, size_t sz)
{
	int ret = of_property_read_variable_u16_array(np, propname, out_values,
						      sz, 0);
	if (ret >= 0)
		return 0;
	else
		return ret;
}

static inline int of_property_read_u16(const struct device_node *np,
				       const char *propname,
				       u16 *out_value)
{
	return of_property_read_u16_array(np, propname, out_value, 1);
}

static inline int of_property_read_s32(const struct device_node *np,
				       const char *propname,
				       s32 *out_value)
{
	return of_property_read_u32(np, propname, (u32*) out_value);
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static inline struct device_node *of_parse_phandle(const struct device_node *np,
						   const char *phandle_name,
						   int index)
{
	struct of_phandle_args args;

	if (__of_parse_phandle_with_args(np, phandle_name, NULL, 0,
					 index, &args))
		return NULL;

	return args.np;
}

static inline int of_property_count_u32_elems(const struct device_node *np,
				const char *propname)
{
	return of_property_count_elems_of_size(np, propname, (int)sizeof(u32));
}

static inline int of_property_read_string_index(const struct device_node *np,
						const char *propname,
						int index, const char **output)
{
	int rc = of_property_read_string_helper(np, propname, output, 1, index);
	return rc < 0 ? rc : 0;
}

static inline int of_driver_match_device(struct device *dev,
					 const struct device_driver *drv)
{
	return (of_match_device(drv->of_match_table, dev) != NULL) ? 1 : 0;
}

static inline struct device_node *dev_of_node(struct device *dev)
{
	if (dev == NULL)
		return NULL;
	return dev->of_node;
}

static inline int of_get_available_child_count(const struct device_node *np)
{
	struct device_node *child;
	int num = 0;

	for_each_available_child_of_node(np, child)
		num++;

	return num;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
void __iomem *devm_ioremap_resource(struct device *dev, const struct resource *res);


#endif /* _OSAL_LINUX_COMPAT_OF_FDT_H */
