#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>
//#include <err.h>
#include <debugfs.h>

#include "osal.h"
#include "hbmem.h"
#include "mem_allocator_osal.h"
#include "ion.h"
#include "ion_client.h"
#include "ion_client_log.h"
#include "libhb_smmu.h"

//CD -- client driver
#define CDTAG "[ION_DRV_CLIENT]"
#define PAGE_SIZE_4K    4096
#define SZ_64K				0x00010000
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
#define seq_puts			seq_printf

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define HOBOT_MAX_CFG_REG_NUM	16
#define HOBOT_PHY_PTE_SHIFT       (28U)
#define HOBOT_MIN_SECTION_SIZE    (0x10000000U)
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
static pthread_mutex_t g_smmu_init_mutex = PTHREAD_MUTEX_INITIALIZER;
#endif

#define ION_ISP_RAW_BUFFER_MASK		26
#define ION_ISP_STAT_BUFFER_MASK	27

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t g_smmu_init_flag = 0;

struct ion_platform_heap {
	enum ion_heap_type type;	/**< type of the heap from ion_heap_type enum */
	unsigned int id;	/**< unique identifier for heap. */
	const char *name;	/**< used for debug purposes */
	const char *raw_name; /**< used for debugfs */
	phys_addr_t base;	/**< base address of heap in physical memory if applicable */
	size_t size;	/**< size of the heap in bytes if applicable */
	phys_addr_t align;	/**< Physical address alignment */
	void *priv;		/**< private info passed from the board file */
};

static struct ion_platform_heap g_hobot_heaps[] = {
		{
			.id	= (uint32_t)ION_HEAP_TYPE_SYSTEM,
			.type	= ION_HEAP_TYPE_SYSTEM,
		},
		{
			.id	= (uint32_t)ION_HEAP_TYPE_SYSTEM_CONTIG,
			.type	= ION_HEAP_TYPE_SYSTEM_CONTIG,
		},
		{
			.id	= (uint32_t)ION_HEAP_TYPE_CARVEOUT,
			.type	= ION_HEAP_TYPE_CARVEOUT,
		},
		{
			.id	= (uint32_t)ION_HEAP_TYPE_CHUNK,
			.type	= ION_HEAP_TYPE_CHUNK,
		},
		{
			.id	= (uint32_t)ION_HEAP_TYPE_DMA,
			.type	= ION_HEAP_TYPE_DMA,
		},
		{
			.id     = (uint32_t)ION_HEAP_TYPE_CUSTOM,
			.type   = ION_HEAP_TYPE_CUSTOM,
		},
		{
			.id 	= (uint32_t)ION_HEAP_TYPE_CMA_RESERVED,
			.type	= ION_HEAP_TYPE_CMA_RESERVED,
		},
		{
			.id = (uint32_t)ION_HEAP_TYPE_SRAM_LIMIT,
			.type	= ION_HEAP_TYPE_SRAM_LIMIT,
		},
		{
			.id = (uint32_t)ION_HEAP_TYPE_INLINE_ECC,
			.type	= ION_HEAP_TYPE_INLINE_ECC,
		},
};

static int ion_client_handle_add(struct ion_client *client, struct ion_handle *handle);

#define HOBOT_ION_CLIENT_MEMORY_END		0x1000000000UL
/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief check whether heap range in memory range
 *
 * @param[in] heap_base: the heap start address
 * @param[in] heap_end: the heap end address
 *
 * @retval "0": success
 * @retval "-EINVAL": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_client_check_heap_valid(phys_addr_t heap_base, phys_addr_t heap_end)
{
	//uint64_t i = 0;
	phys_addr_t block_start = 0UL;
	phys_addr_t block_end = HOBOT_ION_CLIENT_MEMORY_END;

	//for_each_mem_range(i, &block_start, &block_end) {
	if ((heap_base > block_start) && (heap_end <= block_end)) {
		return 0;
	} else {
		return -EINVAL;
	}
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t hobot_ion_get_heap_info(struct device_node *rnode, char *heap_name, int32_t heap_id,
				size_t default_size)
{
	struct device_node *hb_node;
	struct resource ion_pool_reserved;
	const char *status;
	int32_t ret = 0;

	hb_node = of_find_compatible_node(rnode, NULL, heap_name);
	if (hb_node != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		status = of_get_property(hb_node, "status", NULL);
		if ((status == NULL) || (strcmp(status, "okay") == 0)
				|| (strcmp(status, "ok") == 0)) {
			if (of_address_to_resource(hb_node, 0, &ion_pool_reserved) == 0) {
				//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
				g_hobot_heaps[heap_id].base
					= ion_pool_reserved.start;
				//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
				g_hobot_heaps[heap_id].size
					= resource_size(&ion_pool_reserved);
				//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
				MEMLOG(INFO, "%s <%s:%d> Reserverd %s MEM start 0x%lx, size 0x%lx\n",
							CDTAG, __FUNCTION__, __LINE__, heap_name,
							g_hobot_heaps[heap_id].base,
							g_hobot_heaps[heap_id].size);
				//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
				ret = hobot_client_check_heap_valid(g_hobot_heaps[heap_id].base,
						g_hobot_heaps[heap_id].base + g_hobot_heaps[heap_id].size);
				if (ret < 0) {
					MEMLOG(ERR, "%s <%s:%d> Hobot ion-pool not in memory range\n",
							CDTAG, __FUNCTION__, __LINE__);
					of_node_put(hb_node);
					return -EINVAL;
				}
			}
		} else {
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			g_hobot_heaps[heap_id].size = default_size;
		}
		of_node_put(hb_node);
	} else {
		(void)of_node_get(rnode);
	}

	return ret;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief prepare the heaps, read the information from dts
 *
 * @param[in] hb_ion: the hobot ion information structure
 *
 * @retval "0": in the carveout heap range
 * @retval "-EINVAL": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */

static int32_t hobot_heaps_prepare(void)
{
	struct device_node *rnode;
	int32_t ret = 0;

	rnode = of_find_node_by_path("/reserved-memory");
	if (rnode == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Hobot ION can't find reserved mem for heaps\n",
				CDTAG, __FUNCTION__, __LINE__);
		return 0;
	}

	ret = hobot_ion_get_heap_info(rnode, "ion-pool", (int32_t)ION_HEAP_TYPE_CARVEOUT,
							(size_t)0UL);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Hobot ion-pool memory range get failed\n",
				CDTAG, __FUNCTION__, __LINE__);
		return ret;
	}

	ret = hobot_ion_get_heap_info(rnode, "ion-carveout", (int32_t)ION_HEAP_TYPE_CMA_RESERVED,
							(size_t)0UL);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Hobot ion-carveout memory range get failed\n",
				CDTAG, __FUNCTION__, __LINE__);
		return ret;
	}

	ret = hobot_ion_get_heap_info(rnode, "ion-sram", (int32_t)ION_HEAP_TYPE_CUSTOM,
							(size_t)0UL);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Hobot ion-sram memory range get failed\n",
				CDTAG, __FUNCTION__, __LINE__);
		return ret;
	}

	ret = hobot_ion_get_heap_info(rnode, "ion-sram-limit", (int32_t)ION_HEAP_TYPE_SRAM_LIMIT,
							(size_t)0UL);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Hobot ion-sram-limit memory range get failed\n",
				CDTAG, __FUNCTION__, __LINE__);
		return ret;
	}

	ret = hobot_ion_get_heap_info(rnode, "ion-inline-ecc", (int32_t)ION_HEAP_TYPE_INLINE_ECC,
							(size_t)0UL);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Hobot ion-inline-ecc memory range get failed\n",
				CDTAG, __FUNCTION__, __LINE__);
		return ret;
	}

	ret = hobot_ion_get_heap_info(rnode, "ion-cma", (int32_t)ION_HEAP_TYPE_DMA,
							(size_t)0UL);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Hobot ion-cma memory range get failed\n",
				CDTAG, __FUNCTION__, __LINE__);
		return ret;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
