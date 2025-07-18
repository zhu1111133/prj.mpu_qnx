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

#include <linux/vmalloc.h>
#include <linux/mm.h>
#include "mempool.h"
#include "osal.h"

#define MB_POOL_NUM		(256)

#define dlinklist_insert_front(head,x) do { \
	(x)->prev = NULL; \
	(x)->next = head; \
	if ((head) != NULL) \
		(head)->prev = x; \
	(head) = x; \
} while(0)

#define dlinklist_delete(head,x) do { \
	if ((x)->prev == NULL) { \
		(head) = (x)->next; \
		if ((x)->next != NULL) (x)->next->prev = NULL; \
	} else { \
		(x)->prev->next = (x)->next; \
		if ((x)->next != NULL) (x)->next->prev = (x)->prev; \
	} \
} while(0)

static int32_t mb_pool_put(mem_block_t *mb_pool_head, mem_block_t *mb_node);

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void mem_space_init(mem_pool_t *mp, mem_space_t *mm)
{
	mem_block_t *free_list = mm->free_list;

	mm->alloc_mem = 0;
	mm->alloc_prog_mem = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	free_list->is_free = 1;
	free_list->start = mm->start;
	free_list->alloc_mem = mp->mem_pool_size;
	free_list->prev = NULL;
	free_list->next = NULL;
	mm->alloc_list = NULL;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static mem_space_t *extend_memory_list(mem_pool_t *mp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	mem_space_t *mm = (mem_space_t *)osal_malloc(sizeof(mem_space_t));
	if (mm == NULL) {
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	mm->start = (uint8_t *)osal_malloc(mp->mem_pool_size * sizeof(uint8_t));
	if (mm->start == NULL) {
		osal_free(mm);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	mm->free_list = (mem_block_t *)osal_malloc(sizeof(mem_block_t));
	if (mm->free_list == NULL) {
		osal_free(mm->start);
		osal_free(mm);
		return NULL;
	}

	mem_space_init(mp, mm);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	mm->is_self_create = true;
	mm->id = mp->last_id++;
	mm->next = mp->mlist;
	mp->mlist = mm;

	return mm;
}

static mem_space_t *find_memory_list(mem_pool_t *mp, void *p)
{
	mem_space_t *tmp = mp->mlist;

	while (tmp != NULL) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
		if ((tmp->start <= p) && (tmp->start + mp->mem_pool_size > p)) {
			break;
		}
		tmp = tmp->next;
	}

	return tmp;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static bool merge_free_mem_block(mem_pool_t *mp, mem_space_t *mm, mem_block_t *c)
{
	mem_block_t *p0, *p1, *p2;

	p0 = c->prev;
	p1 = c;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS] ## violation reason SYSSW_V_11.9_01
	while (p0 && p0->is_free && p1) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
		if (p0->start + p0->alloc_mem == p1->start) {
			p0->alloc_mem += p1->alloc_mem;
			dlinklist_delete(mm->free_list, p1);
			//free(p1);
			mb_pool_put(mp->mb_pool_head, p1);

			p1 = p0;
			p0 = p1->prev;
		} else {
			break;
		}
	}

	if (p1 == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		return true;
	}

	p2 = p1->next;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS] ## violation reason SYSSW_V_11.9_01
	while (p2 && p2->is_free && p1) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
		if (p1->start + p1->alloc_mem == p2->start) {
			p1->alloc_mem += p2->alloc_mem;
			dlinklist_delete(mm->free_list, p2);
			//free(p2);
			mb_pool_put(mp->mb_pool_head, p2);

			p2 = p1->next;
		} else {
			break;
		}
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	return true;
}

static void mb_pool_deinit(mem_block_t *mb_pool)
{
	mem_block_t *tmp_mb_node;

	if (mb_pool == NULL) {
		return;
	}

	tmp_mb_node = mb_pool->next;

	while (tmp_mb_node != mb_pool) {
		mb_pool->next = tmp_mb_node->next;
		tmp_mb_node->next->prev = mb_pool;
		osal_kfree(tmp_mb_node);
		tmp_mb_node = mb_pool->next;
	}

	osal_kfree(tmp_mb_node);
}

