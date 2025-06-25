/*
 * Register map access API internal header
 *
 * Copyright 2011 Wolfson Microelectronics plc
 *
 * Author: Mark Brown <broonie@opensource.wolfsonmicro.com>
 */

#ifndef _REGMAP_INTERNAL_H
#define _REGMAP_INTERNAL_H

#include "rbtree.h"
#include "regmap-def_qnx.h"
#include "regmap.h"


// #include <linux/device.h>
// #include <linux/regmap.h>
// #include <linux/fs.h>
// #include <linux/list.h>
// #include <linux/wait.h>

// struct regmap;
// struct regcache_ops;

// struct regmap_debugfs_off_cache {
// 	struct list_head list;
// 	off_t min;
// 	off_t max;
// 	unsigned int base_reg;
// 	unsigned int max_reg;
// };

bool regmap_cached(struct regmap *map, unsigned int reg);
bool regmap_writeable(struct regmap *map, unsigned int reg);
bool regmap_readable(struct regmap *map, unsigned int reg);
bool regmap_volatile(struct regmap *map, unsigned int reg);
bool regmap_precious(struct regmap *map, unsigned int reg);
bool regmap_writeable_noinc(struct regmap *map, unsigned int reg);
bool regmap_readable_noinc(struct regmap *map, unsigned int reg);

int _regmap_write(struct regmap *map, unsigned int reg,
		  unsigned int val);

struct regmap_range_node {
	struct rb_node node;
	const char *name;
	struct regmap *map;

	unsigned int range_min;
	unsigned int range_max;

	unsigned int selector_reg;
	unsigned int selector_mask;
	int selector_shift;

	unsigned int window_start;
	unsigned int window_len;
};

struct regmap_field {
	struct regmap *regmap;
	unsigned int mask;
	/* lsb */
	unsigned int shift;
	unsigned int reg;

	unsigned int id_size;
	unsigned int id_offset;
};

// #ifdef CONFIG_DEBUG_FS
// extern void regmap_debugfs_initcall(void);
// extern void regmap_debugfs_init(struct regmap *map);
// extern void regmap_debugfs_exit(struct regmap *map);

// static inline void regmap_debugfs_disable(struct regmap *map)
// {
// 	map->debugfs_disable = true;
// }

// #else
// static inline void regmap_debugfs_initcall(void) { }
// static inline void regmap_debugfs_init(struct regmap *map) { }
// static inline void regmap_debugfs_exit(struct regmap *map) { }
// static inline void regmap_debugfs_disable(struct regmap *map) { }
// #endif

// /* regcache core declarations */
// int regcache_init(struct regmap *map, const struct regmap_config *config);
// void regcache_exit(struct regmap *map);
// int regcache_read(struct regmap *map,
// 		       unsigned int reg, unsigned int *value);
// int regcache_write(struct regmap *map,
// 			unsigned int reg, unsigned int value);
// int regcache_sync(struct regmap *map);
// int regcache_sync_block(struct regmap *map, void *block,
// 			unsigned long *cache_present,
// 			unsigned int block_base, unsigned int start,
// 			unsigned int end);

static inline const void *regcache_get_val_addr(struct regmap *map,
						const void *base,
						unsigned int idx)
{
	return base + (map->cache_word_size * idx);
}

unsigned int regcache_get_val(struct regmap *map, const void *base,
			      unsigned int idx);
// bool regcache_set_val(struct regmap *map, void *base, unsigned int idx,
// 		      unsigned int val);
// int regcache_lookup_reg(struct regmap *map, unsigned int reg);

// int _regmap_raw_write(struct regmap *map, unsigned int reg,
// 		      const void *val, size_t val_len, bool noinc);

// void regmap_async_complete_cb(struct regmap_async *async, int ret);

enum regmap_endian regmap_get_val_endian(struct device *dev,
					 const struct regmap_bus *bus,
					 const struct regmap_config *config);

extern struct regcache_ops regcache_rbtree_ops;
// extern struct regcache_ops regcache_lzo_ops;
extern struct regcache_ops regcache_flat_ops;

static inline const char *regmap_name(const struct regmap *map)
{
	if (map->dev)
		return dev_name(map->dev);

	return map->name;
}

static inline unsigned int regmap_get_offset(const struct regmap *map,
					     unsigned int index)
{
	if (map->reg_stride_order >= 0)
		return index << map->reg_stride_order;
	else
		return index * map->reg_stride;
}

static inline unsigned int regcache_get_index_by_order(const struct regmap *map,
						       unsigned int reg)
{
	return reg >> map->reg_stride_order;
}

static inline void *kmemdup(const void *src, size_t len, uint32_t gfp)
{
	void *p;

	p = osal_kmalloc(len, gfp);
	if (p)
		memcpy(p, src, len);
	return p;
}

#endif
