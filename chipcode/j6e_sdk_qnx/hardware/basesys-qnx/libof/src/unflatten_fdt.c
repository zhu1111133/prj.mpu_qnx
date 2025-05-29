/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file unflatten_fdt.c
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
#include <ctype.h>

#include <osal.h>
#include <of_fdt.h>

#include "../libfdt/libfdt.h"
#include "of_fdt_int.h"

#define DTB_NODE_PADDR 0xF0100000
#define DTB_NODE_SIZE  0x80000
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void *initial_boot_params = NULL;


/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/

#define OF_DYNAMIC		1 /* (and properties) allocated via kmalloc */
#define OF_DETACHED		2 /* detached from the device tree */
#define OF_POPULATED		3 /* device already created */
#define OF_POPULATED_BUS	4 /* platform bus created for children */
#define OF_OVERLAY		5 /* allocated for an overlay */
#define OF_OVERLAY_FREE_CSET	6 /* in overlay cset being freed */

#define OF_BAD_ADDR	((u64)-1)

#define FWNODE_FLAG_LINKS_ADDED			BIT(0)
#define FWNODE_FLAG_NOT_DEVICE			BIT(1)
#define FWNODE_FLAG_INITIALIZED			BIT(2)
#define FWNODE_FLAG_NEEDS_CHILD_BOUND_ON_ADD	BIT(3)
#define FWNODE_FLAG_BEST_EFFORT			BIT(4)
#define FWNODE_FLAG_VISITED			BIT(5)


#define __for_each_child_of_node(parent, child) \
	for (child = __of_get_next_child(parent, NULL); child != NULL; \
	     child = __of_get_next_child(parent, child))

/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------- Function Prototypes -----------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------- Global variables  -----------------------------*/
/******************************************************************************/

extern osal_spinlock_t devtree_lock;

extern osal_list_head_t aliases_lookup;
extern struct device_node *of_root;
extern struct device_node *of_chosen;
extern struct device_node *of_aliases;
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
struct device_node *of_stdout;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static const char *of_stdout_options;

/******************************************************************************/
/*---------------------------- Local variables  ------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------- Global Function -------------------------------*/
/******************************************************************************/

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
bool of_have_populated_dt(void)
{
	return of_root != NULL;
}

char *strchrnul(const char *s, int c)
{
	while (*s != (char)0 && *s != (char)c)
		s++;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	return (char *)s;
}

static struct device_node *__of_get_next_child(const struct device_node *node,
						struct device_node *prev)
{
	struct device_node *next;

	if (node == NULL)
		return NULL;

	next = (prev != NULL) ? prev->sibling : node->child;
	of_node_get(next);
	of_node_put(prev);
	return next;
}


static void *unflatten_dt_alloc(void **mem, unsigned long size,
				       unsigned long align)
{
	void *res;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	*mem = PTR_ALIGN(*mem, align);
	res = *mem;
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	*mem += size;

	return res;
}