hbmem_addr_t hbmem_alloc_test(uint32_t size, uint32_t flag, char *label)
{
	hbmem_addr_t tmp_addr;

	tmp_addr = hbmem_alloc(size, flag, label);
	if (tmp_addr != 0ULL) {
		hbmem_free(tmp_addr);
		return tmp_addr;
	}

	return tmp_addr;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t ion_client_version(void)
{
	int32_t version = 0xA0;
	printf("ion client driver verison: %X \n", version);
	return version;
}

static uint64_t ion_client_align_to_usage_flags(uint32_t align)
{
	uint64_t usage_flags = 0LL;

	switch(align) {
		case DEFAULT_ION_ALIGNMENT:
			usage_flags |= (uint64_t)HB_MEM_USAGE_ALLOC_ALIGN_0x10;
			break;
		case ION_ALIGNMENT_0X20:
			usage_flags |= (uint64_t)HB_MEM_USAGE_ALLOC_ALIGN_0x20;
			break;
		case ION_ALIGNMENT_0X40:
			usage_flags |= (uint64_t)HB_MEM_USAGE_ALLOC_ALIGN_0x40;
			break;
		case ION_ALIGNMENT_0X80:
			usage_flags |= (uint64_t)HB_MEM_USAGE_ALLOC_ALIGN_0x80;
			break;
		case ION_ALIGNMENT_0X100:
			usage_flags |= (uint64_t)HB_MEM_USAGE_ALLOC_ALIGN_0x100;
			break;
		default:
			usage_flags |= (uint64_t)HB_MEM_USAGE_ALLOC_ALIGN_0x10;
			break;
	}

	return usage_flags;
}

static int ion_client_handleset_get_free(struct ion_client *client)
{
	int i = 0;

	for (i = 0; i < client->handle_set_num; i++) {
		if (client->handle_set[i].flag == ION_HANDLE_POS_FREE) {
			return i;
		}
	}

	MEMLOG(ERR, "%s <%s:%d> No handle set space left\n", CDTAG, __FUNCTION__, __LINE__);
	return -1;
}

static int ion_client_handleset_occupy(struct ion_handle *handle, int id)
{
	struct ion_client *client = handle->client;

	if (id >= ION_HANDLE_SET_NUM) {
		MEMLOG(ERR, "%s <%s:%d> Invalid id %d\n", CDTAG, __FUNCTION__, __LINE__, id);
		return -1;
	}

	client->handle_set[id].flag = ION_HANDLE_POS_OCCUPY;
	client->handle_set[id].handle_ptr = handle;
	client->handle_set[id].hb_k_ref = 1U;
	client->handle_set[id].hb_iova_ref = 0U;
	handle->id = id;
	MEMLOG(TRACE, "%s <%s:%d> Add handle(0x%lx) to client(0x%lx) with index %d\n",
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		CDTAG, __FUNCTION__, __LINE__, (uint64_t)handle, (uint64_t)client, id);
	return 0;
}


static struct ion_handle * ion_client_handleset_get_one(struct ion_client *client, int id)
{
	if (id >= ION_HANDLE_SET_NUM) {
		MEMLOG(ERR, "%s <%s:%d> Invalid id %d\n", CDTAG, __FUNCTION__, __LINE__, id);
		return NULL;
	}

	if (client->handle_set[id].flag == ION_HANDLE_POS_FREE) {
		MEMLOG(ERR, "%s <%s:%d> Can't get handle by FREE id %d\n", CDTAG, __FUNCTION__, __LINE__, id);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return (struct ion_handle *)client->handle_set[id].handle_ptr;
}

static int ion_client_handleset_release_one(struct ion_handle *handle)
{
	struct ion_client *client = handle->client;
	int id = handle->id;
	int ret = 0;

	if (id >= ION_HANDLE_SET_NUM || id < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid id %d\n", CDTAG, __FUNCTION__, __LINE__, id);
		return -1;
	}

	if (client->handle_set[id].flag == ION_HANDLE_POS_FREE) {
		MEMLOG(ERR, "%s <%s:%d> handle set id %d has been released already\n", CDTAG, __FUNCTION__, __LINE__, id);
		return -1;
	}

	client->handle_set[id].flag = ION_HANDLE_POS_FREE;
	client->handle_set[id].handle_ptr = NULL;
	client->handle_set[id].hb_k_ref = 0U;
	client->handle_set[id].hb_iova_ref = 0U;

	MEMLOG(TRACE, "%s <%s:%d> Remove handle(0x%lx) from client(0x%lx) with index %d\n",
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		CDTAG, __FUNCTION__, __LINE__, (uint64_t)handle, (uint64_t)client, id);

	osal_free(handle);
	return ret;
}

static void ion_client_handleset_release_all(struct ion_client *client)
{
	int i = 0, ret = 0;

	for (i = 0; i < client->handle_set_num; i++) {
		if (client->handle_set[i].flag == ION_HANDLE_POS_OCCUPY) {
			struct ion_handle *handle = NULL;
			hb_mem_common_buf_t *p_com_buf = NULL;

			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			handle = client->handle_set[i].handle_ptr;
			p_com_buf = (hb_mem_common_buf_t *)handle->buffer;

			ret = hb_mem_free_buf(p_com_buf->fd);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> hb_mem_free_buf failed\n", CDTAG, __FUNCTION__, __LINE__);
			}
			osal_free(p_com_buf);
			osal_free(client->handle_set[i].handle_ptr);

			client->handle_set[i].flag = ION_HANDLE_POS_FREE;
			client->handle_set[i].handle_ptr = NULL;
			client->handle_set[i].hb_k_ref = 0U;
		}
	}
}

static bool ion_handle_validate(struct ion_client *client,
				struct ion_handle *handle)
{
	if (client != handle->client) {
		MEMLOG(TRACE, "%s <%s:%d>handle->client(0x%lx) is not equal to requested client(0x%lx).\n",
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			CDTAG, __FUNCTION__, __LINE__, (uint64_t)handle->client, (uint64_t)client);
		return false;
	}

	if (handle->id >= client->handle_set_num) {
		MEMLOG(TRACE, "%s <%s:%d>Wrong handle id %d, that is exceed limit %d\n", \
			CDTAG, __FUNCTION__, __LINE__, handle->id, client->handle_set_num);
		return false;
	}

	if (client->handle_set[handle->id].handle_ptr != handle) {
		MEMLOG(TRACE, "%s <%s:%d>client(0x%lx)'s handle ele(0x%lx) with index %d is diff with input handle(0x%lx). Maybe input handle was a freed handle.\n",
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			CDTAG, __FUNCTION__, __LINE__, (uint64_t)client, (uint64_t)client->handle_set[handle->id].handle_ptr,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			handle->id, (uint64_t)handle);
		return false;
	}

	return true;
}

static struct ion_handle *ion_client_import_dma_buf_with_shareid_fastpath(struct ion_client *client, int32_t share_id)
{
	int i= 0;
	struct ion_handle *handle = NULL;
	hb_mem_common_buf_t *p_com_buf = NULL;

	if (client == NULL) {
		MEMLOG(ERR, "%s <%s:%d>client cannot be null.\n", CDTAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	osal_mutex_lock(&client->lock);
	for (i = 0; i < client->handle_set_num; i++) {
		if (client->handle_set[i].flag == ION_HANDLE_POS_OCCUPY) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			handle = (struct ion_handle *)client->handle_set[i].handle_ptr;
			p_com_buf = (hb_mem_common_buf_t *)handle->buffer;
			if (p_com_buf != NULL) {
				if (p_com_buf->share_id == share_id) {
					break;
				}
			}
		}
	}

	if (i == client->handle_set_num) {
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		osal_mutex_unlock(&client->lock);
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	if (__sync_add_and_fetch(&client->handle_set[i].hb_k_ref, 1) ==  0U) {
		MEMLOG(ERR, "%s <%s:%d> handle id:%d is overflow.\n", CDTAG, __FUNCTION__, __LINE__, i);
		(void)__sync_fetch_and_sub(&client->handle_set[i].hb_k_ref, 1);
		osal_mutex_unlock(&client->lock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_handle *)ERR_PTR(-EFAULT);
	}
	osal_mutex_unlock(&client->lock);

	return handle;
}

static struct ion_handle *ion_client_import_dma_buf_with_shareid_slowpath(struct ion_client *client, int32_t share_id)
{
	int32_t ret = 0;
	struct ion_handle *pseudo_ion_handle = NULL;
	hb_mem_common_buf_t *p_com_buf;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	pseudo_ion_handle = (struct ion_handle*)osal_malloc(sizeof(struct ion_handle));
	if (pseudo_ion_handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> No memory left for pseudo ion handle.\n",
			CDTAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_com_buf = (hb_mem_common_buf_t *)osal_malloc(sizeof(struct hb_mem_common_buf_t));
	if (p_com_buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> No memory left for pseudo ion handle buffer.\n",
			CDTAG, __FUNCTION__, __LINE__);
		osal_free(pseudo_ion_handle);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	memset(p_com_buf, 0, sizeof(hb_mem_common_buf_t));
	ret = hb_mem_import_dma_buf_with_shareid(share_id, p_com_buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Failed to do hb_mem_import_dma_buf_with_shareid.\n",
			CDTAG, __FUNCTION__, __LINE__);
		osal_free(p_com_buf);
		osal_free(pseudo_ion_handle);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	pseudo_ion_handle->client = client;
	pseudo_ion_handle->buffer = (struct ion_buffer *)p_com_buf;
	pseudo_ion_handle->share_id = p_com_buf->share_id;

	osal_mutex_lock(&client->lock);
	ret = ion_client_handle_add(client, pseudo_ion_handle);
	osal_mutex_unlock(&client->lock);
	if (ret) {
		MEMLOG(ERR, "%s <%s:%d> handle add failed[%d].\n", CDTAG, __FUNCTION__, __LINE__, ret);
		(void)hb_mem_free_buf(p_com_buf->fd);
		osal_free(p_com_buf);
		osal_free(pseudo_ion_handle);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		pseudo_ion_handle = (struct ion_handle *)ERR_PTR(ret);
	}

	return pseudo_ion_handle;
}

static int ion_client_handle_add(struct ion_client *client, struct ion_handle *handle)
{
	int id = ion_client_handleset_get_free(client);

	if (id < 0) {
		return -ENOMEM;
	}

	if (ion_client_handleset_occupy(handle, id)) {
		return -ENOMEM;
	}

	return 0;
}

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief create iovmm struct
 *
 * @param[in] dev: corresponding device
 * @param[in] name: domain name
 * @param[in] domain: iommu domian
 *
 * @retval 非Linux errno: succeed
 * @retval other: failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static struct hobot_iovmm *hobot_iovmm_create_single_iovmm(struct device *dev, const char *name)
{
	struct hobot_iovmm *vmm;
	int32_t ret;

#if 0
	if (dev == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Dev is NULL.\n", CDTAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct hobot_iovmm *)ERR_PTR(-EINVAL);
	}

	if (name == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Name is NULL.\n", CDTAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct hobot_iovmm *)ERR_PTR(-EINVAL);
	}
#endif

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	vmm = (struct hobot_iovmm *)osal_malloc(sizeof(*vmm));
	if (vmm == NULL) {
		ret = -ENOMEM;
		/* MEMLOG(ERR, "%s <%s:%d> IOVMM(%s): Failed to create IOVMM (%d).\n",
			CDTAG, __FUNCTION__, __LINE__, name, ret); */
		MEMLOG(ERR, "%s <%s:%d> IOVMM: Failed to create IOVMM (%d).\n",
			CDTAG, __FUNCTION__, __LINE__, ret);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct hobot_iovmm *)ERR_PTR(ret);
	}

	//vmm->domain_name = name;
	//vmm->dev = dev;
	osal_spin_init(&vmm->vmlist_lock);/*PRQA S 3334*//*kernel function*/
	osal_list_head_init(&vmm->vm_list);

	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	/* MEMLOG(TRACE, "%s <%s:%d> IOVMM(%s): Created IOVMM.\n",
			CDTAG, __FUNCTION__, __LINE__, name); */
	MEMLOG(TRACE, "%s <%s:%d> IOVMM: Created IOVMM.\n",
			CDTAG, __FUNCTION__, __LINE__);

	return vmm;
}

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief destroy iovmm struct 
 *
 * @param[in] dev: corresponding device
 * @param[in] vmm: iovmm struct
 *
 * @retval "=0": succeed
 * @retval other: failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_iovmm_destroy_single_iovmm(struct device *dev,
		struct hobot_iovmm *vmm)
{
#if 0
	if (dev == NULL) {
		pr_err("%s: Dev is NULL.\n", __func__);
		return -EINVAL;
	}
#endif
	if (vmm == NULL) {
		dev_err(dev, "%s: vmm is NULL.\n", __func__);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	MEMLOG(TRACE, "%s <%s:%d> IOVMM: Destroy IOVMM.\n", CDTAG, __FUNCTION__, __LINE__);
	osal_free((void *)vmm);

	return 0;
}

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief add the mapping information into vmm
 *
 * @param[in] vmm: the struct for store mapping information
 * @param[in] start: the IO virtual address
 * @param[in] phys: the physical address
 * @param[in] size: the mapping size
 *
 * @retval "=0": failed
 * @retval "!=0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static dma_addr_t add_iovm_region(struct hobot_iovmm *vmm,
					dma_addr_t start, phys_addr_t phys, size_t size, int32_t mmap_flag, int32_t fix_map)
{
	struct hobot_vm_region *region;

	if (vmm == NULL) {
		MEMLOG(ERR, "%s <%s:%d> invalid vmm struct.\n", CDTAG, __FUNCTION__, __LINE__);

		return (dma_addr_t)-EINVAL;
	}

	/* code review D6: Dynamic alloc memory to record mapped iovm region */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	region = (struct hobot_vm_region *)osal_malloc(sizeof(*region));
	if (region == NULL) {
		MEMLOG(ERR, "%s <%s:%d> alloc vmm region failed.\n", CDTAG, __FUNCTION__, __LINE__);
		return (dma_addr_t)-ENOMEM;
	}

	region->start = start;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	region->size = size;
	region->phys = phys;
	region->dummy_size = 0UL;
	region->mmap_flag = mmap_flag;
	region->fix_map_flag = fix_map;

	osal_list_head_init(&region->list);
	osal_list_add(&region->list, &vmm->vm_list);

	return start;
}

/* code review E1: No need to return value */
// call this with lock
/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief remove the mapping information from vmm
 *
 * @param[in] vmm: the struct for store mapping information
 * @param[in] in_iova: the IO virtual address
 * @param[in] size: the mapping size
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
static void remove_iovm_region(const struct hobot_iovmm *vmm,
			dma_addr_t in_iova, size_t size)
{
	struct hobot_vm_region *region, *tmp_region;

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	osal_list_for_each_entry_safe(region, tmp_region, &vmm->vm_list, list) {/*PRQA S 0497*//*pointer manipulation*/
		if ((region->start == in_iova) && (region->size == size)) {
			osal_list_del(&region->list);
			osal_free((void *)region);
			return;
		}
	}
}

// call this with lock
/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief find the mapping information in vmm by iova and size
 *
 * @param[in] vmm: the struct for store mapping information
 * @param[in] in_iova: the IO virtual address
 * @param[in] size: the mapping size
 *
 * @retval region: mapping information struct
 * @retval "NULL": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
static struct hobot_vm_region *find_iovm_region(const struct hobot_iovmm *vmm,
			dma_addr_t in_iova, size_t size)
{
	struct hobot_vm_region *region, *tmp_region;

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	osal_list_for_each_entry_safe(region, tmp_region, &vmm->vm_list, list) {/*PRQA S 0497*//*pointer manipulation*/
		if ((region->start == in_iova) &&
			((region->size - region->dummy_size) == size)) {
			return region;
		}
	}

	return NULL;
}

/*************************************************************************/
/****************  API INTERFACE ******************************************/
/*************************************************************************/
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t hbmem_flag_to_ion_flag(int64_t flags, uint32_t *heap_id_mask, int32_t *port)
{
	uint32_t alloc_flags = 0;
	uint64_t user_flags = ((uint64_t)flags & (uint64_t)HB_MEM_USAGE_TRIVIAL_MASK);
	uint32_t heap_mask;
	uint64_t heap_flags = (uint64_t)flags & (uint64_t)HB_MEM_USAGE_PRIV_MASK;
	int32_t map_prot = PROT_NONE;
	uint64_t port_flags = ((uint64_t)flags & (uint64_t)HB_MEM_USAGE_CPU_READ_MASK) |
		((uint64_t)flags & (uint64_t)HB_MEM_USAGE_CPU_WRITE_MASK);

	if (((uint64_t)user_flags & (uint64_t)HB_MEM_USAGE_CACHED) != 0UL) {
		alloc_flags |= ((uint32_t)ION_FLAG_CACHED | (uint32_t)ION_FLAG_CACHED_NEEDS_SYNC);
	}

	if (((uint64_t)user_flags & (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED) != 0UL) {
		alloc_flags |= (uint32_t)ION_FLAG_INITIALIZED;
	} else if (((uint64_t)user_flags & (uint64_t)HB_MEM_USAGE_MAP_UNINITIALIZED) != 0UL) {
		alloc_flags |= (uint32_t)ION_FLAG_UNINITIALIZED;
	} else {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		MEMLOG(TRACE, "%s <%s:%d> Use uninitialized default\n", CDTAG, __FUNCTION__, __LINE__);
	}

/* 	if (((uint64_t)user_flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0) {
		alloc_flags |= (uint32_t)ION_FLAG_USE_POOL;
	} */

	// alloc flag's high 16 bit meaning:
	// xxxx (vpu/jpu type id)xxxx xx(vpu/jpu instance id)xx xxxx(vpu/jpu memory
	// type)
	//alloc_flags |= (ionType << 12 | instIndex << 6 | memoryType) << 16;

	// now we can only set the module type to bpu to make the heap mask work
	// we should fix this
	//get the ion alloc flags
	user_flags = ((uint64_t)flags & (uint64_t)HB_MEM_USAGE_HW_MASK);
	switch (user_flags) {
		case (uint64_t)HB_MEM_USAGE_HW_CIM:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_CIM << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_PYRAMID:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_PYRAMID << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_GDC:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_GDC << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_STITCH:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_STITCH << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_OPTICAL_FLOW:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_OPTICAL_FLOW << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_BPU:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_BPU << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_BPU << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_ISP:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_ISP << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_DISPLAY:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_DISPLAY << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_VIDEO_CODEC:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_VIDEO_CODEC << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_JPEG_CODEC:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_JPEG_CODEC << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_VDSP:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_VDSP << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_GDC_OUT:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_GDC_OUT << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_IPC:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_IPC << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_PCIE:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_PCIE << ION_MEM_TYPE_BIT_SHIFT);
			break;
		case (uint64_t)HB_MEM_USAGE_HW_YNR:
			alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
				((uint32_t)ION_MEM_TYPE_YNR << ION_MEM_TYPE_BIT_SHIFT);
			break;
		default:
			if ((uint64_t)flags >> PRIVATE_USER_MODULE_MEM_BIT_SHIFT != 0UL) {
				alloc_flags |= (uint32_t)(((uint64_t)flags >> PRIVATE_USER_MODULE_MEM_BIT_SHIFT) << ION_MEM_TYPE_BIT_SHIFT);
			} else {
				alloc_flags |= ((uint32_t)ION_MODULE_TYPE_INTERNAL << ION_MODULE_TYPE_BIT_SHIFT) |
					((uint32_t)ION_MEM_TYPE_OTHER << ION_MEM_TYPE_BIT_SHIFT);
			}
			break;
	}

	//get the heap id mask
	if ((uint64_t)heap_flags == (uint64_t)HB_MEM_USAGE_PRIV_HEAP_DMA) {/* PRQA S 2995,2991 */
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		heap_mask = (uint32_t)ION_HEAP_DMA_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_RESERVED) != 0UL) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		heap_mask = (uint32_t)ION_HEAP_CARVEOUT_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_SRAM) != 0UL) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		heap_mask = (uint32_t)ION_HEAP_CUSTOM_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_2_RESERVED) != 0UL) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		heap_mask = (uint32_t)ION_HEAP_CMA_RESERVED_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT) != 0UL) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		heap_mask = (uint32_t)ION_HEAP_TYPE_SRAM_LIMIT_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC) != 0UL) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		heap_mask = (uint32_t)ION_HEAP_TYPE_INLINE_ECC_MASK;
	} else {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		heap_mask = (uint32_t)ION_HEAP_DMA_MASK;
	}

	*heap_id_mask = heap_mask;

	//get the port for alloc buffer
	if (((port_flags & (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN) != 0UL)) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		map_prot = (int32_t)((uint32_t)map_prot | (uint32_t)PROT_READ);
	}
	if ((port_flags & (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN) != 0UL) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		map_prot = (int32_t)((uint32_t)map_prot | (uint32_t)PROT_WRITE);
	}

	*port = map_prot;

	return alloc_flags;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int64_t ion_flag_to_hbmem_flag(uint32_t ion_flag, uint32_t heap_id_mask, int64_t pool_flag, int64_t prot)
{
	uint64_t flags = 0;
	uint32_t type = 0;
	//ion_flag<-->ion_flag in driver
		//get cache
	if (((ion_flag & (uint32_t)ION_FLAG_CACHED) != 0U) && ((ion_flag & (uint32_t)ION_FLAG_CACHED_NEEDS_SYNC)) != 0U) {
		flags = flags | (uint64_t)HB_MEM_USAGE_CACHED;
	}
		//get initial
	if ((ion_flag & (uint32_t)ION_FLAG_INITIALIZED) != 0U) {
		flags = flags | (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED;
	} else if ((ion_flag & (uint32_t)ION_FLAG_UNINITIALIZED) != 0U) {
		flags = flags | (uint64_t)HB_MEM_USAGE_MAP_UNINITIALIZED;
	} else {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		MEMLOG(TRACE, "%s <%s:%d> Use uninitialized default\n", CDTAG, __FUNCTION__, __LINE__);
	}
		//get module type
	type = (ion_flag >> ION_MEM_TYPE_BIT_SHIFT) & (uint32_t)0xFFFFU;
	switch(type) {
		case (uint32_t)ION_MEM_TYPE_CIM:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_CIM;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_PYRAMID:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_PYRAMID;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_GDC_OUT:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_GDC_OUT;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_GDC:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_GDC;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_STITCH:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_STITCH;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_OPTICAL_FLOW:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_OPTICAL_FLOW;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_BPU:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_BPU;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_ISP:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_ISP;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_DISPLAY:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_DISPLAY;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_VIDEO_CODEC:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_VIDEO_CODEC;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_JPEG_CODEC:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_JPEG_CODEC;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_VDSP:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_VDSP;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_IPC:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_IPC;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_PCIE:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_PCIE;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_YNR:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_HW_YNR;
			break;
		}
		default:
			if ((ion_flag >> ION_MODULE_TYPE_BIT_SHIFT) != 0U) {
				//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
				flags = flags | (uint64_t)((uint64_t)(ion_flag >> ION_MEM_TYPE_BIT_SHIFT) << PRIVATE_USER_MODULE_MEM_BIT_SHIFT);
			}
			break;
	}
	//heap_id_mask
	switch(heap_id_mask) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case (uint32_t)ION_HEAP_CARVEOUT_MASK:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_RESERVED;
			break;
		}
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case (uint32_t)ION_HEAP_CUSTOM_MASK:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_SRAM;
			break;
		}
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case (uint32_t)ION_HEAP_CMA_RESERVED_MASK:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
			break;
		}
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case (uint32_t)ION_HEAP_DMA_MASK:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_DMA;
			break;
		}
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case (uint32_t)ION_HEAP_TYPE_SRAM_LIMIT_MASK:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT;
			break;
		}
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		case (uint32_t)ION_HEAP_TYPE_INLINE_ECC_MASK:
		{
			flags = flags | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC;
			break;
		}
		default:
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			MEMLOG(TRACE, "%s <%s:%d> default use cma heap\n", CDTAG, __FUNCTION__, __LINE__);
			break;
	}
	//pool_flag is from @mem_usage_t, whether use memory pool
	//prot if from @mem_usage_t，read and write flag
	if (0UL != ((uint64_t)prot & (uint64_t)PROT_READ)) {
		flags = flags | (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN;
	}
	if (0UL != ((uint64_t)prot & (uint64_t)PROT_WRITE)) {
		flags = flags | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN;
	}

	if (0UL != (uint64_t)pool_flag)
		flags = flags | ((uint64_t)HB_MEM_USAGE_MEM_POOL);

	MEMLOG(TRACE, "%s <%s:%d> ion_flag 0x%x, heap_id_mask 0x%x, pool_flag 0x%lx, prot 0x%lx. flags=0x%lx\n", 
		CDTAG, __FUNCTION__, __LINE__,  ion_flag, heap_id_mask, pool_flag, prot, flags);
	return (int64_t)flags;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct ion_device *hobot_ion_get_ion_device(void)
{
	struct ion_device * pseudo_ion_device = NULL;

	if (access(HB_MEM_DEVICE, F_OK) == -1) {
		printf("couldn't find ion device '%s'", HB_MEM_DEVICE);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_device *)ERR_PTR(-ENODEV);
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	pseudo_ion_device = (struct ion_device *)osal_malloc(sizeof( struct ion_device));
	if (pseudo_ion_device == NULL) {
		MEMLOG(ERR, "%s <%s:%d> No memory left for pseudo ion device.\n",
			CDTAG, __FUNCTION__, __LINE__);
	}
	return pseudo_ion_device;
}

/**
 * @NO{S21E04C01I}
 * @ASIL{B}
 * @brief create the ion client
 *
 * @param[in] dev: the ion device
 * @param[in] name: the module name
 *
 * @retval "correct_pte": succeed
 * @retval "=-22": invalid parameter
 * @retval "=-12": out of memory
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct ion_client *ion_client_create(struct ion_device *dev,
					const char *name)
{
	int32_t ret = 0;
	struct ion_client *p_ion_client = NULL;

	if (dev == NULL) {
		MEMLOG(ERR, "%s <%s:%d>: Dev cannot be null\n", CDTAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_client *)ERR_PTR(-EINVAL);
	}

	if (name == NULL) {
		MEMLOG(ERR, "%s <%s:%d>: Name cannot be null\n", CDTAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_client *)ERR_PTR(-EINVAL);
	}

	ret = hb_mem_module_open();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> hb_mem_module_open failed\n",
			CDTAG, __FUNCTION__, __LINE__);
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_client *)ERR_PTR(-EFAULT);
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_ion_client = (struct ion_client*)osal_malloc(sizeof(struct ion_client));
	if (p_ion_client == NULL) {
		MEMLOG(ERR, "%s <%s:%d> ion_client_create failed for no memory left.\n",
			CDTAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(void)hb_mem_module_close();
		return (struct ion_client *)ERR_PTR(-ENOMEM);
	}
	memset(p_ion_client, 0, sizeof(struct ion_client));

	p_ion_client->dev = dev;
	(void)snprintf(p_ion_client->name, sizeof(p_ion_client->name), "%s", name);
	//p_ion_client->handles = RB_ROOT;
	//idr_init(&p_ion_client->handle_idr);
	osal_mutex_init(&p_ion_client->lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_ion_client->handle_set = (struct ion_handle_set *)osal_malloc(sizeof(struct ion_handle_set) * (size_t)ION_HANDLE_SET_NUM);
	if (p_ion_client->handle_set == NULL) {
		MEMLOG(ERR, "%s <%s:%d> ion_client_create failed for no memory left.\n",
			CDTAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(void)hb_mem_module_close();
		osal_free(p_ion_client);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_client *)ERR_PTR(-ENOMEM);
	}
	p_ion_client->handle_set_num = ION_HANDLE_SET_NUM;
	MEMLOG(TRACE, "%s ion client created.\n", p_ion_client->name);
	return p_ion_client;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct ion_handle *ion_handle_get_by_id_nolock(struct ion_client *client, int id)
{
	struct ion_handle *handle;

	//handle = idr_find(&client->handle_idr, (unsigned long)id);
	handle = ion_client_handleset_get_one(client, id);
	if (handle == NULL) {
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	return handle;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct ion_handle *ion_alloc(struct ion_client *client, size_t len,
				size_t align, unsigned int heap_id_mask,
				unsigned int flags)
{
	int32_t ret = 0;
	uint64_t usage_flags = 0;//HB_MEM_USAGE_CACHED;
	struct ion_handle *pseudo_ion_handle = NULL;
	hb_mem_common_buf_t *p_com_buf;
	int64_t prot = (int64_t)((uint32_t)PROT_READ | (uint32_t)PROT_WRITE);
	int64_t pool_flag = 0;
	size_t align_size;
	uint32_t type = 0;

	align_size = ALIGN(len, SZ_64K);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	pseudo_ion_handle = (struct ion_handle *)osal_malloc(sizeof(struct ion_handle));
	if (pseudo_ion_handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d> No memory left for pseudo ion handle.\n",
			CDTAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_com_buf = (hb_mem_common_buf_t *)osal_malloc(sizeof(struct hb_mem_common_buf_t));
	if (p_com_buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> No memory left for pseudo ion handle buffer.\n",
			CDTAG, __FUNCTION__, __LINE__);
		osal_free(pseudo_ion_handle);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	memset(p_com_buf, 0, sizeof(hb_mem_common_buf_t));
	#if 0
	if (((flags & (uint32_t)ION_FLAG_INITIALIZED) == 0U) &&
		((flags & (uint32_t)ION_FLAG_UNINITIALIZED) == 0U)) {
		flags = flags | (uint64_t)HB_MEM_USAGE_MAP_UNINITIALIZED;
	}
	#endif

	type = (flags >> ION_MEM_TYPE_BIT_SHIFT) & (uint32_t)ION_MEM_TYPE_MASK;
	switch(type) {
		case ION_ISP_RAW_BUFFER_MASK:
			flags = flags & ~((uint32_t)ION_ISP_RAW_BUFFER_MASK << ION_MEM_TYPE_BIT_SHIFT);
			flags = flags | ((uint32_t)ION_MEM_TYPE_ISP << ION_MEM_TYPE_BIT_SHIFT);
			MEMLOG(TRACE, "%s <%s:%d> change flags from ION_ISP_RAW_BUFFER_MASK to ION_MEM_TYPE_ISP :0x%x\n",
				CDTAG, __FUNCTION__, __LINE__, flags);
			break;
		case ION_ISP_STAT_BUFFER_MASK:
			flags = flags & ~((uint32_t)ION_ISP_STAT_BUFFER_MASK << ION_MEM_TYPE_BIT_SHIFT);
			flags = flags | ((uint32_t)ION_MEM_TYPE_ISP << ION_MEM_TYPE_BIT_SHIFT);
			MEMLOG(TRACE, "%s <%s:%d> change flags from ION_ISP_STAT_BUFFER_MASK to ION_MEM_TYPE_ISP :0x%x\n",
				CDTAG, __FUNCTION__, __LINE__, flags);
			break;
		default:
			//do nothing
			break;
	}

	usage_flags |= (uint64_t)ion_flag_to_hbmem_flag(flags, heap_id_mask, pool_flag, prot);
	usage_flags |= ion_client_align_to_usage_flags((uint32_t)align);

	MEMLOG(TRACE, "%s <%s:%d> usage_flags = 0x%lx >>>>>>>>>>>>>>>>\n",
			CDTAG, __FUNCTION__, __LINE__, usage_flags);

	ret = hb_mem_alloc_com_buf(align_size, (int64_t)usage_flags, p_com_buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Failed to do hb_mem_alloc_com_buf.\n",
			CDTAG, __FUNCTION__, __LINE__);
		osal_free(p_com_buf);
		osal_free(pseudo_ion_handle);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}
	//kref_init(&pseudo_ion_handle->ref);
	//RB_CLEAR_NODE(&pseudo_ion_handle->hb_node);
	pseudo_ion_handle->client = client;
	pseudo_ion_handle->buffer = (struct ion_buffer *)p_com_buf;
	pseudo_ion_handle->share_id = p_com_buf->share_id;

	osal_mutex_lock(&client->lock);
	ret = ion_client_handle_add(client, pseudo_ion_handle);
	osal_mutex_unlock(&client->lock);
	if (ret) {
		MEMLOG(ERR, "%s <%s:%d> handle add failed[%d].\n", CDTAG, __FUNCTION__, __LINE__, ret);
		(void)hb_mem_free_buf(p_com_buf->fd);
		osal_free(p_com_buf);
		osal_free(pseudo_ion_handle);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		pseudo_ion_handle = (struct ion_handle *)ERR_PTR(ret);
	}

	return pseudo_ion_handle;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int ion_phys(struct ion_client *client, int handle_id,
		phys_addr_t *addr, size_t *len)
{
	int ret = 0;
	struct ion_handle *handle;
	hb_mem_common_buf_t *p_com_buf;

	if (client == NULL) {
		MEMLOG(ERR, "%s <%s:%d>client cannot be null.\n",
			CDTAG, __FUNCTION__, __LINE__);
		return -EINVAL;
	}

	if (addr == NULL) {
		MEMLOG(ERR, "%s <%s:%d>addr cannot be null.\n",
			CDTAG, __FUNCTION__, __LINE__);
		return -EINVAL;
	}

	if (len == NULL) {
		MEMLOG(ERR, "%s <%s:%d>len cannot be null.\n",
			CDTAG, __FUNCTION__, __LINE__);
		return -EINVAL;
	}

	osal_mutex_lock(&client->lock);

	handle = ion_handle_get_by_id_nolock(client, handle_id);
	if (IS_ERR(handle)) {
		osal_mutex_unlock(&client->lock);
		MEMLOG(ERR, "%s <%s:%d>find ion handle failed [%ld].", CDTAG, __FUNCTION__, __LINE__, PTR_ERR(handle));
		return (int)PTR_ERR(handle);
	}

	p_com_buf = (hb_mem_common_buf_t *)handle->buffer;
#if 0
	*len = p_com_buf->size;
#else
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	*len = (((p_com_buf->size) + (PAGE_SIZE_4K - 1UL)) & ~(PAGE_SIZE_4K - 1UL));// PAGE_ALIGN(p_com_buf->size);
#endif
	*addr = p_com_buf->phys_addr;

	osal_mutex_unlock( &client->lock);
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void *ion_map_kernel(struct ion_client *client, struct ion_handle *handle)
{
	void *vaddr;
	hb_mem_common_buf_t *p_com_buf;

	if (client == NULL || handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d>client or handle cannot be null.\n",
			CDTAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);
	}

	osal_mutex_lock(&client->lock);
	if (!ion_handle_validate(client, handle)) {
		MEMLOG(ERR, "%s <%s:%d> invalid handle passed to map_kernel.\n",
			CDTAG, __FUNCTION__, __LINE__);
		osal_mutex_unlock(&client->lock);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-EINVAL);
	}
	p_com_buf = (hb_mem_common_buf_t *)handle->buffer;
	vaddr = p_com_buf->virt_addr;
	osal_mutex_unlock(&client->lock);

	return vaddr;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int ion_share_dma_buf_fd(struct ion_client *client, struct ion_handle *handle)
{
	hb_mem_common_buf_t *p_com_buf = NULL;
	int hb_fd;

	if (client == NULL || handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d>client or handle cannot be null.\n",
			CDTAG, __FUNCTION__, __LINE__);
		return -EINVAL;
	}

	osal_mutex_lock(&client->lock);
	if (!ion_handle_validate(client, handle)) {
		MEMLOG(ERR, "%s <%s:%d> invalid handle passed to ion_share_dma_buf_fd.\n",
			CDTAG, __FUNCTION__, __LINE__);
		osal_mutex_unlock(&client->lock);
		return -EINVAL;
	}
	p_com_buf = (hb_mem_common_buf_t *)handle->buffer;
	if (__sync_add_and_fetch(&client->handle_set[handle->id].hb_k_ref, 1) ==  0U) {
		MEMLOG(ERR, "%s <%s:%d> handle id:%d is overflow.\n", CDTAG, __FUNCTION__, __LINE__, handle->id);
		(void)__sync_fetch_and_sub(&client->handle_set[handle->id].hb_k_ref, 1);
		osal_mutex_unlock(&client->lock);
		return -EFAULT;
	}
	osal_mutex_unlock(&client->lock);
	hb_fd = p_com_buf->fd;
	MEMLOG(TRACE, "%s <%s:%d> phys_addr:fd = <0x%lx>:<%x>.\n",
			CDTAG, __FUNCTION__, __LINE__, p_com_buf->phys_addr, hb_fd);

	return hb_fd;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct ion_handle *ion_import_dma_buf(struct ion_client *client, int fd)
{
	int i= 0;
	struct ion_handle *handle = NULL;
	hb_mem_common_buf_t *p_com_buf = NULL;

	if (client == NULL) {
		MEMLOG(ERR, "%s <%s:%d>client cannot be null.\n",
			CDTAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	osal_mutex_lock(&client->lock);
	for (i = 0; i < client->handle_set_num; i++) {
		if (client->handle_set[i].flag == ION_HANDLE_POS_OCCUPY) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			handle = (struct ion_handle *)client->handle_set[i].handle_ptr;
			p_com_buf = (hb_mem_common_buf_t *)handle->buffer;
			if (p_com_buf != NULL) {
				if (p_com_buf->fd == fd) {
					break;
				}
			}
		}
	}

	if (i == client->handle_set_num) {
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		MEMLOG(ERR, "%s <%s:%d> can't find handle with fd:%d.\n", CDTAG, __FUNCTION__, __LINE__, fd);
		osal_mutex_unlock(&client->lock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	if (__sync_add_and_fetch(&client->handle_set[i].hb_k_ref, 1) ==  0U) {
		MEMLOG(ERR, "%s <%s:%d> handle id:%d is overflow.\n", CDTAG, __FUNCTION__, __LINE__, i);
		(void)__sync_fetch_and_sub(&client->handle_set[i].hb_k_ref, 1);
		osal_mutex_unlock(&client->lock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_handle *)ERR_PTR(-EFAULT);
	}
	osal_mutex_unlock(&client->lock);

	return handle;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct ion_handle *ion_import_dma_buf_with_shareid(struct ion_client *client, int32_t share_id)
{
	struct ion_handle *handle = NULL;

	handle = ion_client_import_dma_buf_with_shareid_fastpath(client, share_id);
	if (!IS_ERR(handle)) {
		return handle;
	}

	return ion_client_import_dma_buf_with_shareid_slowpath(client, share_id);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t ion_check_in_heap_carveout(phys_addr_t start, size_t size)
{
	struct ion_platform_heap *cvt = &g_hobot_heaps[ION_HEAP_TYPE_CARVEOUT];
	struct ion_platform_heap *cma_reserved = &g_hobot_heaps[ION_HEAP_TYPE_CMA_RESERVED];
	struct ion_platform_heap *dma = &g_hobot_heaps[ION_HEAP_TYPE_DMA];
	phys_addr_t end_addr = start + size;

	if ((start == 0ULL) || (size == 0UL)) {
		MEMLOG(ERR, "%s <%s:%d>invalid input parameter, start: 0x%lx, size: 0x%lx.\n",
			CDTAG, __FUNCTION__, __LINE__, start, size);
		return -EINVAL;
	}

	//rolling
	if (start > end_addr) {
		MEMLOG(ERR, "invalid input parameter, start: 0x%lx, size: 0x%lx\n", start, size);
		return -EINVAL;
	}

	if ((start < cvt->base || end_addr > cvt->base + cvt->size)
		&& (start < cma_reserved->base || end_addr > cma_reserved->base + cma_reserved->size)
		&& (start < dma->base || end_addr > dma->base + dma->size)) {
		return -EINVAL;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void ion_unmap_kernel(struct ion_client *client, struct ion_handle *handle)
{
	//int ret = 0;
	//hb_mem_common_buf_t *p_com_buf;

	if (client == NULL || handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d>client or handle cannot be null.\n",
			CDTAG, __FUNCTION__, __LINE__);
		return;
	}

	//osal_mutex_lock(&client->lock);
	//p_com_buf = (hb_mem_common_buf_t *)handle->buffer;
	//p_com_buf->virt_addr= NULL;
	//osal_mutex_unlock(&client->lock);

}

static void ion_client_handle_destroy(struct ion_handle *handle)
{
	ion_client_handleset_release_one(handle);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void ion_free(struct ion_client *client, struct ion_handle *handle)
{
	int ret = 0;
	hb_mem_common_buf_t *p_com_buf;

	if (client == NULL || handle == NULL) {
		MEMLOG(ERR, "%s <%s:%d>client or handle cannot be null.\n", CDTAG, __FUNCTION__, __LINE__);
		return;
	}

	osal_mutex_lock(&client->lock);
	if (!ion_handle_validate(client, handle)) {
		MEMLOG(TRACE, "%s <%s:%d> invalid handle passed to ion_free.\n", CDTAG, __FUNCTION__, __LINE__);
		osal_mutex_unlock(&client->lock);
		return;
	}
	if (__sync_sub_and_fetch(&client->handle_set[handle->id].hb_k_ref, 1) == 0U) {
		p_com_buf = (hb_mem_common_buf_t *)handle->buffer;
		ret = hb_mem_free_buf(p_com_buf->fd);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> hb_mem_free_buf failed\n", CDTAG, __FUNCTION__, __LINE__);
		}
		osal_free(p_com_buf);
		ion_client_handle_destroy(handle);
	}
	osal_mutex_unlock(&client->lock);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void ion_client_destroy(struct ion_client *client)
{
	int ret = 0;

	if (client == NULL) {
		MEMLOG(ERR, "%s <%s:%d> client cannot be nul.\n", CDTAG, __FUNCTION__, __LINE__);
		return;
	}

	osal_mutex_lock(&client->lock);
	#if 0
	while ((n = rb_first(&client->handles)) != NULL) {
		struct ion_handle *handle = rb_entry(n, struct ion_handle, hb_node);
		//ion_share_pool_notify(dev, handle->share_id, -1, 0, 0);
		ion_client_handle_destroy(handle);
	}
	#else
	ion_client_handleset_release_all(client);
	#endif
	osal_mutex_unlock(&client->lock);

	//idr_destroy(&client->handle_idr);
	osal_free(client->handle_set);
	osal_free(client);

	ret = hb_mem_module_close();
	if (ret != 0) {
		printf("hb_mem_module_close failed\n");
	}

}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static dma_addr_t hobot_smmu_get_static_mapping(struct smmu_client *p_smmu_client,
			phys_addr_t phys, size_t size)
{
	dma_addr_t vaddr = 0UL;
	int32_t i = 0;

	for(i = 0; (uint32_t)i < p_smmu_client->mapping_entries_num; i++) {
		if ((phys >= p_smmu_client->entries[i].fixed_paddr) &&
			(phys < (p_smmu_client->entries[i].fixed_paddr + p_smmu_client->entries[i].mapping_len))) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
			vaddr = phys - p_smmu_client->entries[i].fixed_paddr + p_smmu_client->entries[i].fixed_vaddr;
#else
			if (((phys + size) > p_smmu_client->entries[i].fixed_paddr) &&
				((phys + size) <= (p_smmu_client->entries[i].fixed_paddr + p_smmu_client->entries[i].mapping_len))) {
				vaddr = phys - p_smmu_client->entries[i].fixed_paddr + p_smmu_client->entries[i].fixed_vaddr;
			}
#endif
		}
	}

	return vaddr;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t ion_iommu_map_ion_fd(struct device *dev, struct ion_dma_buf_data *dma,
	struct ion_client *client, int32_t hb_fd, int32_t iommu_prot)
{
	struct ion_handle *handle;

	if ((dev == NULL) || (dma == NULL) || (client == NULL)) {
		MEMLOG(ERR, "%s <%s:%d>Invalid input parameters, dev: 0x%lx, dma: 0x%lx, client: 0x%lx!\n",
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			CDTAG, __FUNCTION__, __LINE__, (uint64_t)dev, (uint64_t)dma, (uint64_t)client);
		return -EINVAL;
	}

	handle = ion_import_dma_buf(client, hb_fd);
	if (IS_ERR_OR_NULL((void *)handle)) {
		MEMLOG(ERR, "%s <%s:%d>ion_import_dma_buf(fd=%d) failed: %ld\n",\
			CDTAG, __FUNCTION__, __LINE__, hb_fd, PTR_ERR((void *)handle));
		return (int32_t)PTR_ERR(handle);
	}

	return ion_iommu_map_ion_handle(dev, dma, client, handle, iommu_prot);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void ion_iommu_unmap_ion_fd(struct device *dev, struct ion_dma_buf_data *dma)
{
	struct ion_handle *handle;
	struct ion_client *client;

	if ((dma == NULL) || (dev == NULL)) {
		MEMLOG(ERR, "%s <%s:%d>Invalid input parameters! dma: 0x%lx, dev: 0x%lx\n",
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				CDTAG, __FUNCTION__, __LINE__, (uint64_t)dma, (uint64_t)dev);
		return;
	}

	handle = dma->ion_handle;
	client = dma->client;

	if ((handle == NULL) || (client== NULL)) {
		MEMLOG(ERR, "%s <%s:%d>Invalid input parameters! ion_handle: 0x%lx, client: 0x%lx\n",
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				CDTAG, __FUNCTION__, __LINE__, (uint64_t)handle, (uint64_t)client);
		return;
	}
	ion_iommu_unmap_ion_handle(dev, dma);
	ion_free(client, handle);
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t ion_iommu_map_ion_handle(struct device *dev, struct ion_dma_buf_data *dma,
			struct ion_client *client, struct ion_handle *handle, int32_t iommu_prot)
{
	phys_addr_t paddr = 0ULL;
	dma_addr_t vaddr;
	size_t len = 0UL;
	int ret;
	dma_addr_t ret_vaddr;
	struct hobot_iovmm *vmm = NULL;
	unsigned long flags;

	if ((dev == NULL) || (dma == NULL) || (client == NULL) || (handle == NULL)) {
		MEMLOG(ERR, "%s <%s:%d>Invalid input parameters! dev: 0x%lx, dma: 0x%lx, client: 0x%lx, handle: 0x%lx \n",
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				CDTAG, __FUNCTION__, __LINE__, (uint64_t)dev, (uint64_t)dma, (uint64_t)client, (uint64_t)handle);
		return -EINVAL;
	}

	if (handle->buffer == NULL) {
		MEMLOG(ERR, "%s <%s:%d>Invalid input parameters! buffer: 0x%lx \n",
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			CDTAG, __FUNCTION__, __LINE__, (uint64_t)handle->buffer);
		return -EINVAL;
	}

	dma->ion_handle = handle;
	dma->client = client;

	ret = ion_phys(client, handle->id, &paddr, &len);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d>ion_iommu_map_ion_handle: ion_phys failed\n", CDTAG, __FUNCTION__, __LINE__);
		return -ENODEV;
	}

	MEMLOG(TRACE, "%s <%s:%d>handle->id:%d, paddr:0x%lx, len:%ld \n",\
				CDTAG, __FUNCTION__, __LINE__, handle->id, (uint64_t)paddr, len);
	if (client->smmu == NULL) {
		dma->dma_addr = paddr;
		dma->len = len;
		return 0;
	}

	if (client->smmu->inited == 0) {
		dma->dma_addr = paddr;
		dma->len = len;
		return 0;
	}

	if ((client->smmu->mapping_method & HOBOT_SMMU_DYNAMIC_MAPPING) == 0U) {
		vaddr = hobot_smmu_get_static_mapping(client->smmu, paddr, len);
		if (vaddr == 0UL) {
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			MEMLOG(ERR, "%s <%s:%d>Get wrong vaddr: 0x%lx with paddr:0x%lx\n", CDTAG, __FUNCTION__, __LINE__, (uint64_t)vaddr, paddr);
			return -EFAULT;
		}
	} else {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		vaddr = (dma_addr_t)ion_map_kernel(client, handle);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (IS_ERR_OR_NULL((void *)vaddr)) {
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			MEMLOG(ERR, "%s <%s:%d>Get wrong vaddr: 0x%lx \n", CDTAG, __FUNCTION__, __LINE__, (uint64_t)vaddr);
			return -EFAULT;
		}
		//add mapping
		if (__sync_fetch_and_add(&client->handle_set[handle->id].hb_iova_ref, 1) ==  0U) {
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			ret = client->smmu->smmu_mapping_one(client->smmu, iommu_prot, paddr, len, (uint64_t)vaddr);
			if (ret < 0) {
				MEMLOG(ERR, "%s <%s:%d>smmu mapping failed: ret %d, errno %d (%s)\n", \
					CDTAG, __FUNCTION__, __LINE__, ret, errno, strerror(errno));
				(void)__sync_sub_and_fetch(&client->handle_set[handle->id].hb_iova_ref, 1);
				return ret;
			}
		}
	}

	//add mapping region
	vmm = client->smmu->vmm;
	osal_spin_lock_irqsave(&vmm->vmlist_lock, &flags);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ret_vaddr = add_iovm_region(vmm, (dma_addr_t)vaddr, paddr, len, 0, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (ret_vaddr != (dma_addr_t)vaddr) {
		osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);
		MEMLOG(ERR, "%s <%s:%d>smmu mapping region add failed, vaddr_in:0x%llx, paddr:0x%llx, len:0x%lx, return_vaddr:0x%llx\n",
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			CDTAG, __FUNCTION__, __LINE__, (dma_addr_t)vaddr, paddr, len, ret_vaddr);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if ((client->smmu->mapping_method & HOBOT_SMMU_DYNAMIC_MAPPING) != 0U) {
			if (__sync_sub_and_fetch(&client->handle_set[handle->id].hb_iova_ref, 1) == 0U) {
				client->smmu->smmu_unmap_one(client->smmu, (uint64_t)vaddr, len);
			}
		}
		return (int32_t)ret_vaddr;
	}
	vmm->num_map++;
	osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	dma->dma_addr = (dma_addr_t)vaddr;
	dma->len = len;
	MEMLOG(TRACE, "%s <%s:%d>handle->id:%d, paddr:0x%lx, dma_addr:0x%lx, len:%ld\n", \
			CDTAG, __FUNCTION__, __LINE__, handle->id, (uint64_t)paddr, (uint64_t)dma->dma_addr, len);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void ion_iommu_unmap_ion_handle(struct device *dev, struct ion_dma_buf_data *dma)
{
	struct smmu_client *p_smmu_client;
	struct hobot_vm_region *region = NULL;
	struct hobot_iovmm *vmm = NULL;
	unsigned long flags;

	if ((dma == NULL) || (dev == NULL)) {
		MEMLOG(ERR, "%s <%s:%d>Invalid input parameters! dma: 0x%lx, dev: 0x%lx\n",
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				CDTAG, __FUNCTION__, __LINE__, (uint64_t)dma, (uint64_t)dev);
		return;
	}

	if ((dma->ion_handle == NULL) || (dma->client == NULL)) {
		MEMLOG(ERR, "%s <%s:%d>Invalid input parameters! ion_handle: 0x%lx, client: 0x%lx\n",
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				CDTAG, __FUNCTION__, __LINE__, (uint64_t)dma->ion_handle, (uint64_t)dma->client);
		return;
	}

	if (dma->client->smmu == NULL) {
		(void)memset((void *)dma, 0, sizeof(struct ion_dma_buf_data));
		return;
	}

	p_smmu_client = dma->client->smmu;

	if (p_smmu_client->inited == 0) {
		(void)memset((void *)dma, 0, sizeof(struct ion_dma_buf_data));
		return;
	}

	vmm = p_smmu_client->vmm;
	osal_spin_lock_irqsave(&vmm->vmlist_lock, &flags);
	region = find_iovm_region(vmm, dma->dma_addr, dma->len);
	if (region == NULL) {
		osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);
		MEMLOG(ERR, "%s <%s:%d>Can't find vmm region 0x%llx 0x%lx\n",
				CDTAG, __FUNCTION__, __LINE__, dma->dma_addr, dma->len);
		return;
	}
	remove_iovm_region(p_smmu_client->vmm, dma->dma_addr, dma->len);
	vmm->num_unmap++;
	osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);

	if ((p_smmu_client->mapping_method & HOBOT_SMMU_DYNAMIC_MAPPING) != 0U) {
		if (__sync_sub_and_fetch(&dma->client->handle_set[dma->ion_handle->id].hb_iova_ref, 1) == 0U) {
			p_smmu_client->smmu_unmap_one(p_smmu_client, dma->dma_addr, dma->len);
		}
	}

	(void)memset((void *)dma, 0, sizeof(struct ion_dma_buf_data));
}

/**
 * @NO{S17E08C01I}
 * @ASIL{B}
 * @brief Map physical address
 *
 * @param[in] dev: corresponding device
 * @param[in] phys_addr: physical address
 * @param[in] size: map size
 * @param[out] iova: Mapped IO virtual address
 * @param[in] iommu_prot: iommu map Attributes
 *
 * @retval "=0": succeed
 * @retval "!=0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t ion_iommu_map_ion_phys(struct device *dev,
		phys_addr_t phys_addr, size_t size, dma_addr_t *hb_iova, int32_t iommu_prot)
{
	int32_t ret = 0;
	struct smmu_client *p_smmu_client = NULL;
	dma_addr_t vaddr, ret_vaddr;
	struct hobot_iovmm *vmm = NULL;
	unsigned long flags;
	size_t align_size;

	if ((dev == NULL) || (hb_iova == NULL) || (size == 0U)) {
		MEMLOG(ERR, "%s <%s:%d>Invalid input parameters! dev: 0x%lx, iova: 0x%lx, size: 0x%lx\n",
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				CDTAG, __FUNCTION__, __LINE__, (uint64_t)dev, (uint64_t)hb_iova, size);
		return -EINVAL;
	}

	align_size = ALIGN(size, SZ_64K);
	ret = ion_check_in_heap_carveout(phys_addr, align_size);
	if (ret != 0) {
		MEMLOG(WARN, "%s <%s:%d>Invalid paddr:0x%lx, size = 0x%lx, not in ion heap range\n", \
			CDTAG, __FUNCTION__, __LINE__, phys_addr, align_size);
		return -EINVAL;
	}
	if (NULL == dev->iommu) {
		MEMLOG(WARN, "%s <%s:%d>No smmu handle found\n", CDTAG, __FUNCTION__, __LINE__);
		*hb_iova = phys_addr;
		return 0;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_smmu_client = (struct smmu_client *)dev->iommu->priv;
	if (0 == p_smmu_client->inited) {
		MEMLOG(WARN, "%s <%s:%d>smmu handle is not inited\n", CDTAG, __FUNCTION__, __LINE__);
		return -EINVAL;
	}

	if ((p_smmu_client->mapping_method & HOBOT_SMMU_DYNAMIC_MAPPING) == 0U) {
		vaddr = hobot_smmu_get_static_mapping(p_smmu_client, phys_addr, align_size);
		if (vaddr == 0UL) {
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			MEMLOG(ERR, "%s <%s:%d>Get wrong vaddr: 0x%lx \n", CDTAG, __FUNCTION__, __LINE__, (uint64_t)vaddr);
			return -EFAULT;
		}
	} else {
		ret = p_smmu_client->smmu_map_phys(p_smmu_client, phys_addr, &vaddr, iommu_prot, align_size);
		if (ret) {
			return -EFAULT;
		}
	}

	//add mapping region
	vmm = p_smmu_client->vmm;
	osal_spin_lock_irqsave(&vmm->vmlist_lock, &flags);
	ret_vaddr = add_iovm_region(p_smmu_client->vmm, vaddr, phys_addr, align_size, 1, 0);
	if (ret_vaddr != (dma_addr_t)vaddr) {
		osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);
		MEMLOG(ERR, "%s <%s:%d>smmu mapping region add failed, vaddr_in:0x%llx, paddr:0x%llx, len:0x%lx, return_vaddr:0x%llx\n",
			CDTAG, __FUNCTION__, __LINE__, vaddr, phys_addr, align_size, ret_vaddr);
		if ((p_smmu_client->mapping_method & HOBOT_SMMU_DYNAMIC_MAPPING) != 0U) {
			p_smmu_client->smmu_unmap_phys(p_smmu_client, vaddr, align_size);
		}
		return (int32_t)ret_vaddr;
	}
	vmm->num_map++;
	osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);
	*hb_iova = vaddr;

	MEMLOG(TRACE, "%s <%s:%d>paddr:0x%lx, dma_addr:0x%lx, len:%ld\n",
			CDTAG, __FUNCTION__, __LINE__, phys_addr, vaddr, align_size);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void ion_iommu_unmap_ion_phys(struct device *dev, dma_addr_t hb_iova, size_t size)
{
	struct smmu_client *p_smmu_client = NULL;
	struct hobot_vm_region *region = NULL;
	struct hobot_iovmm *vmm = NULL;
	unsigned long flags;
	size_t align_size;

	if ((dev == NULL) || (hb_iova == 0ULL) || (size == 0U)) {
		MEMLOG(ERR, "%s <%s:%d>Invalid input parameters! dev: 0x%lx, iova: 0x%lx, size: 0x%lx\n",
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				CDTAG, __FUNCTION__, __LINE__, (uint64_t)dev, hb_iova, size);
		return;
	}

	if (NULL == dev->iommu) {
		MEMLOG(WARN, "%s <%s:%d>No smmu handle found\n", CDTAG, __FUNCTION__, __LINE__);
		return;
	}

	align_size = ALIGN(size, SZ_64K);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_smmu_client = (struct smmu_client *)dev->iommu->priv;
	if (0 == p_smmu_client->inited) {
		MEMLOG(WARN, "%s <%s:%d>smmu handle is not inited\n", CDTAG, __FUNCTION__, __LINE__);
		return;
	}

	vmm = p_smmu_client->vmm;
	osal_spin_lock_irqsave(&vmm->vmlist_lock, &flags);
	region = find_iovm_region(vmm, hb_iova, align_size);
	if (region == NULL) {
		osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);
		MEMLOG(ERR, "%s <%s:%d>Can't find vmm region iova: 0x%llx size: 0x%lx\n",
				CDTAG, __FUNCTION__, __LINE__, hb_iova, align_size);
		return;
	}

	remove_iovm_region(p_smmu_client->vmm, hb_iova, align_size);
	vmm->num_unmap++;
	osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);

	if ((p_smmu_client->mapping_method & HOBOT_SMMU_DYNAMIC_MAPPING) != 0U) {
		p_smmu_client->smmu_unmap_phys(p_smmu_client, hb_iova, align_size);
	}
}

/**
 * @NO{S17E08C01I}
 * @ASIL{B}
 * @brief reset all the mapping information for device
 *
 * @param[in] dev: the master device structure
 *
 * @return "0":success
 * @return "<0":fail
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t ion_iommu_reset_mapping(struct device *dev)
{
	int32_t ret = 0;
	struct hobot_iovmm *vmm;
	unsigned long flags;
	struct hobot_vm_region *region, *tmp_region;
	struct smmu_client *p_smmu_client = NULL;
	uint32_t fix_map_count = 0;

	if (dev == NULL) {
		MEMLOG(ERR, "%s <%s:%d>Invalid input parameters\n", CDTAG, __FUNCTION__, __LINE__);
		return -ENODEV;
	}

	if (NULL == dev->iommu) {
		MEMLOG(ERR, "%s <%s:%d>No smmu handle found\n", CDTAG, __FUNCTION__, __LINE__);
		return -ENODEV;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_smmu_client = (struct smmu_client *)dev->iommu->priv;
	if (0 == p_smmu_client->inited) {
		MEMLOG(WARN, "%s <%s:%d>smmu handle is not inited\n", CDTAG, __FUNCTION__, __LINE__);
		return ret;
	}

	vmm = p_smmu_client->vmm;
	if (vmm == NULL) {
		dev_err(dev, "%s: invalid vmm struct\n", __func__);
		return -EINVAL;
	}

	MEMLOG(TRACE, "%s <%s:%d> IOVMM: Reset all mapping\n", CDTAG, __FUNCTION__, __LINE__);

	osal_spin_lock_irqsave(&vmm->vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	osal_list_for_each_entry_safe(region, tmp_region, &vmm->vm_list, list) {/*PRQA S 0497*//*pointer manipulation*/
		if (region->fix_map_flag != 0) {
			fix_map_count++;
			continue;
		}

		if ((p_smmu_client->mapping_method & HOBOT_SMMU_DYNAMIC_MAPPING) != 0U) {
			if (region->mmap_flag != 0) {
				p_smmu_client->smmu_unmap_phys(p_smmu_client, region->start, region->size - region->dummy_size);
			} else {
				p_smmu_client->smmu_unmap_one(p_smmu_client, region->start, region->size - region->dummy_size);
			}
		}
		osal_list_del(&region->list);
		osal_free((void *)region);
	}
	vmm->num_map = fix_map_count;
	vmm->num_unmap = 0;
	osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/

	return ret;
}
/*
     #################### smmu client driver ###############################
*/
/* static int32_t smmu_add_device(struct smmu_object *sop, uint64_t dev_mmio_addr, uint64_t dev_mmio_size)
{
	int result = 0;
	int ret = 0;

	result = smmu_device_add_mmio(sop, dev_mmio_addr, (uint32_t)dev_mmio_size);
	if (0 == result) {
		MEMLOG(INFO, "%s <%s:%d>smmu_device_add_mmio success: (0x%lx, +0x%lx) \n", \
			CDTAG, __FUNCTION__, __LINE__, dev_mmio_addr, dev_mmio_size);
	} else {
		if (result > 0) {
			MEMLOG(WARN, "%s <%s:%d>smmu_device_add_mmio success: ret is %d, you should do more\n", \
				CDTAG, __FUNCTION__, __LINE__, result);
		}
		if (result == EBUSY) {
			MEMLOG(ERR, "%s <%s:%d>smmu_device_add_mmio: obj is busy and owned by another smmuman clinet\n",\
				CDTAG, __FUNCTION__, __LINE__);
		}
		if (result == ENOENT) {
			MEMLOG(ERR, "%s <%s:%d>smmu_device_add_mmio: mmuman service doesn't know which SMMU unit controls the device being added\n",
				CDTAG, __FUNCTION__, __LINE__);
		}
		ret = -1;
	}

	return ret;
} */
//usually flags is SMF_READ|SMF_WRITE
static int32_t smmu_mapping_one(struct smmu_client *client, uint32_t flags, uint64_t phy_addr, uint64_t len, uint64_t vaddr)
{
	// struct smmu_map_entry entry;

	// entry.phys = (uint64_t)vaddr;
	// entry.len = len;
	// return smmu_mapping_add(client->sop, flags | (uint32_t)SMF_TARGET, 0, 1, &entry, phy_addr);
	int32_t i = 0, j = 0;
	int32_t ret = 0;

	for (i = 0; (uint32_t)i < client->client_dev_num; i++) {
		MEMLOG(TRACE, "%s <%s:%d> ready to map sid:%d, i:%d, phy_addr:0x%lx, vaddr:0x%lx, size:0x%lx\n",
				CDTAG, __FUNCTION__, __LINE__, client->sid[i], i, phy_addr, vaddr, len);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		ret = hobot_smmu_map_pages(client->sid[i], phy_addr, vaddr, len, flags);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> failed to map phys:0x%lx to vaddr:0x%lx, size:0%lx, i:%d\n",
				CDTAG, __FUNCTION__, __LINE__, phy_addr, vaddr, len, i);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto unmap_pages;
		}
	}

	return ret;