static mem_block_t *mb_pool_init(uint32_t num)
{
	mem_block_t *tmp_head = NULL;
	mem_block_t *tmp_mb_node, *pre_mb_node;
	uint32_t i;

	for (i = 0; i < num; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
		tmp_mb_node = (mem_block_t *)osal_kzalloc(sizeof(mem_block_t), OSAL_KMALLOC_ATOMIC);
		if (tmp_mb_node == NULL) {
			mb_pool_deinit(tmp_head);
			return NULL;
		}

		if (i == 0u) {
			tmp_mb_node->next = tmp_mb_node;
			tmp_mb_node->prev = tmp_mb_node;
			tmp_head = tmp_mb_node;
			pre_mb_node = tmp_mb_node;
			continue;
		}

		tmp_mb_node->next = tmp_head;
		tmp_head->prev = tmp_mb_node;
		tmp_mb_node->prev = pre_mb_node;
		pre_mb_node->next = tmp_mb_node;
		pre_mb_node = tmp_mb_node;
	}

	return tmp_head;
}

static int32_t mb_pool_append(mem_block_t *mb_pool_head, mem_block_t *to_append_pool)
{
	mem_block_t *tmp_mb_node;

	if ((mb_pool_head == NULL) || (to_append_pool == NULL)) {
		return -1;
	}

	mb_pool_head->prev->next = to_append_pool;
	tmp_mb_node = mb_pool_head->prev;
	mb_pool_head->prev = to_append_pool->prev;
	to_append_pool->prev->next = mb_pool_head;
	to_append_pool->prev = tmp_mb_node;

	return 0;
}

static int32_t get_node_num = 0;
static mem_block_t *mb_pool_get(mem_block_t *mb_pool_head)
{
	mem_block_t *tmp_mb_node;

	if (mb_pool_head == NULL) {
		return NULL;
	}

	tmp_mb_node = mb_pool_head->prev;

	if (tmp_mb_node == mb_pool_head) {
		return NULL;
	}

	mb_pool_head->prev = tmp_mb_node->prev;
	tmp_mb_node->prev->next = mb_pool_head;
	tmp_mb_node->prev = NULL;
	tmp_mb_node->next = NULL;
	get_node_num++;

	return tmp_mb_node;
}

static int32_t mb_pool_put(mem_block_t *mb_pool_head, mem_block_t *mb_node)
{
	if ((mb_pool_head == NULL) || (mb_node == NULL)) {
		return -1;
	}

	mb_pool_head->prev->next = mb_node;
	mb_node->prev = mb_pool_head->prev;
	mb_node->next = mb_pool_head;
	mb_pool_head->prev = mb_node;
	get_node_num--;

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS] ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
mem_pool_t *mem_pool_init(m_size_t size, bool auto_extend, uint32_t align)
{
	mem_pool_t *mp;
	uint8_t *space;

	if (size > MAX_MEM_SIZE) {
		return NULL;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS] ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	mp = (mem_pool_t *)osal_malloc(sizeof(mem_pool_t));
	if (mp == NULL) {
		return NULL;
	}

	mp->last_id = 0;
	mp->total_mem_pool_size = size;
	mp->mem_pool_size = size;
	mp->auto_extend = auto_extend;

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS] ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	mp->mlist = (mem_space_t *)osal_malloc(sizeof(mem_space_t));
	if (mp->mlist == NULL) {
		osal_free(mp);
		return NULL;
	}

	/* alloc mem pool first mem space*/
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS] ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	space = (uint8_t *)osal_malloc(sizeof(uint8_t) * mp->mem_pool_size);
	if (space == NULL) {
		osal_free(mp->mlist);
		osal_free(mp);
		return NULL;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS] ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_03
	mp->mlist->free_list = (mem_block_t *)osal_malloc(sizeof(mem_block_t));
	if (mp->mlist->free_list == NULL) {
		osal_free(space);
		osal_free(mp->mlist);
		osal_free(mp);
		return NULL;
	}

	mp->mb_pool_head = mb_pool_init(MB_POOL_NUM);
	if (mp->mb_pool_head == NULL) {
		osal_free(mp->mlist->free_list);
		osal_free(space);
		osal_free(mp->mlist);
		osal_free(mp);
		return NULL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	osal_spin_init(&mp->spin_lock);

	mp->mlist->start = space;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	mp->mlist->is_self_create = true;
	mem_space_init(mp, mp->mlist);
	mp->mlist->next = NULL;
	mp->align = align;
	mp->mlist->id = mp->last_id;
	mp->last_id++;

	return mp;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS] ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