static void of_node_init(struct device_node *node)
{
// #if defined(CONFIG_OF_KOBJ)
// 	kobject_init(&node->kobj, &of_node_ktype);
// #endif
// 	fwnode_init(&node->fwnode, &of_fwnode_ops);
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
//coverity[misra_c_2012_rule_17_2_violation:SUPPRESS], ## violation reason SYSSW_V_17.2_01
static void reverse_nodes(struct device_node *parent)
{
	struct device_node *child, *next;

	/* In-depth first */
	child = parent->child;
	while (child != NULL) {
		reverse_nodes(child);

		child = child->sibling;
	}

	/* Reverse the nodes in the child list */
	child = parent->child;
	parent->child = NULL;
	while (child != NULL) {
		next = child->sibling;

		child->sibling = parent->child;
		parent->child = child;
		child = next;
	}
}


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
struct device_node *__of_find_node_by_path(struct device_node *parent,
						const char *path)
{
	struct device_node *child;
	int len;

	len = (int)strcspn(path, "/:");
	if (len == 0)
		return NULL;

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	__for_each_child_of_node(parent, child) {
		const char *name = kbasename(child->full_name);
		if (strncmp(path, name, (size_t)len) == 0 && (strlen(name) == (size_t)len))
			return child;
	}
	return NULL;
}

#if 0
static bool of_fdt_device_is_available(const void *blob, unsigned long node)
{
	const char *status = fdt_getprop(blob, node, "status", NULL);

	if (!status)
		return true;

	if (!strcmp(status, "ok") || !strcmp(status, "okay"))
		return true;

	return false;
}
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void of_node_set_flag(struct device_node *n, unsigned long flag)
{
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static uint64_t node_num = 0;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static uint64_t property_num = 0;
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void populate_properties(const void *blob,
				int offset,
				void **mem,
				struct device_node *np,
				const char *nodename,
				bool dryrun)
{
	struct property *pp, **pprev = NULL;
	int cur;
	bool has_name = false;

	pprev = &np->properties;
	for (cur = fdt_first_property_offset(blob, offset);
	     cur >= 0;
	     cur = fdt_next_property_offset(blob, cur)) {
		const __be32 *val;
		const char *pname = NULL;
		int sz;

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		val = fdt_getprop_by_offset(blob, cur, &pname, &sz);
		if (val == NULL) {
			osal_pr_warn("Cannot locate property at 0x%x\n", cur);
			continue;
		}

		if (pname == NULL) {
			osal_pr_warn("Cannot find property name at 0x%x\n", cur);
			continue;
		}

		if (strcmp(pname, "name") == 0)
			has_name = true;

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		pp = unflatten_dt_alloc(mem, sizeof(struct property),
					__alignof__(struct property));
		
		if (dryrun)
			continue;

		/* We accept flattened tree phandles either in
		 * ePAPR-style "phandle" properties, or the
		 * legacy "linux,phandle" properties.  If both
		 * appear and have different values, things
		 * will get weird. Don't do that.
		 */
		if ((strcmp(pname, "phandle") == 0) ||
		    (strcmp(pname, "linux,phandle") == 0)) {
			if (np->phandle == 0U)
				np->phandle = be32_to_cpup(val);
		}

		/* And we process the "ibm,phandle" property
		 * used in pSeries dynamic device tree
		 * stuff
		 */
		if (strcmp(pname, "ibm,phandle") == 0)
			np->phandle = be32_to_cpup(val);

		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		pp->name   = (char *)pname;
		pp->length = sz;
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		pp->value  = (__be32 *)val;
		*pprev     = pp;
		pprev      = &pp->next;
		pp->index  = (int)property_num++;

		fdt_info("pp_id:%03lu, property_name:%s, length:%d\n", property_num, pp->name, pp->length);
	}

	/* With version 0x10 we may not have the name property,
	 * recreate it here from the unit name if absent
	 */
	if (!has_name) {
		const char *p = nodename, *ps = p, *pa = p;
		int len;

		while (*p) {
			if ((*p) == '@') {
				pa = p;
				p++;
			} else if ((*p) == '/') {
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				ps = p + 1;
				p++;
			} else {
				p++;
			}
		}

		if (pa < ps)
			pa = p;
		//coverity[misra_c_2012_rule_18_2_violation:SUPPRESS]
		len = (int)(pa - ps) + 1;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		pp = unflatten_dt_alloc(mem, sizeof(struct property) + (unsigned long)len,
					__alignof__(struct property));
		if (!dryrun) {
			pp->name   = "name";
			pp->length = len;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
			pp->value  = pp + 1;
			*pprev     = pp;
			pp->index  = (int)property_num++;
			memcpy(pp->value, (const void*)ps, (size_t)len - 1UL);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			((char *)pp->value)[len - 1] = (char)0;
			fdt_dbg("fixed up name for %s -> %s\n",
				 nodename, (char *)pp->value);
			fdt_info("pp_id:%03lu, property_name:%s, value:%s\n", property_num, pp->name, (char *)pp->value);
		}
	}
}

static int populate_node(const void *blob,
			  int offset,
			  void **mem,
			  struct device_node *dad,
			  struct device_node **pnp,
			  bool dryrun)
{
	struct device_node *np;
	const char *pathp;
	int len;

	pathp = fdt_get_name(blob, offset, &len);
	if (pathp == NULL) {
		*pnp = NULL;
		return len;
	}

	len++;

	fdt_dbg("pathp:%s\n", pathp);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	np = unflatten_dt_alloc(mem, sizeof(struct device_node) + (unsigned long)len,
				__alignof__(struct device_node));
	if (!dryrun) {
		char *fn;
		of_node_init(np);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		np->full_name = fn = ((char *)np) + sizeof(*np);

		memcpy(fn, pathp, (size_t)len);

		np->index = (int)node_num++;
		fdt_info("np_id:%03lu, full_name:%s\n", node_num, np->full_name);

		if (dad != NULL) {
			np->parent = dad;
			np->sibling = dad->child;
			dad->child = np;
		}
	}

	populate_properties(blob, offset, mem, np, pathp, dryrun);

	if (!dryrun) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		np->name = of_get_property(np, "name", NULL);
		if (np->name == NULL)
			np->name = "<NULL>";
	}

	*pnp = np;
	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int unflatten_dt_nodes(const void *blob,
			      void *mem,
			      struct device_node *dad,
			      struct device_node **nodepp)
{
	struct device_node *root;
	int offset = 0, depth = 0, initial_depth = 0;
#define FDT_MAX_DEPTH	64
	struct device_node *nps[FDT_MAX_DEPTH];
	void *base = mem;
	bool dryrun = (base == NULL);
	int ret;

	if (nodepp != NULL)
		*nodepp = NULL;

	/*
	 * We're unflattening device sub-tree if @dad is valid. There are
	 * possibly multiple nodes in the first level of depth. We need
	 * set @depth to 1 to make fdt_next_node() happy as it bails
	 * immediately when negative @depth is found. Otherwise, the device
	 * nodes except the first one won't be unflattened successfully.
	 */
	if (dad != NULL)
		depth = initial_depth = 1;

	root = dad;
	nps[depth] = dad;

	for (offset = 0;
	     offset >= 0 && depth >= initial_depth;
	     offset = fdt_next_node(blob, offset, &depth)) {
		if (WARN_ON_ONCE(depth >= FDT_MAX_DEPTH - 1))
			continue;

		fdt_dbg("offset:0x%x\n", offset);

#if 0
		if (!IS_ENABLED(CONFIG_OF_KOBJ) &&
		    !of_fdt_device_is_available(blob, offset))
			continue;
#else
		// if (!of_fdt_device_is_available(blob, offset))
			// continue;
#endif
		ret = populate_node(blob, offset, &mem, nps[depth],
				   &nps[depth+1], dryrun);
		if (ret < 0)
			return ret;

		if (!dryrun && (nodepp != NULL) && (*nodepp == NULL))
			*nodepp = nps[depth+1];
		if (!dryrun && root == NULL)
			root = nps[depth+1];
	}

	if (offset < 0 && offset != -FDT_ERR_NOTFOUND) {
		osal_pr_err("Error %d processing FDT\n", offset);
		return -EINVAL;
	}

	/*
	 * Reverse the child list. Some drivers assumes node order matches .dts
	 * node order
	 */
	if (!dryrun)
		reverse_nodes(root);

	return (int)(mem - base);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void *__unflatten_device_tree(const void *blob,
			      struct device_node *dad,
			      struct device_node **mynodes,
			      void *(*dt_alloc)(u64 size, u64 align),
			      bool detached)
{
	int size;
	void *mem;
	int ret;

	if (mynodes != NULL)
		*mynodes = NULL;

	fdt_dbg(" -> unflatten_device_tree()\n");

	if (blob == NULL) {
		fdt_dbg("No device tree pointer\n");
		return NULL;
	}

	fdt_info("Unflattening device tree:\n");
	fdt_info("magic: %08x\n", fdt_magic(blob));
	fdt_info("size: %08x\n", fdt_totalsize(blob));
	fdt_info("version: %08x\n", fdt_version(blob));

	if (fdt_check_header(blob)) {
		osal_pr_err("Invalid device tree blob header\n");
		return NULL;
	}

	fdt_dbg("fdt_check_header OK\n");

	/* First pass, scan for size */
	size = unflatten_dt_nodes(blob, NULL, dad, NULL);
	if (size <= 0)
		return NULL;
	
	fdt_dbg("size of node in fdt: %d\n", size);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	size = ALIGN((uint32_t)size, 4U);
	fdt_dbg("  size is %d, allocating...\n", size);

	/* Allocate memory for the expanded device tree */
	mem = dt_alloc(size + 4, __alignof__(struct device_node));
	if (mem == NULL)
		return NULL;

	memset(mem, 0, (size_t)size);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	*(__be32 *)(mem + size) = cpu_to_be32(0xdeadbeef);

	fdt_dbg("  unflattening %p...\n", mem);

	/* Second pass, do actual unflattening */
	ret = unflatten_dt_nodes(blob, mem, dad, mynodes);

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	if (be32_to_cpup(mem + size) != 0xdeadbeef)
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		osal_pr_warn("End of tree marker overwritten: %08x\n",
			be32_to_cpup(mem + size));

	if (ret <= 0)
		return NULL;

	if (detached && (mynodes != NULL) && (*mynodes != NULL)) {
		of_node_set_flag(*mynodes, OF_DETACHED);
		fdt_dbg("unflattened tree is detached\n");
	}

	fdt_dbg(" <- unflatten_device_tree()\n");
	return mem;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
struct device_node *__of_find_node_by_full_path(struct device_node *node,
						const char *path)
{
	const char *separator = strchr(path, (int)':');

	while ((node != NULL) && *path == '/') {
		struct device_node *tmp = node;

		path++; /* Increment past '/' delimiter */
		node = __of_find_node_by_path(node, path);
		of_node_put(tmp);
		path = strchrnul(path, (int)'/');
		if ((separator != NULL) && separator < path)
			break;
	}
	return node;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
struct device_node *of_find_node_opts_by_path(const char *path, const char **opts)
{
	struct device_node *np = NULL;
	struct property *pp;
	unsigned long flags;
	const char *separator = strchr(path, (int)':');

	if (opts != NULL)
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		*opts = (separator != NULL) ? separator + 1 : NULL;

	if (strcmp(path, "/") == 0)
		return of_node_get(of_root);

	/* The path could begin with an alias */
	if (*path != '/') {
		int len;
		const char *p = separator;

		if (p == NULL)
			p = strchrnul(path, (int)'/');
		len = (int)(p - path);

		/* of_aliases must not be NULL */
		if (of_aliases == NULL)
			return NULL;

		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		for_each_property_of_node(of_aliases, pp) {
			if (strlen(pp->name) == (size_t)len && (strncmp(pp->name, path, (size_t)len) == 0)) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
				np = of_find_node_by_path(pp->value);
				break;
			}
		}
		if (np == NULL)
			return NULL;
		path = p;
	}

	/* Step down the tree matching path components */
	osal_spin_lock_irqsave(&devtree_lock, &flags);
	if (np == NULL)
		np = of_node_get(of_root);
	np = __of_find_node_by_full_path(np, path);
	osal_spin_unlock_irqrestore(&devtree_lock, &flags);
	return np;
}

static void of_alias_add(struct alias_prop *ap, struct device_node *np,
			 int id, const char *stem, int stem_len)
{
	ap->np = np;
	ap->id = id;
	strncpy(ap->stem, stem, (size_t)stem_len);
	ap->stem[stem_len] = (char)0;
	osal_list_add_tail(&ap->link, &aliases_lookup);
	fdt_dbg("adding DT alias:%s: stem=%s id=%i node=%pOF\n",
		 ap->alias, ap->stem, ap->id, np);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void of_alias_scan(void * (*dt_alloc)(u64 size, u64 align))
{
	struct property *pp;

	of_aliases = of_find_node_by_path("/aliases");
	of_chosen = of_find_node_by_path("/chosen");
	if (of_chosen == NULL)
		of_chosen = of_find_node_by_path("/chosen@0");

	if (of_chosen != NULL) {
		/* linux,stdout-path and /aliases/stdout are for legacy compatibility */
		const char *name = NULL;

		if (of_property_read_string(of_chosen, "stdout-path", &name))
			of_property_read_string(of_chosen, "linux,stdout-path",
						&name);
		// if (IS_ENABLED(CONFIG_PPC) && !name)
		// 	of_property_read_string(of_aliases, "stdout", &name);
		if (name != NULL)
			of_stdout = of_find_node_opts_by_path(name, &of_stdout_options);
		// if (of_stdout)
		// 	of_stdout->fwnode.flags |= FWNODE_FLAG_BEST_EFFORT;
	}

	if (of_aliases == NULL)
		return;

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for_each_property_of_node(of_aliases, pp) {
		const char *start = pp->name;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		const char *end = start + strlen(start);
		struct device_node *np;
		struct alias_prop *ap;
		int id;
		int len;
		char *endptr;

		/* Skip those we do not want to proceed */
		if ((strcmp(pp->name, "name") == 0) ||
		    (strcmp(pp->name, "phandle") == 0) ||
		    (strcmp(pp->name, "linux,phandle") == 0))
			continue;

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		np = of_find_node_by_path(pp->value);
		if (np == NULL)
			continue;

		/* walk the alias backwards to extract the id and work out
		 * the 'stem' string */
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		while ((isdigit(*(end-1)) != 0)  && end > start)
			end--;
		len = (int)(end - start);

#if 0
		if (kstrtoint(end, 10, &id) < 0)
			continue;
#else
		//coverity[misra_c_2012_rule_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
		//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		id = (int)strtol(end, &endptr, 10);
		fdt_dbg("str:%s, id:%d, *endptr:%c\n", end, id, *endptr);
		if (*endptr != (char)0)
			continue;
#endif

		/* Allocate an alias_prop with enough space for the stem */
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		ap = dt_alloc((u64)(sizeof(*ap) + (unsigned char)len + 1UL), __alignof__(*ap));
		if (ap == NULL)
			continue;
		memset(ap, 0, (size_t)(sizeof(*ap) + (unsigned int)len + 1UL));
		ap->alias = start;
		of_alias_add(ap, np, id, start, len);
	}
}

static void *early_init_dt_alloc_memory_arch(u64 size, u64 align)
{
	void *ptr = osal_malloc(size);

	fdt_dbg("device node shmem need size:0x%lx, align:0x%lx, ptr:%p\n", size, align, ptr);

	if (ptr == NULL)
		panic("%s: Failed to allocate %lu bytes align=0x%lx\n",
		      __func__, size, align);

	memset(ptr, 0, size);

	return ptr;
}

/**
 * unflatten_device_tree - create tree of device_nodes from flat blob
 *
 * unflattens the device-tree passed by the firmware, creating the
 * tree of struct device_node. It also fills the "name" and "type"
 * pointers of the nodes so the normal device-tree walking functions
 * can be used.
 */
void unflatten_device_tree(void)
{
	__unflatten_device_tree(initial_boot_params, NULL, &of_root,
				early_init_dt_alloc_memory_arch, false);

	/* Get pointer to "/chosen" and "/aliases" nodes for use everywhere */
	of_alias_scan(early_init_dt_alloc_memory_arch);

	// unittest_unflatten_overlay_base();
}