unmap_pages:
	for (j = 0; j < i; j++) {
		(void)hobot_smmu_unmap_pages(client->sid[j], vaddr, len);
	}

	return ret;
}

static int32_t smmu_unmap_one(struct smmu_client *client, uint64_t vaddr, uint64_t len)
{
	// struct smmu_map_entry entry;

	// entry.phys = (uint64_t)vaddr;
	// entry.len = len;
	// return smmu_mapping_add(client->sop, (uint32_t)SMF_NONE, 0, 1, &entry, 0);
	int32_t i = 0;
	int32_t ret = 0;

	for (i = 0; (uint32_t)i < client->client_dev_num; i++) {
		MEMLOG(TRACE, "%s <%s:%d> ready to unmap sid:%d, i:%d, vaddr:0x%lx, size:0x%lx\n",
				CDTAG, __FUNCTION__, __LINE__, client->sid[i], i, vaddr, len);
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		ret = hobot_smmu_unmap_pages(client->sid[i], vaddr, len);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> failed to unmap vaddr:0x%lx, size:0%lx, i:%d\n",
				CDTAG, __FUNCTION__, __LINE__, vaddr, len, i);
			return ret;
		}
	}

	return ret;
}

static int32_t smmu_mapping_more(struct smmu_client *client, uint32_t flags, uint32_t num_entries, struct smmu_map_entry *entries)
{
	return smmu_mapping_add(client->sop, flags, 0, num_entries, entries, 0);
}

