/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file ipcf_hal_data.h
 *
 * @NO{S17E09C01I}
 * @ASIL{B}
 */

#ifndef IPCF_HAL_DATA_H
#define IPCF_HAL_DATA_H
#ifdef __cplusplus
extern "C" {
#endif
/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
//coverity[misra_c_2012_rule_20_1_violation:SUPPRESS], ## violation reason SYSSW_V_20.1_01
#include <stdint.h>

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/


#if defined(FDT_DEBUG)
#define fdt_dbg(fmt, ...) osal_pr_debug("fdt dbg : %s(%d):"fmt, __func__, __LINE__, ##__VA_ARGS__)
#define fdt_info(fmt, ...) osal_pr_info("fdt info: %s(%d):"fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define fdt_dbg(fmt, ...) do {} while (0)
#define fdt_info(fmt, ...) do {} while (0)
#endif

#define of_compat_cmp(s1, s2, l)	strcmp((s1), (s2))
#define of_prop_cmp(s1, s2)		strcmp((s1), (s2))


#ifndef BIT
#define BIT(n) (1UL << (n))
#endif /*BIT*/


#define GOLDEN_RATIO_32 0x61C88647

#define GIC_SPI_IRQ_MIN (32)

#define for_each_property_of_node(dn, pp) \
	for (pp = dn->properties; pp != NULL; pp = pp->next)

#define OF_PHANDLE_CACHE_BITS	7
#define OF_PHANDLE_CACHE_SZ	BIT(OF_PHANDLE_CACHE_BITS)

#define OF_SHMEM_FILE "of_fdt"

#define OF_DESC_MAGIC_START  (0xAAAAAAAA)
#define OF_DESC_MAGIC_FINISH (0x55555555)

/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/


/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
struct of_phandle_iterator {
	/* Common iterator information */
	const char *cells_name;
	int cell_count;
	const struct device_node *parent;

	/* List size information */
	const __be32 *list_end;
	const __be32 *phandle_end;

	/* Current position state */
	const __be32 *cur;
	uint32_t cur_count;
	phandle p_handle;
	struct device_node *node;
};

struct alias_prop {
	osal_list_head_t link;
	const char *alias;
	struct device_node *np;
	int id;
	char stem[];
};

struct of_description {
	volatile osal_atomic_t magic_begin;
	volatile osal_atomic_t magic_finish;

	void  *dtb_addr;
	size_t mem_size;
	size_t dtb_size;
	osal_list_head_t aliases_lookup;

	// osal_spinlock_t dts_spinlock;
	// osal_mutex_t fdt_mutex;
	// pthread_mutexattr_t attr;

	struct device_node *of_root;
	struct device_node *of_chosen;
	struct device_node *of_aliases;
	char pp_def_name[16];
	char np_def_name[16];

	struct device_node *phandle_cache[OF_PHANDLE_CACHE_SZ];
};

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/

extern struct of_description *g_of_desc;

/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/

struct property *of_find_property(const struct device_node *np,
				  const char *name,
				  int *lenp);
struct device_node *of_get_parent(const struct device_node *node);
struct device_node *of_find_node_by_phandle(phandle handle);
const void *of_get_property(const struct device_node *np, const char *name, int *lenp);
bool of_device_is_available(const struct device_node *device);
int of_property_read_u32_index(const struct device_node *np,
				       const char *propname,
				       u32 index, u32 *out_value);
char *strchrnul(const char *s, int c);
void unflatten_device_tree(void);
unsigned long resource_type(const struct resource *res);
int of_irq_parse_one(struct device_node *device, int index, struct of_phandle_args *out_irq);
void *__unflatten_device_tree(const void *blob,
			      struct device_node *dad,
			      struct device_node **mynodes,
			      void *(*dt_alloc)(u64 size, u64 align),
			      bool detached);
void of_alias_scan(void * (*dt_alloc)(u64 size, u64 align));

static inline const char *kbasename(const char *path)
{
	const char *tail = strrchr(path, (int)'/');
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	return (tail != NULL) ? tail + 1 : path;
}

static inline u32 __hash_32_generic(u32 val)
{
	return val * (u32)GOLDEN_RATIO_32;
}

static inline u32 hash_32(u32 val, unsigned int bits)
{
	/* High bits are more random, so use them. */
	return __hash_32_generic(val) >> (32U - bits);
}

static inline int of_node_check_flag(const struct device_node *n, unsigned long flag)
{
	// return osal_test_bit(flag, &n->_flags);
	return 0;
}

static inline bool of_property_read_bool(const struct device_node *np,
					 const char *propname)
{
	struct property *prop = of_find_property(np, propname, NULL);

	return (prop != NULL) ? true : false;
}

#ifdef __cplusplus
}
#endif

#endif/*IPCF_HAL_DATA_H*/
