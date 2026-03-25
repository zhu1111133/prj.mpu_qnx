/*
 * Copyright 2022, Horizon Robotics
 */
#include <stdint.h>
#include <sys/mman.h>
#include <errno.h>
#include <pthread.h>
#include <osal_list.h>
#include <osal_mutex.h>
#include <osal_alloc.h>
#include <osal_debug.h>
#include <osal_io.h>

typedef struct {
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	osal_list_head_t list_head;
	osal_mutex_t lock;
} osal_iomap_t;

typedef struct osal_map_node {
	uint64_t paddr;
	void *vaddr;
	size_t size;
	osal_list_head_t list_entry;
} osal_map_node_t;

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
osal_iomap_t *g_map = NULL;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
osal_mutex_t init_lock = PTHREAD_MUTEX_INITIALIZER;

static int _osal_map_node_add(uint64_t paddr, void *vaddr, size_t size)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	osal_map_node_t *node = osal_malloc(sizeof(osal_map_node_t));

	if (node == NULL) {
		osal_pr_err("failed to create rb_tree node\n");
		return -ENOMEM;
	}
	node->paddr = paddr;
	node->vaddr = vaddr;
	node->size = size;

	osal_mutex_lock(&g_map->lock);
	osal_list_add(&node->list_entry, &g_map->list_head);
	osal_mutex_unlock(&g_map->lock);

	return 0;
}

static int _osal_map_node_del(void *vaddr)
{
	osal_map_node_t *node = NULL;
	osal_map_node_t *tmp = NULL;

	osal_mutex_lock(&g_map->lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(node, tmp, &g_map->list_head, list_entry) {
		if (vaddr == node->vaddr) {
			osal_list_del(&node->list_entry);
			osal_free(node);
			break;
		}
	}
	osal_mutex_unlock(&g_map->lock);

	return 0;
}

static size_t _osal_map_size_get(void *vaddr)
{
	osal_map_node_t *node = NULL;
	size_t size = 0;

	osal_mutex_lock(&g_map->lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry(node, &g_map->list_head, list_entry) {
		if (vaddr == node->vaddr) {
			size = node->size;
			break;
		}
	}
	osal_mutex_unlock(&g_map->lock);

	return size;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int osal_iomap_init(void)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	g_map = osal_malloc(sizeof(*g_map));
	if (g_map == NULL) {
		osal_pr_err("Not enough memory\n");
		return -ENOMEM;
	}

	osal_list_head_init(&g_map->list_head);
	osal_mutex_init(&g_map->lock);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int osal_iomap_deinit(void)
{
	if (g_map != NULL) {
		osal_free(g_map);
	}

	return 0;
}

/**
 * @brief map the specified physical address to virtual
 *
 * @param[in] paddr physical address
 * @param[in] size memory size
 *
 * @return virutal address pointer.
 */
void *osal_iomap(uint64_t paddr, size_t size)
{
	void *vaddr = NULL;
	int32_t prot = (int32_t)((uint32_t)PROT_READ | (uint32_t)PROT_WRITE | (uint32_t)PROT_NOCACHE);

	osal_mutex_lock(&init_lock);
	if (g_map == NULL) {
		if (osal_iomap_init()) {
			return NULL;
		}
	}
	osal_mutex_unlock(&init_lock);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	vaddr = (void *)mmap_device_memory(NULL, size, prot, 0, paddr);
	if (vaddr == MAP_FAILED) {
		osal_pr_err("Failed to map memory, paddr:0x%lx, size:0x%lx, %s\n", paddr, size, strerror(errno));
		return NULL;
	}

	_osal_map_node_add(paddr, vaddr, size);

	return vaddr;
}

/**
 * @brief unmap the specified virtual address
 *
 * @param[in] vaddr virtual address
 */
// fixme: munmap_device_io need len param, similar case as osal_kmalloc, deal with it later
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
void osal_iounmap(void *vaddr)
{
	size_t size = 0;
	int ret = 0;

	if (g_map == NULL) {
		osal_pr_err("Please call osal_iomap first\n");
		return;
	}

	size = _osal_map_size_get(vaddr);
	if (size == 0UL) {
		osal_pr_err("Failed to get memory size with vaddr\n");
		return;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ret = munmap_device_memory(vaddr, size);
	if (ret == -1) {
		osal_pr_err("Failed to unmap memory, vaddr:0x%p, %s\n", vaddr, strerror(errno));
		return;
	}

	(void)_osal_map_node_del(vaddr);
}