static int32_t smmu_unmap_more(struct smmu_client *client, uint32_t num_entries, struct smmu_map_entry *entries)
{
	return smmu_mapping_add(client->sop, (uint32_t)SMF_NONE, 0, num_entries, entries, 0);
}

static int32_t smmu_map_phys(struct smmu_client *client, uint64_t phy_addr, uint64_t *iova, uint32_t flags, uint64_t len)
{
	int32_t fd = 0;
	int32_t ret = 0;
	uint64_t tmp_vaddr;
	uint32_t map_prot = (uint32_t)PROT_WRITE | (uint32_t)PROT_READ;

	fd = posix_typed_mem_open("/memory", O_RDWR, POSIX_TYPED_MEM_MAP_ALLOCATABLE);
	if (fd <= 0) {
		ret = errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to open memory(%d)(%d)(%s)!\n",
			CDTAG, __FUNCTION__, __LINE__, fd, ret, strerror(ret));
		return -1;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	tmp_vaddr = (uint64_t)mmap((void*)((uint64_t)1<<32), len, (int32_t)map_prot, MAP_SHARED | MAP_BELOW, fd, (off_t)phy_addr);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if ((void *)tmp_vaddr == MAP_FAILED) {
		MEMLOG(ERR, "%s <%s:%d> Fail to mmap physical address 0x%llx(%s).\n",
			CDTAG, __FUNCTION__, __LINE__, phy_addr, strerror(errno));
		(void)close(fd);
		return -1;
	}

	ret = smmu_mapping_one(client, flags, phy_addr, len, tmp_vaddr);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> smmu mapping failed: %d %d (%s)\n",\
			CDTAG, __FUNCTION__, __LINE__, ret, errno, strerror(errno));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto MAP_FAILED_OUT;
	}

	*iova = tmp_vaddr;
	(void)close(fd);
	return 0;

