/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file of_fdt.c
 *
 * @NO{S17E09C01U}
 * @ASIL{B}
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <sys/ioctl.h>
#include <dirent.h>
#include <stdint.h>
#include <fcntl.h>
#include <getopt.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <sys/procfs.h>

#include <osal.h>

#include <of_fdt.h>
#include "of_fdt_int.h"
#include "osal_alloc.h"
#include "osal_atomic.h"
#include "osal_debug.h"

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/

#define TYPED_MEMORY_NAME_FDT "fdt"

#define fdt32_to_cpu(x) be32_to_cpu(x)
#define cpu_to_fdt32(x) cpu_to_be32(x)
#define fdt64_to_cpu(x) be64_to_cpu(x)
#define cpu_to_fdt64(x) cpu_to_be64(x)

#define of_for_each_phandle(it, err, np, ln, cn, cc)			\
	for (of_phandle_iterator_init((it), (np), (ln), (cn), (cc)),	\
	     err = of_phandle_iterator_next(it);			\
	     err == 0;							\
	     err = of_phandle_iterator_next(it))

#define OF_PHANDLE_CACHE_BITS	7
#define OF_PHANDLE_CACHE_SZ	BIT(OF_PHANDLE_CACHE_BITS)

#define OF_DETACHED		2 /* detached from the device tree */

#define for_each_of_allnodes_from(from, dn) \
	for (dn = __of_find_all_nodes(from); dn != NULL; dn = __of_find_all_nodes(dn))
#define for_each_of_allnodes(dn) for_each_of_allnodes_from(NULL, dn)

#define PCI_BASE_ADDRESS_0	0x10	/* 32 bits */

#define OF_BAD_ADDR	((u64)-1)

#define PLATFORM_DEVID_NONE	(-1)

#define OF_ROOT_NODE_SIZE_CELLS_DEFAULT 1
#define OF_ROOT_NODE_ADDR_CELLS_DEFAULT 1

#define OF_MAX_ADDR_CELLS	4
#define OF_CHECK_ADDR_COUNT(na)	((na) > 0 && (na) <= OF_MAX_ADDR_CELLS)
#define OF_CHECK_COUNTS(na, ns)	(OF_CHECK_ADDR_COUNT(na) && (ns) > 0)

/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/

enum devm_ioremap_type {
	DEVM_IOREMAP = 0,
};

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/* Callbacks for bus specific translators */
struct of_bus {
	const char	*name;
	const char	*addresses;
	int		(*match)(struct device_node *parent);
	void		(*count_cells)(struct device_node *child,
				       int *addrc, int *sizec);
	u64		(*map)(__be32 *addr, const __be32 *range,
				int na, int ns, int pna);
	int		(*translate)(__be32 *addr, u64 offset, int na);
	bool	has_flags;
	unsigned int	(*get_flags)(const __be32 *addr);
};

/******************************************************************************/
/*-------------------------- Function Prototypes -----------------------------*/
/******************************************************************************/

static inline u64 of_read_number(const __be32 *cell, int size);

/******************************************************************************/
/*---------------------------- Global variables  -----------------------------*/
/******************************************************************************/
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
osal_list_head_t aliases_lookup;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
osal_spinlock_t devtree_lock;
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
osal_mutex_t of_mutex;

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
struct device_node *of_root;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
struct device_node *of_chosen;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
struct device_node *of_aliases;

extern void *initial_boot_params;

static struct device_node *phandle_cache[OF_PHANDLE_CACHE_SZ];

/******************************************************************************/
/*---------------------------- Local variables  ------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------- Global Function -------------------------------*/
/******************************************************************************/



