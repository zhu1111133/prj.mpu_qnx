//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************
 */
/****************************************************************************
 ****************************************************************************
 ***
 ***   This header was automatically generated from a Linux kernel header
 ***   of the same name, to make information necessary for userspace to
 ***   call into the kernel available to libc.  It contains only constants,
 ***   structures, and macros generated from the original header, and thus,
 ***   contains no copyrightable information.
 ***
 ***   To edit the content of this header, modify the corresponding
 ***   source file (e.g. under external/kernel-headers/original/) then
 ***   run bionic/libc/kernel/tools/update_all.py
 ***
 ***   Any manual change here will be lost the next time this script will
 ***   be run. You've been warned!
 ***
 ****************************************************************************
 ****************************************************************************/
#ifndef HB_MEM_ION_H
#define HB_MEM_ION_H

#ifdef __cplusplus
extern "C" {
#endif
#include <stddef.h>
#include <stdint.h>
#include <ioctl.h>
#include <stdbool.h>

typedef int64_t ion_user_handle_t;
typedef int32_t ion_share_handle_t;

#define SPWQTIMEOUT 30

enum ion_heap_type {
	ION_HEAP_TYPE_SYSTEM,	/**< memory allocated via vmalloc */
	ION_HEAP_TYPE_SYSTEM_CONTIG,	/**< memory allocated via kmalloc */
	ION_HEAP_TYPE_CARVEOUT,	/**< memory allocated from a prereserved 
							 * carveout heap, allocations are physically
							 * contiguous*/
	ION_HEAP_TYPE_CHUNK,	/**< chunk memory */
	ION_HEAP_TYPE_DMA,		/**< memory allocated via DMA API*/
	ION_HEAP_TYPE_CUSTOM,	/**< memory allocaedf from SRAM heap*/
	ION_HEAP_TYPE_CMA_RESERVED,	/**< memory allocated from a prereserved 
								 * carveout heap, allocations are physically
								 * contiguous*/
	ION_HEAP_TYPE_SRAM_LIMIT,	/**< memory allocated from sram limit heap.*/
	ION_HEAP_TYPE_INLINE_ECC,	/**< memory allocated from inline ecc heap.*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	ION_HEAP_TYPE_UNCACHE,
#endif
	ION_NUM_HEAPS = 16,
};

#define ION_HEAP_SYSTEM_MASK (1U << ION_HEAP_TYPE_SYSTEM)					/**< system heap mask */
#define ION_HEAP_SYSTEM_CONTIG_MASK (1U << ION_HEAP_TYPE_SYSTEM_CONTIG)		/**< system contigious heap mask */
#define ION_HEAP_CARVEOUT_MASK (1U << ION_HEAP_TYPE_CARVEOUT)				/**< carveout heap mask */
#define ION_HEAP_CHUNK_MASK (1U << ION_HEAP_TYPE_CHUNK)						/**< chunk heap mask */
#define ION_HEAP_DMA_MASK (1U << ION_HEAP_TYPE_DMA)							/**< dma heap mask */
#define ION_HEAP_CUSTOM_MASK (1U << ION_HEAP_TYPE_CUSTOM)					/**< custom heap mask */
#define ION_HEAP_CMA_RESERVED_MASK (1U << ION_HEAP_TYPE_CMA_RESERVED)		/**< cma reserved heap mask */
#define ION_HEAP_TYPE_SRAM_LIMIT_MASK	(1U << ION_HEAP_TYPE_SRAM_LIMIT)	/**< limit sram heap mask.*/
#define ION_HEAP_TYPE_INLINE_ECC_MASK	(1U << ION_HEAP_TYPE_INLINE_ECC)		/**< inline ecc heap mask.*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#define ION_HEAP_TYPE_UNCACHE_MASK	(uint32_t)((uint32_t)1U << (uint32_t)ION_HEAP_TYPE_UNCACHE)
#endif

#define ION_FLAG_CACHED 1				/**< cached flag */
#define ION_FLAG_CACHED_NEEDS_SYNC 2	/**< cached needs sync flag */
#define ION_FLAG_USE_POOL		4		/**< use memory pool flag*/
#define ION_FLAG_READ_PORT		8
#define ION_FLAG_WRITE_PORT		16
#define ION_FLAG_INITIALIZED 256		/**< buffer alloc with initialized flag*/
#define ION_FLAG_UNINITIALIZED 512		/**< buffer alloc with uninitialized flag*/

#define ION_PERMISSION_READ		0x4U
#define ION_PERMISSION_WRITE	0x2U

/**
 * @struct ion_allocation_data
 * @brief metadata passed from userspace for allocations
 * @NO{S21E04C01I}
 */
struct ion_allocation_data {
	size_t len;						/**< size of the allocation */
	size_t align;					/**< required alignment of the allocation */
	unsigned int heap_mask;			/**< mask of heap ids to allocate from */
	unsigned int flags;				/**< flags passed to heap */
	ion_user_handle_t handle;		/**< pointer that will be populated with a cookie to use to refer to this allocation */
	ion_share_handle_t sh_handle;	/**< pointer that will be populated with a cookie to use to refer to share buffer */
};

/**
 * struct ion_heap_query - collection of data about all heaps
 * @cnt - total number of heaps to be copied
 * @heaps - buffer to copy heap data
 */
/**
 * collection of data about all heaps
 */
/**
 * @struct ion_heap_query
 * @brief collection of data about all heaps
 * @NO{S21E04C01I}
 */
struct ion_heap_query {
	uint32_t cnt;			/**< Total number of heaps to be copied */
	uint32_t reserved0;	/**< align to 64bits */
	uint64_t heaps;		/**< buffer to be populated */
	uint32_t reserved1;	/**< reserved */
	uint32_t reserved2;	/**< reserved */
};

/**
 * @struct ion_fd_data
 * @brief metadata passed to/from userspace for a handle/fd pair
 * @NO{S21E04C01I}
 */
struct ion_fd_data {
	ion_user_handle_t handle;	/**< a handle */
	int fd;						/**< a file descriptor representing that handle */
};

/**
 * @struct ion_handle_data
 * @brief a handle passed to/from the kernel
 * @NO{S21E04C01I}
 */
struct ion_handle_data {
	ion_user_handle_t handle;	/**< a handle */
	int64_t user_pid[2];			/**< the current user thread's pid.*/
};

/**
 * @struct ion_share_handle_data
 * @brief ion handle and share handle passed to/from the kernel
 * @NO{S21E04C01I}
 */
struct ion_share_handle_data {
	ion_user_handle_t handle;		/**< ion handle */
	int64_t flags;					/**< memory flags */
	ion_share_handle_t sh_handle;	/**< share handle */
	uint64_t phys_addr;
	uint64_t size;
	int64_t user_pid[2];			/**< the current user thread's pid.*/
#ifdef __QNX__
	shm_handle_t shm_hd;
#endif
};

/**
 * @struct ion_share_pool_data
 * @brief ion share pool data passed to/from the kernel
 * @NO{S21E04C01I}
 */
struct ion_share_pool_data {
	ion_user_handle_t handle;		/**< ion handle id.*/
	int32_t sh_fd;					/**< share fd of ion share handle.*/
	ion_share_handle_t sh_handle;	/**< ion share handle id.*/
	int32_t ref_cnt;				/**< imort count.*/
	int64_t user_pid[2];			/**< the current user thread's pid.*/
};

/**
 * @struct ion_phy_data
 * Define the descriptor of ion physical data.
 * @NO{S21E04C02I}
 */
struct ion_phy_data {
	ion_user_handle_t handle;	/**< ion dst handle id.*/
	ion_user_handle_t src_handle;	/**< ion source handle id*/
	uint64_t paddr;				/**< buffer physical address.*/
	uint64_t len;				/**< buffer size.*/
	uint64_t reserved;			/**< reserved.*/
};

/**
 * @struct ion_share_and_phy_data
 * Define the descriptor of ion share and physical data.
 * @NO{S21E04C02I}
 */
struct ion_share_and_phy_data {
	ion_user_handle_t handle;	/**< ion handle id.*/
 	int fd;						/**< share fd of ion buffer.*/
	uint64_t paddr;				/**< buffer physical address.*/
	uint64_t len;				/**< buffer size.*/
	uint64_t reserved;			/**< reserved.*/
#ifdef __QNX__
	shm_handle_t shm_handle;
	pid_t hb_pid;
#endif
};

struct ion_import_share_id_data {
	ion_user_handle_t handle;		/**< ion handle id.*/
	uint64_t paddr;					/**< buffer physical address.*/
	uint64_t len;					/**< buffer size.*/
	ion_share_handle_t sh_handle;	/**< share id */
	int32_t share_fd;               /**< buffer's share fd>*/
	uint64_t flags;                 /**< buffer's flags>*/
};

/**
 * @struct ion_share_info_data
 * Define the descriptor of ion share info data.
 * @NO{S21E04C02I}
 */
struct ion_share_info_data {
	ion_user_handle_t handle;	/**< ion handle */
	int64_t timeout;			/**< wait time */
	int32_t target_client_cnt;	/**< client target count */
	int32_t cur_client_cnt;		/**< client current count */
	int64_t user_pid[2];			/**< the current user thread's pid.*/
};

/**
 * @struct ion_share_info_data
 * Define the descriptor of ion share info data.
 * @NO{S21E04C02I}
 */
struct ion_consume_info_data {
	ion_user_handle_t handle;	/**< ion handle id.*/
	int64_t timeout;			/**< wait time.*/
	int32_t target_consume_cnt;	/**< target consume count.*/
	int32_t cur_consume_cnt;	/**< the current consume count.*/
	int64_t user_pid[2];			/**< the current user thread's pid.*/
};

/**
 * struct ion_custom_data - metadata passed to/from userspace for a custom ioctl
 * @cmd:	the custom ioctl function to call
 * @arg:	additional data to pass to the custom ioctl, typically a user
 *		pointer to a predefined structure
 *
 * This works just like the regular cmd and arg fields of an ioctl.
 */
/**
 * @struct ion_custom_data
 * Define the descriptor of ion share info data.
 * @NO{S21E04C02I}
 */
struct ion_custom_data {
	unsigned int cmd;	/**< custom command.*/
	struct ion_phy_data arg;		/**< custom data address.*/
};

#define MAX_PROCESS_INFO 16	/**< the max process info number*/

/**
 * @struct ion_process_info_data
 * Define the descriptor of ion process info data.
 * @NO{S21E04C02I}
 */
struct ion_process_info_data {
	int32_t share_id;		/**< the share id*/
	int32_t num;			/**< the process number of the buffer.*/
	int32_t pid[MAX_PROCESS_INFO];	/**< the pid of the process.*/
};

struct ion_process_cons_info_data {
	int32_t share_id;		/**< share handle id*/
	int32_t num;			/**< the process number of the buffer*/
	int32_t hb_pid[MAX_PROCESS_INFO];	/**< the process id of the buffer*/
	int32_t hb_cnt[MAX_PROCESS_INFO];
};

/**
 * @struct ion_version_info_data
 * Define the descriptor of version info data.
 * @NO{S21E04C02I}
 */
struct ion_version_info_data {
	uint32_t major;		/**< the major version number*/
	uint32_t minor;		/**< the minor version number.*/
};

#define ION_MAX_BUFFER_NUM		8	/**< max graphic buffer number of a group*/
#define ION_MAX_SUB_BUFFER_NUM		3	/**< max sub buffer number of a graphic buffer */

/**
 * @struct ion_register_buf_group_data
 * Define the descriptor of register buffer group data.
 * @NO{S21E04C02I}
 */
struct ion_register_buf_group_data {
	uint32_t bitmap;		/**< graphic buffer bitmap*/
	ion_share_handle_t share_id[ION_MAX_BUFFER_NUM * ION_MAX_SUB_BUFFER_NUM];	/**< share id of sub bufer*/
	int32_t group_id;		/**< the retur group id*/
};

/**
 * @struct ion_register_buf_group_data
 * Define the descriptor of register buffer group data.
 * @NO{S21E04C02I}
 */
struct ion_import_buf_group_data {
	uint32_t bitmap;
	ion_share_handle_t share_id[ION_MAX_BUFFER_NUM * ION_MAX_SUB_BUFFER_NUM];
	int32_t group_id;
	uint64_t paddr[ION_MAX_BUFFER_NUM * ION_MAX_SUB_BUFFER_NUM];		/**< buffer physical address.*/
	uint64_t len[ION_MAX_BUFFER_NUM * ION_MAX_SUB_BUFFER_NUM];		/**< buffer size.*/
	int64_t flags[ION_MAX_BUFFER_NUM];
};

struct ion_permission_data {
	ion_share_handle_t share_id;		/**< share handle id*/
	uint32_t pid_flags;
	uint32_t owner_flags;
	uint32_t group_flags;
	uint32_t other_flags;
};

struct ion_gid_data {
	ion_share_handle_t share_id;		/**< share handle id*/
	gid_t hb_gid;
};

struct ion_heap_info_data {
	uint64_t heap_size[(uint32_t)ION_NUM_HEAPS];
	int32_t num;
};

#define ION_MAX_SG_NUM	2U

#define ION_LABEL_LEN	16U

struct ion_scatter_allocation_data {
	char label[ION_LABEL_LEN];			/**< buffer label*/
	size_t len[ION_MAX_SG_NUM];			/**< size of the allocation */
	size_t align;						/**< required alignment of the allocation */
	uint32_t heap_mask[ION_MAX_SG_NUM];	/**< mask of heap ids to allocate from */
	uint32_t flags;						/**< flags passed to heap */
	ion_user_handle_t handle;			/**< pointer that will be populated with a cookie to use to refer to this allocation */
	ion_share_handle_t sh_handle;		/**< pointer that will be populated with a cookie to use to refer to share buffer */
	uint32_t num;						/**< scatter list num*/
	bool shared;						/**< alloc buffer used for sharing*/
};

#define ION_IOC_MAGIC 0x49U
/**
 * DOC: ION_IOC_ALLOC - allocate memory
 *
 * Takes an ion_allocation_data struct and returns it with the handle field
 * populated with the opaque handle for the allocation.
 */
/**
 * @def ION_IOC_ALLOC
 * ion driber alloc buffer command
 */
#define ION_IOC_ALLOC		_IOWR(ION_IOC_MAGIC, 0U, \
				      struct ion_allocation_data)

/**
 * DOC: ION_IOC_FREE - free memory
 *
 * Takes an ion_handle_data struct and frees the handle.
 */
#define ION_IOC_FREE		_IOWR(ION_IOC_MAGIC, 1U, struct ion_handle_data)	/**< ion driver buffer free command */

/**
 * DOC: ION_IOC_MAP - get a file descriptor to mmap
 *
 * Takes an ion_fd_data struct with the handle field populated with a valid
 * opaque handle.  Returns the struct with the fd field set to a file
 * descriptor open in the current address space.  This file descriptor
 * can then be used as an argument to mmap.
 */
#define ION_IOC_MAP		_IOWR(ION_IOC_MAGIC, 2U, struct ion_fd_data)	/**< ion driver map fd command */

/**
 * DOC: ION_IOC_SHARE - creates a file descriptor to use to share an allocation
 *
 * Takes an ion_fd_data struct with the handle field populated with a valid
 * opaque handle.  Returns the struct with the fd field set to a file
 * descriptor open in the current address space.  This file descriptor
 * can then be passed to another process.  The corresponding opaque handle can
 * be retrieved via ION_IOC_IMPORT.
 */
#define ION_IOC_SHARE		_IOWR(ION_IOC_MAGIC, 4U, struct ion_fd_data)	/**< ion driver relates buffer with share fd command */

/**
 * DOC: ION_IOC_IMPORT - imports a shared file descriptor
 *
 * Takes an ion_fd_data struct with the fd field populated with a valid file
 * descriptor obtained from ION_IOC_SHARE and returns the struct with the handle
 * filed set to the corresponding opaque handle.
 */
#define ION_IOC_IMPORT		_IOWR(ION_IOC_MAGIC, 5U, struct ion_fd_data)	/**< ion driver buffer import command */

/**
 * DOC: ION_IOC_CUSTOM - call architecture specific ion ioctl
 *
 * Takes the argument of the architecture specific ioctl to call and
 * passes appropriate userdata for that ioctl
 */
#define ION_IOC_CUSTOM		_IOWR(ION_IOC_MAGIC, 6U, struct ion_custom_data)	/**< ion driver custom command */

/**
 * DOC: ION_IOC_SYNC - syncs a shared file descriptors to memory
 *
 * Deprecated in favor of using the dma_buf api's correctly (syncing
 * will happend automatically when the buffer is mapped to a device).
 * If necessary should be used after touching a cached buffer from the cpu,
 * this will make the buffer in memory coherent.
 */
#define ION_IOC_SYNC		_IOWR(ION_IOC_MAGIC, 7U, struct ion_fd_data)	/**< ion driver buffer sync command */

/**
 * DOC: ION_IOC_HEAP_QUERY - information about available heaps
 *
 * Takes an ion_heap_query structure and populates information about
 * available Ion heaps.
 */
/**
 * @def ION_IOC_HEAP_QUERY
 * ion driber heap query command
 */
#define ION_IOC_HEAP_QUERY     _IOWR(ION_IOC_MAGIC, 8U, \
					struct ion_heap_query)