MAP_FAILED_OUT:
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ret = munmap((void *)tmp_vaddr, len);
	(void)close(fd);
	return -1;
}

static int32_t smmu_unmap_phys(struct smmu_client *client, uint64_t iova, uint64_t len)
{
	int32_t ret = 0;
	uint64_t phy_addr;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ret = mem_offset64((void *)iova, NOFD, 1, (off64_t *)&phy_addr, NULL);
	if (ret != 0) {
		ret = errno;
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		munmap((void *)iova, len);
		MEMLOG(TRACE, "%s <%s:%d> Fail to do mem_offset64(%s).\n", CDTAG, __FUNCTION__, __LINE__, strerror(ret));
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	munmap((void *)iova, len);

	return smmu_unmap_one(client, iova, len);
}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t smmu_create_fixed_mapping(struct smmu_client *client, int32_t fd, struct smmu_fixed_map_entry *entries)
{
	int ret = 0;
	uint64_t tmp_vaddr = 0UL;
	int32_t map_prot = (int32_t)PROT_NONE;  //(int32_t)((uint32_t)PROT_READ | (uint32_t)PROT_WRITE);
	uint64_t fixed_paddr = entries->fixed_paddr;
	uint64_t fixed_vaddr = entries->fixed_vaddr, ret_vaddr;
	uint64_t map_len = entries->mapping_len;
	struct hobot_iovmm *vmm;
	unsigned long flags;


	if ((client->mapping_method & HOBOT_SMMU_DYNAMIC_MAPPING) != 0U) {
		//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		tmp_vaddr = (uint64_t)mmap(NULL, map_len, map_prot, MAP_SHARED, fd, (off_t)fixed_paddr);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if ((void *)tmp_vaddr == MAP_FAILED) {
			MEMLOG(ERR, "%s <%s:%d> Maybe physical address 0x%lx has been mapped (%s).\n",
				CDTAG, __FUNCTION__, __LINE__, fixed_paddr, strerror(errno));
			return -1;
		}
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		munmap((void *)tmp_vaddr, map_len);

		//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		tmp_vaddr = (uint64_t)mmap((void *)fixed_vaddr, map_len, map_prot, MAP_SHARED | MAP_FIXED, fd, (off_t)fixed_paddr);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if ((void *)tmp_vaddr == MAP_FAILED) {
			MEMLOG(ERR, "%s <%s:%d> Fixed mapping failed: paddr 0x%lx vaddr 0x%lx (%s).\n",
				CDTAG, __FUNCTION__, __LINE__, fixed_paddr, fixed_vaddr, strerror(errno));
			return -1;
		}

		if (tmp_vaddr != fixed_vaddr) {
			MEMLOG(ERR, "%s <%s:%d> Fixed mapping failed. return vaddr is 0x%lx, not equal to demanded 0x%lx, (paddr 0x%lx).\n",
				CDTAG, __FUNCTION__, __LINE__, tmp_vaddr, fixed_vaddr, fixed_paddr);
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			munmap((void *)tmp_vaddr, map_len);
			return -1;
		}
	}

	// ret = smmu_mapping_one(client, (uint32_t)SMF_READ | (uint32_t)SMF_WRITE, fixed_paddr, map_len, tmp_vaddr);
	// ret = smmu_mapping_one(client, entries->iommu_port, fixed_paddr, map_len, tmp_vaddr);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = smmu_mapping_one(client, entries->iommu_port, fixed_paddr, map_len, fixed_vaddr);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> smmu mapping failed: %d %d (%s)\n",\
			CDTAG, __FUNCTION__, __LINE__, ret, errno, strerror(errno));
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if ((client->mapping_method & HOBOT_SMMU_DYNAMIC_MAPPING) != 0U) {
			munmap((void *)tmp_vaddr, map_len);
		}
		return -1;
	}

	if ((client->mapping_method & HOBOT_SMMU_DYNAMIC_MAPPING) != 0U) {
		vmm = client->vmm;
		osal_spin_lock_irqsave(&vmm->vmlist_lock, &flags);
		ret_vaddr = add_iovm_region(client->vmm, fixed_vaddr, fixed_paddr, map_len, 1, 1);
		if (ret_vaddr != (dma_addr_t)fixed_vaddr) {
			osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);
			MEMLOG(ERR, "%s <%s:%d>smmu mapping region add failed, vaddr_in:0x%llx, paddr:0x%llx, len:0x%lx, return_vaddr:0x%llx\n",
				CDTAG, __FUNCTION__, __LINE__, fixed_vaddr, fixed_paddr, map_len, ret_vaddr);
			smmu_unmap_one(client, fixed_vaddr, map_len);
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
			munmap((void *)tmp_vaddr, map_len);

			return (int32_t)ret_vaddr;
		}
		vmm->num_map++;
		osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);
	}

	return ret;
}