mem_pool_t *mem_pool_init_restrict_space(void *start, m_size_t size, uint32_t align)
{
	mem_pool_t *mp;

	if (size > MAX_MEM_SIZE) {
		return NULL;
	}

	if (start == NULL) {
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	mp = (mem_pool_t *)osal_malloc(sizeof(mem_pool_t));
	if (mp == NULL) {
		return NULL;
	}

	mp->last_id = 0;
	mp->total_mem_pool_size = size;
	mp->mem_pool_size = size;
	mp->auto_extend = false;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	mp->mlist = (mem_space_t *)osal_malloc(sizeof(mem_space_t));
	if (mp->mlist == NULL) {
		osal_free(mp);
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
	mp->mlist->free_list = (mem_block_t *)osal_malloc(sizeof(mem_block_t));
	if (mp->mlist->free_list == NULL) {
		osal_free(mp->mlist);
		osal_free(mp);
		return NULL;
	}

	mp->mb_pool_head = mb_pool_init(MB_POOL_NUM);
	if (mp->mb_pool_head == NULL) {
		osal_free(mp->mlist->free_list);
		osal_free(mp->mlist);
		osal_free(mp);
		return NULL;
	}

	osal_spin_init(&mp->spin_lock);

	mp->mlist->start = start;
	mp->mlist->is_self_create = false;
	mem_space_init(mp, mp->mlist);
	mp->mlist->next = NULL;
	mp->align = align;
	mp->mlist->id = mp->last_id;
	mp->last_id++;

	return mp;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS] ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
void *mem_pool_alloc(mem_pool_t *mp, m_size_t wantsize)
{
	mem_space_t *mm = NULL, *mm1 = NULL;
	mem_block_t *_free = NULL, *_not_free = NULL;
	mem_block_t *tmp_mb_pool_head;
	uint32_t gap = 0;
	m_size_t total_needed_size = wantsize;
	uint64_t flags;

	if (mp == NULL) {
		return NULL;
	}

	osal_spin_lock_irqsave(&mp->spin_lock, &flags);
	if (total_needed_size > mp->mem_pool_size) {
		osal_spin_unlock_irqrestore(&mp->spin_lock, &flags);
		return NULL;
	}

	do {
		mm = mp->mlist;
		while (mm != NULL) {
			if (mp->mem_pool_size - mm->alloc_mem < total_needed_size) {
				mm = mm->next;
				continue;
			}

			_free = mm->free_list;
			_not_free = NULL;

			while (_free != NULL) {
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
				if ((uint64_t)(_free->start) % mp->align != 0) {
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
					//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
					gap = mp->align - ((uint64_t)_free->start % mp->align);
				} else {
					gap = 0;
				}

				total_needed_size += gap;
				if (_free->alloc_mem  >= total_needed_size) {
					//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
					if ((_free->alloc_mem - total_needed_size) > 0) {
						_not_free = _free;
						//_free = (mem_block_t *)vmalloc(sizeof(mem_block_t));
						_free = mb_pool_get(mp->mb_pool_head);
						if (_free == NULL) {
							tmp_mb_pool_head = mb_pool_init(MB_POOL_NUM);
							if (tmp_mb_pool_head == NULL) {
								osal_spin_unlock_irqrestore(&mp->spin_lock, &flags);
								return NULL;
							}
							mb_pool_append(mp->mb_pool_head, tmp_mb_pool_head);
							_free = mb_pool_get(mp->mb_pool_head);
						}

						*_free = *_not_free;
						//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
						_free->start += total_needed_size;
						_free->alloc_mem -= total_needed_size;


						// update free_list
						if (_free->prev == NULL) {
							mm->free_list = _free;
							if (_free->next != NULL) {
								_free->next->prev = _free;
							}
						} else {
							_free->prev->next = _free;
							if (_free->next != NULL) {
								_free->next->prev = _free;
							}
						}

						//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
						_not_free->is_free = 0;
						_not_free->alloc_mem = total_needed_size;

					} else {
						_not_free = _free;
						dlinklist_delete(mm->free_list, _not_free);
						//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
						_not_free->is_free = 0;
					}

					//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS] ## violation reason SYSSW_V_20.7_01
					dlinklist_insert_front(mm->alloc_list, _not_free);

					mm->alloc_mem += _not_free->alloc_mem;
					mm->alloc_prog_mem += _not_free->alloc_mem;
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
					//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_02
					_not_free->use_start = (void *)((uint8_t *)_not_free->start + gap);

					osal_spin_unlock_irqrestore(&mp->spin_lock, &flags);
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS] ## violation reason SYSSW_V_11.5_04
					return (void *)((uint8_t *)_not_free->use_start);
				}

				_free = _free->next;
			}

			mm = mm->next;
		}

		if (mp->auto_extend) {
			mm1 = extend_memory_list(mp);
			if (mm1 == NULL) {
				osal_spin_unlock_irqrestore(&mp->spin_lock, &flags);
				return NULL;
			}
			mp->total_mem_pool_size += mp->mem_pool_size;
		}
	} while(mp->auto_extend);

	osal_spin_unlock_irqrestore(&mp->spin_lock, &flags);
	return NULL;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS] ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS] ## violation reason SYSSW_V_8.7_02