#define ION_IOC_IMPORT_SHARE_ID  _IOWR(ION_IOC_MAGIC, 9U, struct ion_share_handle_data)	/**< ion driver buffer import with share id command */

#define ION_IOC_GET_SHARE_INFO  _IOWR(ION_IOC_MAGIC, 10U, struct ion_share_info_data)	/**< ion driver get share information command */

#define ION_IOC_WAIT_SHARE_ID  _IOWR(ION_IOC_MAGIC, 11U, struct ion_share_info_data)	/**< ion driver wait for client ref count command */

#define ION_IOC_SHARE_POOL_REGISTER  _IOWR(ION_IOC_MAGIC, 12U, struct ion_share_pool_data)	/**< ion driver register the share pool buffer.*/

#define ION_IOC_SHARE_POOL_UNREGISTER  _IOWR(ION_IOC_MAGIC, 13U, struct ion_share_pool_data)	/**< ion driver unregister the share pool buffer.*/

#define ION_IOC_SHARE_POOL_GET_REF_CNT  _IOWR(ION_IOC_MAGIC, 14U, struct ion_share_pool_data)	/**< ion driver get the share pool buffer reference count.*/

#define ION_IOC_SHARE_POOL_MONITOR_REF_CNT  _IOWR(ION_IOC_MAGIC, 15U, struct ion_share_pool_data)	/**< ion driver get the monitor reference count.*/