#define HOBOT_SMMU_ARRAY_CNTS		2U
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t smmu_fixed_map(struct smmu_client *client, struct smmu_fixed_map_entry *entries, uint32_t entry_num)
{
	/*
	In order to use MAP_FIXED, your process must have the PROCMGR_AID_MAP_FIXED ability enabled. 
	For more information, see procmgr_ability().

	Use MAP_FIXED with caution because it removes any existing mappings, 
	making it easy for a process to corrupt its own address space. In general, 
	you should assume that you can use MAP_FIXED only at an address (and size) 
	that a call to mmap*() without MAP_FIXED returned.

	If you set MAP_FIXED, the addresses in the addr and the off arguments must 
	be aligned with respect to page boundaries; that is, the two values must be 
	equal modulo the page size, or the function fails. For example, 
	the following call generates an error:
	paddr = mmap(vaddr+7, 1, PROT_READ, MAP_SHARED|MAP_FIXED, fd, 1);
	Here, we assume that vaddr contains a page-aligned address and we deliberately 
	add 7 bytes to attain an address that's a bit beyond the start of the memory page, 
	and pass this into the addr argument. Because we set the off argument to 1, 
	these two values are misaligned. If we specified vaddr + 1, then the call would succeed.
	*/
	int i = 0;
	int ret;
	int fd = 0;
	struct smmu_fixed_map_entry *store_entries = NULL, *map_entries = NULL;
	struct device_node *dev_node = NULL;
	uint32_t map_entry_num = 0U;
	uint32_t reserved_num;
	size_t reserved_array_num;
	uint32_t *reserved_prot;
	uint64_t *reserved_iova_reg, *reserved_paddr_reg;
	int32_t default_map = 1;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dev_node = hobot_smmu_get_device_by_base(client->client_dev_info[0][0]);
	if (IS_ERR_OR_NULL(dev_node)) {
		MEMLOG(INFO, "%s <%s:%d> get device node by reg base:0x%lx failed, use default mapping\n",
				CDTAG, __FUNCTION__, __LINE__, client->client_dev_info[0][0]);
		map_entry_num = entry_num;
		map_entries = entries;
		default_map = 1;
	} else {
		if (of_property_read_u32(dev_node, "indirect-reserved-num", &reserved_num)) {
			MEMLOG(INFO, "%s <%s:%d> not find indirect-reserved-num property, use default mapping\n",
				CDTAG, __FUNCTION__, __LINE__);
			map_entry_num = entry_num;
			map_entries = entries;
			default_map = 1;
		} else {
			map_entry_num = reserved_num;
			default_map = 0;
		}
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	store_entries = (struct smmu_fixed_map_entry *)osal_malloc(sizeof(struct smmu_fixed_map_entry) * map_entry_num);
	if (store_entries == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to alloc fixed map entry memory!\n",
			CDTAG, __FUNCTION__, __LINE__);
		return -ENOMEM;
	}

	if (default_map == 0) {
		map_entries = store_entries;
		reserved_array_num = (size_t)HOBOT_SMMU_ARRAY_CNTS * (size_t)reserved_num;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		reserved_iova_reg = osal_malloc(reserved_array_num * sizeof(uint64_t));
		if (NULL == reserved_iova_reg) {
			MEMLOG(ERR, "%s <%s:%d> alloc reserved iova reg array failed\n",
				CDTAG, __FUNCTION__, __LINE__);
			osal_free(store_entries);
			return -ENOMEM;
		}

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		reserved_paddr_reg = osal_malloc(reserved_array_num * sizeof(uint64_t));
		if (NULL == reserved_paddr_reg) {
			MEMLOG(ERR, "%s <%s:%d> alloc reserved paddr reg array failed\n",
				CDTAG, __FUNCTION__, __LINE__);
			osal_free(reserved_iova_reg);
			osal_free(store_entries);
			return -ENOMEM;
		}

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		reserved_prot = (uint32_t *)osal_malloc((size_t)reserved_num * sizeof(uint32_t));
		if (NULL == reserved_prot) {
			MEMLOG(ERR, "%s <%s:%d> alloc reserved prot array failed\n",
				CDTAG, __FUNCTION__, __LINE__);
			osal_free(reserved_iova_reg);
			osal_free(reserved_paddr_reg);
			osal_free(store_entries);
			return -ENOMEM;
		}

		if (of_property_read_u32_array(dev_node, "indirect-reserved-prot", reserved_prot, reserved_num)) {
			MEMLOG(INFO, "%s <%s:%d> use default iommu prot:R/W\n",
				CDTAG, __FUNCTION__, __LINE__);
			for (i = 0; (uint32_t)i < reserved_num; i++) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
				reserved_prot[i] = (uint32_t)IOMMU_READ | (uint32_t)IOMMU_WRITE;
			}
		}

		if (of_property_read_u64_array(dev_node, "indirect-reserved-iova", reserved_iova_reg, reserved_array_num)) {
			MEMLOG(ERR, "%s <%s:%d> Failed to get indirect-reserved-iova base\n",
				CDTAG, __FUNCTION__, __LINE__);
			osal_free(reserved_prot);
			osal_free(reserved_iova_reg);
			osal_free(reserved_paddr_reg);
			osal_free(store_entries);
			return -EINVAL;
		}
		if (of_property_read_u64_array(dev_node, "indirect-reserved-paddr", reserved_paddr_reg, reserved_array_num)) {
			MEMLOG(ERR, "%s <%s:%d> Failed to get indirect-reserved-paddr base\n",
				CDTAG, __FUNCTION__, __LINE__);
			osal_free(reserved_prot);
			osal_free(reserved_iova_reg);
			osal_free(reserved_paddr_reg);
			osal_free(store_entries);
			return -EINVAL;
		}

		for (i = 0; (uint32_t)i < reserved_num; i++) {
			map_entries[i].fixed_vaddr = reserved_iova_reg[(uint32_t)i * HOBOT_SMMU_ARRAY_CNTS];
			map_entries[i].fixed_paddr = reserved_paddr_reg[(uint32_t)i * HOBOT_SMMU_ARRAY_CNTS];
			map_entries[i].mapping_len = reserved_iova_reg[(uint32_t)i * HOBOT_SMMU_ARRAY_CNTS + 1U];
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			map_entries[i].iommu_port = reserved_prot[i];
		}
		map_entry_num = reserved_num;
		osal_free(reserved_prot);
		osal_free(reserved_iova_reg);
		osal_free(reserved_paddr_reg);
	}

	fd = posix_typed_mem_open("/memory", O_RDWR, POSIX_TYPED_MEM_MAP_ALLOCATABLE);
	if (fd <= 0) {
		ret = errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to open memory(%d)(%d)(%s)!\n",
			CDTAG, __FUNCTION__, __LINE__, fd, ret, strerror(ret));
		osal_free(store_entries);
		return -1;
	}

	ret = procmgr_ability(0, PROCMGR_AID_MAP_FIXED | PROCMGR_AOP_ALLOW |
			PROCMGR_ADN_ROOT | PROCMGR_AID_EOL);
	if(ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> set PROCMGR_AID_MAP_FIXED failed, ret %d\n", CDTAG, __FUNCTION__, __LINE__, ret);
		close(fd);
		osal_free(store_entries);
		return ret;
	}

	for (i = 0; (uint32_t)i < map_entry_num; i++) {
		ret = smmu_create_fixed_mapping(client, fd, &map_entries[i]);
		if (ret) {
			MEMLOG(ERR, "%s <%s:%d>Create fixed mapping failed, paddr:0x%lx vaddr:0x%lx len:0x%lx\n", \
				CDTAG, __FUNCTION__, __LINE__, map_entries[i].fixed_paddr, map_entries[i].fixed_vaddr, map_entries[i].mapping_len);
			close(fd);
			osal_free(store_entries);
			return ret;
		}
		if (default_map != 0) {
			(void)memcpy(&store_entries[i], &map_entries[i], sizeof(struct smmu_fixed_map_entry));
		}
	}
	client->entries = store_entries;
	client->mapping_entries_num = map_entry_num;
	for (i = 0; (uint32_t)i < client->mapping_entries_num; i++) {
		MEMLOG(TRACE, "%s <%s:%d>fixed mapping, paddr:0x%lx vaddr:0x%lx len:0x%lx\n", \
				CDTAG, __FUNCTION__, __LINE__, client->entries[i].fixed_paddr, client->entries[i].fixed_vaddr, client->entries[i].mapping_len);
	}
	close(fd);

	return 0;
}
#else
static int32_t smmu_fixed_map(struct smmu_client *client, struct smmu_fixed_map_entry *entries, uint32_t entry_num)
{
	return 0;
}
#endif

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief show the mapping information
 *
 * @param[in] s: string
 * @param[in] unused: reserved
 *
 * @retval "=0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_iovmm_debug_show(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_iovmm *vmm = (struct hobot_iovmm *)s->private;
	struct hobot_vm_region *pos;
	unsigned long flags;
	int32_t i = 0;

	if (vmm == NULL) {
		MEMLOG(ERR, "%s <%s:%d> invalid paramters.\n", CDTAG, __FUNCTION__, __LINE__);
		return -EINVAL;
	}

