/*
 *
 * drivers/staging/android/ion/ion.c
 *
 * Copyright (C) 2011 Google, Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */
/**
 * @file ion.c
 *
 * @NO{S21E04C01U}
 * @ASIL{B}
 */


#include <errno.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <devctl.h>
#include <fcntl.h>
#include <sysfs_api.h>
#include <osal.h>
#include <debugfs.h>
#include <sys/resource.h>

#include "hb_mem_log.h"
#include "ion.h"

//#define ION_DRIVER_API_VERSION_MAJOR	1
//#define ION_DRIVER_API_VERSION_MINOR	0

#define ION_MODULE_TYPE_INTERNAL   0x0		/**< the internal module type.*/
#define ION_MODULE_TYPE_BPU        0x1U		/**< the module type of BPU */

#define ION_MODULE_TYPE_VPU        0x2U		/**< the module type of VPU */

#define ION_MODULE_TYPE_JPU        0x3U		/**< the module type of JPU */

#define PRIVATE_USER_MODULE_MEM_BIT_SHIFT  48	/**< private user module memory shift bits.*/
#define ION_MODULE_TYPE_BIT_SHIFT  28	/**< the shift bits of ion module type.*/

#define SPBUFFD 0					/**< share pool buffer share fd index.*/
#define SPBUFID 1					/**<share pool buffer share handle id index*/
#define SPBUFREFCNT 2				/**<share pool buffer reference count index*/
#define SPBUFNUM 3					/**< share pool buffer num index*/
#ifdef LOG_LEVEL_ALL
#define SPWQTIMEOUT 500
#else
#define SPWQTIMEOUT 100				/**<wait time, Linux version is 30ms, qnx longer*/
#endif				
#define FIFONUM (100 * SPBUFNUM)	/**< fifo number.*/

#define ION_MEM_TYPE_BIT_SHIFT     16		/**< the shift bit of the ion memory type.*/
#define ION_MEM_TYPE_MASK          0xFFF	/**< the ion memory type mask.*/

#define ION_SRAM_SG_NUM				2		/**< the sram scatterlist number in sg_table.*/
#define ION_SRAM_SG_FIR			0			/**< the index 0 of sram scatterlist.*/
#define ION_SRAM_SG_SEC			1			/**< the index 0 of sram scatterlist.*/

#define up_read				osal_sema_up
#define up_write			osal_sema_up
#define down_read			osal_sema_down_interruptible
#define down_write			osal_sema_down_interruptible
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
#define seq_puts			seq_printf
/**
 * @struct share_pool_monitor_sync
 * @brief Define the share pool monitor sync
 * @NO{S21E04C01I}
 */
struct share_pool_monitor_sync {
	osal_waitqueue_t share_pool_wait_q;	/**< the share pool wait queue.*/
	int32_t share_pool_cnt;					/**< the share pool count.*/
	int64_t thread_pid[2];						/**< pid and tid.*/
};

/**
 * @struct ion_share_pool_buf
 * @brief Define the share pool buffer
 * @NO{S21E04C01I}
 */
struct ion_share_pool_buf {
	osal_list_head_t hb_list;		/**< ion iovmm map list*/
	struct kref ref;			/**< the reference count.*/
	struct ion_device *dev;		/**< ion device structure.*/
	struct ion_buffer * buffer;	/**< ion buffer */
	struct rb_node hb_node;		/**< ion share pool rbtree node.*/
	struct ion_client *client;	/**< ion client structure.*/
	// struct ion_share_handle *share_hd;
	int32_t share_fd;			/**< the share fd of the share pool buffer.*/
	int32_t share_id;			/**< the share if of the share handle.*/
	int32_t sw_ref_cnt;			/**< the reference count.*/
};

#define MAXSYNCNUM 16				/**< max sync num*/

struct ion_share_label {
	char label[ION_LABEL_LEN];			/**< the label information */
	struct list_head list;				/**< the list node */
	struct kref refcount;				/**< the refer count */
	int32_t share_id;					/**< the share handle id */
	struct ion_device *dev;				/**< thn ion device */
	struct ion_buffer *buffer;			/**< the ion buffer struct */
};

/**
 * @struct ion_share_handle
 * @brief Define the ion share handle
 * @NO{S21E04C01I}
 */
struct ion_share_handle {
	struct kref ref;			/**< the reference.*/
	struct ion_device *dev;		/**< the ion device.*/
	struct ion_buffer * buffer;	/**< the ion buffer.*/
	int id;						/**< the ion share handle id.*/
	struct rb_node hb_node;		/**< the rbtree node.*/
	osal_mutex_t share_hd_lock;	/**< the share handle mutex lock.*/
	osal_waitqueue_t client_cnt_wait_q;	/**< the client wait queue for client count.*/
	int32_t client_cnt;			/**< the client reference count.*/
	unsigned long bitmap[BITS_TO_LONGS(MAXSYNCNUM)]; /**< share pool bit map*/
	struct share_pool_monitor_sync share_pool_sync[MAXSYNCNUM];	/**< the share pool monitor sync.*/
	osal_waitqueue_t consume_cnt_wait_q;	/**< the client wait queue for consume count.*/
	int32_t consume_cnt;		/**< the consume count.*/
	osal_mutex_t consume_cnt_lock;	/**< the consume count lock.*/
	struct ion_share_label *share_label;	/**< the share label struct*/
	bool label_shared;				/**< the label shared flag */
};

/**
 * @struct ion_share_group_handle
 * @brief Define the ion share group handle
 * @NO{S21E04C01I}
 */
struct ion_share_group_handle {
	struct kref ref;			/**< the reference.*/
	struct ion_device *dev;		/**< the ion device.*/
	int id;						/**< the ion share handle id.*/
	struct rb_node hb_node;		/**< the rbtree node.*/
	int32_t client_cnt;			/**< the client reference count.*/
	int32_t share_id[ION_MAX_BUFFER_NUM * ION_MAX_SUB_BUFFER_NUM];
};

struct ion_group_data {
	struct ion_client *client;
	int32_t group_id;
	int32_t import_cnt;
	struct rb_node hb_node;
};

/**
 * @enum ion_mem_type
 * @brief Define the ion memory type.
 * @NO{S21E04C01U}
 */
enum ion_mem_type {
	ION_MEM_TYPE_PYRAMID = 0x7,		/**< pryamid ion memory type.*/
	ION_MEM_TYPE_ISP = 0xB,			/**< isp ion memory type.*/
	ION_MEM_TYPE_GDC_OUT,			/**< gdc out ion memory type.*/
	ION_MEM_TYPE_DISPLAY,			/**< display ion memory type.*/
	ION_MEM_TYPE_GDC,				/**< gdc ion memory type.*/
	ION_MEM_TYPE_BPU = 0x11,		/**< bpu ion memory type.*/
	ION_MEM_TYPE_VIDEO_CODEC = 0x13,/**< video codec ion memory type.*/
	ION_MEM_TYPE_CIM = 0x19,		/**< cim ion memory type.*/
	ION_MEM_TYPE_STITCH = 0x1C,		/**< sticth ion memory type.*/
	ION_MEM_TYPE_OPTICAL_FLOW,		/**< optical flow ion memory type.*/
	ION_MEM_TYPE_JPEG_CODEC,		/**< jpeg codec ion memory type.*/
	ION_MEM_TYPE_VDSP,				/**< vdsp ion memory type.*/
	ION_MEM_TYPE_IPC,				/**< ipc ion memory type.*/
	ION_MEM_TYPE_PCIE,				/**< pcie ion memory type.*/
	ION_MEM_TYPE_YNR,				/**< ynr ion memory type.*/
	ION_MEM_TYPE_OTHER,				/**< other ion memory type.*/
};

/**
 * Purpose: ion data name
 * Value: NA
 * Range: NA
 * Attention: NA
 */
/**
 * ion data name
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static char *_vio_data_type[] = {
	"ipuds0_other", "ipuds1", "ipuds2", "ipuds3", "ipuds4",
	"ipuus", "pymfb", "pymdata", "siffb", "sifraw",
	"sifyuv", "ispyuv", "gdc", "idu", "gdcfb",
	"pymlayer", "rgn", "bpu0", "bpu1", "vpu",
	"vpu0", "vpu1", "vpu2", "vpu3", "vpu4",
	"cimdma", "ispraw", "ispstat", "stitch", "lkof",
	"jpu", "vdsp", "ipc", "pcie", "ynr",
	"other",
	};

bool ion_buffer_cached(struct ion_buffer *buffer)
{
	return !((buffer->flags & (unsigned long)ION_FLAG_CACHED) == 0UL);
}

#ifdef USE_BUFFER_ID
static int ion_alloc_buffer_id(struct ion_device *dev, struct ion_buffer *buffer)
{
	int id;

	if (idr_pre_get(&dev->buffer_idr, 0) == 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do idr_pre_get.\n", TAG, __FUNCTION__, __LINE__);
		return -ENOMEM;
	}

	if (idr_get_new_above(&dev->buffer_idr, buffer, 1, &id) != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate idr for buffer 0x%lx.\n", 
		    TAG, __FUNCTION__, __LINE__, (uint64_t)buffer);
		return -ENOMEM;
	} else {
        MEMLOG(TRACE, "%s <%s:%d> alloc buffer id <0x%lx>:<0x%x>.\n", 
            TAG, __FUNCTION__, __LINE__, (uint64_t)buffer, id);
	}

	buffer->idr_id = id;

    return 0;
}

static struct ion_buffer * ion_get_buffer_by_id(struct ion_device *dev, int id)
{
    struct ion_buffer * buffer;
    
	osal_mutex_lock(&dev->buffer_lock);
	buffer = idr_find(&dev->buffer_idr, id);
	if (IS_ERR_OR_NULL(buffer)) {
		osal_mutex_unlock(&dev->buffer_lock);
		(void)pr_err("%s: find ion buffer ptr failed [%ld].\n",
				__FUNCTION__, PTR_ERR(buffer));
		return (struct ion_buffer *)ERR_PTR(-EINVAL);
	}
	osal_mutex_unlock(&dev->buffer_lock);
	return buffer;
}

static void ion_remove_buffer_id(struct ion_device *dev, int id)
{
    (void)idr_remove(&dev->buffer_idr, id);
}

#endif

/* this function should only be called while dev->lock is held */
static void ion_buffer_add(struct ion_device *dev,
			   struct ion_buffer *buffer)
{
	struct rb_node **p = &dev->buffers.rb_node;
	struct rb_node *parent = NULL;
	struct ion_buffer *entry;

	while (*p != NULL) {
		parent = *p;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		entry = rb_entry(parent, struct ion_buffer, hb_node);

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if ((uint64_t)buffer < (uint64_t)entry) {
			p = &(*p)->rb_left;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		} else if ((uint64_t)buffer > (uint64_t)entry) {
			p = &(*p)->rb_right;
		} else {
			(void)pr_err("%s: buffer already found.", __FUNCTION__);
			BUG();
		}
	}

	rb_link_node(&buffer->hb_node, parent, p);
	rb_insert_color(&buffer->hb_node, &dev->buffers);

#ifdef USE_BUFFER_ID
    if (ion_alloc_buffer_id(dev, buffer)) {
        MEMLOG(ERR, "%s <%s:%d> Fail to do ion_alloc_buffer_id.\n", 
		    TAG, __FUNCTION__, __LINE__);
		BUG();
    }
#endif
}

static int32_t ion_buffer_permission_flag_set(struct ion_buffer *buffer, uint32_t owner_flags,
		uint32_t group_flags, uint32_t other_flags)
{
	if (buffer == NULL) {
		(void)pr_err("%s: invalid parameter ion_buffer.\n", __FUNCTION__);

		return -EINVAL;
	}
	buffer->permission_flags = 0U;

	MEMLOG(TRACE, "%s: get owner_flags:0x%x, group_flags:0x%x, other_flags:0x%x\n",
		__FUNCTION__, owner_flags, group_flags, other_flags);

	if ((owner_flags & (uint32_t)ION_FLAG_READ_PORT) != 0U) {
		buffer->permission_flags |= ION_PERMISSION_OWNER_READ_FLAG;
	}

	if ((owner_flags & (uint32_t)ION_FLAG_WRITE_PORT) != 0U) {
		buffer->permission_flags |= ION_PERMISSION_OWNER_WRITE_FLAG;
	}

	if ((group_flags & (uint32_t)ION_FLAG_READ_PORT) != 0U) {
		buffer->permission_flags |= ION_PERMISSION_GROUP_READ_FLAG;
	}

	if ((group_flags & (uint32_t)ION_FLAG_WRITE_PORT) != 0U) {
		buffer->permission_flags |= ION_PERMISSION_GROUP_WRITE_FLAG;
	}

	if ((other_flags & (uint32_t)ION_FLAG_READ_PORT) != 0U) {
		buffer->permission_flags |= ION_PERMISSION_OTHER_READ_FLAG;
	}

	if ((other_flags & (uint32_t)ION_FLAG_WRITE_PORT) != 0U) {
		buffer->permission_flags |= ION_PERMISSION_OTHER_WRITE_FLAG;
	}

	MEMLOG(TRACE, "%s: set permission_flags done :0x%x\n", __FUNCTION__, buffer->permission_flags);

	return 0;
}

/* this function should only be called while dev->lock is held */
/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief create an buffer
 *
 * @param[in] heap: the ion heap structure.
 * @param[in] dev: the ion device structure.
 * @param[in] len: the buffer size
 * @param[in] align: the alloc alignment
 * @param[in] flags: the alloc flags
 *
 * @retval "ion_buffer": the ion buffer structure
 * @retval "ERR_PTR": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static struct ion_buffer *ion_buffer_create(struct ion_heap *heap,
				     struct ion_device *dev,
				     unsigned long len,
				     unsigned long align,
				     unsigned long flags, pid_t hb_pid, uid_t hb_uid, gid_t hb_gid)
{
	struct ion_buffer *buffer;
	int ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	buffer = (struct ion_buffer *)osal_kzalloc(sizeof(*buffer), 0);
	if (buffer == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_buffer *)ERR_PTR(-ENOMEM);
	}

	buffer->heap = heap;
	buffer->flags = flags & (~(unsigned long)ION_FLAG_USE_POOL);
	buffer->dev = dev;
	buffer->size = len;
	buffer->priv_buffer = NULL;
	buffer->permission_flags = 0U;
	buffer->hb_pid = hb_pid;
	buffer->hb_uid = hb_uid;
	buffer->hb_gid = hb_gid;
	kref_init(&buffer->ref);

	MEMLOG(TRACE, "%s: buffer permission_flags 0x%x\n", __FUNCTION__, buffer->permission_flags);

	ret = heap->ops->allocate(heap, buffer, len, align, flags);

	if (ret) {
		if ((heap->flags & ION_HEAP_FLAG_DEFER_FREE) == 0UL) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err2;
		}

		(void)ion_heap_freelist_drain(heap, 0);
		ret = heap->ops->allocate(heap, buffer, len, align,
					  flags);
		if (ret) {
			(void)pr_err("%s: ion heap alloc failed[%d]\n", __FUNCTION__, ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err2;
		}
	}

	if (buffer->hb_sg_table == NULL) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		WARN_ONCE(1, "This heap needs to set the sgtable");
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	//osal_list_head_init(&buffer->vmas);
	osal_list_head_init(&buffer->attachments);

#ifdef CONFIG_HOBOT_IOMMU
	osal_list_head_init(&buffer->iovas);
#endif
	osal_mutex_init(&buffer->lock);

	osal_mutex_lock(&dev->buffer_lock);
	ion_buffer_add(dev, buffer);
	osal_mutex_unlock(&dev->buffer_lock);
	return buffer;

err1:
	heap->ops->free(buffer);
err2:
	osal_kfree(buffer);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	return (struct ion_buffer *)ERR_PTR(ret);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void ion_buffer_destroy(struct ion_buffer *buffer)
{
#ifdef CONFIG_HOBOT_IOMMU
	struct ion_iovm_map *iovm_map;
	struct ion_iovm_map *tmp;
#endif
	if (buffer->kmap_cnt > 0) {
		(void)pr_warn_once("%s: buffer still mapped in the kernel\n",
			     __FUNCTION__);
		buffer->heap->ops->unmap_kernel(buffer->heap, buffer);
	}
#ifdef CONFIG_HOBOT_IOMMU
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	osal_list_for_each_entry_safe(iovm_map, tmp, &buffer->iovas, list) { /* PRQA S 3673,0497,2810,1020,3432,0306,1021 */
		(void)hobot_iovmm_unmap_sg(iovm_map->dev, iovm_map->iova, iovm_map->size);
		osal_list_del(&iovm_map->list);
		osal_kfree(iovm_map);
	}
#endif

	buffer->heap->ops->free(buffer);

	osal_kfree(buffer);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void _ion_buffer_destroy(struct kref *hb_kref)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct ion_buffer *buffer = container_of(hb_kref, struct ion_buffer, ref);
	struct ion_heap *heap = buffer->heap;
	struct ion_device *dev = buffer->dev;

	osal_mutex_lock(&dev->buffer_lock);
	rb_erase(&buffer->hb_node, &dev->buffers);
#ifdef USE_BUFFER_ID
	ion_remove_buffer_id(dev, buffer->idr_id);
#endif
	osal_mutex_unlock(&dev->buffer_lock);

	if (buffer->priv_buffer != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		struct ion_buffer *buffer2 = (struct ion_buffer *)buffer->priv_buffer;

		(void)pr_info("ready to free buffer2, the size is %lx, the heap type is %d, the heap name is %s\n",
					buffer2->size, buffer2->heap->type, buffer2->heap->name);
		osal_mutex_lock(&dev->buffer_lock);
		rb_erase(&buffer2->hb_node, &dev->buffers);
		osal_mutex_unlock(&dev->buffer_lock);
		buffer->size = buffer->size - buffer2->size;

		if (heap->flags & ION_HEAP_FLAG_DEFER_FREE)
			ion_heap_freelist_add(heap, buffer2);
		else
			ion_buffer_destroy(buffer2);
	}

	if (heap->flags & ION_HEAP_FLAG_DEFER_FREE)
		ion_heap_freelist_add(heap, buffer);
	else
		ion_buffer_destroy(buffer);
}

static void ion_buffer_get(struct ion_buffer *buffer)
{
	kref_get(&buffer->ref);
}

int ion_buffer_put(struct ion_buffer *buffer)
{
	return kref_put(&buffer->ref, _ion_buffer_destroy);
}

static void ion_buffer_add_to_handle(struct ion_buffer *buffer)
{
	osal_mutex_lock(&buffer->lock);
	buffer->handle_count++;
	osal_mutex_unlock(&buffer->lock);
}

static void ion_buffer_remove_from_handle(struct ion_buffer *buffer)
{
	/*
	 * when a buffer is removed from a handle, if it is not in
	 * any other handles, copy the taskcomm and the pid of the
	 * process it's being removed from into the buffer.  At this
	 * point there will be no way to track what processes this buffer is
	 * being used by, it only exists as a dma_buf file descriptor.
	 * The taskcomm and pid can provide a debug hint as to where this fd
	 * is in the system
	 */
	osal_mutex_lock(&buffer->lock);
	buffer->handle_count--;
	BUG_ON(buffer->handle_count < 0);
	if (buffer->handle_count == 0) {
#if 0
		struct task_struct *task;

		task = current->group_leader;
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		(void)get_task_comm(buffer->task_comm, task);
#endif
		buffer->hb_pid = gettid();
	}
	osal_mutex_unlock(&buffer->lock);
}

static void ion_share_label_destroy(struct kref *hb_kref)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct ion_share_label *share_label = container_of(hb_kref, struct ion_share_label, refcount);

	osal_list_del(&share_label->list);
	osal_kfree(share_label);
}