#define ION_IOC_SHARE_POOL_WAKE_UP_MONITOR  _IOWR(ION_IOC_MAGIC, 16U, struct ion_share_pool_data)	/**< ion driver wake up the monitor thread.*/

#define ION_IOC_SHARE_AND_PHY  _IOWR(ION_IOC_MAGIC, 22U, struct ion_share_and_phy_data)	/**< ion driver relates buffer with share fd and get physical address command*/

#define ION_IOC_GET_BUFFER_PROCESS_INFO  _IOWR(ION_IOC_MAGIC, 30U, struct ion_process_info_data)	/**< ion driver get process info of the buffer.*/

#define ION_IOC_INC_CONSUME_CNT  _IOWR(ION_IOC_MAGIC, 31U, struct ion_share_handle_data)		/**< ion dirver increase the consume count command.*/

#define ION_IOC_DEC_CONSUME_CNT  _IOWR(ION_IOC_MAGIC, 32U, struct ion_share_handle_data)		/**< ion driver decrease the consume count command*/

#define ION_IOC_GET_CONSUME_INFO  _IOWR(ION_IOC_MAGIC, 33U, struct ion_consume_info_data)	/**< ion driver get the consume count command.*/

#define ION_IOC_WAIT_CONSUME_STATUS  _IOWR(ION_IOC_MAGIC, 34U, struct ion_consume_info_data)	/**< ion driver wait for the consume count command.*/

