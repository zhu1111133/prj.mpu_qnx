/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/

#include <errno.h>
#include <sys/mman.h>
#include "hb_vpm_buffer_mgr.h"

/**
* Purpose: printf show buffer state
* Value: fixed string value
* Range: hb_vpm_buffer_mgr.c
* Attention: NA
*/

static const char *const g_buf_state_name[BUFFER_INVALID] = { "Available", "Process", "Done", "Reprocess",
							      "User" }; //printf show buffer state
static pthread_mutex_t g_ion_lock = PTHREAD_MUTEX_INITIALIZER; //lock for ion operation
static uint32_t g_ion_opened = 0; //ion open control
static int32_t g_m_ionClient = -1; //ion open client

/**
 * @file hb_vpm_buffer_mgr.c
 *
 * @NO{S09E06C01U}
 * @ASIL{B}
 */

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Get the general buffer node set of the vpm memory manager
 *
 * @param[in] const buffer_mgr_t * this：Pointer to vpm memory manager
 * @param[out] None
 *
 * @retval Pointer to the normal buffer node set
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static buf_node_t *buffer_mgr_get_buffer_node(const buffer_mgr_t *this)
{
	buf_node_t *node_temp;
	if (this != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		node_temp = (buf_node_t *)(this->buf_nodes);
	} else {
		node_temp = NULL;
	}
	return node_temp;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Convert a node set into a normal buffer node set
 *
 * @param[in] queue_node * node：pointer to the vpm memory manager node set
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static buf_node_t *buffer_mgr_trans_to_buffer_node(queue_node *node)
{
	buf_node_t *node_temp;
	if (node != NULL) {
		node_temp = (buf_node_t *)(node);
	} else {
		node_temp = NULL;
	}
	return node_temp;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Determine whether the two node pointers are the same
 *
 * @param[in] const queue_node *node_pos：Pointer to the current node position
 * @param[in] const queue_node * head：Pointer to the position of the first node of the buffer queue
 * @param[out] None
 *
 * @retval 0: The two node pointers are different
 * @retval 1: The two node pointers are same
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static int32_t buffer_mgr_find_pop_buffer_cmp(const queue_node *node_pos, const queue_node *head)
{
	if (node_pos != head) {
		return 0;
	}
	return 1;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Initialize hbmem and open hbmem module
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval 0: Success
 * @retval -1: Fail，return error code
 *
 * @data_read 
 * static pthread_mutex_t g_ion_lock = PTHREAD_MUTEX_INITIALIZER;
 * static uint32_t g_ion_opened = 0;
 * static int32_t g_m_ionClient = -1;
 * @data_updated
 * static pthread_mutex_t g_ion_lock = PTHREAD_MUTEX_INITIALIZER;
 * static uint32_t g_ion_opened = 0;
 * static int32_t g_m_ionClient = -1;
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */

osal_static int32_t vio_vpm_hb_mem_init(void)
{
	uint32_t v_major, V_minor, v_patch;

	(void)pthread_mutex_lock(&g_ion_lock);
	if (g_ion_opened == 0u) {
		g_m_ionClient = hb_mem_module_open();
		if (g_m_ionClient < 0) {
			/*! <explain> hb_mem_module_open failed*/
			vio_err("hb_mem_module_open failed ret %d\n", g_m_ionClient);
			g_m_ionClient = -1;
			g_ion_opened = 0;
			(void)pthread_mutex_unlock(&g_ion_lock);
			hb_utils_send_sfmu_msg(EventIdMgrIonClientInitErr, __LINE__, SUB_EVENT_NUMBER_1,
					       EVENT_ERROR_LEVEL_1, VPMC);
			return -1;
		}
		hb_mem_get_version(&v_major, &V_minor, &v_patch);
		vio_dbg("hb_mem_module_open success version: %u.%u.%u\n", v_major, V_minor, v_patch);
		g_ion_opened = 1;
	} else {
		g_ion_opened++;
		vio_dbg("skip hb mem open count %d.\n", g_ion_opened);
	}
	(void)pthread_mutex_unlock(&g_ion_lock);
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief De-Initialize hbmem and close hbmem module
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval 0: Success
 * @retval -1: Fail
 *
 * @data_read 
 * static pthread_mutex_t g_ion_lock = PTHREAD_MUTEX_INITIALIZER;
 * static uint32_t g_ion_opened = 0;
 * static int32_t g_m_ionClient = -1;
 * @data_updated
 * static pthread_mutex_t g_ion_lock = PTHREAD_MUTEX_INITIALIZER;
 * static uint32_t g_ion_opened = 0;
 * static int32_t g_m_ionClient = -1;
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */

osal_static void vio_vpm_hb_mem_deinit(void)
{
	int32_t ret;

	(void)pthread_mutex_lock(&g_ion_lock);
	if (g_ion_opened > 0u) {
		g_ion_opened--;
		vio_dbg("Try release hb mem  open count %d.\n", g_ion_opened);
	}

	if ((g_ion_opened == 0u) && (g_m_ionClient == 0)) {
		ret = hb_mem_module_close();
		if (ret < 0) {
			vio_dbg("hb_mem_module_close failed ret %d\n", ret);
		} else {
			vio_dbg("vpm release hb mem done.\n");
		}
		g_m_ionClient = -1;
		g_ion_opened = 0;
	}
	(void)pthread_mutex_unlock(&g_ion_lock);
	return;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Create and initialize a memory manager structure for subsequent buffer management
 *
 * @param[in] uint32_t pipeline_id：Software path id
 * @param[in] VIO_DATA_TYPE_E buffer_type：buffer type
 * @param[out] None
 *
 * @retval no NULL: Success
 * @retval NULL: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

buffer_mgr_t *buffer_mgr_create(uint32_t pipeline_id, VIO_DATA_TYPE_E buffer_type)
{
	buffer_mgr_t *me = NULL;

	if ((HB_VIO_IPU_DS0_DATA <= buffer_type) && (buffer_type < HB_VIO_DATA_TYPE_MAX)) {
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		me = (buffer_mgr_t *)osal_malloc(sizeof(buffer_mgr_t)); /*PRQA S 5118*/
		if (me != NULL) {
			(void)memset((void *)me, 0, sizeof(buffer_mgr_t));
			me->pipeline_id = pipeline_id;
			me->buffer_type = buffer_type;
			vio_dbg("mgr create done. pipeline_id = %u, buffer_type = %d \n", me->pipeline_id,
				(int32_t)me->buffer_type);
		} else {
			/*! <explain> mgr create failed, malloc failed*/
			vio_err("mgr create failed, malloc failed.\n");
		}
	} else {
		/*! <explain> mgr create failed,invaild buf type*/
		vio_err("mgr create failed. pipeline_id = %u, invaild buf type = %d\n", pipeline_id,
			(int32_t)buffer_type);
	}
	return me;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Read the configuration file to the specified memory
 *
 * @param[in] Free the memory occupied by the memory manager structure
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

void buffer_mgr_destroy(buffer_mgr_t *this)
{
	if (this != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free((void *)this); /*PRQA S 5118*/
	}
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Initialize the buffer manager
 *
 * @param[in] buffer_mgr_t *this：Pointer to buffer manager
 * @param[in] uint32_t buffer_num：Number of buffers to allocate
 * @param[out] None
 *
 * @retval 0: Success
 * @retval -1: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t buffer_mgr_init(buffer_mgr_t *this, uint32_t buffer_num)
{
	int32_t ret = -1;
	void *buf_nodes_tmp;
	if (this == NULL) {
		/*! <explain> "buf mgr init but null point set*/
		vio_err("buf mgr init but null point set.\n");
		hb_utils_send_sfmu_msg(EventIdMgInitErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1, VPMC);
		return ret;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS]
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS]
	buf_nodes_tmp = osal_malloc(sizeof(buf_node_t) * buffer_num); /*PRQA S 2707,5118*/
	if (buf_nodes_tmp != NULL) {
		this->buf_nodes = buf_nodes_tmp;
		(void)memset(this->buf_nodes, 0, sizeof(buf_node_t) * buffer_num);
		for (uint32_t i = 0; i < buffer_num; ++i) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			((buf_node_t *)(this->buf_nodes) + i)->vio_buf.img_info.buf_index = -1;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			((buf_node_t *)(this->buf_nodes) + i)->vio_buf.img_info.data_type = this->buffer_type;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			((buf_node_t *)(this->buf_nodes) + i)->vio_buf.img_addr.addr[0] = NULL;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			((buf_node_t *)(this->buf_nodes) + i)->vio_buf.img_addr.addr[1] = NULL;
		}
	} else {
		/*! <explain> buf mgr init malloc buffer node error:no memory*/
		vio_err("buf mgr init malloc buffer node error\n");
		hb_utils_send_sfmu_msg(EventIdMgInitErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1, VPMC);
		return ret;
	}

	this->num_buffers = buffer_num;
	vio_log("init mgr buf nubmer = %d, buffer type = %d", this->num_buffers, (int32_t)this->buffer_type);
	(void)pthread_mutex_init(&(this->lock), NULL);
	ret = vio_vpm_hb_mem_init();

	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Release the memory of the memory manager buffer node structure
 *
 * @param[in] buffer_mgr_t *this：Pointer to buffer manager
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

void buffer_mgr_deinit(buffer_mgr_t *this)
{
	if (this != NULL) {
		if (this->buf_nodes != NULL) {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(this->buf_nodes); /*PRQA S 5118*/
			this->buf_nodes = NULL;
		}
		(void)pthread_mutex_destroy(&this->lock);
		vio_vpm_hb_mem_deinit();
	}
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Perform cache invalid operation on memory
 *
 * @param[in] uint64_t vaddr：buffer virtual address
 * @param[in] uint64_t len: buffer length
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t buffer_mgr_ion_buffer_cache_invalid(uint64_t vaddr, uint64_t len)
{
	return hb_mem_invalidate_buf_with_vaddr(vaddr, len);
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Perform cache flush operation on memory
 *
 * @param[in] uint64_t vaddr：buffer virtual address
 * @param[in] uint64_t len: buffer length
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t buffer_mgr_ion_buffer_cache_flush(uint64_t vaddr, uint64_t len)
{
	return hb_mem_flush_buf_with_vaddr(vaddr, len);
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief free the hb memory
 *
 * @param[in] int32_t *fd：Pointer to ion character handle
 * @param[in] uint32_t size: free size
 * @param[in] char **addr:free address
 * @param[out] None
 *
 * @retval 0: Success
 * @retval -1: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t vpm_hb_mem_buf_free(int32_t *fd, uint32_t size, char **addr)
{
	if ((fd == NULL) || (addr == NULL)) {
		/*! <explain> fd or addr is null*/
		vio_err("fd or addr is null \n");
		hb_utils_send_sfmu_msg(EventIdMgIonBufFreeErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1, VPMC);
		return -1;
	}

	int32_t ret;
	int32_t ionFd = *fd;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	uint64_t start_virt_addr = (uint64_t)*addr;
	vio_log(" vpm_hb_mem_buf_free start_virt_addr =0x%lx \n", start_virt_addr);

	if (ionFd < 0) {
		/*! <explain> inviald fd*/
		vio_err("inviald fd %d \n", ionFd);
		hb_utils_send_sfmu_msg(EventIdMgIonBufFreeErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1, VPMC);
		return -1;
	}

	ret = hb_mem_free_buf_with_vaddr(start_virt_addr);
	if (ret < 0) {
		/*! <explain> hb_mem_free_buf_with_vaddr failed*/
		vio_err("hb_mem_free_buf_with_vaddr %lx size %u failed\n", start_virt_addr, size);
		hb_utils_send_sfmu_msg(EventIdMgIonBufFreeErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1, VPMC);
		return -1;
	}
	*fd = -1;
	*addr = NULL;

	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Allocate the buffer through hbmem to obtain the virtual address and physical address of the buffer
 *
 * @param[in] uint32_t size：buffer size
 * @param[in] uint32_t buf_type: buffer type, 
 * @param[out] int32_t *fd：Pointer to buffer handle
 * @param[out] char **vaddr：buffer virtual address
 * @param[out] uint64_t *paddr：Pointer to the physical address of the buffer
 *
 * @retval 0: Success
 * @retval -1: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t vpm_hb_mem_alloc_phy(uint32_t size, int32_t *fd, uint32_t buf_type, char **vaddr, uint64_t *paddr,
			     BOOL no_cached)
{
	int32_t ret = 0;
	uint64_t alloc_flags = 0;
	hb_mem_common_buf_t hb_common_buf;
	static char *temp_alloc_vaddr;

	if ((vaddr == NULL) || (paddr == NULL)) {
		/*! <explain> input vaddr or paddr is null*/
		vio_err("vaddr or paddr is null \n");
		hb_utils_send_sfmu_msg(EventIdMgIonBufAllocErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -1;
	}
	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	if (no_cached == (BOOL)1) {
		alloc_flags = (uint64_t)buf_type | (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
			      (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN;
		vio_dbg("vpm_hb_mem_alloc_phy alloc no cached buffer\n");
	} else {
		alloc_flags = (uint64_t)buf_type | (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
			      (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN | (uint64_t)HB_MEM_USAGE_CACHED;
		vio_dbg("vpm_hb_mem_alloc_phy alloc cached buffer\n");
	}

	if (buf_type == GDC_FB_BUFFER_MASK) {
		alloc_flags = (uint64_t)alloc_flags | (uint64_t)HB_MEM_USAGE_HW_GDC;
	} else if (buf_type == GDC_DATA_BUFFER_MASK) {
		alloc_flags = (uint64_t)alloc_flags | (uint64_t)HB_MEM_USAGE_HW_GDC_OUT;
	} else {
		vio_err("unsupported buf_type \n");
	}

	ret = hb_mem_alloc_com_buf(size, (int64_t)alloc_flags, &hb_common_buf);
	if (ret < 0) {
		/*! <explain> alloc memory fail:no memory or alloc_flags is invalid*/
		vio_err("hb_mem_alloc_com_buf size %u failed \n", size);
		hb_utils_send_sfmu_msg(EventIdMgIonBufAllocErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return ret;
	}

	temp_alloc_vaddr = (char *)hb_common_buf.virt_addr;
	*vaddr = temp_alloc_vaddr;
	*paddr = hb_common_buf.phys_addr;
	*fd = hb_common_buf.fd;

	vio_dbg("Alloc size:%d  fd :%d  vaddr %p paddr = %lx\n", size, *fd, *vaddr, *paddr);

	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Translate the buffer type of memory management into the buffer type recognized by hbmem
 *
 * @param[in] VIO_DATA_TYPE_E buffer_type: buffer type managed by vpm memory management
 * @param[out] None
 *
 * @retval 0：默认类型； 
 * @retval 14：GDC_FB_BUFFER_MASK
 * @retval 12：GDC_DATA_BUFFER_MASK
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static uint32_t buffer_type_convertion(VIO_DATA_TYPE_E buffer_type)
{
	uint32_t buf_type;

	switch (buffer_type) {
	case HB_VIO_GDC_DATA:
		buf_type = GDC_DATA_BUFFER_MASK;
		break;
	case HB_VIO_GDC_FEEDBACK_SRC_DATA:
		buf_type = GDC_FB_BUFFER_MASK;
		break;
	default:
		buf_type = 0;
		break;
	}
	return buf_type;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief check the buffer manager allocation related parameters
 *
 * @param[in] buffer_mgr_t * this: buffer manager pointer
 * @param[in] uint32_t planeCount: buffer plane count
 * @param[in] const void *img_info: buffer allocation information
 * @param[out] None
 *
 * @retval 0: Success
 * @retval -1: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static int32_t buffer_mgr_ion_alloc_check(buffer_mgr_t *this, const void *img_info)
{
	if ((this == NULL) || (img_info == NULL)) {
		/*! <explain> invaild param:mgr is null or image information is null*/
		vio_err("invaild param, null.\n");
		hb_utils_send_sfmu_msg(EventIdMgIonBufAllocErr, __LINE__, SUB_EVENT_NUMBER_6, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -1;
	}

	if (!(this->buffer_type == HB_VIO_GDC_FEEDBACK_SRC_DATA || this->buffer_type == HB_VIO_SIF_FEEDBACK_SRC_DATA ||
	      this->buffer_type == HB_VIO_PYM_FEEDBACK_SRC_DATA || this->buffer_type == HB_VIO_CIM_FEEDBACK_SRC_DATA)) {
		/*! <explain> Buffer alloc failed: invalid buffer type*/
		vio_err("pipe:%u  buf type:%d Buffer alloc failed.\n", this->pipeline_id, (int32_t)this->buffer_type);
		hb_utils_send_sfmu_msg(EventIdMgIonBufAllocErr, __LINE__, SUB_EVENT_NUMBER_9, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -1;
	}
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief allocate graphic buffer
 *
 * @param[in] uint32_t buf_type: buffer type
 * @param[in] BOOL no_cached: is buffer need cached or not
 * @param[out] hb_vio_buffer_t *buf: buffer to be allocated
 *
 * @retval 0: Success
 * @retval -1: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static int32_t vpm_alloc_graphic_buffer(hb_vio_buffer_t *buf, uint32_t buf_type, BOOL no_cached, int32_t format)
{
	int32_t ret;
	uint64_t alloc_flags = 0;
	hb_mem_graphic_buf_t graphic_buf;
	uint16_t width;
	uint16_t height;
	uint16_t stride;
	uint32_t planeCount;

	if (buf == NULL) {
		/*! <explain> vpm_alloc_graphic_buffer buffer is null*/
		vio_err("vpm_alloc_graphic_buffer buf  is null \n");
		return -1;
	}
	memset(&graphic_buf, 0, sizeof(hb_mem_graphic_buf_t));

	if (no_cached == (BOOL)1) {
		alloc_flags = (uint64_t)buf_type | (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
			      (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN;
		vio_dbg("vpm_hb_mem_alloc_phy alloc no cached buffer\n");
	} else {
		alloc_flags = (uint64_t)buf_type | (uint64_t)HB_MEM_USAGE_MAP_INITIALIZED | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
			      (uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN | (uint64_t)HB_MEM_USAGE_CACHED;
		vio_dbg("vpm_hb_mem_alloc_phy alloc cached buffer\n");
	}

#if 0
	if (buf_type == GDC_FB_BUFFER_MASK) {
		alloc_flags = (uint64_t)alloc_flags | HB_MEM_USAGE_HW_GDC;
	} else if (buf_type == GDC_DATA_BUFFER_MASK) {
		alloc_flags = (uint64_t)alloc_flags | HB_MEM_USAGE_HW_GDC_OUT;
	}
#endif
	width = buf->img_addr.width;
	height = buf->img_addr.height;
	stride = buf->img_addr.stride_size;

	ret = hb_mem_alloc_graph_buf((int32_t)width, (int32_t)height, format, (int64_t)alloc_flags, (int32_t)stride, (int32_t)height, &graphic_buf);
	if (ret < 0) {
		/*! <explain> hb_mem_alloc_graph_buf failed*/
		vio_err("hb_mem_alloc_graph_buf ret %d failed \n", ret);
		return ret;
	}

	planeCount = (uint32_t)graphic_buf.plane_cnt;
	vio_log("graphic_buf.plane_cnt= %d\n", graphic_buf.plane_cnt);
	//HB_VIO_BUFFER_MAX_PLANES equal to graphic max plane count;vps use graph buffer.
	for (uint32_t planeIndex = 0; planeIndex < planeCount; planeIndex++) {
		buf->img_addr.paddr[planeIndex] = graphic_buf.phys_addr[planeIndex];
		buf->img_addr.addr[planeIndex] = (char *)graphic_buf.virt_addr[planeIndex];
		buf->img_info.fd[planeIndex] = graphic_buf.fd[planeIndex];
		buf->img_addr.fd[planeIndex] = graphic_buf.fd[planeIndex];
	}

	buf->img_info.planeCount = planeCount;
	buf->img_info.img_format = format;

	ret = hb_utils_format_convert_to_vps(&buf->img_info.img_format);
	if (ret < 0) {
		return ret;
	}

	vio_log("alloc_graphic_buffer paddr0=0x%llx,paddr1=0x%llx,addr0=%p,addr1=%p\n", graphic_buf.phys_addr[0],
		graphic_buf.phys_addr[1], graphic_buf.virt_addr[0], graphic_buf.virt_addr[1]);
	vio_log("alloc_graphic_buffer fd0 = %d,fd1 = %d,size0 = %lld,size1 = %lld\n", graphic_buf.fd[0],
		graphic_buf.fd[1], graphic_buf.size[0], graphic_buf.size[1]);

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief memory manager allocates memory through hbmem
 *
 * @param[in] const buffer_mgr_t * this：Pointer to vpm memory manager
 * @param[in] uint32_t planeCount：Number of data layers owned by a buffer
 * @param[in] const uint32_t * planeSize：Pointer to buffer data layer size
 * @param[in] const void *img_info：Pointer to buffer information, such as width, height, and stride size
 * @param[out] const buffer_mgr_t * this：Pointer to vpm memory manager
 *
 * @retval 0: Success
 * @retval -1: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t buffer_mgr_ion_alloc(buffer_mgr_t *this, const void *img_info)
{
	int32_t ret = 0;
	const buf_offset_t *offset_info;
	hb_vio_buffer_t *normal_buf_temp;
	buf_node_t *node_temp;
	uint32_t reqBufCount;
	uint32_t pipe_id;
	uint32_t bufIndex;
	uint32_t buf_type;

	if (buffer_mgr_ion_alloc_check(this, img_info) < 0) {
		/*! <explain> buffer_mgr_ion_alloc_check fail*/
		vio_err("buffer_mgr_ion_alloc_check fail.\n");
		hb_utils_send_sfmu_msg(EventIdMgIonBufAllocErr, __LINE__, SUB_EVENT_NUMBER_10, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -1;
	}

	reqBufCount = this->num_buffers;
	pipe_id = this->pipeline_id;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	offset_info = (const buf_offset_t *)(img_info);
	for (bufIndex = 0; bufIndex < reqBufCount; bufIndex++) {
		node_temp = buffer_mgr_get_buffer_node(this);
		if (node_temp == NULL) {
			/*! <explain> vpm_alloc_graphic_buffer buffer is null*/
			vio_err("vpm_alloc_graphic_buffer buf  is null \n");
			return -1;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		normal_buf_temp = &(node_temp + bufIndex)->vio_buf;


		normal_buf_temp->img_info.pipeline_id = pipe_id;
		normal_buf_temp->img_info.data_type = this->buffer_type;
		normal_buf_temp->img_info.buf_index = (int32_t)bufIndex;
		normal_buf_temp->img_addr.width = (uint16_t)offset_info->width;
		normal_buf_temp->img_addr.height = (uint16_t)offset_info->height;
		normal_buf_temp->img_addr.stride_size = (uint16_t)offset_info->stride_size;

		buf_type = buffer_type_convertion(this->buffer_type);

		if (this->buffer_type == HB_VIO_SIF_FEEDBACK_SRC_DATA) {
			vio_log("vpm_alloc_graphic_buffer alloc isp src buffer \n");
			vpm_alloc_graphic_buffer(normal_buf_temp, buf_type, this->buffer_no_cached, (int32_t)MEM_PIX_FMT_RAW24);
			normal_buf_temp->img_info.size[0] =
				(uint32_t)normal_buf_temp->img_addr.stride_size * normal_buf_temp->img_addr.height;
			normal_buf_temp->img_info.size[1] = 0;

		} else if (this->buffer_type == HB_VIO_CIM_FEEDBACK_SRC_DATA) {
			vio_log("vpm_alloc_graphic_buffer alloc cim src buffer \n");
			vpm_alloc_graphic_buffer(normal_buf_temp, buf_type, this->buffer_no_cached, (int32_t)MEM_PIX_FMT_RAW8);
			normal_buf_temp->img_info.size[0] =
				(uint32_t)normal_buf_temp->img_addr.stride_size * normal_buf_temp->img_addr.height;
			normal_buf_temp->img_info.size[1] = 0;

		} else {
			vpm_alloc_graphic_buffer(normal_buf_temp, buf_type, this->buffer_no_cached, (int32_t)MEM_PIX_FMT_NV12);
			normal_buf_temp->img_info.size[0] =
				(uint32_t)normal_buf_temp->img_addr.stride_size * normal_buf_temp->img_addr.height;
			normal_buf_temp->img_info.size[1] = normal_buf_temp->img_info.size[0] / UV_PLANE_SHIFT;
		}
	}

	for (uint32_t i = 0; i < (uint32_t)BUFFER_INVALID; i++) {
		this->queued_count[i] = 0;
		vio_init_list_head(&this->buffer_queue[i]);
	}
	for (uint32_t i = 0; i < reqBufCount; ++i) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		(void)buffer_mgr_buf_enqueue(this, &(((buf_node_t *)(this->buf_nodes) + i)->node), BUFFER_AVAILABLE,
					     MGR_LOCK);
	}

	vio_dbg("Pipe:%u  buf type:%d  alloc done.\n", this->pipeline_id, (int32_t)this->buffer_type);
	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Release all buffers of the vpm memory manager
 *
 * @param[in] const buffer_mgr_t * this：Pointer to vpm memory manager
 * @param[out] None
 *
 * @retval 0: Success
 * @retval -1: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t buffer_mgr_ion_free(const buffer_mgr_t *this)
{
	int32_t ret = 0;
	uint32_t planeCount;
	uint32_t reqBufCount;
	uint32_t bufIndex;
	buf_node_t *buf_node_p;

	if (this == NULL) {
		/*! <explain> buffer manager is null*/
		vio_err("buf mgr null in buffer_mgr_ion_free.");
		hb_utils_send_sfmu_msg(EventIdMgIonBufFreeErr, __LINE__, SUB_EVENT_NUMBER_5, EVENT_ERROR_LEVEL_1, VPMC);
		return -1;
	}

	reqBufCount = this->num_buffers;

	if ((this->buffer_type == HB_VIO_GDC_FEEDBACK_SRC_DATA) ||
	    (this->buffer_type == HB_VIO_PYM_FEEDBACK_SRC_DATA) ||
	    (this->buffer_type == HB_VIO_CIM_FEEDBACK_SRC_DATA) ||
	    (this->buffer_type == HB_VIO_SIF_FEEDBACK_SRC_DATA)) {
		for (bufIndex = 0; bufIndex < reqBufCount; bufIndex++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			buf_node_p = (buffer_mgr_get_buffer_node(this) + bufIndex);
#ifdef BUF_CONSECUTIVE
			buf_node_p->vio_buf.img_info.planeCount = 1u;
			buf_node_p->vio_buf.img_info.size[0] += buf_node_p->vio_buf.img_info.size[1];
#endif
			planeCount = buf_node_p->vio_buf.img_info.planeCount;
			for (uint32_t planeIndex = 0; planeIndex < planeCount; planeIndex++) {
				if (buf_node_p->vio_buf.img_addr.addr[planeIndex] != NULL) {
					ret = vpm_hb_mem_buf_free(&(buf_node_p->vio_buf.img_info.fd[planeIndex]),
								  buf_node_p->vio_buf.img_info.size[planeIndex],
								  &(buf_node_p->vio_buf.img_addr.addr[planeIndex]));
				} else {
					/*! <explain> free buffer is null*/
					vio_warn("buf_index %u plane_index %u ion free skip.", bufIndex, planeIndex);
				}
				if (ret < 0) {
					/*! <explain> free buffer fail*/
					vio_err("buf_index %u plane_index %u free faild.", bufIndex, planeIndex);
				}
			}
		}
	} else {
		/*! <explain> buf type not support*/
		vio_err("pipe:%u buf type:%d not support.\n", this->pipeline_id, (int32_t)this->buffer_type);
		hb_utils_send_sfmu_msg(EventIdMgIonBufFreeErr, __LINE__, SUB_EVENT_NUMBER_6, EVENT_ERROR_LEVEL_1, VPMC);
		return -1;
	}
	ret = 0;
	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief The vpm memory manager manages the status of the buffer and puts the specified buffer node into the specified status queue
 *
 * @param[in] const buffer_mgr_t * this：Pointer to vpm memory manager
 * @param[in] buffer_state_e state：state queue 
 * @param[in] mgr_lock_state_e lock：Whether lock protection operation is carried out
 * @param[in] queue_node * node：Buffer node for buffer status queue conversion
 * @param[out] None
 *
 * @retval 0: Success
 * @retval -1: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t buffer_mgr_buf_enqueue(buffer_mgr_t *this, queue_node *node, buffer_state_e state, mgr_lock_state_e lock)
{
	buf_node_t *buf_node;
	if ((this == NULL) || (node == NULL)) {
		/*! <explain> buf mgr was NULL or queue node is null*/
		vio_err("input paramter was NULL");
		hb_utils_send_sfmu_msg(EventIdMgBufferEnqDeqErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -1;
	}

	if (lock == MGR_LOCK)
		(void)pthread_mutex_lock(&this->lock);

	buf_node = buffer_mgr_trans_to_buffer_node(node);
	if ((buf_node->vio_buf.img_info.state == state) && (state != BUFFER_AVAILABLE)) {
		vio_list_del(node);
		this->queued_count[state]--;
	}

	buf_node->vio_buf.img_info.state = state;
	vio_list_add_tail(&(buf_node->node), &this->buffer_queue[state]);
	this->queued_count[state]++;

	if (lock == MGR_LOCK)
		(void)pthread_mutex_unlock(&this->lock);
	return 0;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Returns the first buffer node of the buffer status queue specified by the memory manager
 *
 * @param[in] const queue_node *buffer_queue_node: buffer queue node
 * @param[out] None
 *
 * @retval Pointer to the queue node structure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static queue_node *buffer_queue_list_first(const queue_node *buffer_queue_node)
{
	return buffer_queue_node->next;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Get the buffer of the buffer status queue of the vpm memory manager and update the buffer status
 *
 * @param[in] buffer_mgr_t * this：Pointer to vpm memory manager
 * @param[in] buffer_state_e state：Status refers to the status queue from which to obtain the buffer
 * @param[in] mgr_lock_state_e lock：Whether lock protection is required for operation
 * @param[out] None
 *
 * @retval no NULL，success. Pointer to queue node, referring to buffer node
 * @retval NULL：Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
queue_node *buffer_mgr_buf_dequeue(buffer_mgr_t *this, buffer_state_e state, mgr_lock_state_e lock)
{
	queue_node *node;
	buf_node_t *buf_node;

	if (this == NULL) {
		/*! <explain> buf mgr was NULL*/
		vio_err("buf mgr was NULL\n");
		hb_utils_send_sfmu_msg(EventIdMgBufferEnqDeqErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return NULL;
	}
	if (state == BUFFER_INVALID) {
		/*! <explain> buf state was BUFFER_INVALID*/
		vio_err("buf state was BUFFER_INVALID\n");
		hb_utils_send_sfmu_msg(EventIdMgBufferEnqDeqErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return NULL;
	}
	if (lock == MGR_LOCK)
		(void)pthread_mutex_lock(&this->lock);
	if (vio_list_empty(&this->buffer_queue[state]) != 0) {
		if (lock == MGR_LOCK)
			(void)pthread_mutex_unlock(&this->lock);
		vio_dbg("buffer_mgr_buf_dequeue(type %d)--->There no item, queued_count[%s] = %d\n",
			(int32_t)this->buffer_type, g_buf_state_name[state], this->queued_count[state]);
		hb_utils_send_sfmu_msg(EventIdMgBufferEnqDeqErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return NULL;
	}

	node = buffer_queue_list_first(&this->buffer_queue[state]);
	if (node != NULL) {
		vio_list_del(node);
		this->queued_count[state]--;

		buf_node = buffer_mgr_trans_to_buffer_node(node);
		buf_node->vio_buf.img_info.state = BUFFER_INVALID;
	}
	if (lock == MGR_LOCK)
		(void)pthread_mutex_unlock(&this->lock);
	return node;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief The vpm memory manager manages the status of the buffer and transfers the specified buffer to the specified status queue
 *
 * @param[in] buffer_mgr_t * this：Pointer to vpm memory manager
 * @param[in] queue_node * node：Buffer node for buffer status queue conversion
 * @param[in] buffer_state_e state：Status refers to the status queue from which to obtain the buffer
 * @param[in] mgr_lock_state_e lock：Whether lock protection is required for operation
 * @param[out] None
 *
 * @retval 0: Success
 * @retval -1: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t buffer_mgr_trans_buffer(buffer_mgr_t *this, queue_node *node, buffer_state_e state, mgr_lock_state_e lock)
{
	buf_node_t *buf_node;
	buffer_state_e buf_state;

	if ((this == NULL) || (node == NULL)) {
		/*! <explain> buf mgr or node was NULL*/
		vio_err("buf mgr or node was NULL");
		hb_utils_send_sfmu_msg(EventIdMgBufferTransPeakErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -1;
	}

	buf_node = buffer_mgr_trans_to_buffer_node(node);
	buf_state = buf_node->vio_buf.img_info.state;

	if ((state == BUFFER_INVALID) || (buf_state == BUFFER_INVALID)) {
		/*! <explain> buf state was BUFFER_INVALID*/
		vio_err("buf state was BUFFER_INVALID, wrong usage not allow "
			" (deque -> trans).");
		hb_utils_send_sfmu_msg(EventIdMgBufferTransPeakErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -1;
	}
	if (lock == MGR_LOCK)
		(void)pthread_mutex_lock(&this->lock);
	if (vio_list_empty(&this->buffer_queue[buf_state]) != 0) {
		if (lock == MGR_LOCK)
			(void)pthread_mutex_unlock(&this->lock);
		vio_log("buffer_mgr_trans_buffer-->There no item, queued_count[%s] = %d", g_buf_state_name[state],
			this->queued_count[state]);
		hb_utils_send_sfmu_msg(EventIdMgBufferTransPeakErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return 0;
	}

	vio_list_del(node);
	this->queued_count[buf_state]--;
	if (lock == MGR_LOCK)
		(void)pthread_mutex_unlock(&this->lock);

	return buffer_mgr_buf_enqueue(this, node, state, lock);
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Get the buffer of the buffer status queue of the vpm memory manager
 *
 * @param[in] buffer_mgr_t * this：Pointer to vpm memory manager
 * @param[in] buffer_state_e state：Status refers to the status queue from which to obtain the buffer
 * @param[in] mgr_lock_state_e lock：Whether lock protection is required for operation
 * @param[out] None
 *
 * @retval no NULL，success. Pointer to queue node
 * @retval NULL：Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
queue_node *buffer_mgr_peek_buffer(buffer_mgr_t *this, buffer_state_e state, mgr_lock_state_e lock)
{
	queue_node *node;

	if (this == NULL) {
		/*! <explain> buf mgr was NULL*/
		vio_err("buf mgr was NULL ");
		hb_utils_send_sfmu_msg(EventIdMgBufferTransPeakErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return NULL;
	}
	if (state == BUFFER_INVALID) {
		/*! <explain> buf state was BUFFER_INVALID */
		vio_err("buf state was BUFFER_INVALID ");
		hb_utils_send_sfmu_msg(EventIdMgBufferTransPeakErr, __LINE__, SUB_EVENT_NUMBER_5, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return NULL;
	}
	if (lock == MGR_LOCK)
		(void)pthread_mutex_lock(&this->lock);
	if (vio_list_empty(&this->buffer_queue[state]) != 0) {
		if (lock == MGR_LOCK)
			(void)pthread_mutex_unlock(&this->lock);
		hb_utils_send_sfmu_msg(EventIdMgBufferTransPeakErr, __LINE__, SUB_EVENT_NUMBER_6, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return NULL;
	}

	node = buffer_queue_list_first(&this->buffer_queue[state]);
	if (lock == MGR_LOCK)
		(void)pthread_mutex_unlock(&this->lock);
	return node;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Find out whether there is a matching buffer in the specified buffer status queue in the vpm memory manager through the buffer serial number. If it matches, remove the buffer from the queue
 *
 * @param[in] buffer_mgr_t * this：Pointer to vpm memory manager
 * @param[in] buffer_state_e state：Status refers to the status queue from which to obtain the buffer
 * @param[in] int32_t buf_index：Buffer serial number required
 * @param[in] mgr_lock_state_e lock：Whether lock protection is required for operation
 * @param[out] None
 *
 * @retval no NULL，success. Pointer to queue node, referring to buffer node
 * @retval NULL：Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
queue_node *buffer_mgr_find_pop_buffer(buffer_mgr_t *this, buffer_state_e state, int32_t buf_index,
				       mgr_lock_state_e lock)
{
	queue_node *node_pos, *node_next;
	buf_node_t *normal_node;
	queue_node *head;

	if ((this == NULL) || (state == BUFFER_INVALID)) {
		/*! <explain> buf mgr was NULL or BUFFER_INVALID*/
		vio_err("buf mgr was NULL or BUFFER_INVALID \n");
		hb_utils_send_sfmu_msg(EventIdMgBufferFindPopErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return NULL;
	}
	if (lock == MGR_LOCK)
		(void)pthread_mutex_lock(&this->lock);

	if (vio_list_empty(&this->buffer_queue[state]) != 0) {
		if (lock == MGR_LOCK)
			(void)pthread_mutex_unlock(&this->lock);
		vio_log("buffer_mgr_find_pop_buffer-->There no item, queued_count[%s] = %d", g_buf_state_name[state],
			this->queued_count[state]);
		return NULL;
	}

	head = &this->buffer_queue[state];
	node_next = NULL;
	//qac 2462 func from kernel
	//list_for_each_safe//((node_pos), (node_next), &this->buffer_queue[state]) {
	for (node_pos = head->next; buffer_mgr_find_pop_buffer_cmp(node_pos, head) == 0; node_pos = node_next) {
		if (node_pos != NULL) {
			node_next = node_pos->next;

			normal_node = buffer_mgr_trans_to_buffer_node(node_pos);
			if (normal_node->vio_buf.img_info.buf_index == buf_index) {
				vio_list_del(node_pos);
				this->queued_count[state]--;
				normal_node->vio_buf.img_info.state = BUFFER_INVALID;
				if (lock == MGR_LOCK)
					(void)pthread_mutex_unlock(&this->lock);
				return node_pos;
			}
		}
	}
	if (lock == MGR_LOCK)
		(void)pthread_mutex_unlock(&this->lock);
	/*! <explain> There no buffer you wanted*/
	vio_err("There no buf :%d  you wanted \n", buf_index);
	hb_utils_send_sfmu_msg(EventIdMgBufferFindPopErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1, VPMC);
	return NULL;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get buffer node vio buffer struct
 *
 * @param[in] buf_node_t *buf_node: buffer node
 * @param[out] None
 *
 * @retval no NULL，success. Pointer to vio buffer struct
 * @retval NULL：Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static hb_vio_buffer_t *get_user_buf(buf_node_t *buf_node)
{
	hb_vio_buffer_t *tmp;

	if (buf_node != NULL) {
		tmp = &buf_node->vio_buf;
	} else {
		tmp = NULL;
	}
	return tmp;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief free vio buffer to buffer manager
 *
 * @param[in] buffer_mgr_t * this：Pointer to vpm memory manager
 * @param[in] const hb_vio_buffer_t * buf: buffer to be free
 * @param[out] None
 *
 * @retval 0: Success
 * @retval -1: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t buffer_mgr_put_done_buf(buffer_mgr_t *mgr, const hb_vio_buffer_t *buf)
{
	buf_node_t *buf_node;
	hb_vio_buffer_t *user_buf;
	uint32_t pipe_id;
	VIO_DATA_TYPE_E buf_type;

	if ((mgr == NULL) || (buf == NULL)) {
		/*! <explain> put done buf Mgr or buf was null*/
		vio_err("put done buf Mgr or buf was null\n");
		hb_utils_send_sfmu_msg(EventIdVioPutDoneBufErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		if (mgr == NULL)
			return -HB_VIO_MANAGER_NULL;
		else
			return -HB_VIO_BUF_NULL;
	}
	pipe_id = mgr->pipeline_id;
	buf_type = buf->img_info.data_type;

	if (buf_type != mgr->buffer_type) {
		/*! <explain> Put done buf Mgr and buf type was mismatch*/
		vio_err("Put done buf Mgr and buf type was mismatch\n");
		hb_utils_send_sfmu_msg(EventIdVioPutDoneBufErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_BUF_TYPE_INVALID;
	}
	(void)pthread_mutex_lock(&mgr->lock);
	buf_node = (buf_node_t *)buffer_mgr_peek_buffer(mgr, BUFFER_USER, MGR_NO_LOCK);
	if (buf_node != NULL) {
		user_buf = get_user_buf(buf_node);
		if (user_buf->img_info.buf_index == buf->img_info.buf_index) {
			(void)buffer_mgr_trans_buffer(mgr, &buf_node->node, BUFFER_AVAILABLE, MGR_NO_LOCK);
		} else {
			buf_node = (buf_node_t *)buffer_mgr_find_pop_buffer(mgr, BUFFER_USER, buf->img_info.buf_index,
									    MGR_NO_LOCK);
			if (buf_node != NULL) {
				(void)buffer_mgr_buf_enqueue(mgr, &buf_node->node, BUFFER_AVAILABLE, MGR_NO_LOCK);
				vio_dbg("pipe:%u Put buf:%d  sequence unmatch but find "
					"(user %d)(now %d)!\n",
					pipe_id, (int32_t)buf_type, user_buf->img_info.buf_index,
					buf->img_info.buf_index);
			} else {
				/*! <explain> no mark in user queue! may already free*/
				vio_err("pipe:%u buf type:%d index:%d user to release, "
					"no mark in user queue! may already free\n",
					pipe_id, (int32_t)buf_type, buf->img_info.buf_index);
				(void)pthread_mutex_unlock(&mgr->lock);
				hb_utils_send_sfmu_msg(EventIdVioPutDoneBufErr, __LINE__, SUB_EVENT_NUMBER_3,
						       EVENT_ERROR_LEVEL_1, VPMC);
				return -HB_VIO_BUF_NO_MARK_IN_USER_QUEUE;
			}
		}
	} else {
		/*! <explain> no mark in user queue! may already free*/
		vio_err("pipe:%u buf type:%d index:%d user to release, "
			"no mark in user queue! may already free\n",
			pipe_id, (int32_t)buf_type, buf->img_info.buf_index);
		(void)pthread_mutex_unlock(&mgr->lock);
		hb_utils_send_sfmu_msg(EventIdVioPutDoneBufErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_GET_PEEK_BUF_NULL;
	}
	(void)pthread_mutex_unlock(&mgr->lock);
	vio_dbg("pipe:%u User put buf type:%d index:%d frame_id:%u time_stamp(%lu)", pipe_id,
		(int32_t)buf->img_info.data_type, buf->img_info.buf_index, buf->img_info.frame_id,
		buf->img_info.time_stamp);
	return 0;
}