/* 	seq_printf(s, "%.6s  %10.s  %10.s  %10.u\n",
			"devname", dev_name(vmm->dev), "sid", master->streams[0].id); */

	seq_printf(s, "%-16s %-16s %-16s %-16s %-16s\n",
			"REGION", "VASTART", "PHSTART", "SIZE", "DUMMYSIZE");
	seq_puts(s, "---------------------------------------------------------------------------------------\n");
	osal_spin_lock_irqsave(&vmm->vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	osal_list_for_each_entry(pos, &vmm->vm_list, list) {/*PRQA S 0497*//*pointer manipulation*/
		seq_printf(s, "%-16d: 0x%-16llx 0x%-16llx 0x%-16zx 0x%-16zx\n",
				i, pos->start, pos->phys, pos->size, pos->dummy_size);
		i++;
	}
	seq_puts(s, "---------------------------------------------------------------------------------------\n");
	seq_printf(s, "Total number of mappings  : %d\n"
		"Total number of unmappings: %d\n",
		vmm->num_map, vmm->num_unmap);

	osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/

	return 0;
}

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief debug node open
 *
 * @param[in] hb_inode: device inode
 * @param[in] hb_file: file struct
 *
 * @retval "=0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_iovmm_debug_open(struct inode *hb_inode, struct file *hb_file)
{
	return single_open(hb_file, hobot_iovmm_debug_show, hb_inode->i_private);
}