#define ION_IOC_GET_VERSION_INFO  _IOWR(ION_IOC_MAGIC, 35U, struct ion_version_info_data)	/**< ion driver get driver version info command.*/

#define ION_IOC_REGISTER_GRAPH_BUF_GROUP	_IOWR(ION_IOC_MAGIC, 36U, struct ion_register_buf_group_data)	/**< ion driver register graphic buffer group command.*/

#define ION_IOC_UNREGISTER_GRAPH_BUF_GROUP	_IOWR(ION_IOC_MAGIC, 37U, struct ion_register_buf_group_data)	/**< ion driver unregister graphic buffer group command.*/

#define ION_IOC_IMPORT_GRAPH_BUF_GROUP		_IOWR(ION_IOC_MAGIC, 38U, struct ion_import_buf_group_data)	/**< ion driver import graphic buffer group command.*/

#define ION_IOC_FREE_GRAPH_BUF_GROUP		_IOWR(ION_IOC_MAGIC, 39U, struct ion_import_buf_group_data)	/**< ion driver free graphic buffer group command.*/

#define ION_IOC_IMPROT_DMA_BUF_SHARE_ID		_IOWR(ION_IOC_MAGIC, 40U, struct ion_import_share_id_data)	/**< ion driver get handle by share id command.*/

#define ION_IOC_PERMISSION_SET				_IOWR(ION_IOC_MAGIC, 41U, struct ion_permission_data)

#define ION_IOC_PERMISSION_GET				_IOWR(ION_IOC_MAGIC, 42U, struct ion_permission_data)

#define ION_IOC_GID_SET				_IOWR(ION_IOC_MAGIC, 43U, struct ion_gid_data)

#define ION_IOC_HEAP_INFO_GET		_IOWR(ION_IOC_MAGIC, 44U, struct ion_heap_info_data)

#define ION_IOC_SCATTER_ALLOC		_IOWR(ION_IOC_MAGIC, 45U, struct ion_scatter_allocation_data)

#define ION_IOC_GET_BUFFER_PROCESS_CONS_INFO  _IOWR(ION_IOC_MAGIC, 46U, struct ion_process_cons_info_data)		/**< ion driver get process info of the buffer.*/

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif
