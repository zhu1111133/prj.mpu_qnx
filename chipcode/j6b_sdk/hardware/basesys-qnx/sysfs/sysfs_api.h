/*
 * Copyright (C) 2024 Horizon Robotics
 *
 *
 * This file is licensed under the terms of the GNU General Public
 * License version 2.  This program is licensed "as is" without any
 * warranty of any kind, whether express or implied.
 *
 */
#ifndef __SYSFS_API_H__
#define __SYSFS_API_H__


#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <stdio.h>
#include <ioctl.h>
#include <devctl.h>
#include <hw/sysinfo.h>
#include <drvr/hwinfo.h>
#include <osal_list.h>
#include <osal_mutex.h>


typedef struct sysfs_param {
	const char *name;
	void *addr;
	uint32_t flag;
} sysfs_param_t;
#define SYSFS_PARAM_FLAG_TUINT		(0x0000)
#define SYSFS_PARAM_FLAG_TSTRING	(0x0100U)
#define SYSFS_PARAM_FLAG_OREAD		(0x0001U)
#define SYSFS_PARAM_FLAG_OWRITE	(0x0002U)
#define SYSFS_PARAM_FLAG_ORW		(0x0003)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define SYSFS_PARAM_START(d) \
	static const struct sysfs_param _sysfs_param_##d[] = {
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define SYSFS_PARAM_ADD_UINT(p, f) { \
		.name = #p, \
		.addr = &p, \
		.flag = f, \
	}
#define SYSFS_PARAM_ADD_UINT_R(p)	\
		SYSFS_PARAM_ADD_UINT(p, SYSFS_PARAM_FLAG_TUINT | SYSFS_PARAM_FLAG_OREAD)
#define SYSFS_PARAM_ADD_UINT_W(p)	\
		SYSFS_PARAM_ADD_UINT(p, SYSFS_PARAM_FLAG_TUINT | SYSFS_PARAM_FLAG_OWRITE)
#define SYSFS_PARAM_ADD_UINT_RW(p)	\
		SYSFS_PARAM_ADD_UINT(p, SYSFS_PARAM_FLAG_TUINT | SYSFS_PARAM_FLAG_ORW)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define SYSFS_PARAM_ADD_STRING(p, f) { \
		.name = #p, \
		.addr = p, \
		.flag = f, \
	}
#define SYSFS_PARAM_ADD_STRING_R(p)	\
		SYSFS_PARAM_ADD_STRING(p, SYSFS_PARAM_FLAG_TSTRING | SYSFS_PARAM_FLAG_OREAD)
#define SYSFS_PARAM_ADD_STRING_W(p)	\
		SYSFS_PARAM_ADD_STRING(p, SYSFS_PARAM_FLAG_TSTRING | SYSFS_PARAM_FLAG_OWRITE)
#define SYSFS_PARAM_ADD_STRING_RW(p)	\
		SYSFS_PARAM_ADD_STRING(p, SYSFS_PARAM_FLAG_TSTRING | SYSFS_PARAM_FLAG_ORW)
#define SYSFS_PARAM_END() { \
		.name = NULL, \
}, }
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define SYSFS_PARAM_USE(d) \
	(_sysfs_param_##d)

#define SYSFS_DEV_NAME_LEN	32
#define SYSFS_NAME_LEN	128

typedef struct sysfs sysfs_t;
typedef struct sysfs_node {
	const char *name;
	int32_t isdir;
	ino_t i_node;
	struct sysfs_node *parent;
	osal_list_head_t list;
	osal_list_head_t child_head;
	union {
		const struct sysfs_node *child;
		struct sysfs_func {
			int32_t (*show)(sysfs_t *, const char *, char *, uint32_t);
			int32_t (*store)(sysfs_t *, const char *, char *, uint32_t);
		} func;
	};
} sysfs_node_t;
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define SYSFS_DIR_START(d) \
	static struct sysfs_node _sysfs_node_dir_##d[] = {
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define SYSFS_DIR_ADD_FILE(f, sh, st)	{ \
		.name = #f, \
		.isdir = 0, \
		.func = {sh, st}, \
	}
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define SYSFS_DIR_ADD_DIR(d) { \
		.name = #d, \
		.isdir = 1, \
		.child = _sysfs_node_dir_##d, \
		.child_head = {&.child_head, &.child_head}, \
	}
#define SYSFS_DIR_END() { \
		.name = NULL, \
}, }
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define SYSFS_DIR_USE(d) \
	(_sysfs_node_dir_##d)

struct sysfs {
	char path[SYSFS_NAME_LEN];
	dispatch_t *dpp;
	dispatch_context_t *ctp;
	resmgr_attr_t resmgr_attr;
	resmgr_connect_funcs_t conn_funcs;
	resmgr_io_funcs_t io_funcs;
	iofunc_attr_t iofunc_attr;
	pthread_t thd;
	int32_t resmgr_id;
	int32_t nbytes;
	int32_t exit;
	int32_t *done;
	int32_t isparam;
	void *priv;
	osal_mutex_t lock;
	osal_list_head_t head;
	struct sysfs_node *self; // only one node is it's self. like /proc/cpuinfo
	union {
		const struct sysfs_node *root;
		const struct sysfs_param *param;
	};
};

struct sysfs_open_node {
	struct sysfs* sys;
	const void *node;
	char *buf;
	size_t data_size;
	int readdir_idx;
};


int32_t os_sysfs_init(struct sysfs *sys);
void os_sysfs_exit(struct sysfs *sys);
int32_t os_sysfs_create_file(struct sysfs *sys, struct sysfs_node *node);
int32_t os_sysfs_delete_file(struct sysfs *sys, struct sysfs_node *node);


#endif
