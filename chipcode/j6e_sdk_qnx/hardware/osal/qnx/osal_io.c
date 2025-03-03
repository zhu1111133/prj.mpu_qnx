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
	osal_list_head_t list_head;
	osal_mutex_t lock;
} osal_iomap_t;

typedef struct osal_map_node {
	uint64_t paddr;
	void *vaddr;
	size_t size;
	osal_list_head_t list_entry;
} osal_map_node_t;

osal_iomap_t *g_map = NULL;
osal_mutex_t init_lock = PTHREAD_MUTEX_INITIALIZER;

static int _osal_map_node_add(uint64_t paddr, void *vaddr, size_t size)
{
	osal_map_node_t *node = osal_malloc(sizeof(osal_map_node_t));

	if (!node) {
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
	osal_list_for_each_entry(node, &g_map->list_head, list_entry) {
		if (vaddr == node->vaddr) {
			size = node->size;
			break;
		}
	}
	osal_mutex_unlock(&g_map->lock);

	return size;
}

int osal_iomap_init(void)
{
	g_map = osal_malloc(sizeof(*g_map));
	if (!g_map) {
		osal_pr_err("Not enough memory\n");
		return -ENOMEM;
	}

	osal_list_head_init(&g_map->list_head);
	osal_mutex_init(&g_map->lock);

	return 0;
}

int osal_iomap_deinit(void)
{
	if (g_map) {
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

	osal_mutex_lock(&init_lock);
	if (!g_map) {
		if (osal_iomap_init()) {
			return NULL;
		}
	}
	osal_mutex_unlock(&init_lock);

	vaddr = (void *)mmap_device_io(size, paddr);
	if (!vaddr) {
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
void osal_iounmap(void *vaddr)
{
	size_t size = 0;
	int ret = 0;

	if (!g_map) {
		osal_pr_err("Please call osal_iomap first\n");
		return;
	}

	size = _osal_map_size_get(vaddr);
	if (size == 0) {
		osal_pr_err("Failed to get memory size with vaddr\n");
		return;
	}

	ret = munmap_device_io((uint64_t)vaddr, size);
	if (ret == -1) {
		osal_pr_err("Failed to unmap memory, vaddr:0x%p\n", vaddr);
		return;
	}

	(void)_osal_map_node_del(vaddr);
}