bool mem_pool_free(mem_pool_t *mp, void *p)
{
	mem_space_t *mm;
	mem_block_t *ck, *mid;
	uint64_t flags;

	if ((p == NULL) || (mp == NULL)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		return false;
	}

	osal_spin_lock_irqsave(&mp->spin_lock, &flags);
	mm = mp->mlist;
	if (mp->auto_extend) {
		mm = find_memory_list(mp, p);
	}

	ck = NULL;
	for (ck = mm->alloc_list; ck != NULL; ck = ck->next) {
		if (ck->use_start == p)
			break;
	}

	if (ck != NULL) {
		dlinklist_delete(mm->alloc_list, ck);
	} else {
		osal_spin_unlock_irqrestore(&mp->spin_lock, &flags);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		return true;
	}

	for(mid = mm->free_list; mid != NULL; mid = mid->next) {
		if (mid->next != NULL) {
			if ((mid->start < ck->start) && mid->next->start > ck->start) {
				ck->next = mid->next;
				mid->next->prev = ck;
				mid->next = ck;
				ck->prev = mid;
				break;
			}
		} else {
			if (mid->start < ck->start) {
				mid->next = ck;
				ck->prev = mid;
				ck->next = NULL;
				break;
			}
		}

		if (mid->prev == NULL) {
			if (mid->start > ck->start) {
				ck->prev = mid->prev;
				ck->next = mid;
				mid->prev = ck;
				if (mid == mm->free_list) {
					mm->free_list = ck;
				}

				break;
			}
		}
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	ck->is_free = true;

	mm->alloc_mem -= ck->alloc_mem;
	mm->alloc_prog_mem -= ck->alloc_mem;

	merge_free_mem_block(mp, mm, ck);

	osal_spin_unlock_irqrestore(&mp->spin_lock, &flags);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	return true;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS] ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
bool mem_pool_destroy(mem_pool_t *mp)
{
	mem_space_t *mm;
	mem_space_t *mm_next;

	if (mp == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
		return false;
	}

	mb_pool_deinit(mp->mb_pool_head);
	mm = mp->mlist;
	mm_next = NULL;
	while (mm != NULL) {
		if (mm->is_self_create) {
			osal_free(mm->start);
		}
		mm_next = mm;
		mm = mm->next;
		osal_free(mm_next->free_list);
		osal_free(mm_next);
	}

	osal_free(mp);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS] ## violation reason SYSSW_V_10.3_03
	return true;
}
