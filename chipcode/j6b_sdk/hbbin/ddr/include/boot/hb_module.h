/**
 * @file        hb_module.h
 * @brief       header file for hobot module
 * @details     include struct define and porting from system software
 * @author      zhipeng.shi@horizon.cc
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 */

#ifndef HB_MODULE_H_
#define HB_MODULE_H_

#define HB_MODULE_NULL_TERMINAL_SIZE 0x40

#ifndef __ASSEMBLY__
#include <stdint.h>

#define HB_MODULE_MAGIC 0xB148414D

#define HB_MODULE_OK          0
#define HB_MODULE_ERROR_INVAL -1
#define HB_MODULE_ERROR_FAULT -2

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define TYPE_CHECK(type, size) _Static_assert(sizeof(type) == (size), "bad " #type " define")

TYPE_CHECK(uint16_t, 2);
TYPE_CHECK(uint32_t, 4);
TYPE_CHECK(uint64_t, 8);

struct hb_module;

typedef struct hb_module {
	uint32_t magic;
	char name[12];
	uint64_t sha_id;
	uint32_t version;
	uint32_t reserved[3];
	int32_t (*init)(struct hb_module *module, void **para);
	void *start_addr;
	int32_t inited;
} __attribute__((packed, aligned(8))) hb_module_t;

_Static_assert(
	sizeof(hb_module_t) <= HB_MODULE_NULL_TERMINAL_SIZE, \
	"HB_MODULE_NULL_TERMINAL_SIZE is smaller than hb_module_t");

#endif  // __ASSEMBLY__
#endif  // HB_MODULE_H_