static struct ion_share_label *ion_share_label_create(struct ion_device *dev, int32_t share_id,
		char *label, struct ion_buffer *buffer)
{
	struct ion_share_label *share_label;
	int32_t ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	share_label = (struct ion_share_label*)osal_kzalloc(sizeof(struct ion_share_label), 0);
	if (share_label == NULL) {
		pr_err("%s:%d alloc ion share label struct failed\n", __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(-ENOMEM);
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = strlcpy(share_label->label, label, ION_LABEL_LEN);
	if (ret == -E2BIG) {
		osal_kfree(share_label);

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return ERR_PTR(ret);
	}

	share_label->dev = dev;
	kref_init(&share_label->refcount);
	osal_mutex_lock(&dev->share_label_lock);
	osal_list_add(&share_label->list, &dev->share_labels);
	osal_mutex_unlock(&dev->share_label_lock);
	share_label->buffer = buffer;
	share_label->share_id = share_id;

	return share_label;
}

static void ion_share_label_put(struct ion_share_label *share_label)
{
	struct ion_device *dev = share_label->dev;
	int ret;

	osal_mutex_lock(&dev->share_label_lock);
	ret = kref_put(&share_label->refcount, ion_share_label_destroy);
	osal_mutex_unlock(&dev->share_label_lock);
}

static void ion_share_label_get(struct ion_share_label *share_label)
{
	kref_get(&share_label->refcount);
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief create an ion share handle for the buffer
 *
 * @param[in] dev: the ion device pointer
 * @param[in] buffer: the buffer pointer
 *
 * @retval "=-12": create the ion share handle failed, lack memory 
 * @retval correct_ptr: create the ion share handle succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct ion_share_handle *ion_share_handle_create(struct ion_device *dev,
									struct ion_buffer *buffer)
{
	int i = 0;
	struct ion_share_handle *share_hd;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	share_hd = (struct ion_share_handle *)osal_kzalloc(sizeof(struct ion_share_handle), 0);
	if (share_hd == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_share_handle *)ERR_PTR(-ENOMEM);
	}

	kref_init(&share_hd->ref);
	osal_mutex_init(&share_hd->share_hd_lock);
	share_hd->dev = dev;
	ion_buffer_get(buffer);
	share_hd->buffer = buffer;
    osal_waitqueue_init(&share_hd->client_cnt_wait_q);
	osal_mutex_init(&share_hd->consume_cnt_lock);
    osal_waitqueue_init(&share_hd->consume_cnt_wait_q);


	share_hd->consume_cnt = 0;
	share_hd->client_cnt++;
	share_hd->label_shared = false;
	for (i = 0; i < MAXSYNCNUM; i++) {
        osal_waitqueue_init(&share_hd->share_pool_sync[i].share_pool_wait_q);
		share_hd->share_pool_sync[i].share_pool_cnt = 0;
		share_hd->share_pool_sync[i].thread_pid[0] = -1;
		share_hd->share_pool_sync[i].thread_pid[1] = -1;
		(void)osal_cmn_test_and_clear_bit((uint32_t)i, share_hd->bitmap);
	}

	return share_hd;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief destroy the ion share handle for the buffer
 *
 * @param[in] kref: the ion share handle reference count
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
static void ion_share_handle_destroy(struct kref *hb_kref)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct ion_share_handle *share_hd = container_of(hb_kref, struct ion_share_handle, ref);
	struct ion_device *dev = share_hd->dev;
	struct ion_buffer *buffer = share_hd->buffer;
	struct ion_share_label *share_label = share_hd->share_label;

	(void)idr_remove(&dev->shd_idr, share_hd->id);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	if (!RB_EMPTY_NODE(&share_hd->hb_node))
		rb_erase(&share_hd->hb_node, &dev->share_buffers);

	(void)ion_buffer_put(buffer);
	if (share_hd->label_shared) {
		ion_share_label_put(share_label);
	}

	osal_kfree(share_hd);
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief increase the ion share handle reference count
 *
 * @param[in] share_hd: the ion share handle pointer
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
static void ion_share_handle_get(struct ion_share_handle *share_hd)
{
	kref_get(&share_hd->ref);
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief decrease the ion share handle reference count, if the count becomes to 0, call ion_share_handle_destroy
 *
 * @param[in] share_hd: the ion share handle pointer
 *
 * @retval "=1": decrease the ion share handle reference count and release the ion share handle 
 * @retval "=0": only decrease the ion share handle reference count
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int ion_share_handle_put(struct ion_share_handle *share_hd)
{
	struct ion_device *dev = share_hd->dev;
	int ret;

	osal_mutex_lock(&dev->share_lock);
	ret = kref_put(&share_hd->ref, ion_share_handle_destroy);
	osal_mutex_unlock(&dev->share_lock);

	return ret;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief increase the ion share handle client reference count
 *
 * @param[in] share_hd: the ion share handle pointer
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
static void ion_share_handle_add_to_handle(struct ion_share_handle *share_hd)
{
	osal_mutex_lock(&share_hd->share_hd_lock);
	share_hd->client_cnt++;
	osal_mutex_unlock(&share_hd->share_hd_lock);
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief decrease the ion share handle client reference count and wake up the wait queue
 *
 * @param[in] share_hd: the ion share handle pointer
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
static void ion_share_handle_remove_from_handle(struct ion_share_handle *share_hd)
{
	osal_mutex_lock(&share_hd->share_hd_lock);
	if (share_hd->client_cnt == 0) {
		(void)pr_warn("%s: Double removing share handle(share id %d) detected! bailing...\n",
			__FUNCTION__, share_hd->id);
	} else {
		share_hd->client_cnt--;
	}
	osal_wake_up_all(&share_hd->client_cnt_wait_q);
	osal_mutex_unlock(&share_hd->share_hd_lock);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t ion_permission_flags_set(struct ion_client *client, pid_t hb_pid, int32_t share_id,
			uint32_t owner_flags, uint32_t group_flags, uint32_t other_flags)
{
	struct ion_buffer *buffer = NULL;
	struct ion_device *dev = NULL;
	struct ion_share_handle *share_hd = NULL;
	int32_t ret = 0;

	if (client == NULL) {
		(void)pr_err("%s(%d): client struct is NULL\n", __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return -EINVAL;
	}
	dev = client->dev;

	//first find buffer use share id
	osal_mutex_lock(&dev->share_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	share_hd = idr_find(&dev->shd_idr, share_id);
	if (IS_ERR_OR_NULL(share_hd)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s: find ion share handle failed [%ld].\n",
				__FUNCTION__, PTR_ERR(share_hd));
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return -EINVAL;
	}
	buffer = share_hd->buffer;
	ion_buffer_get(buffer);
	ion_share_handle_get(share_hd);
	osal_mutex_unlock(&dev->share_lock);

	if (hb_pid != buffer->hb_pid) {
		(void)pr_err("pid:%d not has the permission to set flags, the buffer owner pid:%d\n",
				hb_pid, buffer->hb_pid);
		ion_share_handle_put(share_hd);
		ion_buffer_put(buffer);
		return -EPERM;
	}

	//third change the permission flags
	osal_mutex_lock(&buffer->lock);
	ret = ion_buffer_permission_flag_set(buffer, owner_flags, group_flags, other_flags);
	if (ret < 0) {
		(void)pr_err("%s: set ion buffer permission flags failed [%d].\n",
				__FUNCTION__, ret);
	}
	osal_mutex_unlock(&buffer->lock);
	ion_share_handle_put(share_hd);
	ion_buffer_put(buffer);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t ion_permission_flags_get(struct ion_client *client, struct ion_permission_data *data,
		pid_t hb_pid, uid_t hb_uid, gid_t hb_gid)
{
	struct ion_buffer *buffer = NULL;
	struct ion_device *dev = NULL;
	struct ion_share_handle *share_hd = NULL;
	int32_t ret = 0;

	if (client == NULL) {
		(void)pr_err("%s(%d): client struct is NULL\n", __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return -EINVAL;
	}
	dev = client->dev;

	//first find buffer use share id
	osal_mutex_lock(&dev->share_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	share_hd = idr_find(&dev->shd_idr, data->share_id);
	if (IS_ERR_OR_NULL(share_hd)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s: find ion share handle failed [%ld].\n",
				__FUNCTION__, PTR_ERR(share_hd));
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return -EINVAL;
	}
	buffer = share_hd->buffer;
	data->pid_flags = 0U;
	data->owner_flags = 0U;
	data->group_flags = 0U;
	data->other_flags = 0U;

	osal_mutex_lock(&buffer->lock);
	if (buffer->hb_pid == hb_pid) {
		MEMLOG(TRACE, "%s: current pid flags get\n", __FUNCTION__);
		data->pid_flags |= ION_PERMISSION_VALID;
		if ((buffer->flags & (uint64_t)ION_FLAG_READ_PORT) != 0U) {
			data->pid_flags |= ION_PERMISSION_READ;
		}
		if ((buffer->flags & (uint64_t)ION_FLAG_WRITE_PORT) != 0U) {
			data->pid_flags |= ION_PERMISSION_WRITE;
		}
	} else if (buffer->hb_uid == hb_uid) {
		MEMLOG(TRACE, "%s: owner flags get\n", __FUNCTION__);
		data->owner_flags = (ION_PERMISSION_OWNER_VALID_FLAG | buffer->permission_flags) >> ION_PERMISSION_OWNER_OFFSET;
	} else if (buffer->hb_gid == hb_gid) {
		MEMLOG(TRACE, "%s: group flags get\n", __FUNCTION__);
		data->group_flags = (ION_PERMISSION_GROUP_VALID_FLAG | buffer->permission_flags) >> ION_PERMISSION_GROUP_OFFSET;
	} else {
		MEMLOG(TRACE, "%s: group flags get\n", __FUNCTION__);
		data->other_flags = (ION_PERMISSION_OTHER_VALID_FLAG | buffer->permission_flags) >> ION_PERMISSION_OTHER_OFFSET;
	}
	osal_mutex_unlock(&buffer->lock);
	osal_mutex_unlock(&dev->share_lock);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t ion_buf_gid_set(struct ion_client *client, struct ion_gid_data *data, pid_t hb_pid)
{
	struct ion_buffer *buffer = NULL;
	struct ion_device *dev = NULL;
	struct ion_share_handle *share_hd = NULL;
	int32_t ret = 0;

	if (client == NULL) {
		(void)pr_err("%s(%d): client struct is NULL\n", __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return -EINVAL;
	}
	dev = client->dev;

	//first find buffer use share id
	osal_mutex_lock(&dev->share_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	share_hd = idr_find(&dev->shd_idr, data->share_id);
	if (IS_ERR_OR_NULL(share_hd)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s: find ion share handle failed [%ld].\n",
				__FUNCTION__, PTR_ERR(share_hd));
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return -EINVAL;
	}
	buffer = share_hd->buffer;
	ion_buffer_get(buffer);
	ion_share_handle_get(share_hd);
	osal_mutex_unlock(&dev->share_lock);

	if (hb_pid != buffer->hb_pid) {
		(void)pr_err("pid:%d not has the permission to set gid, the buffer owner pid:%d\n",
				hb_pid, buffer->hb_pid);
		ion_share_handle_put(share_hd);
		ion_buffer_put(buffer);
		return -EPERM;
	}

	osal_mutex_lock(&buffer->lock);
	buffer->hb_gid = data->hb_gid;
	MEMLOG(TRACE, "%s: buffer gid set:%d\n", __FUNCTION__, buffer->hb_gid);
	osal_mutex_unlock(&buffer->lock);
	ion_share_handle_put(share_hd);
	ion_buffer_put(buffer);

	return ret;
}

static int32_t ion_shm_create_handle(struct ion_buffer *buffer, pid_t hb_pid, uid_t hb_uid, gid_t hb_gid,
		shm_handle_t *handlep, uint32_t *perm_flags)
{
	uint32_t permission_flags = 0U;
	int32_t flags = 0, ret = 0;
	shm_handle_t shm_handle;

	osal_mutex_lock(&buffer->lock);
	if (buffer->hb_pid == hb_pid) {
		if ((buffer->flags & (uint64_t)ION_FLAG_READ_PORT) != 0U) {
			permission_flags |= ION_PERMISSION_READ;
			MEMLOG(TRACE, "%s(%d): permission_flags 0x%x\n", __FUNCTION__, __LINE__, permission_flags);
		}
		if ((buffer->flags & (uint64_t)ION_FLAG_WRITE_PORT) != 0U) {
			permission_flags |= ION_PERMISSION_WRITE;
			MEMLOG(TRACE, "%s(%d): permission_flags 0x%x\n", __FUNCTION__, __LINE__, permission_flags);
		}
	} else if (buffer->hb_uid == hb_uid) {
		permission_flags = (buffer->permission_flags) >> ION_PERMISSION_OWNER_OFFSET;
		MEMLOG(TRACE, "%s(%d): permission_flags 0x%x\n", __FUNCTION__, __LINE__, permission_flags);
	} else if (buffer->hb_gid == hb_gid) {
		permission_flags = (buffer->permission_flags) >> ION_PERMISSION_GROUP_OFFSET;
		MEMLOG(TRACE, "%s(%d): permission_flags 0x%x\n", __FUNCTION__, __LINE__, permission_flags);
	} else {
		permission_flags = (buffer->permission_flags) >> ION_PERMISSION_OTHER_OFFSET;
		MEMLOG(TRACE, "%s(%d): permission_flags 0x%x\n", __FUNCTION__, __LINE__, permission_flags);
	}
	osal_mutex_unlock(&buffer->lock);

	if (((permission_flags & ION_PERMISSION_READ) != 0U) &&
		((permission_flags & ION_PERMISSION_WRITE) != 0U)) {
		MEMLOG(TRACE, "%s, read write flags\n", __FUNCTION__);
		flags = O_RDWR;
	} else if ((permission_flags & ION_PERMISSION_WRITE) != 0U) {
		MEMLOG(TRACE, "%s, write only flags\n", __FUNCTION__);
		flags = O_RDWR;
	} else if ((permission_flags & ION_PERMISSION_READ) != 0U) {
		MEMLOG(TRACE, "%s, read only flags\n", __FUNCTION__);
		flags = O_RDONLY;
	} else {
		MEMLOG(TRACE, "%s, NONE flags\n", __FUNCTION__);
		flags = 0;
	}
	MEMLOG(TRACE, "%s: flags 0x%x, pid: %d\n", __FUNCTION__, flags, hb_pid);

	//ret = shm_create_handle(buffer->shm_fd, hb_pid, O_RDWR, &shm_handle, SHM_CREATE_HANDLE_OPT_NOFD);
	ret = shm_create_handle(buffer->shm_fd, hb_pid, flags, &shm_handle, 0);
	if (ret != 0) {
		ret = errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to do shm_create_handle(%s).\n",
			TAG, __func__, __LINE__, strerror(ret));
		return -ret;
	}
	MEMLOG(TRACE, "%s: share handle :%lx create done\n", __FUNCTION__, shm_handle);
	*handlep = shm_handle;
	*perm_flags = permission_flags;

	return ret;
}

static struct ion_group_data *ion_group_data_create(struct ion_client *client, int32_t group_id)
{
	struct ion_group_data *group_data;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	group_data = (struct ion_group_data *)osal_kzalloc(sizeof(*group_data), 0);
	if (group_data == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_group_data *)ERR_PTR(-ENOMEM);
	}

	group_data->client = client;
	group_data->group_id = group_id;
	group_data->import_cnt = 1;

	return group_data;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t ion_group_data_add(struct ion_client *client, struct ion_group_data *group_data)
{
	struct rb_node *parent = NULL;
	struct rb_node **p;
	struct ion_group_data *entry;

	p = &client->group_datas.rb_node;
	while (*p != NULL) {
		parent = *p;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		entry = rb_entry(parent, struct ion_group_data, hb_node);

		if (group_data->group_id < entry->group_id)
			p = &(*p)->rb_left;
		else if (group_data->group_id > entry->group_id)
			p = &(*p)->rb_right;
		else
			WARN(true, "%s: group id already found.", __FUNCTION__);
	}
	rb_link_node(&group_data->hb_node, parent, p);
	rb_insert_color(&group_data->hb_node, &client->group_datas);

	return 0;
}

static void ion_group_data_destroy(struct ion_group_data *group_data)
{
	struct ion_client *client = group_data->client;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	if (!RB_EMPTY_NODE(&group_data->hb_node))
		rb_erase(&group_data->hb_node, &client->group_datas);

	osal_kfree(group_data);
}

static void ion_group_data_get(struct ion_group_data *group_data)
{
	//struct ion_client *client;

	//client = group_data->client;
	group_data->import_cnt++;
}

static void ion_group_data_put(struct ion_group_data *group_data)
{
	struct ion_client *client;

	if (group_data->import_cnt == 0) {
		pr_warn("%s: Double group data(group id %d) detected! bailing...\n",
			__FUNCTION__, group_data->group_id);
		return;
	}

	client = group_data->client;
	osal_mutex_lock(&client->group_lock);
	group_data->import_cnt--;
	if (group_data->import_cnt == 0) {
		ion_group_data_destroy(group_data);
	}
	osal_mutex_unlock(&client->group_lock);
}

static void ion_group_data_put_nolock(struct ion_group_data *group_data)
{
	//struct ion_client *client;

	if (group_data->import_cnt == 0) {
		pr_warn("%s: Double group data(group id %d) detected! bailing...\n",
			__FUNCTION__, group_data->group_id);
		return;
	}

	//client = group_data->client;
	group_data->import_cnt--;
	if (group_data->import_cnt == 0) {
		ion_group_data_destroy(group_data);
	}
}

static struct ion_group_data *ion_group_data_lookup(struct ion_client *client, int32_t group_id)
{
	struct rb_node *n = client->group_datas.rb_node;

	while (n != NULL) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct ion_group_data *entry = rb_entry(n, struct ion_group_data, hb_node);

		if (group_id < entry->group_id)
			n = n->rb_left;
		else if (group_id > entry->group_id)
			n = n->rb_right;
		else
			return entry;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	return ERR_PTR(-EINVAL);
}

static struct ion_share_group_handle *ion_share_handle_group_create(struct ion_device *dev)
{
	struct ion_share_group_handle *share_group_hd;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	share_group_hd = (struct ion_share_group_handle *)osal_kzalloc(sizeof(struct ion_share_group_handle), 0);
	if (share_group_hd == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_share_group_handle *)ERR_PTR(-ENOMEM);
	}

	kref_init(&share_group_hd->ref);
	share_group_hd->dev = dev;
	share_group_hd->client_cnt++;

	return share_group_hd;
}

static void ion_share_handle_group_destroy(struct kref *hb_kref)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct ion_share_group_handle *share_group_hd = container_of(hb_kref, struct ion_share_group_handle, ref);
	struct ion_device *dev = share_group_hd->dev;

	idr_remove(&dev->group_idr, share_group_hd->id);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	if (!RB_EMPTY_NODE(&share_group_hd->hb_node))
		rb_erase(&share_group_hd->hb_node, &dev->share_groups);

	osal_kfree(share_group_hd);
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t ion_share_handle_group_add(struct ion_device *dev, struct ion_share_group_handle *share_group_hd)
{
	struct rb_node *parent = NULL;
	struct rb_node **p;
	struct ion_share_group_handle *entry;
	int id;

	id = idr_alloc(&dev->group_idr, share_group_hd, 1, 0, 0);
	if (id < 0) {
		pr_err("%s: failed alloc idr [%d]\n", __func__, id);
		return id;
	}
	share_group_hd->id = id;

	p = &dev->share_groups.rb_node;
	while (*p != NULL) {
		parent = *p;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		entry = rb_entry(parent, struct ion_share_group_handle, hb_node);

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if ((uint64_t)share_group_hd < (uint64_t)entry)
			p = &(*p)->rb_left;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		else if ((uint64_t)share_group_hd > (uint64_t)entry)
			p = &(*p)->rb_right;
		else
			WARN(true, "%s: ion share group handle already found.", __FUNCTION__);
	}
	rb_link_node(&share_group_hd->hb_node, parent, p);
	rb_insert_color(&share_group_hd->hb_node, &dev->share_groups);

	return 0;
}

static void ion_share_handle_group_get(struct ion_share_group_handle *share_group_hd)
{
	kref_get(&share_group_hd->ref);
}

static int ion_share_handle_group_put(struct ion_share_group_handle *share_group_hd)
{
	struct ion_device *dev = share_group_hd->dev;
	int ret;

	osal_mutex_lock(&dev->share_group_lock);
	ret = kref_put(&share_group_hd->ref, ion_share_handle_group_destroy);
	osal_mutex_unlock(&dev->share_group_lock);

	return ret;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief get the ion share handle client reference count
 *
 * @param[in] share_hd: the ion share handle pointer
 *
 * @return the client reference count
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ion_share_handle_get_share_info(struct ion_share_handle *share_hd)
{
	int32_t ret;

	osal_mutex_lock(&share_hd->share_hd_lock);
	ret = share_hd->client_cnt;
	osal_mutex_unlock(&share_hd->share_hd_lock);

	return ret;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief get the ion share handle consume reference count
 *
 * @param[in] share_hd: the ion share handle pointer
 *
 * @return the client consume count
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ion_share_handle_get_consume_info(struct ion_share_handle *share_hd)
{
	int32_t ret;

	osal_mutex_lock(&share_hd->consume_cnt_lock);
	ret = share_hd->consume_cnt;
	osal_mutex_unlock(&share_hd->consume_cnt_lock);

	return ret;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief increase the ion handle import count and ion share handle client reference count
 *
 * @param[in] handle: the ion handle pointer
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
static void ion_handle_import_get(struct ion_handle *handle)
{
	struct ion_share_handle * sh_hd = handle->sh_hd;

	handle->import_cnt++;
	if (sh_hd != NULL) {
		ion_share_handle_add_to_handle(sh_hd);
	}

	return;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief decrease the ion handle import consume count and ion share handle client consume count
 *
 * @param[in] handle: the ion handle pointer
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
static void ion_handle_import_consume_put(struct ion_handle *handle)
{
	struct ion_share_handle * share_hd = handle->sh_hd;

	if (handle->import_consume_cnt == 0) {
		(void)pr_warn("%s: Double unimport handle(share id %d) detected! bailing...\n",
			__FUNCTION__, handle->share_id);
		return;
	}

	handle->import_consume_cnt--;
	if (share_hd != NULL) {
		osal_mutex_lock(&share_hd->consume_cnt_lock);
		if (share_hd->consume_cnt == 0) {
			(void)pr_warn("%s: Double removing share handle(share id %d) detected! bailing...\n",
				__FUNCTION__, share_hd->id);
		} else {
			share_hd->consume_cnt--;
			MEMLOG(TRACE, "%s <%s:%d> share_hd->consume_cnt = %d \n", TAG, __FUNCTION__, __LINE__, share_hd->consume_cnt);
		}
		osal_wake_up_all(&share_hd->consume_cnt_wait_q);
		osal_mutex_unlock(&share_hd->consume_cnt_lock);
	}
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief decrease the ion handle import count and ion share handle client reference count
 *
 * @param[in] handle: the ion handle pointer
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
static void ion_handle_import_put(struct ion_handle *handle)
{
	struct ion_share_handle * sh_hd = handle->sh_hd;

	if (handle->import_cnt == 0) {
		(void)pr_warn("%s: Double unimport handle(share id %d) detected! bailing...\n",
			__FUNCTION__, handle->share_id);
		return;
	}
	handle->import_cnt--;
	if (sh_hd != NULL) {
		ion_share_handle_remove_from_handle(sh_hd);
	}

	return;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief create an ion handle for the buffer
 *
 * @param[in] client: the ion client
 * @param[in] buffer: the buffer pointer
 *
 * @retval "=-12" create the ion handle failed, lack memory 
 * @retval correct_ptr create the ion handle succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct ion_handle *ion_handle_create(struct ion_client *client,
				     struct ion_buffer *buffer)
{
	struct ion_handle *handle;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	handle = (struct ion_handle *)osal_kzalloc(sizeof(*handle), 0);
	if (handle == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_handle *)ERR_PTR(-ENOMEM);
	}
	kref_init(&handle->ref);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	RB_CLEAR_NODE(&handle->hb_node);
	handle->client = client;
	ion_buffer_get(buffer);
	ion_buffer_add_to_handle(buffer);
	handle->buffer = buffer;
	handle->import_cnt++;
	handle->import_consume_cnt = 0;

	return handle;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief destroy the ion handle for the buffer
 *
 * @param[in] kref: the kref structure for reference count
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void ion_handle_destroy(struct kref *hb_kref)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct ion_handle *handle = container_of(hb_kref, struct ion_handle, ref);
	struct ion_client *client = handle->client;
	struct ion_buffer *buffer = handle->buffer;
	struct ion_share_handle *share_hd;
	struct ion_device *dev = client->dev;

	if (handle->share_id != 0) {
		osal_mutex_lock(&dev->share_lock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		share_hd = idr_find(&dev->shd_idr, handle->share_id);
		osal_mutex_unlock(&dev->share_lock);
		if (IS_ERR_OR_NULL(share_hd)) {
			(void)pr_err("%s: find ion share handle failed [%ld].\n",
					__FUNCTION__, PTR_ERR(share_hd));
		} else {
			while (handle->import_cnt) {
				ion_handle_import_put(handle);
			}
			while (handle->import_consume_cnt) {
				ion_handle_import_consume_put(handle);
			}
			(void)ion_share_handle_put(share_hd);
		}
	}
#if 0
	osal_mutex_lock(&buffer->lock);
	while (handle->kmap_cnt)
		ion_handle_kmap_put(handle);
	osal_mutex_unlock(&buffer->lock);
#endif
	(void)idr_remove(&client->handle_idr, handle->id);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	if (!RB_EMPTY_NODE(&handle->hb_node))
		rb_erase(&handle->hb_node, &client->handles);

	ion_buffer_remove_from_handle(buffer);
	(void)ion_buffer_put(buffer);

	osal_kfree(handle);
}

static void ion_handle_get(struct ion_handle *handle)
{
	kref_get(&handle->ref);
}

/* Must hold the client lock */
/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief Check whether the reference of the handle will overflow
 *
 * @param[in] handle: the ion handle
 *
 * @retval handle: will not overflow
 * @retval others: will overflow
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct ion_handle* ion_handle_get_check_overflow(struct ion_handle *handle)
{
	if (kref_read(&handle->ref) + 1U == 0U) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_handle*)ERR_PTR(-EOVERFLOW);
	}
	ion_handle_get(handle);
	return handle;
}

static int ion_handle_put_nolock(struct ion_handle *handle)
{
	int ret;

	ret = kref_put(&handle->ref, ion_handle_destroy);

	return ret;
}

int ion_handle_put(struct ion_handle *handle)
{
	struct ion_client *client = handle->client;
	int ret;

	osal_mutex_lock(&client->lock);
	ret = ion_handle_put_nolock(handle);
	osal_mutex_unlock(&client->lock);

	return ret;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief lockup the ion handle in client by ion buffer
 *
 * @param[in] client: the ion client structure
 * @param[in] buffer: the ion buffer structure
 *
 * @retval ion_handle: success
 * @retval ERR_PTR: fail
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct ion_handle *ion_handle_lookup(struct ion_client *client,
					    struct ion_buffer *buffer)
{
	struct rb_node *n = client->handles.rb_node;

	while (n != NULL) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct ion_handle *entry = rb_entry(n, struct ion_handle, hb_node);

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if ((uint64_t)buffer < (uint64_t)entry->buffer)
			n = n->rb_left;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		else if ((uint64_t)buffer > (uint64_t)entry->buffer)
			n = n->rb_right;
		else
			return entry;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	return (struct ion_handle *)ERR_PTR(-EINVAL);
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief Check whether the reference of the handle will overflow by ion handle id
 *
 * @param[in] client: the ion client structure
 * @param[in] id: the ion handle id
 *
 * @retval handle: will not overflow
 * @retval others: will overflow
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct ion_handle *ion_handle_get_by_id_nolock(struct ion_client *client,
						      int id)
{
	struct ion_handle *handle;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	handle = idr_find(&client->handle_idr, id);
	if (handle != NULL)
		return ion_handle_get_check_overflow(handle);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	return (struct ion_handle *)ERR_PTR(-EINVAL);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01

struct ion_handle *ion_handle_get_by_id(struct ion_client *client,
						int id)
{
	struct ion_handle *handle;

	osal_mutex_lock(&client->lock);
	handle = ion_handle_get_by_id_nolock(client, id);
	osal_mutex_unlock(&client->lock);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	return (handle != NULL) ? handle : (struct ion_handle *)ERR_PTR(-EINVAL);
}

static bool ion_handle_validate(struct ion_client *client,
				struct ion_handle *handle)
{
	//WARN_ON(!mutex_is_locked(&client->lock));
	return idr_find(&client->handle_idr, handle->id) == handle;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int ion_handle_add(struct ion_client *client, struct ion_handle *handle)
{
	int id;
	struct rb_node **p = &client->handles.rb_node;
	struct rb_node *parent = NULL;
	struct ion_handle *entry;

	id = idr_alloc(&client->handle_idr, handle, 1, 0, 0);
	if (id < 0) {
		(void)pr_err("%s: failed alloc idr [%d]\n", __func__, id);
		return id;
	}

	handle->id = id;

	while (*p != NULL) {
		parent = *p;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		entry = rb_entry(parent, struct ion_handle, hb_node);

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if ((uint64_t)handle->buffer < (uint64_t)entry->buffer)
			p = &(*p)->rb_left;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		else if ((uint64_t)handle->buffer > (uint64_t)entry->buffer)
			p = &(*p)->rb_right;
		else
			WARN(true, "%s: buffer already found.", __FUNCTION__);
	}

	rb_link_node(&handle->hb_node, parent, p);
	rb_insert_color(&handle->hb_node, &client->handles);

	return 0;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief add the ion share handle to dev and ion handle
 *
 * @param[in] dev: the ion device
 * @param[in] share_hd: the ion share handle
 * @param[in] handle: the ion handle
 *
 * @retval "<0": alloc idr failed
 * @retval "=0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int ion_share_handle_add(struct ion_device *dev, struct ion_share_handle * share_hd,
				struct ion_handle *handle)
{
	struct rb_node *parent = NULL;
	struct rb_node **p;
	struct ion_share_handle *entry;
	int id;

	id = idr_alloc(&dev->shd_idr, share_hd, 1, 0, 0);
	if (id < 0) {
		(void)pr_err("%s: failed alloc idr [%d]\n", __func__, id);
		return id;
	}
	share_hd->id = id;
	share_hd->buffer->share_id = id;
	handle->share_id = id;
	handle->sh_hd = share_hd;

	p = &dev->share_buffers.rb_node;
	while (*p != NULL) {
		parent = *p;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		entry = rb_entry(parent, struct ion_share_handle, hb_node);

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if ((uint64_t)share_hd < (uint64_t)entry)
			p = &(*p)->rb_left;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		else if ((uint64_t)share_hd > (uint64_t)entry)
			p = &(*p)->rb_right;
		else
			WARN(true, "%s: share handle already found.", __FUNCTION__);
	}
	rb_link_node(&share_hd->hb_node, parent, p);
	rb_insert_color(&share_hd->hb_node, &dev->share_buffers);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t ion_check_import_phys(struct ion_buffer *buffer, struct ion_share_handle_data *data)
{
	int32_t ret = 0;
	size_t len = 0, in_size = data->size;
	phys_addr_t phys_addr = 0, in_phys = data->phys_addr;
	phys_addr_t phys_addr_end = 0,  in_phys_end = 0;

	if (in_size == 0UL) {
		(void)pr_err("%s(%d): invalid size parameter\n", __FUNCTION__, __LINE__);
		return -EINVAL;
	}

	ret = buffer->heap->ops->phys(buffer->heap, buffer, &phys_addr, &len);

	phys_addr_end = phys_addr + len;
	in_phys_end = in_phys + in_size;

	//1. whether warp
	if (phys_addr_end > phys_addr) {
		//2. contigious buffer check
		if ((in_phys < phys_addr) || (in_phys_end <= phys_addr) ||
			(in_phys_end > phys_addr_end) ||
			(in_phys >= phys_addr_end)) {
			(void)pr_err("%s(%d): Invalid import buffer physical address 0x%lx, size %lu.,Should be 0x%lx and %lu.\n",
				__FUNCTION__, __LINE__, in_phys, in_size, phys_addr, len);
			return -EINVAL;
		}
	} else if (buffer->priv_buffer != NULL) {
		//3. sg warp buffer check，normal buffer will not warp
		if (((in_phys < phys_addr) && (in_phys >= phys_addr_end)) ||
		((in_phys_end <= phys_addr) && (in_phys_end > phys_addr_end))) {
			(void)pr_err("%s(%d): Invalid import buffer physical address 0x%lx, size %lu. sg buffer,"
				"Should be 0x%lx and %lu.\n", __FUNCTION__, __LINE__, in_phys, in_size, phys_addr, len);
			return -EINVAL;
		}
	} else {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		pr_debug("%s:%d check import phys success\n", __FUNCTION__, __LINE__);
	}

	data->size = len;

	return ret;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief use ion share handle to import dma buffer with share id
 *
 * @param[in] client: the ion client
 * @param[in] share_id: the share id
 *
 * @retval "correct_pte": succeed
 * @retval "err_ptr": false share_hd
 * @retval "=-22": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct ion_handle *ion_import_dma_buf_with_shareid(struct ion_client *client, int32_t share_id)
{
	struct ion_buffer *buffer;
	struct ion_handle *handle;
	struct ion_device *dev;
	struct ion_share_handle *share_hd;
	//phys_addr_t *addr;
	int ret;

	if (client == NULL) {
		(void)pr_err("%s(%d): client struct is NULL\n", __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}
	dev = client->dev;

	osal_mutex_lock(&dev->share_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	share_hd = idr_find(&dev->shd_idr, share_id);
	if (IS_ERR_OR_NULL(share_hd)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s: find ion share handle failed [%ld].\n",
				__FUNCTION__, PTR_ERR(share_hd));
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (share_hd != NULL) ? (struct ion_handle *)ERR_CAST(share_hd): (struct ion_handle *)ERR_PTR(-EINVAL);
	}
	buffer = share_hd->buffer;
	ion_buffer_get(buffer);
	ion_share_handle_get(share_hd);
	osal_mutex_unlock(&dev->share_lock);

	osal_mutex_lock(&client->lock);
	/* if a handle exists for this buffer just take a reference to it */
	handle = ion_handle_lookup(client, buffer);
	if (!IS_ERR(handle)) {
		ion_handle_get(handle);
		ion_handle_import_get(handle);
		osal_mutex_unlock(&client->lock);
		(void)ion_share_handle_put(share_hd);
		(void)ion_buffer_put(buffer);
		return handle;
	}

	handle = ion_handle_create(client, buffer);
	if (IS_ERR(handle)) {
		osal_mutex_unlock(&client->lock);
		(void)ion_share_handle_put(share_hd);
		(void)ion_buffer_put(buffer);
		return handle;
	}

	ret = ion_handle_add(client, handle);
	if (ret == 0) {
		handle->share_id = share_id;
		handle->sh_hd = share_hd;
		ion_share_handle_add_to_handle(handle->sh_hd);
	}

	osal_mutex_unlock(&client->lock);
	if (ret) {
		(void)ion_handle_put(handle);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		handle = (struct ion_handle *)ERR_PTR(ret);
		(void)ion_share_handle_put(share_hd);
		(void)ion_buffer_put(buffer);
		return handle;
	}
	(void)ion_buffer_put(buffer);

	return handle;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief use ion share handle to import dma buffer
 *
 * @param[in] client: the ion client
 * @param[in] data: the data from user space
 *
 * @retval "correct_pte": succeed
 * @retval "err_ptr": false share_hd
 * @retval "=-22": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static struct ion_handle *ion_share_handle_import_dma_buf(struct ion_client *client,
					struct ion_share_handle_data *data)
{
	struct ion_buffer *buffer;
	struct ion_handle *handle;
	struct ion_device *dev = client->dev;
	struct ion_share_handle *share_hd;
	int share_id = data->sh_handle;
	int ret;

	osal_mutex_lock(&dev->share_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	share_hd = idr_find(&dev->shd_idr, share_id);
	if (IS_ERR_OR_NULL(share_hd)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s: find ion share handle failed [%ld].\n",
				__FUNCTION__, PTR_ERR(share_hd));
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (share_hd != NULL) ? (struct ion_handle *)ERR_CAST(share_hd): (struct ion_handle *)ERR_PTR(-EINVAL);
	}
	buffer = share_hd->buffer;
	data->flags = (int64_t)buffer->flags;
	ion_buffer_get(buffer);
	ion_share_handle_get(share_hd);
	osal_mutex_unlock(&dev->share_lock);

	//check the physical addr
	ret = ion_check_import_phys(buffer, data);
	if (ret != 0) {
		(void)pr_err("%s:Invalid import buffer physical address check failed\n", __FUNCTION__);
		(void)ion_share_handle_put(share_hd);
		(void)ion_buffer_put(buffer);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	osal_mutex_lock(&client->lock);
	/* if a handle exists for this buffer just take a reference to it */
	handle = ion_handle_lookup(client, buffer);
	if (!IS_ERR(handle)) {
		ion_handle_get(handle);
		ion_handle_import_get(handle);
		osal_mutex_unlock(&client->lock);
		(void)ion_share_handle_put(share_hd);
		(void)ion_buffer_put(buffer);
		return handle;
	}

	handle = ion_handle_create(client, buffer);
	if (IS_ERR(handle)) {
		osal_mutex_unlock(&client->lock);
		(void)ion_share_handle_put(share_hd);
		(void)ion_buffer_put(buffer);
		return handle;
	}

	ret = ion_handle_add(client, handle);
	if (ret == 0) {
		handle->share_id = share_id;
		handle->sh_hd = share_hd;
		ion_share_handle_add_to_handle(handle->sh_hd);
	}

	osal_mutex_unlock(&client->lock);
	if (ret) {
		(void)ion_handle_put(handle);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		handle = (struct ion_handle *)ERR_PTR(ret);
		(void)ion_share_handle_put(share_hd);
		(void)ion_buffer_put(buffer);
		return handle;
	}

	(void)ion_buffer_put(buffer);
	return handle;
}

/* this function should only be called while dev->lock is held */
/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief create an buffer which alloc memory form SRAM have two scatterlist
 *
 * @param[in] heap: the ion heap structure.
 * @param[in] dev: the ion device structure.
 * @param[in] len: the buffer size
 * @param[in] align: the alloc alignment
 * @param[in] flags: the alloc flags
 *
 * @retval "ion_buffer": the ion buffer structure
 * @retval "ERR_PTR": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static struct ion_buffer *ion_sg_buffer_create(struct ion_heap *heap,
				     struct ion_device *dev,
				     unsigned long len,
				     unsigned long align,
				     unsigned long flags, pid_t hb_pid, uid_t hb_uid, gid_t hb_gid)
{
	struct ion_buffer *buffer[ION_SRAM_SG_NUM];
	int32_t ret, i;
	uint64_t avail_mem = 0, max_contigous = 0, res_mem = 0;
	struct sg_table *table;
	struct page *hb_page[ION_SRAM_SG_NUM];
	uint32_t heap_id_mask = 0;
	size_t size[ION_SRAM_SG_NUM];
	struct scatterlist *sg;
	uint32_t j = 0;

	ret = get_carveout_info(heap, &avail_mem, &max_contigous);
	if (avail_mem == 0U) {
		(void)pr_err("%s: ion sram heap avail memory is %lx\n", __FUNCTION__, avail_mem);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_buffer *)ERR_PTR(-ENOMEM);
	}

	buffer[ION_SRAM_SG_FIR] = ion_buffer_create(heap, dev, max_contigous, align, flags, hb_pid, hb_uid, hb_gid);
	if (IS_ERR_OR_NULL(buffer[ION_SRAM_SG_FIR])) {
		(void)pr_err("%s: ion alloc memory from sram for scatterlist failed [%p]\n", __FUNCTION__, buffer[ION_SRAM_SG_FIR]);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_buffer *)ERR_PTR(-ENOMEM);
	}

	res_mem = len - max_contigous;
	buffer[ION_SRAM_SG_SEC] = ion_buffer_create(heap, dev, res_mem, align, flags, hb_pid, hb_uid, hb_gid);
	if (IS_ERR_OR_NULL(buffer[ION_SRAM_SG_SEC])) {
		heap_id_mask |= (((uint32_t)ION_HEAP_CARVEOUT_MASK | (uint32_t)ION_HEAP_TYPE_DMA_MASK) | (uint32_t)ION_HEAP_TYPE_CMA_RESERVED_MASK);
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_list_for_each_entry(heap, &dev->heaps, hb_node) {
			if ((((uint32_t)1U << (uint32_t)heap->type) & heap_id_mask) == 0U)
				continue;
			buffer[ION_SRAM_SG_SEC] = ion_buffer_create(heap, dev, res_mem, align, flags, hb_pid, hb_uid, hb_gid);
			if (!IS_ERR_OR_NULL(buffer[ION_SRAM_SG_SEC]))
				break;
		}
		if (IS_ERR_OR_NULL(buffer[ION_SRAM_SG_SEC])) {
			(void)pr_err("%s: ion alloc memory from other heap failed [%p]\n", __FUNCTION__, buffer[ION_SRAM_SG_SEC]);
			(void)ion_buffer_put(buffer[ION_SRAM_SG_FIR]);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			return (struct ion_buffer *)ERR_PTR(-ENOMEM);
		}
		(void)pr_info("alloc from other heap success, the size is %lx, the heap type is %d, the heap name is %s\n",
					buffer[ION_SRAM_SG_SEC]->size, buffer[ION_SRAM_SG_SEC]->heap->type, buffer[ION_SRAM_SG_SEC]->heap->name);
	}

	for (i = 0; i < ION_SRAM_SG_NUM; i++) {
		hb_page[i] = sg_page(buffer[i]->hb_sg_table->sgl);
		size[i] = buffer[i]->size;
	}

	sg_free_table(buffer[ION_SRAM_SG_FIR]->hb_sg_table);

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	table = (struct sg_table *)osal_kzalloc(sizeof(struct sg_table), 0);
	if (table == NULL) {
		(void)ion_buffer_put(buffer[ION_SRAM_SG_SEC]);
		(void)ion_buffer_put(buffer[ION_SRAM_SG_FIR]);
		(void)pr_err("%s: alloc table structure failed\n", __FUNCTION__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_buffer *)ERR_PTR(-ENOMEM);
	}

	ret = sg_alloc_table(table, ION_SRAM_SG_NUM, 0);
	if (ret) {
		osal_kfree(table);
		(void)ion_buffer_put(buffer[ION_SRAM_SG_SEC]);
		(void)ion_buffer_put(buffer[ION_SRAM_SG_FIR]);
		(void)pr_err("%s: sg alloc table failed\n", __FUNCTION__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_buffer *)ERR_PTR(-ENOMEM);
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for_each_sg(table->sgl, sg, table->nents, j) {
		sg_set_page(sg, hb_page[j], (uint32_t)size[j], 0);
	}

	buffer[ION_SRAM_SG_FIR]->priv_virt = table;
	buffer[ION_SRAM_SG_FIR]->hb_sg_table = table;
	buffer[ION_SRAM_SG_FIR]->priv_buffer = (void *)buffer[ION_SRAM_SG_SEC];
	buffer[ION_SRAM_SG_FIR]->size = ((uint64_t)size[ION_SRAM_SG_FIR] + (uint64_t)size[ION_SRAM_SG_SEC]);

	//the seconed buffer handle count is always 1
	ion_buffer_add_to_handle(buffer[ION_SRAM_SG_SEC]);

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for_each_sg(buffer[ION_SRAM_SG_FIR]->hb_sg_table->sgl, sg, table->nents, j) {
		(void)pr_info("%d:the alloc size is %x\n", j, sg->length);
	}

	return buffer[ION_SRAM_SG_FIR];
}

/**
 * @NO{S21E04C01I}
 * @ASIL{B}
 * @brief allocate buffer
 *
 * @param[in] client: the ion client
 * @param[in] len: the buffer size
 * @param[in] align: the alignment
 * @param[in] heap_id_mask: the heap id mask
 * @param[in] flags: the allocate flags
 *
 * @retval "correct_pte": succeed
 * @retval "err_ptr": produce error ptr
 * @retval "=-22": invalid parameter
 * @retval "=-19": no such device
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct ion_handle *ion_alloc(struct ion_client *client, size_t len,
			     size_t align, unsigned int heap_id_mask,
			     unsigned int flags)
{
	struct ion_handle *handle;
	struct ion_device *dev;
	struct ion_buffer *buffer = NULL;
	struct ion_heap *heap;
	uint32_t last_heap_id_mask = 0;
	int32_t ret;
	int32_t heap_march = 0;
	uint32_t type = 0;
	struct ion_share_handle * share_hd;
	struct ion_buffer *private_buffer;

	if (client == NULL) {
		(void)pr_err("%s: client cannot be null\n", __FUNCTION__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	dev = client->dev;

	/*
	 * traverse the list of heaps available in this system in priority
	 * order.  If the heap type is supported by the client, and matches the
	 * request of the caller allocate from it.  Repeat until allocate has
	 * succeeded or all heaps have been tried
	 */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//len = PAGE_ALIGN(len);
	len = ALIGN(len, SZ_64K);

	if (len == 0UL) {
		(void)pr_err("%s: len invalid\n", __FUNCTION__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	down_read(&dev->lock);
	type = flags >> 16;
	flags = flags & 0xffffU;
	/* bpu default not use cma heap */
	if (type == 0U) {
		heap_id_mask = ION_HEAP_TYPE_CMA_RESERVED_MASK;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_list_for_each_entry(heap, &dev->heaps, hb_node) {
			/* if the caller didn't specify this heap id */
			if ((((uint32_t)1U << (uint32_t)heap->type) & heap_id_mask) != 0U) {
				heap_march = 1;
			}
		}
		/* if no cma reserved heap, use cma*/
		if (heap_march == 0) {
			heap_id_mask &= ~(uint32_t)ION_HEAP_TYPE_CMA_RESERVED_MASK;
			heap_id_mask |= (uint32_t)ION_HEAP_TYPE_DMA_MASK;
		}
	} else {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_list_for_each_entry(heap, &dev->heaps, hb_node) {
			/* if the caller didn't specify this heap id */
			if ((((uint32_t)1U << (uint32_t)heap->type) & heap_id_mask) != 0U) {
				heap_march = 1;
			}
		}
		/* if no carveout heap, use cma */
		if (heap_march == 0) {
			heap_id_mask |= (uint32_t)ION_HEAP_TYPE_DMA_MASK;
		}
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	osal_list_for_each_entry(heap, &dev->heaps, hb_node) {
		/* if the caller didn't specify this heap id */
		if ((((uint32_t)1U << (uint32_t)heap->type) & heap_id_mask) == 0U)
			continue;
		buffer = ion_buffer_create(heap, dev, len, align, flags, client->hb_pid, client->hb_uid, client->hb_gid);
		if (IS_ERR(buffer) && ((((uint32_t)1U << (uint32_t)heap->type) & (uint32_t)ION_HEAP_TYPE_CUSTOM_MASK) != 0U)) {
			if ((flags & (uint32_t)ION_FLAG_USE_POOL) != 0U) {
				pr_err("%s: alloc from sram heap for pool failed, sg not support for memory pool now\n", __FUNCTION__);
				up_read(&dev->lock);
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
				return (struct ion_handle *)ERR_PTR(-ENOMEM);
			}

			pr_info("%s: alloc from sram heap failed, ready to alloc sg\n", __FUNCTION__);
			buffer = ion_sg_buffer_create(heap, dev, len, align, flags, client->hb_pid, client->hb_uid, client->hb_gid);
		} else {
			break;
		}
		if (IS_ERR(buffer)) {
			//pr_err("%s: buffer create failed\n", __FUNCTION__);
			MEMLOG(ERR, "%s <%s:%d> buffer with size %ld create error[%ld].\n", TAG, __FUNCTION__, __LINE__, len, PTR_ERR(buffer));
			up_read(&dev->lock);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			return (struct ion_handle *)ERR_PTR(-ENOMEM);
		}
		//initial the child buffer paramters
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		private_buffer = (struct ion_buffer *)buffer->priv_buffer;
		private_buffer->private_flags = type;
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//get_task_comm(private_buffer->task_comm, current->group_leader);
		(void)snprintf(private_buffer->task_comm, sizeof(private_buffer->task_comm), "%s", client->name);
		//private_buffer->hb_pid = task_pid_nr(current);
	}

#ifndef __QNX__
	/* if carveout/cma reserved can't alloc the mem, try use cma*/
	if ((buffer == NULL) || IS_ERR(buffer)) {
		if ((heap_id_mask & (uint32_t)ION_HEAP_CARVEOUT_MASK) > 0U) {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			MEMLOG(TRACE, "%s <%s:%d> Retry alloc carveout 0x%lxByte from cma reserved heap.\n", TAG, __FUNCTION__, __LINE__, len);
			last_heap_id_mask = heap_id_mask;
			heap_id_mask &= ~(uint32_t)ION_HEAP_CARVEOUT_MASK;
			heap_id_mask |= (uint32_t)ION_HEAP_TYPE_CMA_RESERVED_MASK;
		} else if ((heap_id_mask & (uint32_t)ION_HEAP_TYPE_CMA_RESERVED_MASK) > 0U) {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			MEMLOG(TRACE, "%s <%s:%d> Retry alloc cma reserved 0x%lxByte from carveout heap.\n", TAG, __FUNCTION__, __LINE__, len);
			last_heap_id_mask = heap_id_mask;
			heap_id_mask &= ~(uint32_t)ION_HEAP_TYPE_CMA_RESERVED_MASK;
			heap_id_mask |= (uint32_t)ION_HEAP_CARVEOUT_MASK;
		} else if ((heap_id_mask & (uint32_t)ION_HEAP_TYPE_DMA_MASK) > 0U) {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			MEMLOG(TRACE, "%s <%s:%d> Retry alloc cma  0x%lxByte from cma reserved heap\n", TAG, __FUNCTION__, __LINE__, len);
			last_heap_id_mask = heap_id_mask;
			heap_id_mask &= ~(uint32_t)ION_HEAP_TYPE_DMA_MASK;
			heap_id_mask |= (uint32_t)ION_HEAP_TYPE_CMA_RESERVED_MASK;
		} else {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			MEMLOG(ERR, "%s <%s:%d> Not find replace heap\n", TAG, __FUNCTION__, __LINE__);
		}
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_list_for_each_entry(heap, &dev->heaps, hb_node) {
			/* if the caller didn't specify this heap id */
			if ((((uint32_t)1U << (uint32_t)heap->type) & heap_id_mask) == 0U)
				continue;
			buffer = ion_buffer_create(heap, dev, len, align, flags, client->hb_pid, client->hb_uid, client->hb_gid);
			if (!IS_ERR(buffer))
				break;
		}
	}
#else
	last_heap_id_mask = heap_id_mask;
#endif

	if ((buffer == NULL) || IS_ERR(buffer)) {
		if ((last_heap_id_mask & (uint32_t)ION_HEAP_TYPE_CMA_RESERVED_MASK) > 0U) {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			MEMLOG(TRACE, "%s <%s:%d> Retry cma reserved alloc 0x%lxByte from cma heap\n", TAG, __FUNCTION__, __LINE__, len);
			heap_id_mask &= ~(uint32_t)ION_HEAP_CARVEOUT_MASK;
			heap_id_mask |= (uint32_t)ION_HEAP_TYPE_DMA_MASK;
		} else if ((last_heap_id_mask & (uint32_t)ION_HEAP_CARVEOUT_MASK) > 0U) {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			MEMLOG(TRACE, "%s <%s:%d> Retry alloc carveout 0x%lxByte from cma heap\n", TAG, __FUNCTION__, __LINE__, len);
			heap_id_mask &= ~(uint32_t)ION_HEAP_TYPE_CMA_RESERVED_MASK;
			heap_id_mask |= (uint32_t)ION_HEAP_TYPE_DMA_MASK;
		} else if ((last_heap_id_mask & (uint32_t)ION_HEAP_TYPE_DMA_MASK) > 0U) {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
#ifndef __QNX__
			MEMLOG(TRACE, "%s <%s:%d> Retry alloc carveout 0x%lxByte from carveout heap\n", TAG, __FUNCTION__, __LINE__, len);
			heap_id_mask &= ~(uint32_t)ION_HEAP_TYPE_CMA_RESERVED_MASK;
			heap_id_mask |= (uint32_t)ION_HEAP_CARVEOUT_MASK;
#else
			MEMLOG(ERR, "%s <%s:%d> there is none heap for ion cma\n", TAG, __FUNCTION__, __LINE__);
			up_read(&dev->lock);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			return (struct ion_handle *)ERR_PTR(-ENODEV);
#endif
		} else {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			MEMLOG(ERR, "%s <%s:%d> Not find replace heap\n", TAG, __FUNCTION__, __LINE__);
		}
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_list_for_each_entry(heap, &dev->heaps, hb_node) {
			/* if the caller didn't specify this heap id */
			if ((((uint32_t)1U << (uint32_t)heap->type) & heap_id_mask) == 0U)
				continue;
			buffer = ion_buffer_create(heap, dev, len, align, flags, client->hb_pid, client->hb_uid, client->hb_gid);
			if (!IS_ERR(buffer))
				break;
		}
	}
	up_read(&dev->lock);

	if (buffer == NULL) {
		//(void)pr_err("%s: buffer create failed\n", __FUNCTION__);
		MEMLOG(ERR, "%s <%s:%d> buffer create failed(may be not enough memory).\n", TAG, __FUNCTION__, __LINE__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_handle *)ERR_PTR(-ENODEV);
	}

	if (IS_ERR(buffer)) {
		//(void)pr_err("%s: buffer create error[%ld]\n", __FUNCTION__, PTR_ERR(buffer));
		MEMLOG(ERR, "%s <%s:%d> buffer with size %ld create error[%ld].\n", TAG, __FUNCTION__, __LINE__, len, PTR_ERR(buffer));
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_CAST(buffer);
	}
	buffer->private_flags = type;
	buffer->permission_flags |= client->def_perm_flags;

	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//(void)get_task_comm(buffer->task_comm, current->group_leader);
	(void)snprintf(buffer->task_comm, sizeof(buffer->task_comm), "%s", client->name);
	//buffer->hb_pid = task_pid_nr(current);

	handle = ion_handle_create(client, buffer);
	//buffer->hb_pid = client->hb_pid;

	/*
	 * ion_buffer_create will create a buffer with a ref_cnt of 1,
	 * and ion_handle_create will take a second reference, drop one here
	 */
	(void)ion_buffer_put(buffer);

	if (IS_ERR(handle)) {
		(void)pr_err("%s: handle create error[%ld]\n",
				__FUNCTION__, PTR_ERR(handle));
		return handle;
	}

	share_hd = ion_share_handle_create(dev, buffer);
	if (IS_ERR(share_hd)) {
		(void)ion_handle_put(handle);
		(void)pr_err("%s: handle create error[%ld]\n",
				__FUNCTION__, PTR_ERR(share_hd));
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_CAST(share_hd);
	}

	osal_mutex_lock(&dev->share_lock);
	ret = ion_share_handle_add(dev, share_hd, handle);
	osal_mutex_unlock(&dev->share_lock);
	if (ret) {
		(void)pr_err("%s: share handle add failed[%d]\n", __FUNCTION__, ret);
		(void)ion_share_handle_put(share_hd);
		(void)ion_handle_put(handle);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		if (ret == -EAGAIN) { //idr分配尽，ION失去分配内存能力，认为发生Too Many Files错误
			MEMLOG(ERR, "%s <%s:%d> Not enough idr to alloc[%d]\n", TAG, __FUNCTION__, __LINE__, ret);
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			handle = (struct ion_handle *)ERR_PTR(-EMFILE); 
		} else {
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			handle = (struct ion_handle *)ERR_PTR(ret); //ENOSPC
		}
		return handle;
	}

	osal_mutex_lock(&client->lock);
	ret = ion_handle_add(client, handle);
	osal_mutex_unlock(&client->lock);
	if (ret) {
		(void)pr_err("%s: handle add failed[%d]\n", __FUNCTION__, ret);
		(void)ion_handle_put(handle);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		if (ret == -EAGAIN) { //idr分配尽，ION失去分配内存能力，认为发生Too Many Files错误
			MEMLOG(ERR, "%s <%s:%d> Not enough idr to alloc[%d]\n", TAG, __FUNCTION__, __LINE__, ret);
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			handle = (struct ion_handle *)ERR_PTR(-EMFILE); 
		} else {
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			handle = (struct ion_handle *)ERR_PTR(ret); //ENOSPC
		}
	}

	return handle;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01

static struct ion_share_label *hobot_ion_find_buffer_by_label(struct ion_client *client, const char *label)
{
	struct ion_device *dev;
	struct ion_share_label *share_label = NULL;

	dev = client->dev;
	osal_mutex_lock(&dev->share_label_lock);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	osal_list_for_each_entry(share_label, &dev->share_labels, list) {
		if (strncmp(share_label->label, label, ION_LABEL_LEN) == 0) {
			ion_share_label_get(share_label);
			osal_mutex_unlock(&dev->share_label_lock);

			return share_label;
		}
	}
	osal_mutex_unlock(&dev->share_label_lock);

	return NULL;
}

static void hobot_ion_cleanup_label_list(struct ion_device *dev)
{
	struct ion_share_label *label_node, *tmp_node = NULL;

	osal_mutex_lock(&dev->share_label_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(label_node, tmp_node, &dev->share_labels, list) {
		osal_list_del(&label_node->list);
		osal_kfree(label_node);
	}
	osal_mutex_unlock(&dev->share_label_lock);
}

#ifdef __linux__
/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief alloc scatter buffer with label
 *
 * @param[in] client: the ion client
 * @param[in] sizes: the alloc buffer sizes ptr
 * @param[in] align: the alloc align
 * @param[in] heap_mask: the alloc buffer heap mask ptr
 * @param[in] flags: the alloc buffer flags
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static struct ion_buffer *ion_scatter_alloc_buffer(struct ion_client *client, size_t *sizes,
			size_t align, uint32_t *heap_mask, uint32_t flags)
{
	struct ion_device *dev;
	struct ion_buffer *buffer[ION_SRAM_SG_NUM];
	struct ion_heap *heap;
	int32_t ret, i;
	struct sg_table *table;
	struct page *hb_page[ION_SRAM_SG_NUM];
	size_t size[ION_SRAM_SG_NUM];
	struct scatterlist *sg;
	uint32_t j = 0;

	dev = client->dev;
	flags = flags & 0xffffU;
	if ((flags & (uint32_t)ION_FLAG_CACHED) == 0U) {
		pr_err("%s: Don't allow alloc uncache buffer from sram heap!\n", __func__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_buffer *)ERR_PTR(-EINVAL);
	}

	if ((flags & (uint32_t)ION_FLAG_USE_SG) == 0U) {
		pr_err("%s: Don't allow alloc sg buffer without flag:0x%x!\n", __func__, (uint32_t)ION_FLAG_USE_SG);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_buffer *)ERR_PTR(-EINVAL);
	}

	buffer[ION_SRAM_SG_FIR] = NULL;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	osal_list_for_each_entry(heap, &dev->heaps, hb_node) {
		/* if the caller didn't specify this heap id */
		if ((((uint32_t)1U << (uint32_t)heap->type) & heap_mask[ION_SRAM_SG_FIR]) == 0U)
			continue;
		buffer[ION_SRAM_SG_FIR] = ion_buffer_create(heap, dev, sizes[0], align, flags, client->hb_pid, client->hb_uid, client->hb_gid);
	}
	if (IS_ERR_OR_NULL(buffer[ION_SRAM_SG_FIR])) {
		pr_err("%s: alloc from sram heap failed\n", __func__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_buffer *)ERR_PTR(-ENOMEM);
	}

	buffer[ION_SRAM_SG_SEC] = NULL;
	osal_list_for_each_entry(heap, &dev->heaps, hb_node) {
		/* if the caller didn't specify this heap id */
		if ((((uint32_t)1U << (uint32_t)heap->type) & heap_mask[ION_SRAM_SG_SEC]) == 0U)
			continue;
		buffer[ION_SRAM_SG_SEC] = ion_buffer_create(heap, dev, sizes[1], align, flags, client->hb_pid, client->hb_uid, client->hb_gid);
	}
	if (IS_ERR_OR_NULL(buffer[ION_SRAM_SG_SEC])) {
		pr_err("%s: alloc from ddr heap failed\n", __func__);
		ion_buffer_put(buffer[ION_SRAM_SG_FIR]);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_buffer *)ERR_PTR(-ENOMEM);
	}

	pr_debug("alloc from other heap success, the size is %lx, the heap type is %d, the heap name is %s\n",
				buffer[ION_SRAM_SG_SEC]->size, buffer[ION_SRAM_SG_SEC]->heap->type, buffer[ION_SRAM_SG_SEC]->heap->name);

	for (i = 0; i < ION_SRAM_SG_NUM; i++) {
		hb_page[i] = sg_page(buffer[i]->hb_sg_table->sgl);
		size[i] = buffer[i]->size;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	table = (struct sg_table *)osal_kzalloc(sizeof(struct sg_table), 0);
	if (table == NULL) {
		(void)ion_buffer_put(buffer[ION_SRAM_SG_SEC]);
		(void)ion_buffer_put(buffer[ION_SRAM_SG_FIR]);
		(void)pr_err("%s: alloc table structure failed\n", __func__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_buffer *)ERR_PTR(-ENOMEM);
	}

	ret = sg_alloc_table(table, ION_SRAM_SG_NUM, 0);
	if (ret) {
		osal_kfree(table);
		(void)ion_buffer_put(buffer[ION_SRAM_SG_SEC]);
		(void)ion_buffer_put(buffer[ION_SRAM_SG_FIR]);
		(void)pr_err("%s: sg alloc table failed\n", __func__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_buffer *)ERR_PTR(-ENOMEM);
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for_each_sg(table->sgl, sg, table->nents, j) {
		sg_set_page(sg, hb_page[j], (uint32_t)size[j], 0);
	}

	sg_free_table(buffer[ION_SRAM_SG_FIR]->hb_sg_table);
	osal_kfree(buffer[ION_SRAM_SG_FIR]->hb_sg_table);

	buffer[ION_SRAM_SG_FIR]->priv_virt = table;
	buffer[ION_SRAM_SG_FIR]->hb_sg_table = table;
	buffer[ION_SRAM_SG_FIR]->priv_buffer = (void *)buffer[ION_SRAM_SG_SEC];
	buffer[ION_SRAM_SG_FIR]->size = ((uint64_t)size[ION_SRAM_SG_FIR] + (uint64_t)size[ION_SRAM_SG_SEC]);

	//the seconed buffer handle count is always 1
	ion_buffer_add_to_handle(buffer[ION_SRAM_SG_SEC]);

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	for_each_sg(buffer[ION_SRAM_SG_FIR]->hb_sg_table->sgl, sg, table->nents, j) {
		pr_debug("%d:the alloc size is %x\n", j, sg->length);
	}

	return buffer[ION_SRAM_SG_FIR];
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief try to alloc scatter buffer with label
 *
 * @param[in] client: the ion client
 * @param[in] sizes: the alloc buffer sizes ptr
 * @param[in] align: the alloc align
 * @param[in] heap_mask: the alloc buffer heap mask ptr
 * @param[in] flags: the alloc buffer flags
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct ion_handle *ion_scatter_alloc_mem(struct ion_client *client, size_t *sizes,
			size_t align, uint32_t *heap_mask, uint32_t flags)
{
	struct ion_handle *handle;
	struct ion_buffer *buffer, *priv_buffer;
	struct ion_share_handle *share_hd;
	struct ion_device *dev;
	uint32_t type = 0;
	int32_t ret;
	size_t align_size;

	align_size = ALIGN(sizes[ION_SRAM_SG_FIR], SZ_64K);
	if ((align_size - sizes[ION_SRAM_SG_FIR]) != 0UL) {
		(void)pr_err("%s: invalid first size:0x%lx, should algin:0%x\n", __func__,
				sizes[ION_SRAM_SG_FIR], SZ_64K);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	dev = client->dev;
	down_read(&dev->lock);
	type = flags >> 16;
	buffer = ion_scatter_alloc_buffer(client, sizes, align, heap_mask, flags);
	up_read(&dev->lock);
	if (IS_ERR_OR_NULL(buffer)) {
		(void)pr_err("%s: alloc scatter buffer failed, size0:0x%lx, size2:0x%lx, align:0x%lx, heap_mask_id0:%d, \
				heap_mask_id1:%d, flags:0x%x\n", __func__, sizes[0], sizes[1], align,
				heap_mask[0], heap_mask[1], flags);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)buffer;
	}
	buffer->private_flags = type;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	priv_buffer = (struct ion_buffer*)buffer->priv_buffer;
	priv_buffer->private_flags = type;

#ifdef __linux__
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	(void)get_task_comm(buffer->task_comm, current->group_leader);
	buffer->hb_pid = task_pid_nr(current);
#endif

	handle = ion_handle_create(client, buffer);

	/*
	* ion_buffer_create will create a buffer with a ref_cnt of 1,
	* and ion_handle_create will take a second reference, drop one here
	*/
	(void)ion_buffer_put(buffer);

	if (IS_ERR(handle)) {
		(void)pr_err("%s: handle create error[%ld]\n",
				__func__, PTR_ERR(handle));
		(void)ion_buffer_put(buffer);
		return handle;
	}

	share_hd = ion_share_handle_create(dev, buffer);
	if (IS_ERR(share_hd)) {
		(void)ion_handle_put(handle);
		(void)pr_err("%s: handle create error[%ld]\n",
				__func__, PTR_ERR(share_hd));
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_CAST(share_hd);
	}

	osal_mutex_lock(&dev->share_lock);
	ret = ion_share_handle_add(dev, share_hd, handle);
	osal_mutex_unlock(&dev->share_lock);
	if (ret) {
		(void)pr_err("%s: share handle add failed[%d]\n", __func__, ret);
		(void)ion_share_handle_put(share_hd);
		(void)ion_handle_put(handle);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		handle = (struct ion_handle *)ERR_PTR(ret);
		return handle;
	}

	osal_mutex_lock(&client->lock);
	ret = ion_handle_add(client, handle);
	osal_mutex_unlock(&client->lock);
	if (ret) {
		(void)pr_err("%s: handle add failed[%d]\n", __func__, ret);
		(void)ion_handle_put(handle);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		handle = (struct ion_handle *)ERR_PTR(ret);
	}

	return handle;
}
#endif

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief try to alloc scatter buffer or normal with label
 *
 * @param[in] client: the ion client
 * @param[in] data: the ion_scatter_allocation_data from userspace
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static struct ion_handle *ion_scatter_alloc_label(struct ion_client *client,
		struct ion_scatter_allocation_data *data)
{
	struct ion_handle *handle;
	struct ion_share_label *share_label;
	struct ion_device *dev;
#ifdef __linux__
	struct ion_buffer *priv_buffer;
	int32_t i;
#endif
	bool shared = false;
	uint32_t num;

	dev = client->dev;
	shared = data->shared;
	num = data->num;
	if (num == 1U) {
		handle = ion_alloc(client, data->len[0], data->align, data->heap_mask[0], data->flags);
		if (IS_ERR_OR_NULL(handle)) {
			(void)pr_err("%s: alloc failed, size:0x%lx, align:0x%lx, heap_mask_id:%d, flags:0x%x\n", __func__,
					data->len[0], data->align, data->heap_mask[0], data->flags);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			return handle;
		}
	} else {
#ifdef __linux__
		//heap mask check
		if ((data->heap_mask[ION_SRAM_SG_FIR] & ION_HEAP_TYPE_CUSTOM_MASK) == 0U) {
			(void)pr_err("%s: first heap mask:0x%x should be: 0%x, which alloc from sram\n", __func__,
					data->heap_mask[ION_SRAM_SG_FIR], ION_HEAP_TYPE_CUSTOM_MASK);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			return (struct ion_handle *)ERR_PTR(-EINVAL);
		}

		for (i = 1; (uint32_t)i < num; i++) {
			if ((data->heap_mask[i] & ION_HEAP_TYPE_CUSTOM_MASK) != 0U) {
				(void)pr_err("%s: index:%d heap mask:0x%x, should not has bit 0%x\n", __func__,
						i, data->heap_mask[i], ION_HEAP_TYPE_CUSTOM_MASK);
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				return (struct ion_handle *)ERR_PTR(-EINVAL);
			}
		}

		handle = ion_scatter_alloc_mem(client, data->len, data->align, data->heap_mask, data->flags);
		if (IS_ERR_OR_NULL(handle)) {
			(void)pr_err("%s: alloc failed, size0:0x%lx, size2:0x%lx, align:0x%lx, heap_mask_id0:%d, \
					heap_mask_id1:%d, flags:0x%x\n", __func__, data->len[0], data->len[1], data->align,
					data->heap_mask[0], data->heap_mask[1], data->flags);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			return handle;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		priv_buffer = (struct ion_buffer*)handle->buffer->priv_buffer;
		strlcpy(priv_buffer->hb_label, data->label, strlen(data->label) + 1U);
#else
		(void)pr_err("%s: not support scatter alloc\n", __func__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_handle *)ERR_PTR(-EFAULT);
#endif
	}

	if (shared) {
		//insert label
		share_label = ion_share_label_create(dev, handle->share_id, data->label, handle->buffer);
		if (IS_ERR_OR_NULL(share_label)) {
			ion_handle_put(handle);
			(void)pr_err("%s: alloc share lable struct failed\n", __func__);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			return (struct ion_handle *)ERR_PTR(-ENOMEM);
		}
		handle->sh_hd->share_label = share_label;
		handle->sh_hd->label_shared = true;
	}
	strlcpy(handle->buffer->hb_label, data->label, strlen(data->label) + 1U);

	return handle;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief try check import flags from userspace
 *
 * @param[in] buffer: the scatter buffer
 * @param[in] input_flags: the import flags from userspace
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ion_scatter_import_flags_check(struct ion_buffer* buffer, uint32_t input_flags)
{
	uint32_t origin_flags, change_in_flags;
	uint32_t origin_type, change_in_type;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	origin_flags = buffer->flags & (~((uint32_t)ION_FLAG_READ_PORT | (uint32_t)ION_FLAG_WRITE_PORT));
	change_in_flags = (input_flags & 0xFFFFU) & (~(uint32_t)ION_FLAG_USE_POOL);
	change_in_flags = change_in_flags & (~((uint32_t)ION_FLAG_READ_PORT | (uint32_t)ION_FLAG_WRITE_PORT));
	if (origin_flags != change_in_flags) {
		(void)pr_err("%s(%d): invalid input flags:0x%x, shoulde be:0x%x.\n",
				__func__, __LINE__, change_in_flags, origin_flags);

		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	origin_type = buffer->private_flags;
	change_in_type = input_flags >> 16U;
	if (origin_type != change_in_type) {
		(void)pr_err("%s(%d): invalid input flags type:0x%x, shoulde be:0x%x.\n",
				__func__, __LINE__, change_in_type, origin_type);

		return -EINVAL;
	}

	return 0;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief try check import data from userspace
 *
 * @param[in] client: the ion client
 * @param[in] data: the ion_scatter_allocation_data from userspace
 * @param[in] buffer: the scatter buffer
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t ion_scatter_import_params_check(struct ion_client *client,
		struct ion_scatter_allocation_data *data, struct ion_buffer *buffer)
{
	size_t align_size;
	struct ion_buffer *priv_buffer;
	int32_t i, ret;

	//heap mask check
	if ((data->heap_mask[ION_SRAM_SG_FIR] & ION_HEAP_TYPE_CUSTOM_MASK) == 0U) {
		(void)pr_err("%s: first heap mask:0x%x should be: 0%x, which alloc from sram\n", __func__,
				data->heap_mask[ION_SRAM_SG_FIR], ION_HEAP_TYPE_CUSTOM_MASK);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return -EINVAL;
	}

	for (i = 1; (uint32_t)i < data->num; i++) {
		if ((data->heap_mask[i] & ION_HEAP_TYPE_CUSTOM_MASK) != 0U) {
			(void)pr_err("%s: index:%d heap mask:0x%x, should not has bit 0%x\n", __func__,
					i, data->heap_mask[i], ION_HEAP_TYPE_CUSTOM_MASK);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			return -EINVAL;
		}
	}

	align_size = ALIGN(data->len[ION_SRAM_SG_FIR], SZ_64K);
	if ((align_size - data->len[ION_SRAM_SG_FIR]) != 0UL) {
		(void)pr_err("%s: invalid first size:0x%lx, should algin:0%x\n", __func__,
				data->len[ION_SRAM_SG_FIR], SZ_64K);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	priv_buffer = (struct ion_buffer*)buffer->priv_buffer;
	if ((buffer->size - priv_buffer->size) != data->len[ION_SRAM_SG_FIR]) {
		(void)pr_err("%s: invalid input size0:0x%lx, shoulde be:0x%lx.\n",
				__func__, data->len[ION_SRAM_SG_FIR], buffer->size - priv_buffer->size);

		return -EINVAL;
	}

	if (priv_buffer->size != ALIGN(data->len[ION_SRAM_SG_SEC], SZ_64K)) {
		(void)pr_err("%s: invalid input size1:0x%lx, shoulde be:0x%lx.\n",
				__func__, data->len[ION_SRAM_SG_SEC], priv_buffer->size);

		return -EINVAL;
	}

	//ignore r/w
	ret = ion_scatter_import_flags_check(buffer, data->flags);
	if (ret != 0) {
		(void)pr_err("%s: flag check failed.\n", __func__);

		return -EINVAL;
	}

	return 0;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief try import scatter buffer
 *
 * @param[in] client: the ion client
 * @param[in] data: the ion_scatter_allocation_data from userspace
 * @param[in] share_hd: the ion share handle for scatter buffer
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static struct ion_handle *ion_scatter_import(struct ion_client *client,
			struct ion_scatter_allocation_data *data, struct ion_share_handle *share_hd)
{
	struct ion_handle *handle;
	struct ion_buffer *buffer;
	int32_t ret;
	uint32_t num;

	buffer = share_hd->buffer;
	num = data->num;
	if (num == 1U) {
		if (buffer->size != ALIGN(data->len[ION_SRAM_SG_FIR], SZ_64K)) {
			(void)pr_err("%s: invalid input size:0x%lx, shoulde be:0x%lx.\n",
					__func__, data->len[ION_SRAM_SG_FIR], buffer->size);

			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			return ERR_PTR(-EINVAL);
		}
		ret = ion_scatter_import_flags_check(buffer, data->flags);
		if (ret != 0) {
			(void)pr_err("%s: flag check failed.\n", __func__);

			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			return ERR_PTR(-EINVAL);
		}
	} else {
		ret = ion_scatter_import_params_check(client, data, buffer);
		if (ret != 0) {
			(void)pr_err("%s: parameters check failed.\n", __func__);

			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
			return ERR_PTR(-EINVAL);
		}
	}

	//import
	handle = ion_import_dma_buf_with_shareid(client, share_hd->id);
	if (IS_ERR_OR_NULL(handle)) {
		(void)pr_err("%s: import buffer with share id:%d failed\n", __func__, share_hd->id);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	}

	return handle;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief try to alloc or import scatter buffer
 *
 * @param[in] client: the ion client
 * @param[in] data: the ion_scatter_allocation_data from userspace
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static struct ion_handle *ion_scatter_alloc(struct ion_client *client, struct ion_scatter_allocation_data *data)
{
	struct ion_handle *handle;
	struct ion_share_label *share_label;
	struct ion_buffer *buffer;
	struct ion_share_handle *share_hd;
	struct ion_device *dev;
	int32_t share_id;

	dev = client->dev;
	// normal buffer
	if (data->shared) {
		// share buffer
		//find label buffer
		osal_mutex_lock(&dev->share_label_insert_lock);
		osal_mutex_lock(&dev->share_lock);
		share_label = hobot_ion_find_buffer_by_label(client, data->label);
		if (IS_ERR_OR_NULL(share_label)) {
			osal_mutex_unlock(&dev->share_lock);
			handle = ion_scatter_alloc_label(client, data);
			osal_mutex_unlock(&dev->share_label_insert_lock);
			if (IS_ERR_OR_NULL(handle)) {
				(void)pr_err("%s: failed to alloc share buffer\n", __func__);
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				return handle;
			}
		} else {
			share_id = share_label->share_id;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			share_hd = idr_find(&dev->shd_idr, (unsigned long)share_id);
			if (IS_ERR_OR_NULL(share_hd)) {
				osal_mutex_unlock(&dev->share_lock);
				osal_mutex_unlock(&dev->share_label_insert_lock);
				ion_share_label_put(share_label);
				(void)pr_err("%s: find ion share handle failed, share id:[%d].\n",
						__func__, share_id);
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
				return (share_hd != NULL) ? (struct ion_handle *)ERR_CAST(share_hd): (struct ion_handle *)ERR_PTR(-EINVAL);
			}
			buffer = share_hd->buffer;
			ion_buffer_get(buffer);
			ion_share_handle_get(share_hd);
			osal_mutex_unlock(&dev->share_lock);
			osal_mutex_unlock(&dev->share_label_insert_lock);

			//check flags
			handle = ion_scatter_import(client, data, share_hd);
			ion_share_handle_put(share_hd);
			ion_buffer_put(buffer);
			ion_share_label_put(share_label);
			if (IS_ERR_OR_NULL(handle)) {
				(void)pr_err("%s: failed to import share buffer\n", __func__);
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				return handle;
			}
		}
	} else {
		// normal alloc buffer
		handle = ion_scatter_alloc_label(client, data);
		if (IS_ERR_OR_NULL(handle)) {
			(void)pr_err("%s: failed to alloc normal buffer\n", __func__);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			return handle;
		}
	}

	return handle;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief unregister all the share memory pool buffer
 *
 * @param[in] client: the ion client
 *
 * @retval "0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int share_pool_unregister_all(struct ion_client *client)
{
	struct rb_node *n;
	struct ion_share_pool_buf *entry;
	struct ion_device *dev = client->dev;
	struct ion_share_pool_buf *buf_map;
	struct ion_share_pool_buf *tmp;
	osal_list_head_t buf_list;
	struct rb_root *share_pool_buffers;

	osal_list_head_init(&buf_list);

	share_pool_buffers = &dev->share_pool_buffers;

	for (n = rb_first(share_pool_buffers); n != NULL; n = rb_next(n)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		entry = rb_entry(n, struct ion_share_pool_buf, hb_node);
		if (entry->client == client) {
			osal_list_head_init(&entry->hb_list);
			osal_list_add(&entry->hb_list, &buf_list);
		}
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_list_for_each_entry_safe(buf_map, tmp, &buf_list, hb_list) { /* PRQA S 3673,0497,2810,1020,3432,0306,1021 */
		osal_list_del(&buf_map->hb_list);
		rb_erase(&buf_map->hb_node, share_pool_buffers);
		osal_kfree(buf_map);
	}

	return 0;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief add the share pool buffer to device rbtree
 *
 * @param[in] dev: the ion device structure
 * @param[in] share_pool_buf: the share pool buffer structure
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int ion_share_pool_buf_add(
	struct ion_device *dev,	struct ion_share_pool_buf * share_pool_buf)
{
	struct rb_node *parent = NULL;
	struct rb_node **p;
	struct ion_share_pool_buf *entry;

	p = &dev->share_pool_buffers.rb_node;
	while (*p != NULL) {
		parent = *p;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		entry = rb_entry(parent, struct ion_share_pool_buf, hb_node);

		if (share_pool_buf->share_id < entry->share_id) {
			p = &(*p)->rb_left;
		} else if (share_pool_buf->share_id > entry->share_id) {
			p = &(*p)->rb_right;
		} else {
			(void)pr_info("ion_share_pool_buf_add %d failed\n", share_pool_buf->share_id);
			return -EINVAL;
		}
	}
	rb_link_node(&share_pool_buf->hb_node, parent, p);
	rb_insert_color(&share_pool_buf->hb_node, &dev->share_pool_buffers);

	return 0;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief create a share pool buffer
 *
 * @param[in] dev: the ion device structure
 * @param[in] buffer: the ion buffer structure
 * @param[in] client: the ion client structure
 * @param[in] share_fd: the share fd of the ion buffer
 * @param[in] share_id: the share id of the ion share handle structure
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct ion_share_pool_buf *ion_share_pool_buf_create(
		struct ion_device *dev,	struct ion_buffer *buffer,
		struct ion_client *client, int32_t share_fd, int32_t share_id)
{
	struct ion_share_pool_buf *share_pool_buf;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	share_pool_buf = (struct ion_share_pool_buf *)osal_kzalloc(sizeof(struct ion_share_pool_buf), 0);
	if (share_pool_buf == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_share_pool_buf *)ERR_PTR(-ENOMEM);
	}

	kref_init(&share_pool_buf->ref);
	share_pool_buf->dev = dev;
	share_pool_buf->buffer = buffer;
	share_pool_buf->client = client;
	share_pool_buf->share_fd = share_fd;
	share_pool_buf->share_id = share_id;

	return share_pool_buf;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief create a share pool buffer
 *
 * @param[in] kref: the reference structure
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void ion_share_pool_buf_destroy(struct kref *hb_kref)
{
	struct ion_share_pool_buf *share_pool_buf =
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		container_of(hb_kref, struct ion_share_pool_buf, ref);
	struct ion_device *dev = share_pool_buf->dev;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	if (!RB_EMPTY_NODE(&share_pool_buf->hb_node))
		rb_erase(&share_pool_buf->hb_node, &dev->share_pool_buffers);

	osal_kfree(share_pool_buf);
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief decrease the share pool buffer reference
 *
 * @param[in] share_pool_buf: the share pool buffer
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int ion_share_pool_buf_put(struct ion_share_pool_buf *share_pool_buf)
{
	struct ion_device *dev = share_pool_buf->dev;
	int ret;
	osal_mutex_lock(&dev->share_lock);
	ret = kref_put(&share_pool_buf->ref, ion_share_pool_buf_destroy);
	osal_mutex_unlock(&dev->share_lock);

	return ret;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief find the share pool buffer in ion device by share id
 *
 * @param[in] dev: the ion device structure
 * @param[in] share_id: the ion share id of the ion share handle
 *
 * @retval "ion_share_pool_buf": succeed
 * @retval "ERR_PTR": fail
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct ion_share_pool_buf *ion_share_pool_buf_lookup(
	struct ion_device *dev, int32_t share_id)
{
	struct ion_share_pool_buf *entry;
	struct rb_node *n = dev->share_pool_buffers.rb_node;

	while (n != NULL) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		entry = rb_entry(n, struct ion_share_pool_buf, hb_node);
		if (share_id < entry->share_id)
			n = n->rb_left;
		else if (share_id > entry->share_id)
			n = n->rb_right;
		else
			return entry;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	return ERR_PTR(-EINVAL);
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief find sync index
 *
 * @param[in] share_hd: the ion share handle
 *
 * @retval ">=0": succeed
 * @retval "-1": fail
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t share_pool_sync_idx(struct ion_share_handle *share_hd, int64_t *user_pid)
{
	int32_t i;

	for (i = 0; i < MAXSYNCNUM; i++) {
		if (share_hd->share_pool_sync[i].thread_pid[0] == user_pid[0] && \
			share_hd->share_pool_sync[i].thread_pid[1] == user_pid[1]) {
			return i;
		}
	}

	return -1;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief notify for import count updating
 *
 * @param[in] dev: the ion device structure
 * @param[in] share_id: the share id of the ion share hanlde
 * @param[in] import_cnt: the import count
 * @param[in] timeout: the wait time
 * @param[in] retry: the flag for whether retry
 *
 * @retval "=0": succeed
 * @retval "<0": fail
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t ion_share_pool_notify(struct ion_device *dev, int32_t share_id, int64_t *user_pid,
	int32_t import_cnt, int32_t timeout, int32_t retry)
{
	struct ion_share_pool_buf *share_pool_buf;
	int32_t buf[SPBUFNUM];
	int32_t ret = 0;
	int32_t idx = 0;
	int16_t *ptr = (int16_t *)&(buf[SPBUFREFCNT]);
	struct ion_share_handle *share_hd;

	osal_mutex_lock(&dev->share_lock);
	share_pool_buf = ion_share_pool_buf_lookup(dev, share_id);
	if (IS_ERR_OR_NULL(share_pool_buf)) {
		osal_mutex_unlock(&dev->share_lock);
		return 0;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	share_hd = idr_find(&dev->shd_idr, share_id);
	if (IS_ERR_OR_NULL(share_hd)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s: find ion share handle failed [%ld].\n",
				__FUNCTION__, PTR_ERR(share_hd));
		return -EINVAL;
	}
	osal_mutex_unlock(&dev->share_lock);

	// share_pool_wait_q timeout last notify
	if (retry > 0) {
	    if (user_pid != NULL) {
		    idx = share_pool_sync_idx(share_hd, user_pid);
		} else {
			(void)pr_err("%s:%d cannot find user_pid\n", __FUNCTION__, __LINE__);
		}
		if (idx >= 0 && idx < MAXSYNCNUM) {
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			ret = osal_wait_event_interruptible_timeout(share_hd->share_pool_sync[idx].share_pool_wait_q,
				share_hd->share_pool_sync[idx].share_pool_cnt == 1,	(int64_t)timeout);
			MEMLOG(TRACE, "%s <%s:%d> WAIT EVENT, COND: share_hd->share_pool_sync[%d].share_pool_cnt=%d, ret=%d.\n", 
			        TAG, __FUNCTION__, __LINE__, idx, share_hd->share_pool_sync[idx].share_pool_cnt, ret);
			if (ret > 0) {
				//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
				MEMLOG(TRACE, "%s <%s:%d> wake up\n", TAG, __FUNCTION__, __LINE__);
			} else if (ret == -1) {
				MEMLOG(ERR, "%s <%s:%d> failed %d\n", TAG, __FUNCTION__, __LINE__, ret);
				return ret;
			} else {
				MEMLOG(ERR, "%s <%s:%d> timeout\n", TAG, __FUNCTION__, __LINE__);
				return -ETIMEDOUT;
			}

			share_hd->share_pool_sync[idx].share_pool_cnt = 0;
			share_hd->share_pool_sync[idx].thread_pid[0] = -1;
			share_hd->share_pool_sync[idx].thread_pid[1] = -1;
			(void)osal_cmn_test_and_clear_bit((uint32_t)idx, share_hd->bitmap);
			return 0;
		}
	}

	if (timeout > 0) {
		osal_mutex_lock(&dev->share_lock);
		//一个buffer最多支持MAXSYNCNUM个实体共享，通过idr来区分
		idx = (int32_t)osal_find_first_zero_bit(share_hd->bitmap, (unsigned long)MAXSYNCNUM);
		if (idx < 0 || idx >= MAXSYNCNUM) {
			osal_mutex_unlock(&dev->share_lock);
			(void)pr_err("%s:%d cannot find sync wq, bitmap %lx\n", __FUNCTION__, __LINE__, share_hd->bitmap[0]);
			return -EINVAL;
		}
		MEMLOG(TRACE, "%s <%s:%d> find idx %d\n", TAG, __FUNCTION__, __LINE__, idx);
		osal_set_bit((uint32_t)idx, share_hd->bitmap);
		if (user_pid != NULL) {
		    share_hd->share_pool_sync[idx].thread_pid[0] = user_pid[0];
			share_hd->share_pool_sync[idx].thread_pid[1] = user_pid[1];
			MEMLOG(TRACE, "%s <%s:%d> find idx %d, user_pid is %ld:%ld\n", TAG, __FUNCTION__, __LINE__, idx, user_pid[0], user_pid[1]);
		} else {
		    (void)pr_err("%s:%d cannot find user_pid\n", __FUNCTION__, __LINE__);
		}
		share_hd->share_pool_sync[idx].share_pool_cnt = 0;
		osal_mutex_unlock(&dev->share_lock);
	}

	osal_mutex_lock(&dev->share_lock);
	buf[SPBUFFD] = share_pool_buf->share_fd;
	buf[SPBUFID] = share_pool_buf->share_id;
	ptr[0] = (int16_t)import_cnt;
	ptr[1] = (int16_t)idx;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = osal_fifo_in_spinlocked(&share_pool_buf->client->hb_fifo,
		buf, (uint32_t)((size_t)SPBUFNUM * sizeof(int32_t)), &share_pool_buf->client->fifo_lock);
	if ((size_t)ret != (size_t)SPBUFNUM * sizeof(int32_t)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s:%d kfifo overflow.\n", __FUNCTION__, __LINE__);
		return -EINVAL;
	}
	share_pool_buf->client->wq_cnt = 1;
	osal_wake_up(&share_pool_buf->client->wq);
	osal_mutex_unlock(&dev->share_lock);

	if (timeout > 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = osal_wait_event_interruptible_timeout(share_hd->share_pool_sync[idx].share_pool_wait_q,
			share_hd->share_pool_sync[idx].share_pool_cnt == 1, (int64_t)timeout);
		MEMLOG(TRACE, "%s <%s:%d> WAIT EVENT, COND: share_hd->share_pool_sync[%d].share_pool_cnt=%d, ret=%d.\n", 
			        TAG, __FUNCTION__, __LINE__, idx, share_hd->share_pool_sync[idx].share_pool_cnt, ret);
		if (ret > 0) {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			MEMLOG(TRACE, "%s <%s:%d> wake up\n", TAG, __FUNCTION__, __LINE__);
		} else if (ret == -1) {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			MEMLOG(WARN, "%s <%s:%d> failed %d\n", TAG, __FUNCTION__, __LINE__, ret);
			return ret;
		} else {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			MEMLOG(WARN, "%s <%s:%d> timeout\n", TAG, __FUNCTION__, __LINE__);
			return -ETIMEDOUT;
		}

		share_hd->share_pool_sync[idx].share_pool_cnt = 0;
		share_hd->share_pool_sync[idx].thread_pid[0] = -1;
		share_hd->share_pool_sync[idx].thread_pid[1] = -1;
		(void)osal_cmn_test_and_clear_bit((uint32_t)idx, share_hd->bitmap);
		
	}

	return 0;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief wake up the reference count wait event
 *
 * @param[in] client: the ion client structure
 * @param[in] data: the ion share pool data from userspace
 *
 * @retval "=0": succeed
 * @retval "<0": fail
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ion_share_pool_wake_up_ref_cnt(struct ion_client *client,
	struct ion_share_pool_data *data)
{
	struct ion_device *dev = client->dev;
	struct ion_share_handle *share_hd;
	int32_t share_id = data->sh_handle;
	int32_t idx = data->import_cnt;

	osal_mutex_lock(&dev->share_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	share_hd = idr_find(&dev->shd_idr, share_id);
	if (IS_ERR_OR_NULL(share_hd)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s: find ion share handle failed [%ld].\n",
				__FUNCTION__, PTR_ERR(share_hd));
		return -EINVAL;
	}

	if ((idx >=0) && (idx < MAXSYNCNUM)) {
		share_hd->share_pool_sync[idx].share_pool_cnt = 1;
		osal_wake_up(&share_hd->share_pool_sync[idx].share_pool_wait_q);
	}
	osal_mutex_unlock(&dev->share_lock);

	return 0;
}

static void ion_free_nolock(struct ion_client *client,
			    struct ion_handle *handle)
{
	bool valid_handle;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	WARN_ON(client != handle->client);

	valid_handle = ion_handle_validate(client, handle);
	if (!valid_handle) {
		WARN(true, "%s: invalid handle passed to free.\n", __FUNCTION__);
		return;
	}
	if ((handle->share_id != 0) && (handle->sh_hd != NULL)) {
		ion_handle_import_put(handle);
	}
	(void)ion_handle_put_nolock(handle);
}

/**
 * @NO{S21E04C01I}
 * @ASIL{B}
 * @brief free buffer
 *
 * @param[in] client: the ion client
 * @param[in] handle: the ion handle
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
void ion_free(struct ion_client *client, struct ion_handle *handle)
{
	if (client == NULL) {
		(void)pr_err("%s: client cannot be null\n", __FUNCTION__);
		return;
	}

	if (handle == NULL) {
		(void)pr_err("%s: handle cannot be null\n", __FUNCTION__);
		return;
	}

	BUG_ON(client != handle->client);

	osal_mutex_lock(&client->lock);
	ion_free_nolock(client, handle);
	osal_mutex_unlock(&client->lock);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01

//int ion_phys(struct ion_client *client, struct ion_handle *handle,
/**
 * @NO{S21E04C01I}
 * @ASIL{B}
 * @brief get the phys address
 *
 * @param[in] client: the ion client
 * @param[in] handle_id: the ion handle id
 * @param[out] addr: the phys address
 * @param[out] len: the buffer size
 *
 * @retval "=0": succeed
 * @retval "err_ptr": error ion handle
 * @retval "=-22": invalid parameter
 * @retval "=-19": no such device
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int ion_phys(struct ion_client *client, int handle_id,
	     phys_addr_t *addr, size_t *len)
{
	struct ion_buffer *buffer;
	int ret;
	struct ion_handle *handle;
	osal_mutex_t *hb_lock;

	if (client == NULL) {
		(void)pr_err("%s: client cannot be null\n", __FUNCTION__);
		return -EINVAL;
	}

	if (addr == NULL) {
		(void)pr_err("%s: addr cannot be null\n", __FUNCTION__);
		return -EINVAL;
	}

	if (len == NULL) {
		(void)pr_err("%s: len cannot be null\n", __FUNCTION__);
		return -EINVAL;
	}

	hb_lock = &client->lock;
	osal_mutex_lock(hb_lock);

	handle = ion_handle_get_by_id_nolock(client, handle_id);
	if (IS_ERR(handle)) {
		osal_mutex_unlock(hb_lock);
		(void)pr_err("%s:%d find ion handle failed [%ld].",
				__FUNCTION__, __LINE__, PTR_ERR(handle));
		return (int)PTR_ERR(handle);
	}

	buffer = handle->buffer;

	if (buffer->heap->ops->phys == NULL) {
		(void)pr_err("%s: ion_phys is not implemented by this heap (name=%s, type=%d).\n",
			__FUNCTION__, buffer->heap->name, buffer->heap->type);
		(void)ion_handle_put_nolock(handle);
		osal_mutex_unlock(hb_lock);
		return -ENODEV;
	}
	ret = buffer->heap->ops->phys(buffer->heap, buffer, addr, len);
	(void)ion_handle_put_nolock(handle);
	osal_mutex_unlock(hb_lock);
	return ret;
}


//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static uint32_t hobot_ion_get_alloc_flags(uint64_t user_flags, int64_t flags)
{
	uint32_t alloc_flags = 0;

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

	return alloc_flags;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static uint32_t hobot_ion_get_heap_id_mask(uint64_t heap_flags)
{
	uint32_t heap_id_mask;

	if ((uint64_t)heap_flags == (uint64_t)HB_MEM_USAGE_PRIV_HEAP_DMA) {/* PRQA S 2995,2991 */
		heap_id_mask = (uint32_t)ION_HEAP_TYPE_DMA_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_RESERVED) != 0UL) {
		heap_id_mask = (uint32_t)ION_HEAP_CARVEOUT_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_SRAM) != 0UL) {
		heap_id_mask = (uint32_t)ION_HEAP_TYPE_CUSTOM_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_2_RESERVED) != 0UL) {
		heap_id_mask = (uint32_t)ION_HEAP_TYPE_CMA_RESERVED_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT) != 0UL) {
		heap_id_mask = (uint32_t)ION_HEAP_TYPE_SRAM_LIMIT_MASK;
	} else if (((uint64_t)heap_flags & (uint64_t)HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC) != 0UL) {
		heap_id_mask = (uint32_t)ION_HEAP_TYPE_INLINE_ECC_MASK;
	} else {
		heap_id_mask = (uint32_t)ION_HEAP_TYPE_DMA_MASK;
	}

	return heap_id_mask;
}


/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the ion flag by hbmem flag
 *
 * @param[in] flags: the hbmem alloc flag
 * @param[out] heap_id_mask: the alloc heap id mask
 * @param[out] port: the alloc port
 *
 * @retval alloc_flags: succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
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
		pr_debug("%s:%d Use uninitialized default\n", __func__, __LINE__);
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
	alloc_flags |= hobot_ion_get_alloc_flags(user_flags, flags);

	//get the heap id mask
	heap_mask = hobot_ion_get_heap_id_mask(heap_flags);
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
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(hbmem_flag_to_ion_flag);

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static uint64_t hobot_ion_get_module_flag(uint32_t type)
{
	uint64_t module_flag = 0;

	switch(type) {
		case (uint32_t)ION_MEM_TYPE_CIM:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_CIM;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_PYRAMID:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_PYRAMID;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_GDC_OUT:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_GDC_OUT;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_GDC:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_GDC;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_STITCH:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_STITCH;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_OPTICAL_FLOW:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_OPTICAL_FLOW;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_BPU:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_BPU;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_ISP:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_ISP;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_DISPLAY:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_DISPLAY;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_VIDEO_CODEC:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_VIDEO_CODEC;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_JPEG_CODEC:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_JPEG_CODEC;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_VDSP:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_VDSP;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_IPC:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_IPC;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_PCIE:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_PCIE;
			break;
		}
		case (uint32_t)ION_MEM_TYPE_YNR:
		{
			module_flag = module_flag | (uint64_t)HB_MEM_USAGE_HW_YNR;
			break;
		}
		default:
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			pr_debug("%s:%d default use other\n", __func__, __LINE__);
			break;
	}

	return module_flag;
}

static uint64_t hobot_ion_get_heap_mask(uint32_t heap_id_mask)
{
	uint64_t heap_mask = 0;

	switch(heap_id_mask) {
		case (uint32_t)ION_HEAP_CARVEOUT_MASK:
		{
			heap_mask = heap_mask | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_RESERVED;
			break;
		}
		case (uint32_t)ION_HEAP_TYPE_CUSTOM_MASK:
		{
			heap_mask = heap_mask | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_SRAM;
			break;
		}
		case (uint32_t)ION_HEAP_TYPE_CMA_RESERVED_MASK:
		{
			heap_mask = heap_mask | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
			break;
		}
		case (uint32_t)ION_HEAP_TYPE_DMA_MASK:
		{
			heap_mask = heap_mask | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_DMA;
			break;
		}
		case (uint32_t)ION_HEAP_TYPE_SRAM_LIMIT_MASK:
		{
			heap_mask = heap_mask | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_SRAM_LIMIT;
			break;
		}
		case (uint32_t)ION_HEAP_TYPE_INLINE_ECC_MASK:
		{
			heap_mask = heap_mask | (uint64_t)HB_MEM_USAGE_PRIV_HEAP_INLINE_ECC;
			break;
		}
		default:
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			pr_debug("%s:%d default use cma heap\n", __func__, __LINE__);
			break;
	}

	return heap_mask;
}

/**
 * @NO{S21E04C01I}
 * @ASIL{B}
 * @brief transfer the ion flag to hbmem flag
 *
 * @param[in] ion_flag: the ion flag
 * @param[in] heap_id_mask: the heap id mask
 * @param[in] pool_flag: the whether user memory pool flag
 * @param[in] prot: the write/read flag
 *
 * @return "flag": hbmem flag
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int64_t ion_flag_to_hbmem_flag(uint32_t ion_flag, uint32_t heap_id_mask, int64_t pool_flag, int64_t prot)
{
	uint64_t flags = 0, module_flag = 0, heap_mask = 0;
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
		pr_debug("%s:%d Use uninitialized default\n", __func__, __LINE__);
	}
		//get module type
	type = (ion_flag >> ION_MEM_TYPE_BIT_SHIFT) & (uint32_t)ION_MEM_TYPE_MASK;
	module_flag = hobot_ion_get_module_flag(type);
	flags = flags | module_flag;

	//heap_id_mask
	heap_mask = hobot_ion_get_heap_mask(heap_id_mask);
	flags = flags | heap_mask;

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

	return (int64_t)flags;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01

static int32_t ion_debug_client_list_show(struct sysfs *sys, const char *name, char *buf, uint32_t max_len)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_ion *mem_server = (struct hobot_ion *)sys->priv;
	struct ion_device *dev = mem_server->ion_dev;
	struct rb_node *hb_node;
	struct rb_node *n;
	int32_t offset = 0;
	int32_t written_len = 0;
	int32_t ret = 0;

	memset(buf, 0 , max_len);
	down_write(&dev->lock);
	//printf("%20.20s, %20.20s, %16.16s, %10.10s\n", "client->name", "client->display_name", "process id", "thread id");
	//printf("--------------------------------------------------------------------------------------\n\n\n");
	ret = ion_snprintf(buf, (size_t)max_len, &written_len, "%20.20s, %20.20s, %16.16s, %10.10s\n",
					"name", "display_name", "process id", "thread id");
	offset += written_len;
	if (ret) {
		up_write(&dev->lock);
		return offset;
	}

	for (hb_node = rb_first(&dev->clients); hb_node != NULL; hb_node = rb_next(hb_node)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct ion_client *client = rb_entry(hb_node, struct ion_client, hb_node);

		osal_mutex_lock(&client->lock);
		for (n = rb_first(&client->handles); n != NULL; n = rb_next(n)) {
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//offset += snprintf(&buf[offset], max_len - offset, "%20.20s, %20.20s, %5d\n",
			//		client->name, client->display_name, client->hb_pid);
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			ret = ion_snprintf(&buf[offset], (size_t)(max_len - (uint32_t)offset), &written_len, "%20.20s, %20.20s, %16d, %10d\n",
					client->name, client->display_name, client->hb_pid, client->hb_tid);
			offset += written_len;
			if (ret) {
				osal_mutex_unlock(&client->lock);
				up_write(&dev->lock);
				return offset;
			}
		}
		osal_mutex_unlock(&client->lock);
	}
	up_write(&dev->lock);
	ION_SYS_CHECK_BUF_LEN((uint32_t)offset, max_len);
	//printf(buf);
	//printf("====================================================\n\n\n");
	return offset;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief show the client alloced buffer
 *
 * @param[in] s: Pointer to the kernel file structure
 * @param[in] unused: a unused pointer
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int ion_debug_client_show(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct ion_client *client = (struct ion_client *)s->private;
	struct rb_node *n;
	size_t total_size = 0;

	seq_printf(s, "%16.16s: %16.16s : %16.16s : %16.16s : %16.16s : %16.16s : %16.16s : %16.20s\n",
		   "heap_name", "size_in_bytes", "handle refcount", "handle import",
		   "buffer ptr", "buffer refcount", "buffer share id",
		   "buffer share count");

	osal_mutex_lock(&client->lock);
	for (n = rb_first(&client->handles); n != NULL; n = rb_next(n)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct ion_handle *handle = rb_entry(n, struct ion_handle,
						     hb_node);
		struct ion_buffer *buffer = handle->buffer;
		uint32_t handle_ref, buffer_ref;

		handle_ref = kref_read(&handle->ref);
		buffer_ref = kref_read(&handle->buffer->ref);

		if (handle->buffer->priv_buffer != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			buffer = (struct ion_buffer *)handle->buffer->priv_buffer;
			//first print the sram information
			seq_printf(s, "%16.16s: %16zx : %16d : %16d : %16pK : %16d: %16d : %16d\n",
				handle->buffer->heap->name,
				handle->buffer->size - buffer->size,
				handle_ref,
				handle->import_cnt,
				handle->buffer,
				buffer_ref,
				handle->share_id, handle->sh_hd->client_cnt);
			//then print the other heap information
		}

		seq_printf(s, "%16.16s: %16zx : %16d : %16d : %16pK : %16d: %16d : %16d\n",
			buffer->heap->name,
			buffer->size,
			handle_ref,
			handle->import_cnt,
			buffer,
			buffer_ref,
			handle->share_id, handle->sh_hd->client_cnt);

		seq_puts(s, "\n");
		total_size += handle->buffer->size;
	}
	osal_mutex_unlock(&client->lock);
	seq_puts(s, "-------------------------------------------------------------------------\n");
	seq_printf(s, "%16s %16zx\n", "total ", total_size);
	seq_puts(s, "-------------------------------------------------------------------------\n");
	return 0;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief open the client debugfs file
 *
 * @param[in] inode: device inode
 * @param[in] file: the kernel file structure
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
static int ion_debug_client_open(struct inode *hb_inode, struct file *hb_file)
{
	return single_open(hb_file, ion_debug_client_show, hb_inode->i_private);
}

#if 0
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations debug_client_fops = {
	.open = ion_debug_client_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};
# endif

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief Check whether the client with the corresponding name already exists, add label if it exists
 *
 * @param[in] root: ion client inode
 * @param[in] name: client name
 *
 * @retval serial: same client name number
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int ion_get_client_serial(const struct rb_root *root,
					const unsigned char *name)
{
	int serial = -1;
	struct rb_node *hb_node;

	for (hb_node = rb_first(root); hb_node != NULL; hb_node = rb_next(hb_node)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct ion_client *client = rb_entry(hb_node, struct ion_client,
						hb_node);

		if (strcmp(client->name, (const char *)name))
			continue;
		serial = max(serial, client->display_serial);
	}
	return serial + 1;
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
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
struct ion_client *ion_client_create(struct ion_device *dev,
				     const char *name)
{
	struct ion_client *client;
	//struct task_struct *task;
	struct rb_node **p;
	struct rb_node *parent = NULL;
	struct ion_client *entry;
	//pid_t hb_pid;
	int32_t ret;

	if (dev == NULL) {
		(void)pr_err("%s: Dev cannot be null\n", __FUNCTION__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_client *)ERR_PTR(-EINVAL);
	}

	if (name == NULL) {
		(void)pr_err("%s: Name cannot be null\n", __FUNCTION__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_client *)ERR_PTR(-EINVAL);
	}
	MEMLOG(TRACE, "%s <%s:%d> ion_client name is (%s).\n", TAG, __FUNCTION__, __LINE__, name);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	client = (struct ion_client *)osal_kzalloc(sizeof(*client), 0);
	if (client == NULL) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_put_task_struct;
	}

	client->dev = dev;
	client->handles = RB_ROOT;
	idr_init(&client->handle_idr);
	osal_mutex_init(&client->lock);
	osal_mutex_init(&client->group_lock);
	client->group_datas = RB_ROOT;
	//client->task = task;
	//client->hb_pid = gettid();
	(void)snprintf(client->name, sizeof(client->name), "%s", name);

	down_write(&dev->lock);
	client->display_serial = ion_get_client_serial(&dev->clients, (const unsigned char *)name);
	(void)snprintf(client->display_name, sizeof(client->display_name), "%s-%d",
		name, client->display_serial);
	p = &dev->clients.rb_node;
	while (*p != NULL) {
		parent = *p;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		entry = rb_entry(parent, struct ion_client, hb_node);

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if ((uint64_t)client < (uint64_t)entry)
			p = &(*p)->rb_left;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		else if ((uint64_t)client > (uint64_t)entry)
			p = &(*p)->rb_right;
		else
			WARN(true, "%s: client already found.", __FUNCTION__);
	}
	rb_link_node(&client->hb_node, parent, p);
	rb_insert_color(&client->hb_node, &dev->clients);
#if 0
	client->debug_root = debugfs_create_file(client->display_name, 0664,
						dev->clients_debug_root,
						client, &debug_client_fops);
	if (client->debug_root == NULL) {
		//char buf[256], *hb_path;

		//hb_path = dentry_path(dev->clients_debug_root, buf, 256);
		(void)pr_err("Failed to create client debugfs at %s\n",
			client->display_name);
	}
#endif
	osal_waitqueue_init(&client->wq);
	client->wq_cnt = 0;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	ret = osal_fifo_alloc(&client->hb_fifo, (uint32_t)((size_t)FIFONUM * sizeof(u32)), 0);
	if (ret) {
		up_write(&dev->lock);
		(void)pr_err("%s: failed to create kfifo\n", __FUNCTION__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free_client_name;
	}
	osal_spin_init(&client->fifo_lock);
	up_write(&dev->lock);
	client->def_perm_flags = dev->def_perm_flags;
	MEMLOG(TRACE, "%s <%s:%d> default permission flags :0x%x.\n",
			TAG, __FUNCTION__, __LINE__, client->def_perm_flags);

	return client;

err_free_client_name:
	//osal_kfree(client->name);
//err_free_client:
	osal_kfree(client);
err_put_task_struct:
	//if (task != NULL)
		//put_task_struct(current->group_leader);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	return (struct ion_client *)ERR_PTR(-ENOMEM);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01

static void ion_group_data_unregister_all(struct ion_client *client)
{
	struct ion_device *dev;
	struct rb_node *n;

	dev = client->dev;
	osal_mutex_lock(&client->group_lock);
	while ((n = rb_first(&client->group_datas)) != NULL) {
		struct ion_group_data *group_data;
		struct ion_share_group_handle *share_group_hd;

		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		group_data = rb_entry(n, struct ion_group_data, hb_node);
		osal_mutex_lock(&dev->share_group_lock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		share_group_hd = idr_find(&dev->group_idr, group_data->group_id);
		osal_mutex_unlock(&dev->share_group_lock);
		if (IS_ERR_OR_NULL(share_group_hd)) {
			pr_err("%s: find ion share handle group failed, group id [%d].\n",
					__FUNCTION__, group_data->group_id);
			continue;
		}
		while (group_data->import_cnt > 0) {
			group_data->import_cnt--;
			ion_share_handle_group_put(share_group_hd);
		}
		ion_group_data_destroy(group_data);
	}
	osal_mutex_unlock(&client->group_lock);
}

/**
 * @NO{S21E04C01I}
 * @ASIL{B}
 * @brief destroy the ion client
 *
 * @param[in] client: the ion client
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void ion_client_destroy(struct ion_client *client)
{
	struct ion_device *dev;
	struct rb_node *n;


	if (client == NULL) {
		(void)pr_err("%s: client cannot be null\n", __FUNCTION__);
		return;
	}
    MEMLOG(TRACE, "%s <%s:%d> Enter ion_client_destroy\n", TAG, __FUNCTION__, __LINE__);
    
	dev = client->dev;

	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//pr_debug("%s: %d\n", __func__, __LINE__);
	down_write(&dev->lock);
	rb_erase(&client->hb_node, &dev->clients);
	up_write(&dev->lock);

	/* After this completes, there are no more references to client */
	//debugfs_remove_recursive(client->debug_root);

	osal_mutex_lock(&client->lock);
	while ((n = rb_first(&client->handles)) != NULL) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct ion_handle *handle = rb_entry(n, struct ion_handle,
						     hb_node);
		ion_share_pool_notify(dev, handle->share_id, NULL, -1, 0, 0);

		ion_handle_destroy(&handle->ref);
	}
	osal_mutex_unlock(&client->lock);

	ion_group_data_unregister_all(client);
	osal_mutex_lock(&dev->share_lock);
	share_pool_unregister_all(client);
	osal_mutex_unlock(&dev->share_lock);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	osal_fifo_free(&client->hb_fifo);
	idr_destroy(&client->handle_idr);
	//if (client->task != NULL)
	//	put_task_struct(client->task);
	//osal_kfree(client->display_name);
	//osal_kfree(client->name);
	osal_kfree(client);
	MEMLOG(TRACE, "%s <%s:%d> Leave ion_client_destroy\n", TAG, __FUNCTION__, __LINE__);
}


#ifdef CONFIG_HOBOT_IOMMU
struct ion_dma_buf_attachment {
	struct device *dev;
	struct sg_table *table;
	osal_list_head_t list;
};

static struct sg_table *ion_map_dma_buf(struct dma_buf_attachment *attachment,
                                        enum dma_data_direction direction)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct ion_dma_buf_attachment *a = (struct ion_dma_buf_attachment *)attachment->priv;
	struct sg_table *table;
	struct dma_buf *dmabuf = attachment->dmabuf;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct ion_buffer *buffer = (struct ion_buffer *)dmabuf->priv;
	struct ion_iovm_map *iovm_map;
	struct iommu_domain *domain;
	struct device *dev = attachment->dev;
	const struct dma_map_ops *ops = get_dma_ops(dev);
	int32_t ret;

	table = a->table;

#ifdef CONFIG_DMA_OPS_BYPASS
	dev_err("%s: Please check the necessary of CONFIG_DMA_OPS_BYPASS\n", __FUNCTION__);
#endif
	if (ops == NULL) {
		ret = dma_map_sgtable(attachment->dev, table, direction, 0);
		if (ret) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			return (struct sg_table *)ERR_PTR(ret);
		}
		return table;
	}

	domain = hobot_iovmm_get_domain_from_dev(attachment->dev);
	if (domain == NULL) {
		(void)pr_err("%s: invalid iommu device.\n", __FUNCTION__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct sg_table *)ERR_PTR(-ENODEV); /* PRQA S 2895 */
	}

	osal_mutex_lock(&buffer->lock);

	/* code review D6: Dynamic alloc memory to record mapped ion memory */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	iovm_map = (struct ion_iovm_map *)osal_kzalloc(sizeof(struct ion_iovm_map), GFP_ATOMIC);
	if (iovm_map == NULL) {
		pr_err("%s: Failed to allocate ion_iovm_map for %s\n",
			__FUNCTION__, dev_name(dev));
		osal_mutex_unlock(&buffer->lock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct sg_table *)ERR_PTR(-ENOMEM);
	}

	iovm_map->iova = hobot_iovmm_map_sg(dev, table->sgl, buffer->size,
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
						//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
						direction, (int32_t)((uint32_t)IOMMU_READ | (uint32_t)IOMMU_WRITE));

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (IS_ERR_VALUE(iovm_map->iova)) {/*PRQA S 2895*//*kernel function*/
		pr_err("%s: Unable to allocate IOVA for %s, ret = %llx.\n",
			__FUNCTION__, dev_name(dev), iovm_map->iova);
		osal_kfree((void *)iovm_map);
		osal_mutex_unlock(&buffer->lock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct sg_table *)ERR_PTR(-EFAULT);
	}

	iovm_map->dev = dev;
	iovm_map->domain = hobot_iovmm_get_domain_from_dev(dev);
	iovm_map->map_cnt = 1;
	iovm_map->size = buffer->size;

		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	pr_debug("%s: new map added for dev %s, iova %pa\n", __FUNCTION__,/*PRQA S 1294, 0685*//*kernel function*/
		dev_name(dev), &iovm_map->iova);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	pr_debug("%s: dma address in table sgl:0x%llx, dma address in buffer sgl:0x%llx\n", __FUNCTION__,
		table->sgl->dma_address, buffer->hb_sg_table->sgl->dma_address);

	osal_list_add_tail(&iovm_map->list, &buffer->iovas);
	osal_mutex_unlock(&buffer->lock);

        return table;
}

static void ion_unmap_dma_buf(struct dma_buf_attachment *attachment,
                              struct sg_table *table,
                              enum dma_data_direction direction)
{
	int32_t ret;
	struct ion_iovm_map *this_map = NULL;
	struct ion_iovm_map *iovm_map;
	struct device *dev = attachment->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct ion_buffer *buffer = (struct ion_buffer *)attachment->dmabuf->priv;
	struct iommu_domain *domain;
	dma_addr_t hb_iova = 0;
	const struct dma_map_ops *ops = get_dma_ops(dev);

#ifdef CONFIG_DMA_OPS_BYPASS
	dev_err("%s: Please check the necessary of CONFIG_DMA_OPS_BYPASS\n", __FUNCTION__);
#endif
	if (ops == NULL) {
		dma_unmap_sgtable(attachment->dev, table, direction, 0);
	} else {
		domain = hobot_iovmm_get_domain_from_dev(attachment->dev);
		if (domain == NULL) {
			(void)pr_err("%s: invalid iommu device\n", __FUNCTION__);
			return;
		}

		hb_iova = sg_dma_address(table->sgl);
		osal_mutex_lock(&buffer->lock);
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		osal_list_for_each_entry(iovm_map, &buffer->iovas, list) {/*PRQA S 0497*//*pointer manipulation*/
			if ((domain == iovm_map->domain) && (hb_iova == iovm_map->iova)) {
				if (iovm_map->map_cnt > 0U)
					iovm_map->map_cnt--;
				this_map = iovm_map;
				break;
			}
		}

		if (this_map == NULL) {
			(void)pr_warn("%s: IOVA 0x%llx is not found for %s\n",
				__FUNCTION__, hb_iova, dev_name(dev));
			osal_mutex_unlock(&buffer->lock);
			return;
		}
		if (this_map->map_cnt == 0U) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			pr_debug("%s: unmap previous %pa for dev %s\n",/*PRQA S 0685, 1294*//*kernel function*/
				__FUNCTION__, &this_map->iova, dev_name(this_map->dev));
			ret = hobot_iovmm_unmap_sg(this_map->dev, this_map->iova, this_map->size);
			if (ret != 0) {
				(void)pr_err("%s: Failed to unmap previous %pa for dev %s\n",
					__FUNCTION__, &this_map->iova, dev_name(this_map->dev));
			}
			osal_list_del(&this_map->list);
			osal_kfree((void *)this_map);
		}

		osal_mutex_unlock(&buffer->lock);
	}

}

#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int ion_buffer_id(struct ion_client *client, struct ion_handle *handle)
{
#ifdef USE_BUFFER_ID
	struct ion_buffer *buffer;
	bool valid_handle;
	int id;

	if (client == NULL) {
		(void)pr_err("%s: client cannot be null\n", __FUNCTION__);
		return -EINVAL;
	}

	if (handle == NULL) {
		(void)pr_err("%s: handle cannot be null\n", __FUNCTION__);
		return -EINVAL;
	}

    osal_mutex_lock(&client->lock);
	valid_handle = ion_handle_validate(client, handle);
	if (!valid_handle) {
		WARN(true, "%s: invalid handle passed to share.\n", __FUNCTION__);
		osal_mutex_unlock(&client->lock);
		return -EINVAL;
	}
	buffer = handle->buffer;
	//ion_buffer_get(buffer);
	osal_mutex_unlock(&client->lock);

	id = buffer->idr_id;
	if (id <= 0) {
		(void)pr_err("%s: Got buf idr id error[%d].", __FUNCTION__, id);
		BUG();
	}
    
	return id;
#else
//linux里面，hb_fd代表了buffer对应的dmabuf的fd，用来传给用户态，供其打开buffer并管理
//但qnx里，server下没有dmabuf，也基本无法从linux移植，所以返回0。用户态自己用打开typed memory的方法得到通用的fd
	return 0;
#endif
}

/**
 * @NO{S21E04C01I}
 * @ASIL{B}
 * @brief import the dma buffer
 *
 * @param[in] client: the ion client structure
 * @param[in] fd: the share fd
 *
 * @retval "correct_pte": succeed
 * @retval "ERR_PTR": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct ion_handle *ion_import_dma_buf(struct ion_client *client, int hb_fd)
{
#ifdef USE_BUFFER_ID
	struct ion_buffer *buffer;
	struct ion_handle *handle;
	struct ion_share_handle *share_hd;
	int32_t share_id;
	struct ion_device *dev;
	int buffer_idr_id = hb_fd;
	int ret;

	if (client == NULL) {
		(void)pr_err("%s: client cannot be null\n", __FUNCTION__);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (struct ion_handle *)ERR_PTR(-EINVAL);
	}

	dev = client->dev;
	buffer = ion_get_buffer_by_id(dev, buffer_idr_id);
    if (NULL == buffer) {
        (void)pr_err("%s:%d buffer cannot be null\n", __FUNCTION__, __LINE__);
		return (struct ion_handle *)ERR_PTR(-EINVAL);
    } else {
        MEMLOG(TRACE, "%s <%s:%d> Got buffer and its idr_id <0x%lx>:<%x> \n",
            TAG, __FUNCTION__, __LINE__, buffer, buffer_idr_id);
    }
    
	share_id = buffer->share_id;
	osal_mutex_lock(&dev->share_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	share_hd = idr_find(&dev->shd_idr, (unsigned long)share_id);
	if (IS_ERR_OR_NULL(share_hd)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s: find ion share handle failed [%ld].\n",
				__FUNCTION__, PTR_ERR(share_hd));
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return (share_hd != NULL) ? (struct ion_handle *)ERR_CAST(share_hd): (struct ion_handle *)ERR_PTR(-EINVAL);
	}
	ion_buffer_get(buffer);
	ion_share_handle_get(share_hd);
	osal_mutex_unlock(&dev->share_lock);

	osal_mutex_lock(&client->lock);
	/* if a handle exists for this buffer just take a reference to it */
	handle = ion_handle_lookup(client, buffer);
	if (!IS_ERR(handle)) {
		handle = ion_handle_get_check_overflow(handle);
		if (!IS_ERR(handle) && (handle->share_id != 0) && (handle->sh_hd != NULL)) {
			ion_handle_import_get(handle);
		}
		osal_mutex_unlock(&client->lock);
		(void)ion_share_handle_put(share_hd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto end;
	}

	handle = ion_handle_create(client, buffer);
	if (IS_ERR(handle)) {
		osal_mutex_unlock(&client->lock);
		(void)ion_share_handle_put(share_hd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto end;
	}

	ret = ion_handle_add(client, handle);
	if (ret == 0) {
		handle->share_id = share_id;
		handle->sh_hd = share_hd;
		ion_share_handle_add_to_handle(handle->sh_hd);
	}

	osal_mutex_unlock(&client->lock);
	if (ret) {
		(void)ion_handle_put(handle);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		handle = ERR_PTR(ret);
		(void)ion_share_handle_put(share_hd);
	}

end:
	(void)ion_buffer_put(buffer);
	return handle;
#else
    return NULL;
#endif
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01

static int ion_sync_for_device(struct ion_client *client, int hb_fd)
{
	return 0;
}

/**
 * @NO{S21E04C01I}
 * @ASIL{B}
 * @brief increase the handle import consume count and share handle client consume count
 *
 * @param[in] client: the ion client structure
 * @param[in] data: the share handle data for user space
 *
 * @retval "-EINVAL": invalid parameter
 * @retval "=0": success
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ion_share_handle_import_consume_cnt(struct ion_client *client,
					struct ion_share_handle_data *data)
{
	struct ion_buffer *buffer;
	struct ion_device *dev = client->dev;
	struct ion_share_handle *share_hd;
	struct ion_handle *handle;
	int share_id = data->sh_handle;
	int32_t ret = 0;

	osal_mutex_lock(&dev->share_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	share_hd = idr_find(&dev->shd_idr, share_id);
	if (IS_ERR_OR_NULL(share_hd)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s: find ion share handle failed [%ld].\n",
				__FUNCTION__, PTR_ERR(share_hd));
		return -EINVAL;
	}
	buffer = share_hd->buffer;
	ion_buffer_get(buffer);
	ion_share_handle_get(share_hd);
	osal_mutex_unlock(&dev->share_lock);

	osal_mutex_lock(&client->lock);
	/* if a handle exists for this buffer just take a reference to it */
	handle = ion_handle_lookup(client, buffer);
	if (IS_ERR(handle)) {
		osal_mutex_unlock(&client->lock);
		(void)ion_share_handle_put(share_hd);
		(void)ion_buffer_put(buffer);
		return -EINVAL;
	}
	handle->import_consume_cnt++;
	osal_mutex_unlock(&client->lock);

	osal_mutex_lock(&share_hd->consume_cnt_lock);
	share_hd->consume_cnt++;
	MEMLOG(TRACE, "%s <%s:%d> share_hd->consume_cnt = %d \n", TAG, __FUNCTION__, __LINE__, share_hd->consume_cnt);
	osal_mutex_unlock(&share_hd->consume_cnt_lock);
	(void)ion_share_handle_put(share_hd);
	(void)ion_buffer_put(buffer);

	return ret;
}

/**
 * @NO{S21E04C01I}
 * @ASIL{B}
 * @brief decrease the handle import consume count and share handle client consume count
 *
 * @param[in] client: the ion client structure
 * @param[in] data: the share handle data for user space
 *
 * @retval "-EINVAL": invalid parameter
 * @retval "=0": success
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ion_share_handle_free_consume_cnt(struct ion_client *client,
					struct ion_share_handle_data *data)
{
	struct ion_buffer *buffer;
	struct ion_device *dev = client->dev;
	struct ion_share_handle *share_hd;
	struct ion_handle *handle;
	int share_id = data->sh_handle;
	int32_t ret = 0;

	osal_mutex_lock(&dev->share_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	share_hd = idr_find(&dev->shd_idr, share_id);
	if (IS_ERR_OR_NULL(share_hd)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s: find ion share handle failed [%ld].\n",
				__FUNCTION__, PTR_ERR(share_hd));
		return -EINVAL;
	}
	buffer = share_hd->buffer;
	ion_buffer_get(buffer);
	ion_share_handle_get(share_hd);
	osal_mutex_unlock(&dev->share_lock);

	osal_mutex_lock(&client->lock);
	/* if a handle exists for this buffer just take a reference to it */
	handle = ion_handle_lookup(client, buffer);
	if (IS_ERR(handle)) {
		osal_mutex_unlock(&client->lock);
		(void)ion_share_handle_put(share_hd);
		(void)ion_buffer_put(buffer);
		return -EINVAL;
	}
	if (handle->import_consume_cnt == 0) {
		(void)pr_warn("%s: Double unimport handle(share id %d) detected! bailing...\n",
			__FUNCTION__, handle->share_id);
		osal_mutex_unlock(&client->lock);
		(void)ion_share_handle_put(share_hd);
		(void)ion_buffer_put(buffer);
		return -EINVAL;
	}
	handle->import_consume_cnt--;
	osal_mutex_unlock(&client->lock);

	osal_mutex_lock(&share_hd->consume_cnt_lock);
	share_hd->consume_cnt--;
	MEMLOG(TRACE, "%s <%s:%d> share_hd->consume_cnt = %d \n", TAG, __FUNCTION__, __LINE__, share_hd->consume_cnt);
	osal_wake_up_all(&share_hd->consume_cnt_wait_q);
	osal_mutex_unlock(&share_hd->consume_cnt_lock);
	(void)ion_share_handle_put(share_hd);
	(void)ion_buffer_put(buffer);

	return ret;
}

/* fix up the cases where the ioctl direction bits are incorrect */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static unsigned int ion_ioctl_dir(unsigned int cmd)
{
	switch (cmd) {
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_SYNC:
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//case ION_IOC_FREE:
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_CUSTOM:
		return _IOC_WRITE;
	default:
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		return _IOC_DIR(cmd);
	}
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief register the share memory pool buffer
 *
 * @param[in] client: the ion client
 * @param[in] data: the share pool data form userspace
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ion_share_pool_register_buf(struct ion_client *client,
		struct ion_share_pool_data *data)
{
	struct ion_buffer *buffer;
	struct ion_device *dev = client->dev;
	struct ion_share_handle *share_hd;
	int share_id = data->sh_handle;
	struct ion_share_pool_buf *share_pool_buf;

	osal_mutex_lock(&dev->share_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	share_hd = idr_find(&dev->shd_idr, share_id);
	if (IS_ERR_OR_NULL(share_hd)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s: find ion share handle failed [%ld].\n",
				__FUNCTION__, PTR_ERR(share_hd));
		return -EINVAL;
	}
	buffer = share_hd->buffer;
	share_pool_buf =
		ion_share_pool_buf_create(dev, buffer, client, data->sh_fd, share_id);
	if (IS_ERR(share_pool_buf)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s: share pool buf create error[%ld]\n",
				__FUNCTION__, PTR_ERR(share_pool_buf));
		return -EINVAL;
	}

	(void)ion_share_pool_buf_add(dev, share_pool_buf);
	osal_mutex_unlock(&dev->share_lock);

	return 0;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief unregister the share memory pool buffer
 *
 * @param[in] client: the ion client
 * @param[in] data: the share pool data form userspace
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ion_share_pool_unregister_buf(struct ion_client *client,
		struct ion_share_pool_data *data)
{
	struct ion_device *dev = client->dev;
	int share_id = data->sh_handle;
	struct ion_share_pool_buf *share_pool_buf;

	osal_mutex_lock(&dev->share_lock);
	share_pool_buf = ion_share_pool_buf_lookup(dev, share_id);
	if (IS_ERR_OR_NULL(share_pool_buf)) {
		osal_mutex_unlock(&dev->share_lock);
		return -EINVAL;
	}
	osal_mutex_unlock(&dev->share_lock);

	(void)ion_share_pool_buf_put(share_pool_buf);

	return 0;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief get the share memory pool buffer reference count
 *
 * @param[in] client: the ion client
 * @param[in] share_id: the share id of the buffer
 * @param[out] import_cnt: the buffer reference count
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ion_share_pool_get_ref_cnt(
	struct ion_client *client, int share_id, int32_t *import_cnt)
{
	struct ion_buffer *buffer;
	struct ion_device *dev = client->dev;
	struct ion_share_handle *share_hd;
	struct ion_handle *handle;

	osal_mutex_lock(&dev->share_lock);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	share_hd = idr_find(&dev->shd_idr, share_id);
	if (IS_ERR_OR_NULL(share_hd)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s: find ion share handle %d failed [%ld].\n",
				__FUNCTION__, share_id, PTR_ERR(share_hd));
		return -EINVAL;
	}

	buffer = share_hd->buffer;
	handle = ion_handle_lookup(client, buffer);
	if (IS_ERR(handle)) {
		osal_mutex_unlock(&dev->share_lock);
		(void)pr_err("%s:%d find ion handle failed.\n",	__FUNCTION__, __LINE__);
		return -EINVAL;
	}

	*import_cnt = handle->import_cnt;
	osal_mutex_unlock(&dev->share_lock);

	return 0;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief wait the buffer reference updata
 *
 * @param[in] client: the ion client
 * @param[in] data: the share pool data form userspace
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t ion_share_pool_monitor_ref_cnt(struct ion_client *client,
		struct ion_share_pool_data *data)
{
	int32_t ret = 0;
	int32_t buf[SPBUFNUM];

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//ret表示返回的fifo元素个数（SPBUFNUM）
	ret = (int32_t)osal_fifo_out_spinlocked(
		&client->hb_fifo, buf, (uint32_t)((size_t)SPBUFNUM * sizeof(int32_t)), &client->fifo_lock);
	if (ret > 0) {
		data->sh_fd = buf[SPBUFFD];
		data->sh_handle = buf[SPBUFID];
		data->import_cnt = buf[SPBUFREFCNT];
		client->wq_cnt = 0;
		return 0;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//
	ret = (int32_t) osal_wait_event_interruptible(client->wq, client->wq_cnt != 0);
	if (ret != 0) {
		MEMLOG(INFO, "%s <%s:%d> failed %d, may need to wait more time...\n", TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	client->wq_cnt = 0;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ret = (int32_t)osal_fifo_out_spinlocked(
		&client->hb_fifo, buf, (uint32_t)((size_t)SPBUFNUM * sizeof(int32_t)), &client->fifo_lock);
	if (ret > 0) {
		data->sh_fd = buf[SPBUFFD];
		data->sh_handle = buf[SPBUFID];
		data->import_cnt = buf[SPBUFREFCNT];
		MEMLOG(TRACE, "%s <%s:%d> client->wq waked up: sh_fd = %d, sh_handle=0x%d, import_cnt=%d, user_pid=%ld:%ld\n", \
			TAG, __FUNCTION__, __LINE__, data->sh_fd, data->sh_handle, data->import_cnt, data->user_pid[0], data->user_pid[1]);
		return 0;
	} else {
		ret = -EINVAL;
	}

	return ret;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief wake up the reference wait event
 *
 * @param[in] client: the ion client
 *
 * @retval "0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ion_share_pool_wake_up_monitor(struct ion_client *client)
{
	client->wq_cnt = 1; 
    osal_wake_up(&client->wq);
	return 0;
}

/**
 * @NO{S21E04C01U}
 * @ASIL{B}
 * @brief get the process info of the buffer
 *
 * @param[in] dev: the ion device
 * @param[in] data: the process info data form userspace
 *
 * @retval "0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ion_get_buffer_process_info(struct ion_device *dev,
		struct ion_process_info_data *data)
{
	int32_t share_id = data->share_id;
	struct rb_node *hb_node;
	struct rb_node *n;
	int idx = 0;
	int max_idx = data->num > MAX_PROCESS_INFO ?  MAX_PROCESS_INFO : data->num;

	down_write(&dev->lock);
	data->num = 0;
	for (hb_node = rb_first(&dev->clients); hb_node != NULL; hb_node = rb_next(hb_node)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct ion_client *client = rb_entry(hb_node, struct ion_client, hb_node);

		osal_mutex_lock(&client->lock);
		for (n = rb_first(&client->handles); n != NULL; n = rb_next(n)) {
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			struct ion_handle *handle = rb_entry(n, struct ion_handle, hb_node);
			if (handle->share_id == share_id) {
				data->hb_pid[idx++] = client->hb_pid;
				data->num = idx;
				if (idx >= max_idx) {
					osal_mutex_unlock(&client->lock);
					up_write(&dev->lock);
					return 0;
				}
				break;
			}
		}
		osal_mutex_unlock(&client->lock);
	}
	up_write(&dev->lock);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t ion_buf_group_register(struct ion_client *client, struct ion_register_buf_group_data *register_buf_data)
{
	int32_t ret = 0, group_id;
	struct ion_device *dev;
	struct ion_share_group_handle *share_group_hd;
	struct ion_group_data *group_data;

	dev = client->dev;
	group_id = register_buf_data->group_id;
	if (group_id > 0) {
		osal_mutex_lock(&dev->share_group_lock);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		share_group_hd = idr_find(&dev->group_idr, group_id);
		if (IS_ERR_OR_NULL(share_group_hd)) {
			osal_mutex_unlock(&dev->share_group_lock);
			pr_err("%s: find ion share handle group failed, group id [%d].\n",
					__FUNCTION__, group_id);
			return (share_group_hd != NULL) ? (int32_t)PTR_ERR(share_group_hd): (-EINVAL);
		}
		ion_share_handle_group_get(share_group_hd);
		osal_mutex_unlock(&dev->share_group_lock);

		osal_mutex_lock(&client->group_lock);
		group_data = ion_group_data_lookup(client, group_id);
		osal_mutex_unlock(&client->group_lock);
		if (!IS_ERR_OR_NULL(group_data)) {
		    ion_group_data_get(group_data);
			return 0;
	    }
	} else if (group_id == 0) {
	//first register will create ion share handle group
	share_group_hd = ion_share_handle_group_create(dev);
	if (IS_ERR(share_group_hd)) {
		pr_err("%s: share handle  group create error[%ld]\n",
				__FUNCTION__, PTR_ERR(share_group_hd));
		return (int32_t)PTR_ERR(share_group_hd);
	}

	osal_mutex_lock(&dev->share_group_lock);
	ret = ion_share_handle_group_add(dev, share_group_hd);
	osal_mutex_unlock(&dev->share_group_lock);
	if (ret != 0) {
		pr_err("%s: share handle group add failed[%d]\n", __FUNCTION__, ret);
		ion_share_handle_group_put(share_group_hd);
		return ret;
		}
	} else {
		pr_err("%s: invalid group id [%d].\n",
				__FUNCTION__, group_id);
		return -EINVAL;
	}

	group_data = ion_group_data_create(client, share_group_hd->id);
	if (IS_ERR(group_data)) {
		pr_err("%s: Group data create error[%ld]\n",
				__FUNCTION__, PTR_ERR(group_data));
		ion_share_handle_group_put(share_group_hd);
		return (int32_t)PTR_ERR(group_data);
	}

	osal_mutex_lock(&client->group_lock);
	ret = ion_group_data_add(client, group_data);
	if (ret != 0) {
		pr_err("%s: group data add failed[%d]\n", __FUNCTION__, ret);
		osal_mutex_unlock(&client->group_lock);
		ion_group_data_put(group_data);
		ion_share_handle_group_put(share_group_hd);
		return ret;
	}
	osal_mutex_unlock(&client->group_lock);

	register_buf_data->group_id = share_group_hd->id;

	return ret;
}

static int32_t ion_buf_group_unregister(struct ion_client *client,
					struct ion_register_buf_group_data *register_buf_data)
{
	int32_t ret = 0, group_id;
	struct ion_device *dev;
	struct ion_share_group_handle *share_group_hd;
	struct ion_group_data *group_data;

	dev = client->dev;
	group_id = register_buf_data->group_id;
	osal_mutex_lock(&dev->share_group_lock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	share_group_hd = idr_find(&dev->group_idr, group_id);
	if (IS_ERR_OR_NULL(share_group_hd)) {
		osal_mutex_unlock(&dev->share_group_lock);
		pr_err("%s: find ion share handle group failed, group id [%d].\n",
				__FUNCTION__, group_id);
		return (share_group_hd != NULL) ? (int32_t)PTR_ERR(share_group_hd): (-EINVAL);
	}
	osal_mutex_unlock(&dev->share_group_lock);

	osal_mutex_lock(&client->group_lock);
	group_data = ion_group_data_lookup(client, group_id);
	if (IS_ERR_OR_NULL(group_data)) {
		osal_mutex_unlock(&client->group_lock);
		pr_err("%s: find group_data failed, group id [%d].\n",
				__FUNCTION__, group_id);
		return (group_data != NULL) ? (int32_t)PTR_ERR(group_data): (-EINVAL);
	}
	ion_group_data_put_nolock(group_data);
	ion_share_handle_group_put(share_group_hd);
	osal_mutex_unlock(&client->group_lock);

	return ret;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t ion_check_import_group_phys(struct ion_client *client,
					   struct ion_import_buf_group_data *import_buf_data)
{
	int32_t ret = 0, i;
	struct ion_device *dev;
	uint32_t bitmap;

	dev = client->dev;
	bitmap = import_buf_data->bitmap;
	for (i = 0; i < ION_MAX_SUB_BUFFER_NUM * ION_MAX_BUFFER_NUM; i++) {
		if ((bitmap & ((uint32_t)(1u) << ((uint32_t)i / (uint32_t)ION_MAX_SUB_BUFFER_NUM))) != 0U) {
			struct ion_buffer *buffer;
			struct ion_share_handle *share_hd;
			size_t len = 0, in_size = import_buf_data->len[i];
			phys_addr_t phys_addr = 0, in_phys = import_buf_data->paddr[i];

			if (import_buf_data->share_id[i] <= 0) {
				continue;
			}

			osal_mutex_lock(&dev->share_lock);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			share_hd = idr_find(&dev->shd_idr, import_buf_data->share_id[i]);
			if (IS_ERR_OR_NULL(share_hd)) {
				osal_mutex_unlock(&dev->share_lock);
				pr_err("%s: find ion share handle failed [%ld], share id:%d, index :%d.\n",
						__FUNCTION__, PTR_ERR(share_hd), import_buf_data->share_id[i], i);
				return -EINVAL;
			}
			buffer = share_hd->buffer;
			osal_mutex_unlock(&dev->share_lock);

			ion_buffer_get(buffer);
			ret = buffer->heap->ops->phys(buffer->heap, buffer, &phys_addr, &len);

			//1. whether warp
			if (phys_addr + len > phys_addr) {
				//2. contigious buffer check
				if ((in_phys < phys_addr) || ((in_phys + in_size) <= phys_addr) ||
					((in_phys + in_size) > (phys_addr + len)) ||
					(in_phys >= (phys_addr + len))) {
					pr_err("%s(%d): Invalid import buffer physical address 0x%lx, size %lu.,\
						Should be 0x%lx and %lu.\n", __FUNCTION__, __LINE__, in_phys, in_size,
						phys_addr, len);
					ion_buffer_put(buffer);
					return -EINVAL;
				}
			} else if (buffer->priv_buffer != NULL) {
				//3. sg warp buffer check，normal buffer will not warp
				if (((in_phys < phys_addr) && (in_phys >= (phys_addr + len))) ||
				(((in_phys + in_size) <= phys_addr) && ((in_phys + in_size) > (phys_addr + len)))) {
					pr_err("%s(%d): Invalid import buffer physical address 0x%lx, size %lu.sg \
						buffer, Should be 0x%lx and %lu.\n", __FUNCTION__, __LINE__, in_phys,
						in_size, phys_addr, len);
					ion_buffer_put(buffer);
					return -EINVAL;
				}
			} else {
				//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
				pr_debug("%s:%d check import phys success\n", __FUNCTION__, __LINE__);
			}
			ion_buffer_put(buffer);
		}
	}

	return ret;
}

static int32_t ion_buf_group_release(struct ion_client *client, struct ion_import_buf_group_data *import_buf_data,
				     int32_t buffer_index)
{
	int32_t ret = 0, i;
	struct ion_device *dev;
	uint32_t bitmap;

	dev = client->dev;
	bitmap = import_buf_data->bitmap;
	for (i = 0; i < buffer_index; i++) {
		if ((bitmap & ((uint32_t)(1u) << ((uint32_t)i / (uint32_t)ION_MAX_SUB_BUFFER_NUM))) != 0U) {
			struct ion_buffer *buffer;
			struct ion_handle *handle;
			struct ion_share_handle *share_hd;

			if (import_buf_data->share_id[i] <= 0) {
				continue;
			}

			osal_mutex_lock(&dev->share_lock);
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			share_hd = idr_find(&dev->shd_idr, import_buf_data->share_id[i]);
			if (IS_ERR_OR_NULL(share_hd)) {
				osal_mutex_unlock(&dev->share_lock);
				pr_err("%s: find ion share handle failed [%ld].\n",
						__FUNCTION__, PTR_ERR(share_hd));
				continue;
			}
			buffer = share_hd->buffer;
			ion_share_handle_get(share_hd);
			ion_buffer_get(buffer);
			osal_mutex_unlock(&dev->share_lock);

			osal_mutex_lock(&client->lock);
			/* if a handle exists for this buffer just take a reference to it */
			handle = ion_handle_lookup(client, buffer);
			if (IS_ERR(handle)) {
				osal_mutex_unlock(&client->lock);
				ion_share_handle_put(share_hd);
				ion_buffer_put(buffer);
				pr_err("%s:%d find ion handle failed [%ld].\n",
						__FUNCTION__, __LINE__, PTR_ERR(handle));
				continue;
			}
			osal_mutex_unlock(&client->lock);
			ion_free(client, handle);
			ion_share_handle_put(share_hd);
			ion_buffer_put(buffer);
		}
	}

	return ret;
}

static int32_t ion_buf_group_import(struct ion_client *client, struct ion_import_buf_group_data *import_buf_data)
{
	int32_t ret = 0, i;
	uint32_t bitmap = import_buf_data->bitmap;

	ret = ion_check_import_group_phys(client, import_buf_data);
	if (ret != 0) {
		pr_err("%s(%d): check import group phys failed\n", __FUNCTION__, __LINE__);

		return -EINVAL;
	}

	for (i = 0; i < ION_MAX_BUFFER_NUM * ION_MAX_SUB_BUFFER_NUM; i++) {
		if ((bitmap & ((uint32_t)(1u) << ((uint32_t)i / (uint32_t)ION_MAX_SUB_BUFFER_NUM))) != 0U) {
			struct ion_handle *handle;

			if (import_buf_data->share_id[i] <= 0) {
				continue;
			}

			handle = ion_import_dma_buf_with_shareid(client, import_buf_data->share_id[i]);
			if (IS_ERR(handle)) {
				//release handle
				ion_buf_group_release(client, import_buf_data, i);
				ret = (int32_t)PTR_ERR(handle);
				return ret;
			}
		}
	}

	return ret;
}

/**
 * @NO{S21E04C01I}
 * @ASIL{B}
 * @brief the ion driver ioctl
 *
 * @param[in] filp: the filp struct
 * @param[in] cmd: the operation cmd
 * @param[in] arg: dditional data to pass to the ion ioctl
 *
 * @retval "correct_pte": succeed
 * @retval "=-22": invalid parameter
 * @retval "=-14": bad address 
 * @retval "=-25": Not a typewriter
 * @retval "=-62": out of time
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CALLS:SUPPRESS], ## violation reason SYSSW_V_CALLS_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//static long ion_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
int32_t hb_mem_server_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	int32_t ret = 0;
	uint16_t d_size = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_mem_ctx *ctx = (struct hb_mem_ctx *)ocb->reserved;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_ion *mem_server = (struct hobot_ion*)ctx->server;
	struct ion_client *client = ctx->client;
	struct ion_device *dev = mem_server->ion_dev;
	pid_t user_pid = client->hb_pid;
	//struct ion_handle *cleanup_handle = NULL;
	unsigned int dir;
	int32_t cmd = msg->i.dcmd;

	//MEMLOG(TRACE, "%s <%s:%d> Command=0x%x [+]\n", TAG, __FUNCTION__, __LINE__, msg->i.dcmd);
    iofunc_attr_unlock(&mem_server->dev.attr_base); //使能ioctl的并发
    
	ret = iofunc_devctl_default(ctp, msg, ocb);
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if (ret != _RESMGR_DEFAULT) {
		MEMLOG(ERR, "%s <%s:%d> Fail to do devctl(%d).\n", TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	union {
		struct ion_fd_data ion_fd;
		struct ion_allocation_data allocation;
		struct ion_handle_data handle;
		struct ion_custom_data custom;
		struct ion_share_handle_data share_hd;
		struct ion_share_info_data share_info;
		struct ion_share_pool_data share_hd_fd;
		struct ion_share_and_phy_data share_phy_data;
		struct ion_process_info_data process_info;
		struct ion_consume_info_data consume_info;
		struct ion_version_info_data version_info;
		struct ion_register_buf_group_data register_group_data;
		struct ion_import_buf_group_data import_group_data;
		struct ion_import_share_id_data import_share_id_data;
		struct ion_permission_data permission_data;
		struct ion_gid_data	gid_data;
		struct ion_heap_info_data heap_info_data;
		struct ion_scatter_allocation_data scatter_alloca_data;
	} data;
	(void)memset(&data, 0x00, sizeof(data));

	dir = ion_ioctl_dir((uint32_t)cmd);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	if ((uint64_t)_IOC_SIZE(cmd) > sizeof(data)) {
		ret = -EINVAL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto RESMSG_OUT;
	}

	if (dir & _IOC_WRITE) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_04
		memcpy((void *)&data, _DEVCTL_DATA(msg->i), IOCPARM_LEN((uint64_t)msg->i.dcmd));
	}
	ret = 0;
	switch (cmd) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_ALLOC:
	{
		struct ion_handle *handle;
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_ALLOC = 0x%x(%d). align:0x%lx, heap_id_mask:0x%x, flags=0x%x\n", 
		        TAG, __FUNCTION__, __LINE__, cmd, user_pid, data.allocation.align, data.allocation.heap_id_mask,
		        data.allocation.flags);
		handle = ion_alloc(client, data.allocation.len,
						data.allocation.align,
						data.allocation.heap_id_mask,
						data.allocation.flags);
		if (IS_ERR(handle)) {
			ret = (int32_t)PTR_ERR(handle);
			break;
			//return PTR_ERR(handle);
		}

		data.allocation.handle = handle->id;
		data.allocation.sh_handle = handle->share_id;
		//cleanup_handle = handle;
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_FREE:
	{
		struct ion_handle *handle;
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_FREE = 0x%x(%d).\n", TAG, __FUNCTION__, __LINE__, cmd, user_pid);
		osal_mutex_lock(&client->lock);

		handle = ion_handle_get_by_id_nolock(client,
						     (int)data.handle.handle);
		if (IS_ERR(handle)) {
			osal_mutex_unlock(&client->lock);
			ret = (int32_t)PTR_ERR(handle);
			break;
			//return PTR_ERR(handle);
		}
        (void)ion_share_pool_notify(dev, handle->share_id, data.handle.user_pid, -1, SPWQTIMEOUT, 0);
		ion_free_nolock(client, handle);
		(void)ion_handle_put_nolock(handle);
		osal_mutex_unlock(&client->lock);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_SHARE:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_SHARE = 0x%x.\n", TAG, __FUNCTION__, __LINE__, cmd);
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_MAP:
	{
		struct ion_handle *handle;
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_MAP = 0x%x.\n", TAG, __FUNCTION__, __LINE__, cmd);
		handle = ion_handle_get_by_id(client, (int)data.ion_fd.handle);
		if (IS_ERR(handle)) {
			(void)pr_err("%s:%d find ion handle failed [%ld].",
					__FUNCTION__, __LINE__, PTR_ERR(handle));
			ret = (int32_t)PTR_ERR(handle);
			break;
			//return PTR_ERR(handle);
		}
#ifdef USE_BUFFER_ID
		data.ion_fd.hb_fd = ion_buffer_id(client, handle);
#else
		osal_mutex_lock(&dev->dev_share_fd.lock);
		dev->dev_share_fd.share_fd++;
		if (dev->dev_share_fd.share_fd == 0) {
		    dev->dev_share_fd.share_fd = 1;
		}
		data.ion_fd.hb_fd = dev->dev_share_fd.share_fd;
		osal_mutex_unlock(&dev->dev_share_fd.lock);
#endif
		(void)ion_handle_put(handle);
		if (data.ion_fd.hb_fd < 0)
			ret = data.ion_fd.hb_fd;
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_IMPORT:
	{
		struct ion_handle *handle;
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_IMPORT = 0x%x(%d).\n", TAG, __FUNCTION__, __LINE__, cmd, user_pid);
		handle = ion_import_dma_buf(client, data.ion_fd.hb_fd);
		if (IS_ERR_OR_NULL(handle))
			ret = (int)PTR_ERR(handle);
		else
			data.ion_fd.handle = handle->id;
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_SYNC:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_SYNC = 0x%x.\n", TAG, __FUNCTION__, __LINE__, cmd);
		ret = ion_sync_for_device(client, data.ion_fd.hb_fd);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_CUSTOM:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_CUSTOM = 0x%x(%d).\n", TAG, __FUNCTION__, __LINE__, cmd, user_pid);
		if (dev->custom_ioctl == NULL) {
			ret = -ENOTTY;
			break;
			//return -ENOTTY;
		}

		ret = (int32_t)dev->custom_ioctl(client, data.custom.cmd,
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
						(unsigned long)&data.custom.arg);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_IMPORT_SHARE_ID:
	{
		struct ion_handle *handle;
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_IMPORT_SHARE_ID = 0x%x(%d).\n", TAG, __FUNCTION__, __LINE__, cmd, user_pid);
        ret = ion_share_pool_notify(dev, data.share_hd.sh_handle, data.share_hd.user_pid, 1, SPWQTIMEOUT, 1);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> failed ret[%d].\n", TAG, __FUNCTION__, __LINE__, ret);
			break;
		}

		handle = ion_share_handle_import_dma_buf(client, &data.share_hd);
		if (IS_ERR(handle)) {
			ret = (int)PTR_ERR(handle);
		} else {
			data.share_hd.handle = handle->id;
		}
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_GET_SHARE_INFO:
	{
		struct ion_handle *handle;
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_GET_SHARE_INFO = 0x%x(%d).\n", TAG, __FUNCTION__, __LINE__, cmd, user_pid);
		osal_mutex_lock(&client->lock);
		handle = ion_handle_get_by_id_nolock(client, (int)data.share_info.handle);
		if (IS_ERR(handle)) {
			osal_mutex_unlock(&client->lock);
			(void)pr_err("%s:%d find ion handle failed [%ld].\n",
					__FUNCTION__, __LINE__, PTR_ERR(handle));
			ret = (int32_t)PTR_ERR(handle);
			break;
			//return PTR_ERR(handle);
		}

		if ((handle->share_id != 0) && (handle->sh_hd != NULL)) {
			data.share_info.cur_client_cnt = ion_share_handle_get_share_info(handle->sh_hd);
		} else {
			(void)pr_err("%s:%d invalid handle with share id %d and ptr %p.",
					__FUNCTION__, __LINE__, handle->share_id, handle->sh_hd);
			ret = -EINVAL;
		}
		(void)ion_handle_put_nolock(handle);
		osal_mutex_unlock(&client->lock);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_WAIT_SHARE_ID:
    {
		struct ion_handle *handle;
		struct ion_share_handle * share_hd;
		
        MEMLOG(TRACE, "%s <%s:%d> ION_IOC_WAIT_SHARE_ID = 0x%x(%d), timeout=%ld ms.\n", \
			TAG, __FUNCTION__, __LINE__, cmd, user_pid, data.share_info.timeout);
		osal_mutex_lock(&client->lock);
		handle = ion_handle_get_by_id_nolock(client, (int)data.share_info.handle);
		if (IS_ERR(handle)) {
			osal_mutex_unlock(&client->lock);
			(void)pr_warn("%s:%d find ion handle failed [%ld].",
					__FUNCTION__, __LINE__, PTR_ERR(handle));
			ret = (int32_t)PTR_ERR(handle);
			break;
			//return PTR_ERR(handle);
		}
		if ((handle->share_id == 0) || (handle->sh_hd == NULL)) {
			(void)ion_handle_put_nolock(handle);
			osal_mutex_unlock(&client->lock);
			(void)pr_err("%s:%d invalid handle with share id %d and ptr %p.",
					__FUNCTION__, __LINE__, handle->share_id, handle->sh_hd);
			ret = -EINVAL;
			break;
			//return -EINVAL;
		}
		ion_share_handle_get(handle->sh_hd);
		share_hd = handle->sh_hd;
		osal_mutex_unlock(&client->lock);


		if (data.share_info.timeout > 0) {
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			ret = (int32_t) osal_wait_event_timeout(share_hd->client_cnt_wait_q,
				share_hd->client_cnt <= data.share_info.target_client_cnt,
				(int64_t)data.share_info.timeout);
			MEMLOG(TRACE, "%s <%s:%d> WAIT EVENT TIMEOUT, COND(a<=b): share_hd->client_cnt=%d, data.share_info.target_client_cnt=%d, ret=%d.\n", 
			        TAG, __FUNCTION__, __LINE__, share_hd->client_cnt, data.share_info.target_client_cnt, ret);
			if (ret > 0) {
				ret = 0;
			} else if (ret == -1) {
				//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
				pr_debug("%s:%d failed\n", __FUNCTION__, __LINE__);
			} else {
				ret = -ETIME;
			}
		} else if (data.share_info.timeout < 0) {
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			do {
				ret = (int32_t) osal_wait_event_interruptible(share_hd->client_cnt_wait_q,
					share_hd->client_cnt <= data.share_info.target_client_cnt);
				if (ret == 0) {
					break;
				}
				if (share_hd->client_cnt <= data.share_info.target_client_cnt) {
					ret = 0;
					break;
				}
			} while(1);
		} else {
			//do nothing
			;
		}
		data.share_info.cur_client_cnt = share_hd->client_cnt;

		(void)ion_share_handle_put(share_hd);
		(void)ion_handle_put(handle);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_SHARE_POOL_REGISTER:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_SHARE_POOL_REGISTER = 0x%x(%d).\n", TAG, __FUNCTION__, __LINE__, cmd, user_pid);
		ret = ion_share_pool_register_buf(client, &data.share_hd_fd);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_SHARE_POOL_UNREGISTER:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_SHARE_POOL_UNREGISTER = 0x%x(%d).\n", TAG, __FUNCTION__, __LINE__, cmd, user_pid);
		ret = ion_share_pool_unregister_buf(client, &data.share_hd_fd);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_SHARE_POOL_GET_REF_CNT:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_SHARE_POOL_GET_REF_CNT = 0x%x(%d).\n", TAG, __FUNCTION__, __LINE__, cmd, user_pid);
		ret = ion_share_pool_get_ref_cnt(
			client, data.share_hd_fd.sh_handle, &data.share_hd_fd.import_cnt);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_SHARE_POOL_MONITOR_REF_CNT:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_SHARE_POOL_MONITOR_REF_CNT = 0x%x(%d).\n", TAG, __FUNCTION__, __LINE__, cmd, user_pid);
		//wait for import count of share fd changing
		ret = ion_share_pool_monitor_ref_cnt(client, &data.share_hd_fd);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_SHARE_POOL_WAKE_UP_MONITOR:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_SHARE_POOL_WAKE_UP_MONITOR = 0x%x(%d).\n", TAG, __FUNCTION__, __LINE__, cmd, user_pid);
		if (data.share_hd_fd.sh_handle == -1) {
			//when monitor thread destroy in userspace
			ret = ion_share_pool_wake_up_monitor(client);
		} else {
			//wake up the next pid import count updata for the same buffer
			ret = ion_share_pool_wake_up_ref_cnt(client, &data.share_hd_fd);
		}
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_GET_BUFFER_PROCESS_INFO:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_GET_BUFFER_PROCESS_INFO = 0x%x.\n", TAG, __FUNCTION__, __LINE__, cmd);
		ret = ion_get_buffer_process_info(dev, &data.process_info);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_SHARE_AND_PHY:
	{
		struct ion_handle *handle;

		handle = ion_handle_get_by_id(client, (int)data.share_phy_data.handle);
		if (IS_ERR(handle)) {
			(void)pr_err("%s: find ion handle failed [%ld].",
					__FUNCTION__, PTR_ERR(handle));
			ret = (int32_t)PTR_ERR(handle);
			break;
			//return PTR_ERR(handle);
		}
#ifdef __QNX__
		uint32_t permission_flags = 0U;
		struct ion_buffer *buffer = handle->buffer;
		shm_handle_t shm_handle = 0U;
		struct _client_info client_info;
		uid_t hb_uid;
		gid_t hb_gid;

		if (ConnectClientInfo(ctp->info.scoid, &client_info, 0) == -1) {
			MEMLOG(ERR, "%s <%s:%d> Fail to connect client info.\n", TAG, __FUNCTION__, __LINE__);
			ret = -EFAULT;;
			break;
		}
		hb_uid = client_info.cred.ruid;
		hb_gid = client_info.cred.rgid;

		ret = ion_shm_create_handle(buffer, ctp->info.pid, hb_uid, hb_gid, &shm_handle, &permission_flags);
		if (ret != 0) {
			ret = errno;
			MEMLOG(ERR, "%s <%s:%d> Fail to do shm_create_handle(%s).\n",
				TAG, __func__, __LINE__, strerror(ret));
			(void)ion_handle_put(handle);
			break;
		}

		data.share_phy_data.reserved = permission_flags;
		data.share_phy_data.shm_handle = shm_handle;
		data.share_phy_data.hb_pid = getpid();

		MEMLOG(TRACE, "ION_IOC_SHARE_AND_PHY, permission_flags:0x%x, shm_handle:0x%lx, pid:%d\n",
				permission_flags, shm_handle, data.share_phy_data.hb_pid);
#endif
		(void)ion_handle_put(handle);

		ret = ion_phys(client, (int)data.share_phy_data.handle,
					&data.share_phy_data.paddr, &data.share_phy_data.len);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_INC_CONSUME_CNT:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_INC_CONSUME_CNT = 0x%x(%d).\n", TAG, __FUNCTION__, __LINE__, cmd, user_pid);
		ret = ion_share_handle_import_consume_cnt(client, &data.share_hd);
		if (ret != 0) {
			(void)pr_err("%s:%d import consume cnt failed [%d].",
					__FUNCTION__, __LINE__, ret);
		}
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_DEC_CONSUME_CNT:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_DEC_CONSUME_CNT = 0x%x(%d).\n", TAG, __FUNCTION__, __LINE__, cmd, user_pid);
		ret = ion_share_handle_free_consume_cnt(client, &data.share_hd);
		if (ret != 0) {
			(void)pr_err("%s:%d free consume cnt failed [%d].",
					__FUNCTION__, __LINE__, ret);
		}
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_GET_CONSUME_INFO:
	{
		struct ion_handle *handle;
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_GET_CONSUME_INFO = 0x%x.\n", TAG, __FUNCTION__, __LINE__, cmd);
		osal_mutex_lock(&client->lock);
		handle = ion_handle_get_by_id_nolock(client, (int)data.consume_info.handle);
		if (IS_ERR(handle)) {
			osal_mutex_unlock(&client->lock);
			(void)pr_err("%s:%d find ion handle failed [%ld].",
					__FUNCTION__, __LINE__, PTR_ERR(handle));
			ret = (int32_t)PTR_ERR(handle);
			break;
			//return PTR_ERR(handle);
		}

		if ((handle->share_id != 0) && (handle->sh_hd != NULL)) {
			data.consume_info.cur_consume_cnt = ion_share_handle_get_consume_info(handle->sh_hd);
		} else {
			(void)pr_err("%s:%d invalid handle with share id %d and ptr %p.",
					__FUNCTION__, __LINE__, handle->share_id, handle->sh_hd);
			ret = -EINVAL;
		}
		(void)ion_handle_put_nolock(handle);
		osal_mutex_unlock(&client->lock);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_WAIT_CONSUME_STATUS:
    {
		struct ion_handle *handle;
		struct ion_share_handle * share_hd;

        MEMLOG(TRACE, "%s <%s:%d> ION_IOC_WAIT_CONSUME_STATUS = 0x%x(%d).\n", TAG, __FUNCTION__, __LINE__, cmd, user_pid);
		osal_mutex_lock(&client->lock);
		handle = ion_handle_get_by_id_nolock(client, (int)data.consume_info.handle);
		if (IS_ERR(handle)) {
			osal_mutex_unlock(&client->lock);
			(void)pr_warn("%s:%d find ion handle failed [%ld].",
					__FUNCTION__, __LINE__, PTR_ERR(handle));
			ret = (int32_t)PTR_ERR(handle);
			break;
			//return PTR_ERR(handle);
		}
		if ((handle->share_id == 0) || (handle->sh_hd == NULL)) {
			(void)ion_handle_put_nolock(handle);
			osal_mutex_unlock(&client->lock);
			(void)pr_err("%s:%d invalid handle with share id %d and ptr %p.",
					__FUNCTION__, __LINE__, handle->share_id, handle->sh_hd);
			ret = -EINVAL;
			break;
		}
		ion_share_handle_get(handle->sh_hd);
		share_hd = handle->sh_hd;
		(void)ion_handle_put_nolock(handle);
		osal_mutex_unlock(&client->lock);

		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_WAIT_CONSUME_STATUS: handle_ref=%d, share_hd->consume_cnt=%d, data.consume_info.target_consume_cnt=%d, timeout=%ld.\n", 
			        TAG, __FUNCTION__, __LINE__, kref_read(&handle->ref), share_hd->consume_cnt, data.consume_info.target_consume_cnt, data.consume_info.timeout);

		if (data.consume_info.timeout > 0) {
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			ret = (int32_t) osal_wait_event_timeout(share_hd->consume_cnt_wait_q,
				share_hd->consume_cnt <= data.consume_info.target_consume_cnt,
				(int64_t)data.consume_info.timeout);
			MEMLOG(TRACE, "%s <%s:%d> WAIT EVENT TIMEOUT, COND(a<=b): handle_ref=%d, share_hd->consume_cnt=%d, data.consume_info.target_consume_cnt=%d, ret=%d.\n", 
			        TAG, __FUNCTION__, __LINE__, kref_read(&handle->ref), share_hd->consume_cnt, data.consume_info.target_consume_cnt, ret);
			if (ret > 0) {
				ret = 0;
			} else if (ret == -1) {
				//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
				pr_debug("%s:%d failed\n", __FUNCTION__, __LINE__);
			} else {
				ret = -ETIME;
			} 
		} else if (data.consume_info.timeout < 0) {
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			do {
				ret = (int32_t) osal_wait_event_interruptible(share_hd->consume_cnt_wait_q,
					share_hd->consume_cnt <= data.consume_info.target_consume_cnt);
				MEMLOG(TRACE, "%s <%s:%d> WAIT EVENT, COND(a<=b): handle_ref=%d, share_hd->consume_cnt=%d, data.consume_info.target_consume_cnt=%d, ret=%d.\n", 
						TAG, __FUNCTION__, __LINE__, kref_read(&handle->ref), share_hd->consume_cnt, data.consume_info.target_consume_cnt, ret);
				if (ret == 0) {
					break;
				}
				if (share_hd->consume_cnt <= data.consume_info.target_consume_cnt) {
					ret = 0;
					break;
				}
			} while(1);
		} else {
			//do nothing
			;
		}
		data.consume_info.cur_consume_cnt = share_hd->consume_cnt;

		(void)ion_share_handle_put(share_hd);
		//(void)ion_handle_put(handle);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_GET_VERSION_INFO:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_GET_VERSION_INFO = 0x%x.\n", TAG, __FUNCTION__, __LINE__, cmd);
		data.version_info.major = USER_API_VERSION_MAJOR;
		data.version_info.minor = USER_API_VERSION_MINOR;
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_REGISTER_GRAPH_BUF_GROUP:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_REGISTER_GRAPH_BUF_GROUP = 0x%x (%d).\n", TAG, __FUNCTION__, __LINE__, cmd, client->hb_pid);
		ret = ion_buf_group_register(client, &data.register_group_data);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_UNREGISTER_GRAPH_BUF_GROUP:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_UNREGISTER_GRAPH_BUF_GROUP = 0x%x (%d).\n", TAG, __FUNCTION__, __LINE__, cmd, client->hb_pid);
		ret = ion_buf_group_unregister(client, &data.register_group_data);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_IMPORT_GRAPH_BUF_GROUP:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_IMPORT_GRAPH_BUF_GROUP = 0x%x (%d).\n", TAG, __FUNCTION__, __LINE__, cmd, client->hb_pid);
		ret = ion_buf_group_import(client, &data.import_group_data);
		break;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case ION_IOC_FREE_GRAPH_BUF_GROUP:
	{
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_FREE_GRAPH_BUF_GROUP = 0x%x (%d).\n", TAG, __FUNCTION__, __LINE__, cmd, client->hb_pid);
		ret = ion_buf_group_release(client, &data.import_group_data,
					    ION_MAX_BUFFER_NUM * ION_MAX_SUB_BUFFER_NUM);
		break;
	}
	case ION_IOC_IMPROT_DMA_BUF_SHARE_ID:
	{
		struct ion_handle *handle;
		struct ion_buffer *buffer;
		
		MEMLOG(TRACE, "%s <%s:%d> ION_IOC_IMPROT_DMA_BUF_SHARE_ID = 0x%x(%d). share_id:%d\n", 
		        TAG, __FUNCTION__, __LINE__, cmd, user_pid, data.import_share_id_data.sh_handle);
		handle = ion_import_dma_buf_with_shareid(client, data.import_share_id_data.sh_handle);
		if (IS_ERR(handle)) {
			ret = (int32_t)PTR_ERR(handle);
			break;
			//return PTR_ERR(handle);
		}
		buffer = handle->buffer;
		data.import_share_id_data.handle = handle->id;
		data.import_share_id_data.paddr = buffer->priv_phys;
		data.import_share_id_data.len = buffer->size;
		data.import_share_id_data.share_fd = buffer->hb_fd;
		data.import_share_id_data.flags = buffer->flags;
		break;
	}
	case ION_IOC_PERMISSION_SET:
	{
		//check pid, only the buffer only can change the permission flags
		ret = ion_permission_flags_set(client, ctp->info.pid, data.permission_data.share_id,
				data.permission_data.owner_flags, data.permission_data.group_flags, data.permission_data.other_flags);
		break;
	}
	case ION_IOC_PERMISSION_GET:
	{
		uid_t hb_uid;
		gid_t hb_gid;
#ifdef __QNX__
		struct _client_info client_info;

		if (ConnectClientInfo(ctp->info.scoid, &client_info, 0) == -1) {
			MEMLOG(ERR, "%s <%s:%d> Fail to connect client info.\n", TAG, __FUNCTION__, __LINE__);
			ret = -EFAULT;;
			break;
		}
		hb_uid = client_info.cred.ruid;
		hb_gid = client_info.cred.rgid;
#else

#endif
		//check pid, only the buffer only can change the permission flags
		ret = ion_permission_flags_get(client, &data.permission_data, ctp->info.pid, hb_uid, hb_gid);
		if (ret != 0) {
			pr_err("get permission falied\n");
		}
		break;
	}
	case ION_IOC_GID_SET:
	{
		ret = ion_buf_gid_set(client, &data.gid_data, ctp->info.pid);
		if (ret != 0) {
			pr_err("set gid falied\n");
		}
		break;
	}
	case ION_IOC_HEAP_INFO_GET :
	{
		ret = ion_get_all_heap_size(data.heap_info_data.heap_size, data.heap_info_data.num);
		if (ret != 0) {
			(void)pr_err("%s:%d fail to get heap info [%d].",
					__func__, __LINE__, ret);
		}
		break;
	}
	case ION_IOC_SCATTER_ALLOC :
	{
		struct ion_handle *handle;

		handle = ion_scatter_alloc(client, &data.scatter_alloca_data);
		if (IS_ERR(handle)) {
			ret = (int32_t)PTR_ERR(handle);
			(void)pr_err("%s:%d fail to do ion_scatter_alloc [%d].",
					__func__, __LINE__, ret);
			break;
		}

		data.scatter_alloca_data.handle = handle->id;
		data.scatter_alloca_data.sh_handle = handle->share_id;
#ifdef __linux__
		cleanup_handle = handle;
#endif
		break;
	}
	default:
	{
		ret = -ENOTTY;

		//return -ENOTTY;
	}
	}

RESMSG_OUT:
	if (dir & _IOC_READ) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		// coverity[overrun:SUPPRESS]
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_04
		//coverity[cert_arr38_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_arr38_01
		memcpy(_DEVCTL_DATA(msg->i), (void *)&data, _IOC_SIZE((uint64_t)cmd));
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	d_size = IOCPARM_LEN(msg->i.dcmd);
	memset(&msg->o, 0, sizeof(msg->o));
	msg->o.ret_val = ret;
	msg->o.nbytes = d_size;

	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	return(_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + d_size));
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void hb_mem_print_cmd(void)
{
	MEMLOG(TRACE, "%s ION_IOC_ALLOC = 0x%x.\n", TAG, ION_IOC_ALLOC);
	MEMLOG(TRACE, "%s ION_IOC_FREE = 0x%x.\n", TAG, ION_IOC_FREE);
	MEMLOG(TRACE, "%s ION_IOC_MAP = 0x%x.\n", TAG, ION_IOC_MAP);
	MEMLOG(TRACE, "%s ION_IOC_SHARE = 0x%x.\n", TAG, ION_IOC_SHARE);
	MEMLOG(TRACE, "%s ION_IOC_IMPORT = 0x%x.\n", TAG, ION_IOC_IMPORT);
	MEMLOG(TRACE, "%s ION_IOC_CUSTOM = 0x%x.\n", TAG, ION_IOC_CUSTOM);
	MEMLOG(TRACE, "%s ION_IOC_SYNC = 0x%x.\n", TAG, ION_IOC_SYNC);
	MEMLOG(TRACE, "%s ION_IOC_HEAP_QUERY = 0x%x.\n", TAG, ION_IOC_HEAP_QUERY);
	MEMLOG(TRACE, "%s ION_IOC_IMPORT_SHARE_ID = 0x%x.\n", TAG, ION_IOC_IMPORT_SHARE_ID);

	MEMLOG(TRACE, "%s ION_IOC_IMPORT_SHARE_ID = 0x%x.\n", TAG, ION_IOC_IMPORT_SHARE_ID);
	MEMLOG(TRACE, "%s ION_IOC_GET_SHARE_INFO = 0x%x.\n", TAG, ION_IOC_GET_SHARE_INFO);
	MEMLOG(TRACE, "%s ION_IOC_WAIT_SHARE_ID = 0x%x.\n", TAG, ION_IOC_WAIT_SHARE_ID);
	MEMLOG(TRACE, "%s ION_IOC_SHARE_POOL_REGISTER = 0x%x.\n", TAG, ION_IOC_SHARE_POOL_REGISTER);
	MEMLOG(TRACE, "%s ION_IOC_SHARE_POOL_UNREGISTER = 0x%x.\n", TAG, ION_IOC_SHARE_POOL_UNREGISTER);
	MEMLOG(TRACE, "%s ION_IOC_SHARE_POOL_GET_REF_CNT = 0x%x.\n", TAG, ION_IOC_SHARE_POOL_GET_REF_CNT);
	MEMLOG(TRACE, "%s ION_IOC_SHARE_POOL_MONITOR_REF_CNT = 0x%x.\n", TAG, ION_IOC_SHARE_POOL_MONITOR_REF_CNT);
}

static size_t ion_debug_heap_total(struct ion_client *client,
				   unsigned int id)
{
	size_t size = 0;
	struct rb_node *n;

	osal_mutex_lock(&client->lock);
	for (n = rb_first(&client->handles); n != NULL; n = rb_next(n)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct ion_handle *handle = rb_entry(n,
						     struct ion_handle,
						     hb_node);
		struct ion_buffer *buffer = handle->buffer;
		if (buffer->priv_buffer != NULL) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			buffer = (struct ion_buffer *)handle->buffer->priv_buffer;
			if (handle->buffer->heap->id == id)
				size += (handle->buffer->size - buffer->size);
		}
		if (buffer->heap->id == id)
			size += buffer->size;
	}
	osal_mutex_unlock(&client->lock);
	return size;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int ion_heap_show(struct ion_heap *heap, struct seq_file *s,
				      void *unused)
{
	struct ion_device *dev = heap->dev;
	struct rb_node *n;
	size_t total_size = 0;
	size_t heap_total_size = 0;
	size_t total_orphaned_size = 0;
	uint32_t moduletype = 0;
	uint32_t datatype = 0;
	char iontype[32];
	char *ptrtype;

	//heap_total_size = hobot_get_heap_size(heap->id);
	seq_puts(s, "-------------------------------------------------------------------------\n");
	seq_printf(s, "the heap id is %d\n", heap->id);
	seq_puts(s, "-------------------------------------------------------------------------\n");
	heap_total_size = heap->total_size;
	seq_puts(s, "-------------------------------------------------------------------------\n");
	seq_printf(s, "%16s %16s %16zu\n", heap->name, "heap total size", heap_total_size);
	seq_puts(s, "-------------------------------------------------------------------------\n");

	seq_printf(s, "%16s %16s %16s %16s\n", "heap name", "client", "pid", "size");
	seq_puts(s, "-------------------------------------------------------------------------\n");

	down_read(&dev->lock);
	for (n = rb_first(&dev->clients); n != NULL; n = rb_next(n)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct ion_client *client = rb_entry(n, struct ion_client,
						     hb_node);
		size_t size = ion_debug_heap_total(client, heap->id);

		if (size == 0UL)
			continue;
#if 0
		if (client->task != NULL) {
			char task_comm[TASK_COMM_LEN];

			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			(void)get_task_comm(task_comm, client->task);
			seq_printf(s, "%16s %16s %16u %16zu\n", heap->name, task_comm,
				   client->hb_pid, size);
		} else {
			seq_printf(s, "%16s %16s %16u %16zu\n", heap->name, client->name,
				   client->hb_pid, size);
		}
#else
		seq_printf(s, "%16s %16s %16u %16zuMB\n", heap->name, client->name,
				   client->hb_pid, size>>20);
#endif
	}
	up_read(&dev->lock);

	seq_puts(s, "-------------------------------------------------------------------------\n");
	seq_puts(s, "allocations (info is from last known client):\n");
	osal_mutex_lock(&dev->buffer_lock);
	for (n = rb_first(&dev->buffers); n != NULL; n = rb_next(n)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct ion_buffer *buffer = rb_entry(n, struct ion_buffer,
							hb_node);
		//the second scatterlist buffer, NULL is no matter
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		struct ion_buffer *priv_buffer = (struct ion_buffer *)buffer->priv_buffer;
		size_t size = buffer->size;
		if (priv_buffer != NULL) {
			size -= priv_buffer->size;	//the fisrt buffer should sub the second buffer size
		}

		if (buffer->heap->id != heap->id)
			continue;
		total_size += size;

		moduletype = (uint32_t)(buffer->private_flags >> 12);
		datatype = (uint32_t)(buffer->private_flags & 0xfffU);
		if (moduletype == 0U) {
			uint32_t datatype_num = (uint32_t)(sizeof(_vio_data_type)/sizeof(_vio_data_type[1]));
			if (datatype >= datatype_num ) datatype = datatype_num - 1U;
			ptrtype = _vio_data_type[datatype];
		} else if (moduletype == ION_MODULE_TYPE_BPU) {
			ptrtype = "bpu";
		} else if (moduletype == ION_MODULE_TYPE_VPU) {
			uint32_t vpuid = datatype >> 6U;
			uint32_t vputype = datatype & 0x3fU;
			(void)snprintf(iontype, sizeof(iontype), "vpuchn%d_%d", vpuid, vputype);
			ptrtype = iontype;
		} else if (moduletype == ION_MODULE_TYPE_JPU) {
			uint32_t jpuid = datatype >> 6U;
			uint32_t jputype = datatype & 0x3fU;
			(void)snprintf(iontype, sizeof(iontype), "jpuchn%d_%d", jpuid, jputype);
			ptrtype = iontype;
		} else {
			ptrtype = "other";
		}

		if (buffer->handle_count == 0) {
			seq_printf(s, "%16s %16u %16s %16zu %d orphaned\n",
				buffer->task_comm, buffer->hb_pid,
				ptrtype,
				size, buffer->kmap_cnt);
				/* atomic_read(&buffer->ref.refcount)); */
			total_orphaned_size += size;
		} else {
			seq_printf(s, "%16s %16u %16s %16zu %d\n",
				buffer->task_comm, buffer->hb_pid,
				ptrtype,
				size, buffer->kmap_cnt);
		}
	}

	osal_mutex_unlock(&dev->buffer_lock);
	seq_puts(s, "-------------------------------------------------------------------------\n");
	seq_printf(s, "%16s %16zu\n", "total orphaned",
		   total_orphaned_size);
	seq_printf(s, "%16s %16zu\n", "total ", total_size);
	if (heap->flags & ION_HEAP_FLAG_DEFER_FREE)
		seq_printf(s, "%16s %16zu\n", "deferred free",
				heap->free_list_size);
	seq_puts(s, "-------------------------------------------------------------------------\n");

	if (heap->debug_show != NULL)
		(void)heap->debug_show(heap, s, unused);

	return 0;
}

static int ion_debug_heap_show(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct ion_heap *heap = (struct ion_heap *)s->private;

	return ion_heap_show(heap, s, unused);
}

static int ion_debug_heap_open(struct inode *hb_inode, struct file *hb_file)
{
	return single_open(hb_file, ion_debug_heap_show, hb_inode->i_private);
}

static ssize_t ion_debug_config_write(struct file *filp, const char __user *buf, size_t len, loff_t *off)
{
	char value[32];

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	(void)memcpy(value, buf, len);

	(void)pr_info("%16s\n", value);

	return (ssize_t)len;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations debug_heap_fops = {
	.open = ion_debug_heap_open,
	.write = ion_debug_config_write,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

static int ion_debug_all_heap_show(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct ion_device *dev = (struct ion_device *)s->private;
	struct ion_heap *heap;
	int ret = 0;

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	osal_list_for_each_entry(heap, &dev->heaps, hb_node) {
		ret = ion_heap_show(heap, s, unused);
	}

	return 0;
}

static int ion_debug_all_heap_open(struct inode *hb_inode, struct file *hb_file)
{
	return single_open(hb_file, ion_debug_all_heap_show, hb_inode->i_private);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations debug_all_heap_fops = {
	.open = ion_debug_all_heap_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

#ifdef DEBUG_HEAP_SHRINKER
static int debug_shrink_set(void *data, u64 val)
{
	struct ion_heap *heap = data;
	struct shrink_control sc;
	int objs;

	sc.gfp_mask = GFP_HIGHUSER;
	sc.nr_to_scan = val;

	if (!val) {
		objs = heap->hb_shrinker.count_objects(&heap->hb_shrinker, &sc);
		sc.nr_to_scan = objs;
	}

	heap->hb_shrinker.scan_objects(&heap->hb_shrinker, &sc);
	return 0;
}

static int debug_shrink_get(void *data, u64 *val)
{
	struct ion_heap *heap = data;
	struct shrink_control sc;
	int objs;

	sc.gfp_mask = GFP_HIGHUSER;
	sc.nr_to_scan = 0;

	objs = heap->hb_shrinker.count_objects(&heap->hb_shrinker, &sc);
	*val = objs;
	return 0;
}

DEFINE_SIMPLE_ATTRIBUTE(debug_shrink_fops, debug_shrink_get,
			debug_shrink_set, "%llu\n");
#endif

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void ion_device_add_heap(struct ion_device *dev, struct ion_heap *heap)
{
	struct dentry *debug_file;

	if ((heap->ops->allocate == NULL) || (heap->ops->free == NULL) || (heap->ops->map_dma == NULL) ||
	    (heap->ops->unmap_dma == NULL))
		(void)pr_err("%s: can not add heap with invalid ops struct.\n",
		       __FUNCTION__);

	osal_spin_init(&heap->free_lock);
	heap->free_list_size = 0;

	//if (heap->flags & ION_HEAP_FLAG_DEFER_FREE)
	//	(void)ion_heap_init_deferred_free(heap);

	if (((heap->flags & ION_HEAP_FLAG_DEFER_FREE) != 0UL) || (heap->ops->shrink != NULL))
		ion_heap_init_shrinker(heap);

	heap->dev = dev;
	down_write(&dev->lock);
	heap->id = (uint32_t)heap->type;
	/*
	 * use negative heap->id to reverse the priority -- when traversing
	 * the list later attempt higher id numbers first
	 */
	osal_list_head_init(&heap->hb_node);
	osal_list_add(&heap->hb_node, &dev->heaps);

	debug_file = debugfs_create_file(heap->raw_name, 0664,
					dev->heaps_debug_root, heap,
					&debug_heap_fops);

	if (debug_file == NULL) {
		//char buf[256], *hb_path;

		//hb_path = dentry_path(dev->heaps_debug_root, buf, 256);
		(void)pr_err("Failed to create heap debugfs at %s\n",
			heap->raw_name);
	}

#ifdef DEBUG_HEAP_SHRINKER
	if (heap->shrinker.count_objects && heap->shrinker.scan_objects) {
		char debug_name[64];

		snprintf(debug_name, 64, "%s_shrink", heap->raw_name);
		debug_file = debugfs_create_file(
			debug_name, 0644, dev->debug_root, heap,
			&debug_shrink_fops);
		if (!debug_file) {
			//char buf[256], *hb_path;

			//hb_path = dentry_path(dev->debug_root, buf, 256);
			pr_err("Failed to create heap shrinker debugfs at %s/%s\n",
				hb_path, debug_name);
		}
	}
#endif
	up_write(&dev->lock);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01

void ion_device_del_heap(struct ion_device *dev, struct ion_heap *heap)
{
/* 	struct dentry *debug_file;

	debug_file = debugfs_lookup(heap->name, dev->heaps_debug_root);
	if (debug_file != NULL) {
		debugfs_remove(debug_file);
	}
*/
	osal_list_del(&heap->hb_node);
}

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
static int _ion_buf_show(struct ion_device *dev, struct seq_file *s, int32_t share_id)
{
	struct rb_node *hb_node;
	struct rb_node *n;

	down_write(&dev->lock);
	for (hb_node = rb_first(&dev->clients); hb_node != NULL; hb_node = rb_next(hb_node)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		struct ion_client *client = rb_entry(hb_node, struct ion_client, hb_node);
		osal_mutex_lock(&client->lock);
		for (n = rb_first(&client->handles); n != NULL; n = rb_next(n)) {
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			struct ion_handle *handle = rb_entry(n, struct ion_handle, hb_node);
			if (handle->share_id == share_id) {
				seq_printf(s, "%20.20s, %20.20s, %5d, %8d\n",
					client->name, client->display_name, client->hb_pid, share_id);
				break;
			}
		}
		osal_mutex_unlock(&client->lock);
		}
	seq_printf(s, "\n");
	up_write(&dev->lock);

	return 0;
}

static int ion_buf_show(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct ion_device *dev = (struct ion_device *)s->private;
	struct rb_node *hb_node;
	struct ion_share_handle * share_hd;
	int32_t *share_id;
	int32_t total_num = 0, i = 0;

	osal_mutex_lock(&dev->share_lock);
	for (hb_node = rb_first(&dev->share_buffers); hb_node != NULL; hb_node = rb_next(hb_node)) {
		total_num++;
	}
	osal_mutex_unlock(&dev->share_lock);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	share_id = (int32_t *)osal_kzalloc(sizeof(int32_t) * (size_t)total_num, 0);
	if (share_id == NULL) {
		return -ENOMEM;
	}

	osal_mutex_lock(&dev->share_lock);
	for (hb_node = rb_first(&dev->share_buffers); hb_node != NULL; hb_node = rb_next(hb_node)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		share_hd = rb_entry(hb_node, struct ion_share_handle, hb_node);
		share_id[i++] = share_hd->id;
		if (i >= total_num) {
			break;
		}
	}
	total_num = i;
	osal_mutex_unlock(&dev->share_lock);

	seq_printf(s, "%20.20s, %20.20s, %5s, %8s\n",
		"process name", "display name", "pid", "share_id");

	for (i = 0; i < total_num; i++) {
		(void)_ion_buf_show(dev, s, share_id[i]);
	}

	osal_kfree(share_id);

	return 0;
}

static int ion_buf_open(struct inode *hb_inode, struct file *hb_file)
{
	return single_open(hb_file, ion_buf_show, hb_inode->i_private);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations ion_buf_fops = {
	.open = ion_buf_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};

#define HOBOT_ION_MAX_ULIMIT_FD		20000UL

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int debug_ion_ulimit_set(void *data, u64 val)
{
	struct rlimit old, new;
	pid_t hb_pid = getpid();

	if ((val > 0UL) && (val <= HOBOT_ION_MAX_ULIMIT_FD)) {
		prlimit(hb_pid, RLIMIT_NOFILE, NULL, &old);
		pr_info("(%d) old ulimit -n:%ld\n", hb_pid, old.rlim_cur);
		new.rlim_cur = new.rlim_max = val;
		prlimit(hb_pid, RLIMIT_NOFILE, &new, NULL);
		prlimit(hb_pid, RLIMIT_NOFILE, NULL, &old);
		pr_info("(%d) new ulimit -n:%ld\n", hb_pid, old.rlim_cur);
	} else {
		//invalid paramters
		osal_pr_err("invalid input val:%ld, should between 1 and 20000\n", val);
		return -EINVAL;
	}

	return 0;
}

static int debug_ion_ulimit_get(void *data, u64 *val)
{
	struct rlimit old;
	pid_t hb_pid = getpid();

	prlimit(hb_pid, RLIMIT_NOFILE, NULL, &old);
	pr_info("(%d) current ulimit -n:%ld\n", hb_pid, old.rlim_cur);

	return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
DEFINE_SIMPLE_ATTRIBUTE(debug_ion_ulimit_fops, debug_ion_ulimit_get,
			debug_ion_ulimit_set, "%llu\n");

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
struct ion_device *ion_device_create(long (*custom_ioctl)
				     (struct ion_client *client,
				      unsigned int cmd,
				      unsigned long arg))
{
	struct ion_device *idev;
	int ret;
	struct dentry *debug_file;

	MEMLOG(TRACE, "%s <%s:%d> [+]\n", TAG, __FUNCTION__, __LINE__);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	idev = (struct ion_device *)osal_kzalloc(sizeof(*idev), 0);
	if (idev == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		return (struct ion_device *)ERR_PTR(-ENOMEM);
	}

	idev->debug_root = debugfs_create_dir("ion", NULL);
	if (idev->debug_root == NULL) {
		(void)pr_err("ion: failed to create debugfs root directory.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto debugfs_done;
	}
	idev->heaps_debug_root = debugfs_create_dir("heaps", idev->debug_root);
	if (idev->heaps_debug_root == NULL) {
		(void)pr_err("ion: failed to create debugfs heaps directory.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto debugfs_done;
	}
	idev->clients_debug_root = debugfs_create_dir("clients",
						idev->debug_root);
	if (idev->clients_debug_root == NULL)
		(void)pr_err("ion: failed to create debugfs clients directory.\n");

	debug_file = debugfs_create_file("all_heap_info", 0664,
					idev->heaps_debug_root, idev,
					&debug_all_heap_fops);
	if (debug_file == NULL) {
		//char buf[256], *hb_path;

		//hb_path = dentry_path(idev->heaps_debug_root, buf, 256);
		(void)pr_err("Failed to create heap debugfs at all_heap_info\n");
	}

	idev->ion_buf_debug_file = debugfs_create_file("ion_buf",
						0644, idev->debug_root, idev, &ion_buf_fops);

	idev->ion_ulimit_debug_file = debugfs_create_file("ion_ulimit",
						0664, idev->debug_root, idev, &debug_ion_ulimit_fops);

debugfs_done:

	ret = cache_init(0, &idev->cinfo, NULL);
	if (ret != 0) {
		osal_kfree(idev);
		MEMLOG(ERR, "%s <%s:%d> Fail to do cache_init(%s).\n", TAG, __FUNCTION__, __LINE__, strerror(errno));
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		return ERR_PTR(-EFAULT);
	}
	MEMLOG(TRACE, "%s <%s:%d> Cache cache_line_size=%u, cache_flush_rate=%d, "
		"cache_invalidate_rate=%u, fd=%d, flags=0x%x\n",
		TAG, __FUNCTION__, __LINE__, idev->cinfo.cache_line_size,
		idev->cinfo.cache_flush_rate, idev->cinfo.cache_invalidate_rate,
		idev->cinfo.fd, idev->cinfo.flags);

	idev->custom_ioctl = custom_ioctl;
	idev->buffers = RB_ROOT;
	osal_mutex_init(&idev->buffer_lock);
	osal_sema_init(&idev->lock, 1);
	osal_list_head_init(&idev->heaps);
	idev->clients = RB_ROOT;
	idev->share_buffers = RB_ROOT;
	idev->share_pool_buffers = RB_ROOT;
	idev->share_groups = RB_ROOT;
	idr_init(&idev->shd_idr);
	idr_init(&idev->group_idr);
	idr_init(&idev->buffer_idr);
	osal_mutex_init(&idev->share_lock);
	osal_mutex_init(&idev->share_group_lock);
	osal_mutex_init(&idev->share_label_lock);
	osal_mutex_init(&idev->share_label_insert_lock);
	osal_list_head_init(&idev->share_labels);

	MEMLOG(TRACE, "%s <%s:%d> [-]\n", TAG, __FUNCTION__, __LINE__);
	return idev;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01

void ion_device_destroy(struct ion_device *dev)
{
	MEMLOG(TRACE, "%s <%s:%d> [+]\n", TAG, __FUNCTION__, __LINE__);

	hobot_ion_cleanup_label_list(dev);
	idr_destroy(&dev->shd_idr);
	idr_destroy(&dev->group_idr);
	idr_destroy(&dev->buffer_idr);
	//misc_deregister(&dev->dev);
	debugfs_remove(dev->ion_buf_debug_file);
	debugfs_remove_recursive(dev->debug_root);
	/* XXX need to free the heaps and clients ? */
	cache_fini(&dev->cinfo);
	osal_kfree(dev);
	MEMLOG(TRACE, "%s <%s:%d> [-]\n", TAG, __FUNCTION__, __LINE__);
}
#if 0
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct sysfs sysfs_ion, sysfs_clients, sysfs_heaps;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
SYSFS_DIR_START(ion)
SYSFS_DIR_ADD_FILE(ion_buf, ion_buf_show, NULL),
SYSFS_DIR_END();

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
SYSFS_DIR_START(clients)
SYSFS_DIR_ADD_FILE(client_all, ion_debug_client_show, NULL),
SYSFS_DIR_ADD_FILE(client_list, ion_debug_client_list_show, NULL),
SYSFS_DIR_END();

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
SYSFS_DIR_START(heaps)
SYSFS_DIR_ADD_FILE(all_heap_info, ion_debug_all_heap_show, NULL),
SYSFS_DIR_END();

static int32_t ion_sysfs_init_internal(struct hobot_ion *mem_server, struct sysfs *hb_sysfs_node, const char *ion_dir_path, int index)
{
    int32_t ret = 0;

    memset(hb_sysfs_node, 0, sizeof(*hb_sysfs_node));

    ret = snprintf(hb_sysfs_node->path, sizeof(hb_sysfs_node->path), ion_dir_path);
	if (ret <= 0) {
		osal_pr_err("[%s] format sys path error %d\n", __func__, ret);
		return ret;
	}
    hb_sysfs_node->nbytes = ION_MAX_SYSFS_SIZE;
    hb_sysfs_node->exit = 0;
	hb_sysfs_node->isparam = 0;
	if (index == 0) {
    	hb_sysfs_node->root = SYSFS_DIR_USE(ion);
	}
	if (index == 1) {
    	hb_sysfs_node->root = SYSFS_DIR_USE(clients);
	}
	if (index == 2) {
    	hb_sysfs_node->root = SYSFS_DIR_USE(heaps);
	}
    hb_sysfs_node->priv = mem_server;

    ret = os_sysfs_init(hb_sysfs_node);
    if (ret < 0) {
        osal_pr_err("[%s] init sysfs error %d\n", __func__, ret);
    }

    return ret;
}
#endif
int32_t ion_create_sys(struct hobot_ion *mem_server)
{
#if 0
	//static struct sysfs sysfs_ion, sysfs_clients, sysfs_heaps;
	int32_t ret = 0;

	ret = ion_sysfs_init_internal(mem_server, &sysfs_ion, "/sys/kernel/debug/ion", 0);
	if (ret < 0) {
		osal_pr_err("[%s] init sysfs_ion error %d\n", __func__, ret);
		return ret;
	}

    ret = ion_sysfs_init_internal(mem_server, &sysfs_clients, "/sys/kernel/debug/clients", 1);
	if (ret < 0) {
		(void)osal_pr_err("[%s] init sysfs_clients error %d\n", __func__, ret);
		return ret;
	}

	ret = ion_sysfs_init_internal(mem_server, &sysfs_heaps, "/sys/kernel/debug/heaps", 2);
	if (ret < 0) {
		(void)osal_pr_err("[%s] init sysfs_heaps error %d\n", __func__, ret);
		return ret;
	}

	(void)osal_pr_info("ion_create_sys success\n");
#endif
	return 0;

}
