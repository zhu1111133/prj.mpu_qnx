/*
 * MIT License
 *
 * Copyright (c) 2018
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 */

#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

#include "osal.h"

#define m_size_t		uint64_t

#define KB		((m_size_t)0x1u << 10u)
#define MB		((m_size_t)0x1u << 20u)
#define GB		((m_size_t)0x1u << 30u)

#define MAX_MEM_SIZE	((m_size_t)32 * (GB))

/* represent allocated memory block */
typedef struct _mem_block
{
	struct _mem_block *prev;
	struct _mem_block *next;
	void *start;
	void *use_start;;
	m_size_t alloc_mem;
	bool is_free;
} mem_block_t;

/* represent alloc a memory space*/
typedef struct _mem_space
{
	struct _mem_space *next;
	void *start;
	uint32_t id;
	m_size_t alloc_mem;
	m_size_t alloc_prog_mem;
	mem_block_t *free_list;
	mem_block_t *alloc_list;
	bool is_self_create;
} mem_space_t;

/*
 * represent alloc a memory pool
 * which include many memory spaces
 */
typedef struct _mem_pool
{
	uint32_t last_id;
	m_size_t mem_pool_size;
	m_size_t total_mem_pool_size;
	struct _mem_space *mlist;
	mem_block_t *mb_pool_head;
	osal_spinlock_t spin_lock;
	uint32_t align;
	bool auto_extend;
} mem_pool_t;

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS] ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
mem_pool_t *mem_pool_init(m_size_t mempoolsize, bool auto_extend, uint32_t align);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS] ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
mem_pool_t *mem_pool_init_restrict_space(void *start_addr, m_size_t mempoolsize, uint32_t align);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS] ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
void *mem_pool_alloc(mem_pool_t *mp, m_size_t wantsize);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS] ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
bool mem_pool_free(mem_pool_t *mp, void *p);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS] ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
bool mem_pool_destroy(mem_pool_t *mp);

#endif