/**
 * @NO{S17E08C01U}
 * @ASIL{B}
 * @brief debug write
 *
 * @param[in] filp: file struct
 * @param[in] p: user pointer
 * @param[in] len: size
 * @param[in] off: offset
 *
 * @retval ">0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static ssize_t hobot_iovmm_debug_write(struct file *filp, const char __user *p,
				size_t len, loff_t *off)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct seq_file *s = (struct seq_file *)filp->private_data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_iovmm *vmm = (struct hobot_iovmm *)s->private;
	unsigned long flags;

	/* clears the map count in IOVMM */
	osal_spin_lock_irqsave(&vmm->vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
	vmm->num_map = 0;
	vmm->num_unmap = 0;
	osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
	return (ssize_t)len;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations hobot_iovmm_debug_fops = {
	.open = hobot_iovmm_debug_open,
	.read = seq_read,
	.write = hobot_iovmm_debug_write,
	.llseek = seq_lseek,
	.release = single_release,
};

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static int32_t hobot_iommu_mapping_info_get(struct smmu_client *client,
			uint64_t client_dev_info[][2])
{
	int32_t ret = 0, i = 0;
	struct smmu_fixed_map_entry *store_entries = NULL;
	struct device_node *dev_node = NULL;
	struct device_node *ref_np;
	uint32_t reg_val[HOBOT_MAX_CFG_REG_NUM];
	struct property *prop = NULL;
	const __be32 *cur_ptr = NULL;
	uint32_t reg_value;
	int32_t index = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_02
	store_entries = (struct smmu_fixed_map_entry *)osal_malloc(sizeof(struct smmu_fixed_map_entry) * HOBOT_MAX_CFG_REG_NUM);
	if (store_entries == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to alloc fixed map entry memory!\n",
			CDTAG, __FUNCTION__, __LINE__);
		return -ENOMEM;
	}

	//get device node
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dev_node = hobot_smmu_get_device_by_base(client_dev_info[0][0]);
	if (IS_ERR_OR_NULL(dev_node)) {
		//use default config
		MEMLOG(ERR, "%s <%s:%d> invalid regbase information:0x%lx!\n",
			CDTAG, __FUNCTION__, __LINE__, client_dev_info[0][0]);
		osal_free(store_entries);
		return -EINVAL;
	}

	ref_np = of_parse_phandle(dev_node, "iommus", 0);
	if (ref_np == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Failed to parse iommus for :0x%lx!\n",
			CDTAG, __FUNCTION__, __LINE__, client_dev_info[0][0]);
		osal_free(store_entries);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	of_property_for_each_u32(ref_np, "reg_cfg", prop, cur_ptr, reg_value) {
		reg_val[index] = reg_value;
		index++;
		if (index >= HOBOT_MAX_CFG_REG_NUM) {
			MEMLOG(WARN, "%s <%s:%d> Get %d register value done, others data will be drop, for :0x%lx\n",
				CDTAG, __FUNCTION__, __LINE__, HOBOT_MAX_CFG_REG_NUM, client_dev_info[0][0]);
			break;
		}
	}

	for (i = 0; i < HOBOT_MAX_CFG_REG_NUM; i++) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		store_entries[i].fixed_vaddr = (uint64_t)((uint32_t)i << HOBOT_PHY_PTE_SHIFT);
		store_entries[i].fixed_paddr = (uint64_t)reg_val[i] << (uint64_t)HOBOT_PHY_PTE_SHIFT;
		store_entries[i].mapping_len = (uint64_t)HOBOT_MIN_SECTION_SIZE;
	}
	client->entries = store_entries;
	client->mapping_entries_num = HOBOT_MAX_CFG_REG_NUM;

	return ret;
}
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct smmu_client *smmu_client_create(uint64_t client_dev_info[][2], uint32_t dev_num, uint32_t flags)
{
	int result = 0;
	// struct smmu_object *sop;
	int i = 0;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	int smmu_client_num = (int32_t)dev_num;
#endif
	struct smmu_client *p_smmu_client;
	struct dentry *debug_file;
	char smmu_dir_name[MAX_STR_LEN];

	MEMLOG(INFO, "\n%s <%s:%d>================Enter vio_smmu_init======================================\n\n", CDTAG, __FUNCTION__, __LINE__);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_smmu_client = (struct smmu_client *)osal_malloc(sizeof(struct smmu_client));
	if (p_smmu_client == NULL) {
		MEMLOG(ERR, "%s <%s:%d> smmu_client_create failed for no memory left.\n", CDTAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct smmu_client *)ERR_PTR(-ENOMEM);
	}
	memset(p_smmu_client, 0, sizeof(struct smmu_client));

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_smmu_client->client_dev_info = (uint64_t (*)[2])osal_malloc(dev_num * sizeof(*p_smmu_client->client_dev_info));
	if (p_smmu_client->client_dev_info == NULL) {
		MEMLOG(ERR, "%s <%s:%d> smmu_client_create failed for no memory left.\n", CDTAG, __FUNCTION__, __LINE__);
		osal_free(p_smmu_client);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct smmu_client *)ERR_PTR(-ENOMEM);
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//only use for J6B
	result = hobot_iommu_mapping_info_get(p_smmu_client, client_dev_info);
	if (result != 0) {
		MEMLOG(ERR, "%s <%s:%d> hobot iommu mapping info get failed.\n", CDTAG, __FUNCTION__, __LINE__);
		osal_free(p_smmu_client->client_dev_info);
		osal_free(p_smmu_client);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct smmu_client *)ERR_PTR(result);
	}
#endif

	p_smmu_client->vmm = hobot_iovmm_create_single_iovmm(NULL, NULL);
	if (IS_ERR_OR_NULL(p_smmu_client->vmm)) {
		MEMLOG(ERR, "%s <%s:%d> hobot_iovmm_create_single_iovmm failed for no memory left.\n", CDTAG, __FUNCTION__, __LINE__);
		osal_free(p_smmu_client->client_dev_info);
		osal_free(p_smmu_client);
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct smmu_client *)ERR_PTR(-ENOMEM);
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	result = procmgr_daemon( 0, PROCMGR_DAEMON_NODEVNULL | PROCMGR_DAEMON_NOCLOSE);
	if (result < 0) {
		MEMLOG(ERR, "%s <%s:%d>procmgr_daemon failed : %s\n", CDTAG, __FUNCTION__, __LINE__, strerror(errno));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto SMMU_CLINET_OUT1;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	pthread_mutex_lock(&g_smmu_init_mutex);
	if (__sync_fetch_and_add(&g_smmu_init_flag, 1) ==  0U) {
		MEMLOG(INFO, "%s <%s:%d> ready to init smmu\n", CDTAG, __FUNCTION__, __LINE__);
		// result = smmu_init(0);
		result = hobot_smmu_init();
		if (result != 0) {
			(void)__sync_sub_and_fetch(&g_smmu_init_flag, 1);
			pthread_mutex_unlock(&g_smmu_init_mutex);
			MEMLOG(ERR, "%s <%s:%d>smmu_init failed, errno=%d(%s)\n", CDTAG, __FUNCTION__, __LINE__, errno, strerror(errno));
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto SMMU_CLINET_OUT1;
		}
		MEMLOG(INFO, "%s <%s:%d> init smmu done\n", CDTAG, __FUNCTION__, __LINE__);
	}

	// sop = smmu_obj_create((uint32_t)SOCF_NONE);
	// if (NULL == sop) {
	// 	MEMLOG(ERR, "%s <%s:%d>vio_smmu_init: smmu_obj_create failed, errno=%d\n", CDTAG, __FUNCTION__, __LINE__, errno);
	// 	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	// 	goto SMMU_CLINET_OUT2;
	// }

	for (i = 0 ; i < smmu_client_num; i++) {
		// result = smmu_add_device(sop, client_dev_info[i][0], (uint32_t)client_dev_info[i][1]);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		result = hobot_smmu_attach_dev(client_dev_info[i][0], &p_smmu_client->sid[i]);
		if (result != 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			pthread_mutex_unlock(&g_smmu_init_mutex);
			goto SMMU_CLINET_OUT2;
		}
		p_smmu_client->client_dev_info[i][0] = client_dev_info[i][0];
		p_smmu_client->client_dev_info[i][1] = client_dev_info[i][1];
	}
	pthread_mutex_unlock(&g_smmu_init_mutex);
#endif

	(void)snprintf(smmu_dir_name, sizeof(smmu_dir_name), "%s-0x%lx",
		"smmu", client_dev_info[0][0]);

	p_smmu_client->debugfs_root = debugfs_create_dir(smmu_dir_name, NULL);
	if (p_smmu_client->debugfs_root == NULL) {
		MEMLOG(ERR, "%s <%s:%d>Failed to create debugfs entry\n", CDTAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto SMMU_CLINET_OUT2;
	} else {
		MEMLOG(TRACE, "%s <%s:%d>Created debugfs entry at debugfs/iovmm\n", CDTAG, __FUNCTION__, __LINE__);
	}

	debug_file = debugfs_create_file("mapping", 0664,
					p_smmu_client->debugfs_root, (void *)p_smmu_client->vmm,
					&hobot_iovmm_debug_fops);
	if (debug_file == NULL) {
		MEMLOG(ERR, "%s <%s:%d>Failed to create smmu debugfs node(%d)\n", CDTAG, __FUNCTION__, __LINE__, gettid());
		debugfs_remove_recursive(p_smmu_client->debugfs_root);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto SMMU_CLINET_OUT2;
	}
	p_smmu_client->vmm->vmm_dbg_fs = debug_file;
	p_smmu_client->vmm->num_map = 0;
	p_smmu_client->vmm->num_unmap = 0;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	if ((flags & HOBOT_SMMU_DYNAMIC_MAPPING) != 0U) {
		MEMLOG(INFO, "%s <%s:%d> use dynamic mapping method(%d)\n", CDTAG, __FUNCTION__, __LINE__, gettid());
		p_smmu_client->mapping_method = HOBOT_SMMU_DYNAMIC_MAPPING;	//0x1
	} else {
		MEMLOG(INFO, "%s <%s:%d> use static mapping method(%d)\n", CDTAG, __FUNCTION__, __LINE__, gettid());
		p_smmu_client->mapping_method = HOBOT_SMMU_STATIC_MAPPING; //0x0
	}
#else
	p_smmu_client->mapping_method = HOBOT_SMMU_STATIC_MAPPING;
#endif

	osal_mutex_init(&p_smmu_client->lock);
	// p_smmu_client->client_dev_info = client_dev_info;
	p_smmu_client->client_dev_num = dev_num;
	// p_smmu_client->sop = sop;
	p_smmu_client->smmu_mapping_one = smmu_mapping_one;
	p_smmu_client->smmu_unmap_one = smmu_unmap_one;
	p_smmu_client->smmu_mapping_more = smmu_mapping_more;
	p_smmu_client->smmu_unmap_more = smmu_unmap_more;
	p_smmu_client->smmu_map_phys = smmu_map_phys;
	p_smmu_client->smmu_unmap_phys = smmu_unmap_phys;
	p_smmu_client->smmu_fixed_map = smmu_fixed_map;
	p_smmu_client->inited = 1;

	for (i = 0; (uint32_t)i < p_smmu_client->client_dev_num; i++) {
		MEMLOG(INFO, "%s <%s:%d> sid:%d, i:%d\n\n", CDTAG, __FUNCTION__, __LINE__, p_smmu_client->sid[i], i);
	}

	MEMLOG(INFO, "%s <%s:%d>================Leave vio_smmu_init======================================\n\n", CDTAG, __FUNCTION__, __LINE__);
	return p_smmu_client;

SMMU_CLINET_OUT2:
	if (__sync_sub_and_fetch(&g_smmu_init_flag, 1U) == 0U) {
		// smmu_fini();
		hobot_smmu_deinit();
	}
SMMU_CLINET_OUT1:
	(void)hobot_iovmm_destroy_single_iovmm(NULL, p_smmu_client->vmm);
	osal_free(p_smmu_client->client_dev_info);
	osal_free(p_smmu_client);
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return (struct smmu_client *)ERR_PTR(-EFAULT); 
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void smmu_client_destroy(struct smmu_client *p_smmu_client)
{
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	int i = 0;
#endif
	struct hobot_iovmm *vmm;
	unsigned long flags;
	struct hobot_vm_region *region, *tmp_region;

	if (p_smmu_client == NULL) {
		MEMLOG(WARN, "%s <%s:%d>smmu client is NULL\n", CDTAG, __FUNCTION__, __LINE__);
		return;
	}

	debugfs_remove_recursive(p_smmu_client->debugfs_root);
	vmm = p_smmu_client->vmm;
	if (vmm != NULL) {
		osal_spin_lock_irqsave(&vmm->vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		osal_list_for_each_entry_safe(region, tmp_region, &vmm->vm_list, list) {/*PRQA S 0497*//*pointer manipulation*/
			if (region->mmap_flag != 0) {
				p_smmu_client->smmu_unmap_phys(p_smmu_client, region->start, region->size - region->dummy_size);
			} else {
				p_smmu_client->smmu_unmap_one(p_smmu_client, region->start, region->size - region->dummy_size);
			}
			osal_list_del(&region->list);
			osal_free((void *)region);
		}
		vmm->num_map = 0;
		vmm->num_unmap = 0;
		osal_spin_unlock_irqrestore(&vmm->vmlist_lock, &flags);/*PRQA S 2996*//*kernel function*/
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	for (i = 0; (uint32_t)i < p_smmu_client->client_dev_num; i++) {
		// smmu_device_add_mmio(NULL, p_smmu_client->client_dev_info[i][0], (uint32_t)p_smmu_client->client_dev_info[i][1]);
		hobot_smmu_detach_dev(p_smmu_client->sid[i]);
	}
	// smmu_obj_destroy(p_smmu_client->sop);
	pthread_mutex_lock(&g_smmu_init_mutex);
	if (__sync_sub_and_fetch(&g_smmu_init_flag, 1) == 0U) {
		MEMLOG(INFO, "%s <%s:%d> ready to deinit smmu\n", CDTAG, __FUNCTION__, __LINE__);
		//smmu_fini();
		hobot_smmu_deinit();
	}
	pthread_mutex_unlock(&g_smmu_init_mutex);
#endif
	osal_free(p_smmu_client->entries);
	osal_free(p_smmu_client->client_dev_info);
	osal_free(p_smmu_client);
	p_smmu_client = NULL;
}

__attribute__((constructor))
static void ion_client_init(void)
{
	MEMLOG(INFO, "%s <%s:%d> ready to init ion client so\n", CDTAG, __FUNCTION__, __LINE__);
	(void)libfdt_init_once();
    (void)hobot_heaps_prepare();
}