//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int of_bus_n_addr_cells(struct device_node *np)
{
	u32 cells;

	for (; np != NULL; np = np->parent)
		if ((of_property_read_u32(np, "#address-cells", &cells) == 0))
			return (int)cells;

	/* No #address-cells property for the root node */
	return OF_ROOT_NODE_ADDR_CELLS_DEFAULT;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_n_addr_cells(struct device_node *np)
{
	if (np->parent != NULL)
		np = np->parent;

	return of_bus_n_addr_cells(np);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int of_bus_n_size_cells(struct device_node *np)
{
	u32 cells;

	for (; np != NULL; np = np->parent)
		if ((of_property_read_u32(np, "#size-cells", &cells)) == 0)
			return (int)cells;

	/* No #size-cells property for the root node */
	return OF_ROOT_NODE_SIZE_CELLS_DEFAULT;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_n_size_cells(struct device_node *np)
{
	if (np->parent != NULL)
		np = np->parent;

	return of_bus_n_size_cells(np);
}

/*
 * Default translator (generic bus)
 */

static void of_bus_default_count_cells(struct device_node *dev,
				       int *addrc, int *sizec)
{
	if (addrc != NULL)
		*addrc = of_n_addr_cells(dev);
	if (sizec != NULL)
		*sizec = of_n_size_cells(dev);
}

static u64 of_bus_default_map(__be32 *addr, const __be32 *range,
		int na, int ns, int pna)
{
	u64 cp, s, da;

	cp = of_read_number(range, na);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	s  = of_read_number(range + na + pna, ns);
	da = of_read_number(addr, na);

	fdt_dbg("default map, cp=%lx, s=%lx, da=%lx\n", cp, s, da);

	if (da < cp || da >= (cp + s))
		return OF_BAD_ADDR;
	return da - cp;
}

static int of_bus_default_translate(__be32 *addr, u64 offset, int na)
{
	u64 a = of_read_number(addr, na);
	memset(addr, 0, (size_t)na * 4UL);
	a += offset;
	if (na > 1)
		addr[na - 2] = cpu_to_be32(a >> 32);
	addr[na - 1] = cpu_to_be32(a & 0xffffffffu);

	return 0;
}

static unsigned int of_bus_default_get_flags(const __be32 *addr)
{
	return IORESOURCE_MEM;
}

static unsigned int of_bus_pci_get_flags(const __be32 *addr)
{
	unsigned int flags = 0;
	u32 w = be32_to_cpup(addr);

	// if (!IS_ENABLED(CONFIG_PCI))
	// 	return 0;

	//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
	switch((w >> 24) & (uint32_t)0x03) {
	case 0x01:
		flags |= (uint32_t)IORESOURCE_IO;
		break;
	case 0x02: /* 32 bits */
		flags |= (uint32_t)IORESOURCE_MEM;
		break;

	case 0x03: /* 64 bits */
		flags |= (uint32_t)IORESOURCE_MEM | (uint32_t)IORESOURCE_MEM_64;
		break;
	}
	if (w & (uint32_t)0x40000000)
		flags |= (uint32_t)IORESOURCE_PREFETCH;
	return flags;
}

/*
 * PCI bus specific translator
 */

static bool of_node_is_pcie(struct device_node *np)
{
	bool is_pcie = of_node_name_eq(np, "pcie");

	if (is_pcie)
		osal_pr_warn("%pOF: Missing device_type\n", np);

	return is_pcie;
}

static inline const char *of_node_get_device_type(const struct device_node *np)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	return of_get_property(np, "device_type", NULL);
}

static inline bool of_node_is_type(const struct device_node *np, const char *type)
{
	const char *match = of_node_get_device_type(np);

	return (np != NULL) && (match != NULL) && (type != NULL) && (strcmp(match, type) == 0);
}

static int of_bus_pci_match(struct device_node *np)
{
	/*
 	 * "pciex" is PCI Express
	 * "vci" is for the /chaos bridge on 1st-gen PCI powermacs
	 * "ht" is hypertransport
	 *
	 * If none of the device_type match, and that the node name is
	 * "pcie", accept the device as PCI (with a warning).
	 */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	return  of_node_is_type(np, "pci") || of_node_is_type(np, "pciex") ||
		of_node_is_type(np, "vci") || of_node_is_type(np, "ht") ||
		of_node_is_pcie(np);
}

static void of_bus_pci_count_cells(struct device_node *np,
				   int *addrc, int *sizec)
{
	if (addrc != NULL)
		*addrc = 3;
	if (sizec != NULL)
		*sizec = 2;
}

static u64 of_bus_pci_map(__be32 *addr, const __be32 *range, int na, int ns,
		int pna)
{
	u64 cp, s, da;
	unsigned int af, rf;

	af = of_bus_pci_get_flags(addr);
	rf = of_bus_pci_get_flags(range);

	/* Check address type match */
	if ((af ^ rf) & ((uint32_t)IORESOURCE_MEM | (uint32_t)IORESOURCE_IO))
		return OF_BAD_ADDR;

	/* Read address values, skipping high cell */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	cp = of_read_number(range + 1, na - 1);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	s  = of_read_number(range + na + pna, ns);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	da = of_read_number(addr + 1, na - 1);

	fdt_dbg("PCI map, cp=%lx, s=%lx, da=%lx\n", cp, s, da);

	if (da < cp || da >= (cp + s))
		return OF_BAD_ADDR;
	return da - cp;
}

static int of_bus_pci_translate(__be32 *addr, u64 offset, int na)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	return of_bus_default_translate(addr + 1, offset, na - 1);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct of_bus of_busses[] = {
	/* PCI */
	{
		.name = "pci",
		.addresses = "assigned-addresses",
		.match = of_bus_pci_match,
		.count_cells = of_bus_pci_count_cells,
		.map = of_bus_pci_map,
		.translate = of_bus_pci_translate,
		.has_flags = true,
		.get_flags = of_bus_pci_get_flags,
	},
	/* Default */
	{
		.name = "default",
		.addresses = "reg",
		.match = NULL,
		.count_cells = of_bus_default_count_cells,
		.map = of_bus_default_map,
		.translate = of_bus_default_translate,
		.get_flags = of_bus_default_get_flags,
	},
};

static struct of_bus *of_match_bus(struct device_node *np)
{
	int i;

	for (i = 0; i < (int)ARRAY_SIZE(of_busses); i++)
		if ((of_busses[i].match == NULL) || (of_busses[i].match(np) != 0))
			return &of_busses[i];
	// BUG();
	osal_pr_err("######## of_match_bus error! !!!!!\n");
	return NULL;
}

static u32 of_phandle_cache_hash(phandle handle)
{
	return hash_32(handle, OF_PHANDLE_CACHE_BITS);
}


struct device_node *of_get_parent(const struct device_node *node)
{
	struct device_node *np;
	unsigned long flags;

	if (node == NULL)
		return NULL;

	osal_spin_lock_irqsave(&devtree_lock, &flags);
	np = of_node_get(node->parent);
	osal_spin_unlock_irqrestore(&devtree_lock, &flags);
	return np;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
struct device_node *of_get_next_parent(struct device_node *node)
{
	struct device_node *parent;
	unsigned long flags;

	if (node == NULL)
		return NULL;

	osal_spin_lock_irqsave(&devtree_lock, &flags);
	parent = of_node_get(node->parent);
	of_node_put(node);
	osal_spin_unlock_irqrestore(&devtree_lock, &flags);
	return parent;
}

static struct property *__of_find_property(const struct device_node *np,
					   const char *name, int *lenp)
{
	struct property *pp;

	if (np == NULL)
		return NULL;

	for (pp = np->properties; pp != NULL; pp = pp->next) {
		if (of_prop_cmp(pp->name, name) == 0) {
			if (lenp != NULL)
				*lenp = pp->length;
			break;
		}
	}

	return pp;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
const void *__of_get_property(const struct device_node *np,
			      const char *name, int *lenp)
{
	struct property *pp = __of_find_property(np, name, lenp);

	return (pp != NULL) ? pp->value : NULL;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static bool __of_device_is_available(const struct device_node *device)
{
	const char *status;
	int statlen;

	if (device == NULL)
		return false;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	status = __of_get_property(device, "status", &statlen);
	if (status == NULL)
		return true;

	if (statlen > 0) {
		if ((strcmp(status, "okay") == 0) || (strcmp(status, "ok") == 0))
			return true;
	}

	return false;
}

/**
 *  of_device_is_available - check if a device is available for use
 *
 *  @device: Node to check for availability
 *
 *  Return: True if the status property is absent or set to "okay" or "ok",
 *  false otherwise
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
bool of_device_is_available(const struct device_node *device)
{
	unsigned long flags;
	bool res;

	osal_spin_lock_irqsave(&devtree_lock, &flags);
	res = __of_device_is_available(device);
	osal_spin_unlock_irqrestore(&devtree_lock, &flags);
	return res;

}

struct property *of_find_property(const struct device_node *np,
				  const char *name,
				  int *lenp)
{
	struct property *pp;
	unsigned long flags;

	osal_spin_lock_irqsave(&devtree_lock, &flags);
	pp = __of_find_property(np, name, lenp);
	osal_spin_unlock_irqrestore(&devtree_lock, &flags);

	return pp;
}

const void *of_get_property(const struct device_node *np, const char *name,
			    int *lenp)
{
	struct property *pp = of_find_property(np, name, lenp);

	return (pp != NULL) ? pp->value : NULL;
}

static void *of_find_property_value_of_size(const struct device_node *np,
			const char *propname, u32 min, u32 max, size_t *len)
{
	struct property *prop = of_find_property(np, propname, NULL);

	if (prop == NULL)
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);
	if (prop->value == NULL)
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-ENODATA);
	if (prop->length < (int)min)
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EOVERFLOW);
	if ((max != 0U) && prop->length > (int)max)
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EOVERFLOW);

	if (len != NULL)
		*len = (size_t)(prop->length);

	return prop->value;
}

int of_property_read_u32_index(const struct device_node *np,
				       const char *propname,
				       u32 index, u32 *out_value)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const u32 *val = of_find_property_value_of_size(np, propname,
					(uint32_t)(((size_t)index + 1UL) * sizeof(*out_value)),
					0,
					NULL);

	if (IS_ERR(val))
		return (int)PTR_ERR(val);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	*out_value = be32_to_cpup(((__be32 *)val) + index);
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_property_match_string(const struct device_node *np, const char *propname,
			     const char *string)
{
	const struct property *prop = of_find_property(np, propname, NULL);
	size_t l;
	int i;
	const char *p, *end;

	if (prop == NULL)
		return -EINVAL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	if (prop->value == NULL)
		return -ENODATA;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	p = prop->value;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	end = p + prop->length;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	for (i = 0; p < end; i++, p += l) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		l = strnlen(p, end - p) + 1UL;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		if (p + l > end)
			return -EILSEQ;
		osal_pr_debug("comparing %s with %s\n", string, p);
		if (strcmp(string, p) == 0)
			return i; /* Found it; return index */
	}
	return -ENODATA;
}

int of_property_read_variable_u16_array(const struct device_node *np,
					const char *propname, u16 *out_values,
					size_t sz_min, size_t sz_max)
{
	size_t sz = 0UL, count = 0UL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const __be16 *val = of_find_property_value_of_size(np, propname,
						(uint32_t)(sz_min * sizeof(*out_values)),
						(uint32_t)(sz_max * sizeof(*out_values)),
						&sz);

	if (IS_ERR(val))
		return (int)PTR_ERR(val);

	if (sz_max == 0U)
		sz = sz_min;
	else
		sz /= sizeof(*out_values);

	count = sz;
	while (count--)
		*out_values++ = be16_to_cpup(val++);

	return (int)sz;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_property_read_variable_u32_array(const struct device_node *np,
			       const char *propname, u32 *out_values,
			       size_t sz_min, size_t sz_max)
{
	size_t sz = 0UL, count = 0UL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const __be32 *val = of_find_property_value_of_size(np, propname,
						(uint32_t)(sz_min * sizeof(*out_values)),
						(uint32_t)(sz_max * sizeof(*out_values)),
						&sz);

	if (IS_ERR(val))
		return (int)PTR_ERR(val);

	if (sz_max == 0U)
		sz = sz_min;
	else
		sz /= sizeof(*out_values);

	count = sz;
	while (count--)
		*out_values++ = be32_to_cpup(val++);

	return (int)sz;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_property_read_u32_array(const struct device_node *np,
					     const char *propname,
					     u32 *out_values, size_t sz)
{
	int ret = of_property_read_variable_u32_array(np, propname, out_values,
						      sz, 0);
	if (ret >= 0)
		return 0;
	else
		return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_property_read_u32(const struct device_node *np,
				       const char *propname,
				       u32 *out_value)
{
	return of_property_read_u32_array(np, propname, out_value, 1);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_property_read_u64(const struct device_node *np, const char *propname,
			 u64 *out_value)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const __be32 *val = of_find_property_value_of_size(np, propname,
						(uint32_t)sizeof(*out_value),
						0,
						NULL);

	if (IS_ERR(val))
		return (int)PTR_ERR(val);

	*out_value = of_read_number(val, 2);
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_property_read_u64_index(const struct device_node *np,
				       const char *propname,
				       u32 index, u64 *out_value)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const u64 *val = of_find_property_value_of_size(np, propname,
					(uint32_t)((uint32_t)(index + 1U) * sizeof(*out_value)),
					0, NULL);

	if (IS_ERR(val))
		return (int)PTR_ERR(val);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	*out_value = be64_to_cpup(((__be64 *)val) + index);
	return 0;
}

int of_property_read_string(const struct device_node *np, const char *propname,
				const char **out_string)
{
	const struct property *prop = of_find_property(np, propname, NULL);
	if (prop == NULL)
		return -EINVAL;
	if (prop->length == 0)
		return -ENODATA;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	if (strnlen(prop->value, (size_t)(prop->length)) >= (size_t)(prop->length))
		return -EILSEQ;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	*out_string = prop->value;
	return 0;
}

int of_property_read_string_helper(const struct device_node *np,
				   const char *propname, const char **out_strs,
				   size_t sz, int skip)
{
	const struct property *prop = of_find_property(np, propname, NULL);
	int l = 0, i = 0;
	const char *p, *end;

	if (prop == NULL)
		return -EINVAL;
	if (prop->value == NULL)
		return -ENODATA;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	p = prop->value;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	end = p + prop->length;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	for (i = 0; p < end && ( (out_strs == NULL) || i < skip + (int)sz); i++, p += l) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		l = (int)strnlen(p, end - p) + 1;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		if (p + l > end)
			return -EILSEQ;
		if ((out_strs != NULL) && i >= skip)
			*out_strs++ = p;
	}
	i -= skip;
	return i <= 0 ? -ENODATA : i;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int of_phandle_iterator_args(struct of_phandle_iterator *it,
			     uint32_t *args,
			     int size)
{
	int i, count;

	count = (int)(it->cur_count);

	if (WARN_ON(size < count))
		count = size;

	for (i = 0; i < count; i++)
		args[i] = be32_to_cpup(it->cur++);

	return count;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
struct device_node *__of_find_all_nodes(struct device_node *prev)
{
	struct device_node *np;
	if (prev == NULL) {
		np = of_root;
	} else if (prev->child != NULL) {
		np = prev->child;
	} else {
		/* Walk back up looking for a sibling, or the end of the structure */
		np = prev;
		while ((np->parent != NULL) && (np->sibling == NULL))
			np = np->parent;
		np = np->sibling; /* Might be null at the end of the tree */
	}
	return np;
}

struct device_node *of_get_next_available_child(const struct device_node *node,
	struct device_node *prev)
{
	struct device_node *next;
	unsigned long flags;

	if (node == NULL)
		return NULL;

	osal_spin_lock_irqsave(&devtree_lock, &flags);
	next = (prev != NULL) ? prev->sibling : node->child;
	for (; next != NULL; next = next->sibling) {
		if (!__of_device_is_available(next))
			continue;
		if (of_node_get(next) != NULL)
			break;
	}
	of_node_put(prev);
	osal_spin_unlock_irqrestore(&devtree_lock, &flags);
	return next;
}

struct device_node *of_find_node_by_phandle(phandle handle)
{
	struct device_node *np = NULL;
	unsigned long flags;
	u32 handle_hash;

	if (handle == 0U)
		return NULL;

	handle_hash = of_phandle_cache_hash(handle);

	osal_spin_lock_irqsave(&devtree_lock, &flags);

	if ((phandle_cache[handle_hash] != NULL)&&
	    handle == phandle_cache[handle_hash]->phandle)
		np = phandle_cache[handle_hash];

	if (np == NULL) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		for_each_of_allnodes(np)
			if (np->phandle == handle &&
			    (of_node_check_flag(np, OF_DETACHED) == 0)) {
				phandle_cache[handle_hash] = np;
				break;
			}
	}

	of_node_get(np);
	osal_spin_unlock_irqrestore(&devtree_lock, &flags);
	return np;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int of_phandle_iterator_next(struct of_phandle_iterator *it)
{
	uint32_t count = 0;

	if (it->node != NULL) {
		of_node_put(it->node);
		it->node = NULL;
	}

	if ((it->cur == NULL) || it->phandle_end >= it->list_end)
		return -ENOENT;

	it->cur = it->phandle_end;

	/* If phandle is 0, then it is an empty entry with no arguments. */
	it->p_handle = be32_to_cpup(it->cur++);

	if (it->p_handle) {

		/*
		 * Find the provider node and parse the #*-cells property to
		 * determine the argument length.
		 */
		it->node = of_find_node_by_phandle(it->p_handle);

		if (it->cells_name != NULL) {
			if ((it->node == NULL)) {
				osal_pr_err("%pOF: could not find phandle %d\n",
				       it->parent, it->p_handle);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err;
			}

			if (of_property_read_u32(it->node, it->cells_name,
						 &count)) {
				/*
				 * If both cell_count and cells_name is given,
				 * fall back to cell_count in absence
				 * of the cells_name property
				 */
				if (it->cell_count >= 0) {
					count = (uint32_t)(it->cell_count);
				} else {
					osal_pr_err("%pOF: could not get %s for %pOF\n",
					       it->parent,
					       it->cells_name,
					       it->node);
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
					goto err;
				}
			}
		} else {
			count = (uint32_t)(it->cell_count);
		}

		/*
		 * Make sure that the arguments actually fit in the remaining
		 * property data length
		 */
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		if (it->cur + count > it->list_end) {
			if (it->cells_name != NULL)
				osal_pr_err("%pOF: %s = %d found %td\n",
					it->parent, it->cells_name,
					count, it->list_end - it->cur);
			else
				osal_pr_err("%pOF: phandle %s needs %d, found %td\n",
					it->parent, of_node_full_name(it->node),
					count, it->list_end - it->cur);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	it->phandle_end = it->cur + count;
	it->cur_count = count;

	return 0;

err:
	if (it->node != NULL) {
		of_node_put(it->node);
		it->node = NULL;
	}

	return -EINVAL;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int of_phandle_iterator_init(struct of_phandle_iterator *it,
		const struct device_node *np,
		const char *list_name,
		const char *cells_name,
		int cell_count)
{
	const __be32 *list;
	int size;

	memset(it, 0, sizeof(*it));

	/*
	 * one of cell_count or cells_name must be provided to determine the
	 * argument length.
	 */
	if (cell_count < 0 && (cells_name == NULL))
		return -EINVAL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	list = of_get_property(np, list_name, &size);
	if (list == NULL)
		return -ENOENT;

	it->cells_name = cells_name;
	it->cell_count = cell_count;
	it->parent = np;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	it->list_end = list + (u32)size / (u32)sizeof(*list);
	it->phandle_end = list;
	it->cur = list;

	return 0;
}

int __of_parse_phandle_with_args(const struct device_node *np,
				 const char *list_name,
				 const char *cells_name,
				 int cell_count, int index,
				 struct of_phandle_args *out_args)
{
	struct of_phandle_iterator it;
	int rc, cur_index = 0;

	if (index < 0)
		return -EINVAL;

	/* Loop over the phandles until all the requested entry is found */
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	of_for_each_phandle(&it, rc, np, list_name, cells_name, cell_count) {
		/*
		 * All of the error cases bail out of the loop, so at
		 * this point, the parsing is successful. If the requested
		 * index matches, then fill the out_args structure and return,
		 * or return -ENOENT for an empty entry.
		 */
		rc = -ENOENT;
		if (cur_index == index) {
			if (it.p_handle == 0U)
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err;

			if (out_args != NULL) {
				int c;

				c = of_phandle_iterator_args(&it,
							     out_args->args,
							     MAX_PHANDLE_ARGS);
				out_args->np = it.node;
				out_args->args_count = c;
			} else {
				of_node_put(it.node);
			}

			/* Found it! return success */
			return 0;
		}

		cur_index++;
	}

	/*
	 * Unlock node before returning result; will be one of:
	 * -ENOENT : index is for empty phandle
	 * -EINVAL : parsing error on data
	 */

 err:
	of_node_put(it.node);
	return rc;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_parse_phandle_with_args(const struct device_node *np,
					     const char *list_name,
					     const char *cells_name,
					     int index,
					     struct of_phandle_args *out_args)
{
	int cell_count = -1;

	/* If cells_name is NULL we assume a cell count of 0 */
	if (cells_name == NULL)
		cell_count = 0;

	return __of_parse_phandle_with_args(np, list_name, cells_name,
					    cell_count, index, out_args);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int of_count_phandle_with_args(const struct device_node *np, const char *list_name,
                                const char *cells_name)
{
        struct of_phandle_iterator it;
        int rc, cur_index = 0;

        /*
         * If cells_name is NULL we assume a cell count of 0. This makes
         * counting the phandles trivial as each 32bit word in the list is a
         * phandle and no arguments are to consider. So we don't iterate through
         * the list but just use the length to determine the phandle count.
         */
        if (cells_name == NULL) {
                const __be32 *list;
                int size;

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
                list = of_get_property(np, list_name, &size);
                if (list == NULL)
                        return -ENOENT;

                return size / (int)sizeof(*list);
        }

        rc = of_phandle_iterator_init(&it, np, list_name, cells_name, -1);
        if (rc)
                return rc;

        while ((rc = of_phandle_iterator_next(&it)) == 0)
                cur_index += 1;

        if (rc != -ENOENT)
                return rc;

        return cur_index;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_property_count_strings(const struct device_node *np,
					    const char *propname)
{
	return of_property_read_string_helper(np, propname, NULL, 0, 0);
}

int of_property_count_elems_of_size(const struct device_node *np,
				const char *propname, int elem_size)
{
	struct property *prop = of_find_property(np, propname, NULL);

	if (prop == NULL)
		return -EINVAL;
	if (prop->value == NULL)
		return -ENODATA;

	if (prop->length % elem_size != 0) {
		osal_pr_err("size of %s in node %pOF is not a multiple of %d\n",
		       propname, np, elem_size);
		return -EINVAL;
	}

	return prop->length / elem_size;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_property_read_string_array(const struct device_node *np,
						const char *propname, const char **out_strs,
						size_t sz)
{
	return of_property_read_string_helper(np, propname, out_strs, sz, 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_alias_get_id(struct device_node *np, const char *stem)
{
	struct alias_prop *app;
	int id = -ENODEV;

	osal_mutex_lock(&of_mutex);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry(app, &aliases_lookup, link) {
		if (strcmp(app->stem, stem) != 0)
			continue;

		if (np == app->np) {
			id = app->id;
			break;
		}
	}
	osal_mutex_unlock(&of_mutex);

	return id;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
const __be32 *of_prop_next_u32(struct property *prop, const __be32 *cur,
			       u32 *pu)
{
	const void *curv = cur;

	if (prop == NULL)
		return NULL;

	if (cur == NULL) {
		curv = prop->value;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out_val;
	}

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	curv += sizeof(*cur);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	if (curv >= prop->value + prop->length)
		return NULL;

out_val:
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	*pu = be32_to_cpup(curv);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	return curv;
}

static void of_dump_addr(const char *s, const __be32 *addr, int na) { }

static int of_translate_one(struct device_node *parent, struct of_bus *bus,
			    struct of_bus *pbus, __be32 *addr,
			    int na, int ns, int pna, const char *rprop)
{
	const __be32 *ranges;
	int rlen;
	int rone;
	u64 offset = OF_BAD_ADDR;

	/*
	 * Normally, an absence of a "ranges" property means we are
	 * crossing a non-translatable boundary, and thus the addresses
	 * below the current cannot be converted to CPU physical ones.
	 * Unfortunately, while this is very clear in the spec, it's not
	 * what Apple understood, and they do have things like /uni-n or
	 * /ht nodes with no "ranges" property and a lot of perfectly
	 * useable mapped devices below them. Thus we treat the absence of
	 * "ranges" as equivalent to an empty "ranges" property which means
	 * a 1:1 translation at that level. It's up to the caller not to try
	 * to translate addresses that aren't supposed to be translated in
	 * the first place. --BenH.
	 *
	 * As far as we know, this damage only exists on Apple machines, so
	 * This code is only enabled on powerpc. --gcl
	 *
	 * This quirk also applies for 'dma-ranges' which frequently exist in
	 * child nodes without 'dma-ranges' in the parent nodes. --RobH
	 */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	ranges = of_get_property(parent, rprop, &rlen);
	if (ranges == NULL &&
	    (strcmp(rprop, "dma-ranges") != 0)) {
		fdt_dbg("no ranges; cannot translate\n");
		return 1;
	}
	if (ranges == NULL || rlen == 0) {
		offset = of_read_number(addr, na);
		memset(addr, 0, (size_t)pna * 4UL);
		fdt_dbg("empty ranges; 1:1 translation\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto finish;
	}

	fdt_dbg("walking ranges...\n");

	/* Now walk through the ranges */
	rlen /= 4;
	rone = na + pna + ns;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	for (; rlen >= rone; rlen -= rone, ranges += rone) {
		offset = bus->map(addr, ranges, na, ns, pna);
		if (offset != OF_BAD_ADDR)
			break;
	}
	if (offset == OF_BAD_ADDR) {
		fdt_dbg("not found !\n");
		return 1;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	memcpy(addr, ranges + na, 4UL * (size_t)pna);

 finish:
	of_dump_addr("parent translation for:", addr, pna);
	fdt_dbg("with offset: %lx\n", offset);

	/* Translate it into parent bus space */
	return pbus->translate(addr, offset, pna);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
bool of_node_name_eq(const struct device_node *np, const char *name)
{
	const char *node_name;
	size_t len;

	if (np == NULL)
		return false;

	node_name = kbasename(np->full_name);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	len = strchrnul(node_name, (int)'@') - node_name;

	// if (strncmp(np->full_name, name, strlen(np->full_name)) == 0) {
	// 	return true;
	// }

	return (strlen(name) == len) && (strncmp(node_name, name, len) == 0);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
struct device_node *of_find_node_by_name(struct device_node *from,
	const char *name)
{
	struct device_node *np;
	unsigned long flags;

	osal_spin_lock_irqsave(&devtree_lock, &flags);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for_each_of_allnodes_from(from, np) {
		fdt_dbg("np->fullname:%s, name:%s\n", np->full_name, name);
		if (of_node_name_eq(np, name) && (of_node_get(np) != NULL))
			break;
	}
	of_node_put(from);
	osal_spin_unlock_irqrestore(&devtree_lock, &flags);

	return np;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
struct device_node *of_find_node_by_index(struct device_node *from, int index)
{
	struct device_node *np;
	unsigned long flags;

	osal_spin_lock_irqsave(&devtree_lock, &flags);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for_each_of_allnodes_from(from, np) {
		fdt_info("np->fullname:%s, np->id:%d, index:%d\n", np->full_name, np->index, index);
		if (np->index == index && (of_node_get(np) != NULL))
			break;
	}
	of_node_put(from);
	osal_spin_unlock_irqrestore(&devtree_lock, &flags);

	return np;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
unsigned int irq_of_parse_and_map(struct device_node *dev, int index)
{
	struct of_phandle_args oirq;
	uint32_t irq = 0;

	if (of_irq_parse_one(dev, index, &oirq))
		return 0;

	if (3 != oirq.args_count) {
		osal_pr_err("irq item count error: %dn", oirq.args_count);
		return 0U;
	}

	irq = oirq.args[1]; // dts: interrupts = <0x1 0x5 0x4>;

	fdt_dbg("get irq id:%d\n", irq);

	irq += (uint32_t)GIC_SPI_IRQ_MIN;

	return irq;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
struct platform_device *platform_device_alloc(const char *name, int id)
{
	struct platform_device *pdev;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	pdev = osal_malloc(sizeof(*pdev));
	if (pdev != NULL) {
		memset(pdev, 0, sizeof(*pdev));
		pdev->id = (uint32_t)id;
	}

	return (pdev != NULL) ? pdev : NULL;
}

static inline u64 of_read_number(const __be32 *cell, int size)
{
	u64 r = 0;
	for (; size--; cell++)
		r = (r << 32) | be32_to_cpu(*cell);
	return r;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
const __be32 *__of_get_address(struct device_node *dev, int index, int bar_no,
			       u64 *size, unsigned int *flags)
{
	const __be32 *prop;
	int psize;
	struct device_node *parent;
	struct of_bus *bus;
	int onesize, i, na, ns;

	/* Get parent & match bus type */
	parent = of_get_parent(dev);
	if (parent == NULL)
		return NULL;
	bus = of_match_bus(parent);
	if ((strcmp(bus->name, "pci") != 0) && (bar_no >= 0)) {
		of_node_put(parent);
		return NULL;
	}
	bus->count_cells(dev, &na, &ns);
	of_node_put(parent);
	if (!OF_CHECK_ADDR_COUNT(na))
		return NULL;

	/* Get "reg" or "assigned-addresses" property */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	prop = of_get_property(dev, bus->addresses, &psize);
	if (prop == NULL)
		return NULL;
	psize /= 4;

	onesize = na + ns;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	for (i = 0; psize >= onesize; psize -= onesize, prop += onesize, i++) {
		u32 val = be32_to_cpu(prop[0]);
		/* PCI bus matches on BAR number instead of index */
		if (((bar_no >= 0) && ((val & 0xffU) == ((uint32_t)bar_no * 4U +(uint32_t)PCI_BASE_ADDRESS_0))) ||
		    ((index >= 0) && (i == index))) {
			if (size != NULL)
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				*size = of_read_number(prop + na, ns);
			if (flags != NULL)
				*flags = bus->get_flags(prop);
			return prop;
		}
	}
	return NULL;
}

static u64 __of_translate_address(struct device_node *dev,
				  struct device_node *(*get_parent)(const struct device_node *),
				  const __be32 *in_addr, const char *rprop,
				  struct device_node **host)
{
	struct device_node *parent = NULL;
	struct of_bus *bus, *pbus;
	__be32 addr[OF_MAX_ADDR_CELLS];
	int na, ns, pna, pns;
	u64 result = OF_BAD_ADDR;

	fdt_dbg("** translation for device %pOF **\n", dev);

	/* Increase refcount at current level */
	of_node_get(dev);

	*host = NULL;
	/* Get parent & match bus type */
	parent = get_parent(dev);
	if (parent == NULL)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto bail;
	bus = of_match_bus(parent);

	/* Count address cells & copy address locally */
	bus->count_cells(dev, &na, &ns);
	if (!OF_CHECK_COUNTS(na, ns)) {
		fdt_dbg("Bad cell count for %pOF\n", dev);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto bail;
	}
	memcpy(addr, in_addr, (size_t)na * 4UL);

	fdt_dbg("bus is %s (na=%d, ns=%d) on %pOF\n",
	    bus->name, na, ns, parent);
	of_dump_addr("translating address:", addr, na);

	/* Translate */
	for (;;) {
		// struct logic_pio_hwaddr *iorange;

		/* Switch to parent bus */
		of_node_put(dev);
		dev = parent;
		parent = get_parent(dev);

		/* If root, we have finished */
		if (parent == NULL) {
			fdt_dbg("reached root node\n");
			result = of_read_number(addr, na);
			break;
		}

		// /*
		//  * For indirectIO device which has no ranges property, get
		//  * the address from reg directly.
		//  */
		// iorange = find_io_range_by_fwnode(&dev->fwnode);
		// if (iorange && (iorange->flags != LOGIC_PIO_CPU_MMIO)) {
		// 	result = of_read_number(addr + 1, na - 1);
		// 	fdt_dbg("indirectIO matched(%pOF) 0x%lx\n",
		// 		 dev, result);
		// 	*host = of_node_get(dev);
		// 	break;
		// }

		/* Get new parent bus and counts */
		pbus = of_match_bus(parent);
		pbus->count_cells(dev, &pna, &pns);
		if (!OF_CHECK_COUNTS(pna, pns)) {
			osal_pr_err("Bad cell count for %pOF\n", dev);
			break;
		}

		fdt_dbg("parent bus is %s (na=%d, ns=%d) on %pOF\n",
		    pbus->name, pna, pns, parent);

		/* Apply bus translation */
		if (of_translate_one(dev, bus, pbus, addr, na, ns, pna, rprop))
			break;

		/* Complete the move up one level */
		na = pna;
		ns = pns;
		bus = pbus;

		of_dump_addr("one level translation:", addr, na);
	}
 bail:
	of_node_put(parent);
	of_node_put(dev);

	return result;
}


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
u64 of_translate_address(struct device_node *dev, const __be32 *in_addr)
{
	struct device_node *host;
	u64 ret;

	ret = __of_translate_address(dev, of_get_parent,
				     in_addr, "ranges", &host);
	if (host != NULL) {
		of_node_put(host);
		return OF_BAD_ADDR;
	}

	return ret;
}

static u64 of_translate_ioport(struct device_node *dev, const __be32 *in_addr,
			u64 size)
{
	u64 taddr;
	unsigned long port;
	struct device_node *host;

	osal_pr_err("#### TODO: not implement\n");

	taddr = __of_translate_address(dev, of_get_parent,
				       in_addr, "ranges", &host);
#if 0 // TODO 
	if (host) {
		/* host-specific port access */
		port = logic_pio_trans_hwaddr(&host->fwnode, taddr, size);
		of_node_put(host);
	} else {
		/* memory-mapped I/O range */
		port = pci_address_to_pio(taddr);
	}
#else
	port = taddr;
#endif

	if (port == (unsigned long)-1)
		return OF_BAD_ADDR;

	return port;
}

static int __of_address_to_resource(struct device_node *dev, int index, int bar_no,
		struct resource *r)
{
	u64 taddr;
	const __be32	*addrp;
	u64		size;
	unsigned int	flags;
	const char	*name = NULL;

	addrp = __of_get_address(dev, index, bar_no, &size, &flags);
	if (addrp == NULL)
		return -EINVAL;

	/* Get optional "reg-names" property to add a name to a resource */
	if (index >= 0)
		of_property_read_string_index(dev, "reg-names",	index, &name);

	if (flags & (uint32_t)IORESOURCE_MEM)
		taddr = of_translate_address(dev, addrp);
	else if (flags & (uint32_t)IORESOURCE_IO)
		taddr = of_translate_ioport(dev, addrp, size);
	else
		return -EINVAL;

	if (taddr == OF_BAD_ADDR)
		return -EINVAL;
	memset(r, 0, sizeof(struct resource));

	fdt_dbg("taddr:0x%lx, size:0x%lx\n", taddr, size);

	r->start = taddr;
	r->end = taddr + size - 1U;
	r->flags = flags;
	r->name = (name != NULL) ? name : dev->full_name;

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int of_address_to_resource(struct device_node *dev, int index,
			   struct resource *r)
{
	return __of_address_to_resource(dev, index, -1, r);
}


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
const char *of_prop_next_string(struct property *prop, const char *cur)
{
	const void *curv = cur;

	if (prop == NULL)
		return NULL;

	if (cur == NULL)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		return prop->value;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	curv += strlen(cur) + 1U;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	if (curv >= prop->value + prop->length)
		return NULL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	return curv;
}

static bool __of_node_is_type(const struct device_node *np, const char *type)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const char *match = __of_get_property(np, "device_type", NULL);

	return (np != NULL) && (match != NULL) && (type != NULL) && (strcmp(match, type) == 0);
}

/**
 * __of_device_is_compatible() - Check if the node matches given constraints
 * @device: pointer to node
 * @compat: required compatible string, NULL or "" for any match
 * @type: required device_type value, NULL or "" for any match
 * @name: required node name, NULL or "" for any match
 *
 * Checks if the given @compat, @type and @name strings match the
 * properties of the given @device. A constraints can be skipped by
 * passing NULL or an empty string as the constraint.
 *
 * Returns 0 for no match, and a positive integer on match. The return
 * value is a relative score with larger values indicating better
 * matches. The score is weighted for the most specific compatible value
 * to get the highest score. Matching type is next, followed by matching
 * name. Practically speaking, this results in the following priority
 * order for matches:
 *
 * 1. specific compatible && type && name
 * 2. specific compatible && type
 * 3. specific compatible && name
 * 4. specific compatible
 * 5. general compatible && type && name
 * 6. general compatible && type
 * 7. general compatible && name
 * 8. general compatible
 * 9. type && name
 * 10. type
 * 11. name
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int __of_device_is_compatible(const struct device_node *device,
				     const char *compat, const char *type, const char *name)
{
	struct property *prop;
	const char *cp;
	int index = 0, score = 0;
	uint32_t tmp = 0U;

	/* Compatible match has highest priority */
	if ((compat != NULL) && (compat[0] != (char)0)) {
		prop = __of_find_property(device, "compatible", NULL);
		for (cp = of_prop_next_string(prop, NULL); cp != NULL;
		     cp = of_prop_next_string(prop, cp), index++) {
			if (of_compat_cmp(cp, compat, strlen(compat)) == 0) {
				tmp = (uint32_t)index << 2U;
				score = INT_MAX/2 - (int)tmp;
				break;
			}
		}
		if (score == 0)
			return 0;
	}

	/* Matching type is better than matching name */
	if ((type != NULL) && (type[0] != (char)0)) {
		if (!__of_node_is_type(device, type))
			return 0;
		score += 2;
	}

	/* Matching name is a bit better than not */
	if ((name != NULL) && (name[0] != (char)0)) {
		if (!of_node_name_eq(device, name))
			return 0;
		score++;
	}

	return score;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
int of_device_is_compatible(const struct device_node *device,
		const char *compat)
{
	unsigned long flags;
	int res;

	osal_spin_lock_irqsave(&devtree_lock, &flags);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	res = __of_device_is_compatible(device, compat, NULL, NULL);
	osal_spin_unlock_irqrestore(&devtree_lock, &flags);
	return res;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
struct device_node *of_find_compatible_node(struct device_node *from,
	const char *type, const char *compatible)
{
	struct device_node *np;
	unsigned long flags;

	osal_spin_lock_irqsave(&devtree_lock, &flags);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for_each_of_allnodes_from(from, np)
		if ((__of_device_is_compatible(np, compatible, type, NULL) != 0) &&
		    (of_node_get(np) != NULL))
			break;
	of_node_put(from);
	osal_spin_unlock_irqrestore(&devtree_lock, &flags);
	return np;
}

int of_property_read_variable_u8_array(const struct device_node *np,
					const char *propname, u8 *out_values,
					size_t sz_min, size_t sz_max)
{
	size_t sz = 0UL, count = 0UL;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	const u8 *val = of_find_property_value_of_size(np, propname,
						(uint32_t)(sz_min * sizeof(*out_values)),
						(uint32_t)(sz_max * sizeof(*out_values)),
						&sz);

	if (IS_ERR(val))
		return (int)PTR_ERR(val);

	if (sz_max == 0U)
		sz = sz_min;
	else
		sz /= sizeof(*out_values);

	count = sz;
	while (count--)
		*out_values++ = *val++;

	return (int)sz;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void *of_iomap(struct device_node *np, int index)
{
	struct resource res;

	if (of_address_to_resource(np, index, &res))
		return NULL;

	fdt_dbg("%s: addr:0x%lx, size:0x%lx\n", np->full_name, res.start, resource_size(&res));
	return osal_iomap(res.start, resource_size(&res));
}

unsigned long resource_type(const struct resource *res)
{
	return res->flags & (unsigned long)IORESOURCE_TYPE_BITS;
}


static void __iomem *
__devm_ioremap_resource(struct device *dev, const struct resource *res,
			enum devm_ioremap_type type)
{
	resource_size_t size;
	void __iomem *dest_ptr;
	// char *pretty_name;

	BUG_ON(dev == NULL);

	if ((res == NULL) || resource_type(res) != (unsigned long)IORESOURCE_MEM) {
		osal_pr_err("invalid resource\n");
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);
	}

	// if (type == DEVM_IOREMAP && res->flags & IORESOURCE_MEM_NONPOSTED)
	// 	type = DEVM_IOREMAP_NP;

	size = resource_size(res);

	// if (res->name)
	// 	pretty_name = devm_kasprintf(dev, GFP_KERNEL, "%s %s",
	// 				     dev_name(dev), res->name);
	// else
	// 	pretty_name = devm_kstrdup(dev, dev_name(dev), GFP_KERNEL);
	// if (!pretty_name) {
	// 	dev_err(dev, "can't generate pretty name for resource %pR\n", res);
	// 	return IOMEM_ERR_PTR(-ENOMEM);
	// }

	// if (!devm_request_mem_region(dev, res->start, size, pretty_name)) {
	// 	dev_err(dev, "can't request region for resource %pR\n", res);
	// 	return IOMEM_ERR_PTR(-EBUSY);
	// }

	dest_ptr = osal_iomap(res->start, size);
	if (dest_ptr == NULL) {
		osal_pr_err("ioremap failed for resource %pR\n", res);
		// devm_release_mem_region(dev, res->start, size);
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		dest_ptr = ERR_PTR(-ENOMEM);
	}

	return dest_ptr;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void __iomem *devm_ioremap_resource(struct device *dev,
				    const struct resource *res)
{
	return __devm_ioremap_resource(dev, res, DEVM_IOREMAP);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void platform_device_put(struct platform_device *pdev)
{
	// if (!IS_ERR_OR_NULL(pdev))
	// 	put_device(&pdev->dev);
}

static const struct of_device_id *__of_match_node(const struct of_device_id *matches,
					   const struct device_node *node)
{
	const struct of_device_id *best_match = NULL;
	int score, best_score = 0;

	if (matches == NULL)
		return NULL;

	for (; (matches->name[0] != (char)0)|| (matches->type[0] != (char)0) || (matches->compatible[0] != (char)0); matches++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		score = __of_device_is_compatible(node, matches->compatible,
						  matches->type, matches->name);
		if (score > best_score) {
			best_match = matches;
			best_score = score;
		}
	}

	return best_match;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
const struct of_device_id *of_match_node(const struct of_device_id *matches,
					 const struct device_node *node)
{
	const struct of_device_id *match;
	unsigned long flags;

	osal_spin_lock_irqsave(&devtree_lock, &flags);
	match = __of_match_node(matches, node);
	osal_spin_unlock_irqrestore(&devtree_lock, &flags);
	return match;
}

const struct of_device_id *of_match_device(const struct of_device_id *matches,
					   const struct device *dev)
{
	if ((matches == NULL) || (dev->of_node == NULL))
		return NULL;
	return of_match_node(matches, dev->of_node);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
const char *of_get_cmdline(void)
{
	struct device_node *of_bootargs = of_find_node_by_name(NULL, "bootargs");
	const char *cmdline = NULL;
	int ret = 0;

	if (of_bootargs == NULL)
		return NULL;

	ret = of_property_read_string(of_bootargs, "cmdline", &cmdline);
	if (ret) {
		osal_pr_err("of_property_read_string error\n");
		return NULL;
	}

	return cmdline;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int device_pm_init(struct device *dev)
{
	int ret;
	int32_t fd;
	const char *pd_name;
	struct of_phandle_args pd_args;

	if (dev->of_node == NULL)
		return 0;

	dev->power.runtime_status = RPM_SUSPENDED;
	dev->power.disable_depth = 1;
	osal_atomic_set(&dev->power.usage_count, 0);
	osal_spin_init(&dev->power.lock);

	/* only support 1 PM domain in dts now */
	if (of_count_phandle_with_args(dev->of_node, "power-domains",
						"#power-domain-cells") != 1)
		return 0;

	ret = of_parse_phandle_with_args(dev->of_node, "power-domains",
					"#power-domain-cells", 0, &pd_args);
	if (ret < 0) {
		osal_pr_warn("dev %s fail to parse pm info, %d\n", dev->of_node->full_name, ret);
		return ret;
	}

	pd_name = of_node_full_name(pd_args.np);
	/* similar to reset, we simply compare clk node's name */
	if (strncmp(pd_name, "scmi_devpd",strlen("scmi_devpd")) == 0) {
		fd = open("/dev/scmi_mb", O_RDWR);
		if (fd < 0) {
			osal_pr_err("%s, fail to open dev %s\n", __func__, "/dev/scmi_mb");
			return -ENODEV;
		}
	} else if (strncmp(pd_name, "protocol@11",strlen("protocol@11")) == 0) {
		fd = open("/dev/scmi_smc", O_RDWR);
		if (fd < 0) {
			osal_pr_err("%s, fail to open dev %s\n", __func__, "/dev/scmi_smc");
			return -ENODEV;
		}
	} else {
		osal_pr_err("%s, invalid node name %s\n", __func__, pd_name);
		return -ENOENT;
	}

	dev->power.pd_available = 1;
	dev->power.pd_id = (int)pd_args.args[0];
	dev->power.pd_fd = (uint32_t)fd;

	osal_pr_info("%s, dev name %s, pd id %d, fd %d\n",
		__func__, of_node_full_name(dev->of_node), dev->power.pd_id, dev->power.pd_fd);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void dump_all_node_and_property(void)
{
	struct device_node *np;
	struct property *pp;

	osal_mutex_lock(&of_mutex);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for_each_of_allnodes(np) {
		printf("device_node:%s\n", np->name);

		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		for_each_property_of_node(np, pp) {
			printf("\t\t property:%s\n", pp->name);
		}
	}
	osal_mutex_unlock(&of_mutex);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
struct platform_device *of_device_alloc(struct device_node *np,
				  const char *bus_id,
				  struct device *parent)
{
	struct platform_device *dev;
	int rc, i, num_reg = 0;
	struct resource *res, temp_res;

	dev = platform_device_alloc("", PLATFORM_DEVID_NONE);
	if (dev == NULL)
		return NULL;

	dev->dev.of_node = of_node_get(np);
	device_pm_init(&dev->dev);

	/* count the io resources */
	while (of_address_to_resource(np, num_reg, &temp_res) == 0)
		num_reg++;

	fdt_dbg("%s: num_reg:%d\n", np->full_name, num_reg);

	/* Populate the resource table */
	if (num_reg) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		res = osal_calloc((uint32_t)num_reg, sizeof(*res));
		if (res == NULL) {
			platform_device_put(dev);
			return NULL;
		}

		dev->num_resources = (uint32_t)num_reg;
		dev->resource = res;
		for (i = 0; i < num_reg; i++, res++) {
			rc = of_address_to_resource(np, i, res);
			fdt_dbg("%s: res:0x%lx - 0x%lx\n", np->full_name, res->start, res->end);
			WARN_ON(rc != 0);
		}
	}

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	dev->dev.init_name = (char *)np->full_name;
	dev->name = np->name;
	np->dev = &dev->dev;

	// dev->dev.fwnode = &np->fwnode;
	// dev->dev.parent = parent ? : &platform_bus;

	// if (bus_id)
	// 	dev_set_name(&dev->dev, "%s", bus_id);
	// else
	// 	of_device_make_bus_id(&dev->dev);

	return dev;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void of_core_init(void)
{
	struct device_node *np;

	osal_mutex_lock(&of_mutex);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for_each_of_allnodes(np) {
		if ((np->name != NULL) && (np->full_name != NULL)) {
			fdt_dbg("device_node:%p, name:%s, fullname:%s\n", 
						np, np->name, np->full_name);
		}

		if ((np->phandle != 0U) && (phandle_cache[of_phandle_cache_hash(np->phandle)] == NULL))
			phandle_cache[of_phandle_cache_hash(np->phandle)] = np;
	}
	osal_mutex_unlock(&of_mutex);
}

static int of_fdt_addr_get(off_t *fdt_addr, size_t *fdt_size)
{
	int fd = -1, len = 0, i = 0, n = 0;
	struct syspage_entry *ptr = NULL;
	struct asinfo_entry *as = NULL;
	char *str = NULL;
	pid_t pid = 0;
	char path[PROC_NAME_MAX] = {0};
	bool found = false;

	pid = getpid();

	snprintf(path, sizeof(path), "/proc/%d/as", pid);

	fd = open(path, O_RDONLY);
	if (fd == -1) {
		osal_pr_err("%s: open error! %s\n", __func__, strerror(errno));
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (devctl(fd, DCMD_PROC_SYSINFO, NULL, 0, &len) != EOK) {
		osal_pr_err("%s: devctl get len error! %s\n", __func__, strerror(errno));
		return -EFAULT;
	}

	/* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
	ptr = osal_malloc((size_t)len);
	if (ptr == NULL) {
		osal_pr_err("%s: malloc error! %s\n", __func__, strerror(errno));
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (devctl(fd, DCMD_PROC_SYSINFO, ptr, (size_t)len, NULL) != EOK) {
		osal_pr_err("%s(%d): devctl get sysinfo error! %s\n", __func__, __LINE__, strerror(errno));
		osal_free(ptr);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	str = _SYSPAGE_ENTRY(ptr, strings)->data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	as = _SYSPAGE_ENTRY(ptr, asinfo);
	n = (int)ptr->asinfo.entry_size / (int)sizeof(struct asinfo_entry);

	for (i = 0; i < n; ++i, ++as) {
		if (strcmp(&str[as->name], TYPED_MEMORY_NAME_FDT) == 0) {
			found = true;
			*fdt_addr = (off_t)as->start;
			*fdt_size = as->end - as->start + 1UL;
			break;
		}
	}

	osal_free(ptr);

	if (!found)
		return -EINVAL;

	return EOK;
}


static int of_fdt_init(void)
{
	int32_t prot = (int32_t)((uint32_t)PROT_READ | (uint32_t)PROT_NOCACHE);
	off_t  fdt_addr = 0;
	size_t fdt_size = 0UL;

	if (of_fdt_addr_get(&fdt_addr, &fdt_size) != EOK) {
		osal_pr_err("%s: of_fdt_addr_get error!\n", __func__);
		return -EFAULT;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	initial_boot_params = mmap_device_memory(NULL, fdt_size, prot, MAP_SHARED, fdt_addr);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (initial_boot_params == MAP_FAILED) {
		perror("dtb: mmap_device_memory");
		return -EFAULT;
	}
	fdt_info("DTB shmem vaddr:%p, paddr:0x%x, size:0x%x\n", initial_boot_params, fdt_addr, fdt_size);

	/* parse deivce tree */
	unflatten_device_tree();

	return 0;
}

static int libfdt_init(void)
{
	int ret = 0;

	osal_list_head_init(&aliases_lookup);
	osal_spin_init(&devtree_lock);
	osal_mutex_init(&of_mutex);

	ret = of_fdt_init();
	if (ret != 0) {
		return -EFAULT;
	}

	of_core_init();

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int libfdt_init_once(void)
{
	static bool init_done = false;
	static osal_mutex_t libfdt_init_lock = PTHREAD_MUTEX_INITIALIZER;
	int ret = 0;

	osal_mutex_lock(&libfdt_init_lock);
	if (!init_done) {
		ret = libfdt_init();
		if (ret) {
			osal_pr_err("of_fdt_init error: %d\n", ret);
			osal_mutex_unlock(&libfdt_init_lock);
			return -EFAULT;
		}

		init_done = true;
		fdt_dbg("fdt init OK\n");
	}
	osal_mutex_unlock(&libfdt_init_lock);

	// dump_all_node_and_property();

	return 0;
}


static inline s32 qnx_init_device_sysfs(struct platform_device *pdev, char* path)
{
	s32 ret = 0;
	struct device *dev;
	struct kobject *kobj;

	dev = &pdev->dev;
	kobj = &dev->kobj;
	kobj->dev = dev;
	kobj->sfs.nbytes = PAGE_SIZE;
	ret = snprintf(kobj->sfs.path, sizeof(kobj->sfs.path), path);

	return ret <= 0? -1 : 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
struct platform_device *qnx_drv_register_device(const char *match_name,
			const char *compatible, int (*probe)(struct platform_device *pdev))
{
	return qnx_drv_register_device_sysfs(match_name, compatible, probe, NULL);
}


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
struct platform_device *qnx_drv_register_device_sysfs(const char *match_name,
				const char *compatible, int (*probe)(struct platform_device *pdev), char *path)
{

	struct platform_device *pdev = NULL;
	struct device_node *dev_node = NULL;
	int ret = 0;
	char *status = NULL;

	ret = libfdt_init_once();
	if (ret) {
		osal_pr_err("libfdt_init_once error: %d\n", ret);
		return NULL;
	}

	if (compatible != NULL) {
		while ((dev_node = of_find_compatible_node(dev_node, NULL, compatible)) != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
			status = (void*)of_get_property(dev_node, "status", NULL);
			if ((status != NULL) && (strcmp(status, "disabled") == 0)) {
				fdt_info("node:%s is disabled\n", dev_node->full_name);
				continue;
			}

			fdt_info("of_find_compatible_node OK, node:%s\n", dev_node->full_name);

			pdev = of_device_alloc(dev_node, NULL, NULL);
			if (pdev == NULL) {
				osal_pr_err("Alloc platform_device error, compatible:%s\n", compatible);
				return NULL;
			}
			if (path != NULL) {
				ret = qnx_init_device_sysfs(pdev, path);
				if (ret) {
					osal_pr_err("init_device_sysfs %s faild error: %d\n", compatible, ret);
					osal_free(pdev);
					return NULL;
				}
			}
			ret = probe(pdev);
			if (ret) {
				osal_pr_err("Dev compatible %s probe error: %d\n", compatible, ret);
				osal_free(pdev);
				return NULL;
			}

		}

		return pdev; /* the last pdev */
	} else if (match_name != NULL) {
		dev_node = of_find_node_by_name(NULL, match_name);
		if (dev_node == NULL) {
			osal_pr_err("Can not find dev node, name:%s\n", match_name);
			return NULL;
		}

		fdt_info("of_find_node_by_name OK, node:%s\n", dev_node->full_name);

		pdev = of_device_alloc(dev_node, NULL, NULL);
		if (pdev == NULL) {
			osal_pr_err("Alloc platform_device error, name:%s\n", match_name);
			return NULL;
		}
		if (path != NULL) {
			ret = qnx_init_device_sysfs(pdev, path);
			if (ret) {
				osal_pr_err("init_device_sysfs %s faild error: %d\n", match_name, ret);
				osal_free(pdev);
				return NULL;
			}
		}
		ret = probe(pdev);
		if (ret) {
			osal_pr_err("Dev %s probe error: %d\n", match_name, ret);
			osal_free(pdev);
			return NULL;
		}

		return pdev;
	} else {
		osal_pr_err("Must assign match_name or compatible!\n");
		return NULL;
	}
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int qnx_drv_release_device(struct platform_device *pdev)
{
	if (pdev != NULL)
		osal_free(pdev);

	return 0;
}
