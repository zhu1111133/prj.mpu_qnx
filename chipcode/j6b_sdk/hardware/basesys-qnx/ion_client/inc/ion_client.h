/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file ion_client.h
 *
 * @NO{S21E04C02I}
 * @ASIL{B}
 */
#ifndef ION_CLIENT_H
#define ION_CLIENT_H

#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>
#include <smmu.h>
//#include <atomic.h>
//#include "refcount.h"
//#include "kref.h"
//#include "rbtree.h"
//#include "idr.h"
//#include "list.h"


#define HB_MEM_DEVICE "/dev/hbmem"

#ifndef MAX_STR_LEN
#define MAX_STR_LEN 32
#endif

#define ION_HANDLE_SET_NUM     4096 
#define ION_HANDLE_POS_FREE     0
#define ION_HANDLE_POS_OCCUPY   1

#if 0
//typedef int64_t phys_addr_t;

typedef struct os_mutex {
	pthread_mutex_t lock;
} os_mutex_t;
#endif
/**
 * struct ion_device - the metadata of the ion device node
 * @dev:		the actual misc device
 * @buffers:		an rb tree of all the existing buffers
 * @buffer_lock:	lock protecting the tree of buffers
 * @lock:		rwsem protecting the tree of heaps and clients
 * @heaps:		list of all the heaps in the system
 * @user_clients:	list of all the clients created from userspace
 */
/**
 * the metadata of the ion device node
 */
/**
 * @struct ion_device
 * @brief Define the ion device
 * @NO{S21E04C01I}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ion_device {
	//struct miscdevice dev;	/**< the actual misc device */
	//struct rb_root buffers;	/**< an rb tree of all the existing buffers */
	osal_mutex_t buffer_lock;	/**< lock protecting the tree of buffers */
	osal_mutex_t lock;	/**< rwsem protecting the tree of heaps and clients */
	//struct rb_root clients;		/**< an rb tree of all the existing clients */
	//struct ion_share_fd dev_share_fd;	/**< 记录最新的share fd值 */
};

/**
 * @struct hobot_vm_region
 * @brief Define the descriptor of hobot mapping region
 * @NO{S17E08C01I}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct hobot_vm_region {
	osal_list_head_t list;	/**< the mapping region list.*/
	dma_addr_t start;		/**< the io virtual address.*/
	phys_addr_t phys;		/**< the physical address.*/
	size_t size;			/**< the mapping size.*/
	size_t dummy_size;		/**< the dummy size.*/
	int32_t mmap_flag;
	int32_t fix_map_flag;
};

/**
 * @struct hobot_iovmm
 * @brief Define the descriptor of hobot iovmm
 * @NO{S17E08C01I}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct hobot_iovmm {
	struct device *dev;				/**< the master device structure.*/
	const char *domain_name;		/**< the domain name.*/
	osal_list_head_t vm_list;		/**< the vm mapping region list.*/
	osal_spinlock_t vmlist_lock;			/**< the vm mapping region list spinlock.*/
	uint32_t num_map;				/**< mapping number.*/
	uint32_t num_unmap;				/**< unmapping number.*/
	struct dentry * vmm_dbg_fs;		/**< the debug fs entry.*/
};

#define IOMMU_READ	(1 << 0)
#define IOMMU_WRITE	(1 << 1)
#define IOMMU_CACHE	(1 << 2) /* DMA cache coherency */
#define IOMMU_NOEXEC	(1 << 3)
#define IOMMU_MMIO	(1 << 4) /* e.g. things like MSI doorbells */
#define IOMMU_PRIV	(1 << 5)
#define IOMMU_CONTIG	(1 << 6)

struct smmu_fixed_map_entry {
	uint64_t fixed_vaddr;
	uint64_t fixed_paddr;
	uint64_t mapping_len;
	int32_t iommu_port;
};

#define HOBOT_SMMU_MAX_SID_LEN	16

#define HOBOT_SMMU_STATIC_MAPPING	0x0U
#define HOBOT_SMMU_DYNAMIC_MAPPING	0x1U

struct smmu_client {
	int inited;
	int32_t sid[HOBOT_SMMU_MAX_SID_LEN];
	uint64_t (*client_dev_info)[2];
	uint32_t client_dev_num;
	struct smmu_object *sop;
	int32_t (*smmu_mapping_one)(struct smmu_client *client, uint32_t flags, uint64_t phy_addr, uint64_t len, uint64_t vaddr);
	int32_t (*smmu_unmap_one)(struct smmu_client *client, uint64_t vaddr, uint64_t len);
	int32_t (*smmu_mapping_more)(struct smmu_client *client, uint32_t flags, uint32_t num_entries, struct smmu_map_entry *entries);
	int32_t (*smmu_unmap_more)(struct smmu_client *client, uint32_t num_entries, struct smmu_map_entry *entries);
	int32_t (*smmu_map_phys)(struct smmu_client *client, uint64_t phy_addr, uint64_t *iova, uint32_t flags, uint64_t len);
	int32_t (*smmu_unmap_phys)(struct smmu_client *client, uint64_t iova, uint64_t len);
	int32_t (*smmu_fixed_map)(struct smmu_client *client, struct smmu_fixed_map_entry *entries, uint32_t entry_num);
	osal_mutex_t lock;
	struct hobot_iovmm *vmm;
	struct dentry *debugfs_root;
	struct smmu_fixed_map_entry *entries;
	uint32_t mapping_entries_num;
	uint32_t mapping_method;
};

struct ion_handle_set {
    void    *handle_ptr;
    int     flag; //0:free  1:occupied
	uint32_t hb_k_ref;
	uint32_t hb_iova_ref;
};

/**
 * struct ion_client - a process/hw block local address space
 * @node:		node in the tree of all clients
 * @dev:		backpointer to ion device
 * @handles:		an rb tree of all the handles in this client
 * @idr:		an idr space for allocating handle ids
 * @lock:		lock protecting the tree of handles
 * @name:		used for debugging
 * @display_name:	used for debugging (unique version of @name)
 * @display_serial:	used for debugging (to make display_name unique)
 * @task:		used for debugging
 *
 * A client represents a list of buffers this client may access.
 * The mutex stored here is used to protect both handles tree
 * as well as the handles themselves, and should be held while modifying either.
 */
/**
 * a process/hw block local address space
 */
/**
 * @struct ion_client
 * @brief Define the ion client
 * @NO{S21E04C01I}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ion_client {
	//struct rb_node hb_node;	/**< node in the tree of all clients */
	struct ion_device *dev;	/**< backpointer to ion device */
	struct smmu_client *smmu;
	//struct rb_root handles;	/**< an rb tree of all the handles in this client */
	struct ion_handle_set *handle_set;
	int    handle_set_num;
	//struct idr handle_idr;			/**< an idr space for allocating handle ids*/
	osal_mutex_t lock;		/**< lock protecting the tree of handles */
	char name[MAX_STR_LEN];		/**< used for debugging */
	//char display_name[MAX_STR_LEN];		/**< used for debugging (unique version of @name) */
};

/**
 * struct ion_buffer - metadata for a particular buffer
 * @ref:		refernce count
 * @node:		node in the ion_device buffers tree
 * @dev:		back pointer to the ion_device
 * @heap:		back pointer to the heap the buffer came from
 * @flags:		buffer specific flags
 * @private_flags:	internal buffer specific flags
 * @size:		size of the buffer
 * @priv_virt:		private data to the buffer representable as
 *			a void *
 * @priv_phys:		private data to the buffer representable as
 *			an phys_addr_t (and someday a phys_addr_t)
 * @lock:		protects the buffers cnt fields
 * @kmap_cnt:		number of times the buffer is mapped to the kernel
 * @vaddr:		the kernel mapping if kmap_cnt is not zero
 * @dmap_cnt:		number of times the buffer is mapped for dma
 * @sg_table:		the sg table for the buffer if dmap_cnt is not zero
 * @pages:		flat array of pages in the buffer -- used by fault
 *			handler and only valid for buffers that are faulted in
 * @vmas:		list of vma's mapping this buffer
 * @handle_count:	count of handles referencing this buffer
 * @task_comm:		taskcomm of last client to reference this buffer in a
 *			handle, used for debugging
 * @pid:		pid of last client to reference this buffer in a
 *			handle, used for debugging
 */
/**
 * @struct ion_buffer
 * @brief Define the ion buffer
 * @NO{S21E04C01I}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ion_buffer {
	struct ion_device *dev;		/**< back pointer to the ion_device */
	unsigned long flags;		/**< buffer specific flags */
	unsigned long private_flags;	/**< internal buffer specific flags */
	size_t size;				/**< size of the buffer */
	//union {
		void *priv_virt;		/**< private data to the buffer representable as a void * */
		phys_addr_t priv_phys;	/**< private data to the buffer representable as an phys_addr_t (and someday a phys_addr_t) */
	//};
	osal_mutex_t lock;			/**< protects the buffers cnt fields */
	int kmap_cnt;				/**< number of times the buffer is mapped to the kernel */
	void *vaddr;				/**< the kernel mapping if kmap_cnt is not zero */
	int dmap_cnt;				/**< number of times the buffer is mapped for dma */
	/* used to track orphaned buffers */
	int handle_count;			/**< count of handles referencing this buffer */
	int32_t share_id;			/**< the share handle id.*/
	pid_t hb_pid;					/**< pid of last client to reference this buffer in a handle, used for debugging*/
	void *priv_buffer;			/**< the next buffer address for sram scatterlist.*/
};

/**
 * ion_handle - a client local reference to a buffer
 * @ref:		reference count
 * @client:		back pointer to the client the buffer resides in
 * @buffer:		pointer to the buffer
 * @node:		node in the client's handle rbtree
 * @kmap_cnt:		count of times this client has mapped to kernel
 * @id:			client-unique id allocated by client->idr
 *
 * Modifications to node, map_cnt or mapping should be protected by the
 * lock in the client.  Other fields are never changed after initialization.
 */
/**
 * @struct ion_handle
 * @brief Define the ion handle
 * @NO{S21E04C01I}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ion_handle {
	//struct kref ref;				/**< reference count */
	struct ion_client *client;		/**< back pointer to the client the buffer resides in */
	struct ion_buffer *buffer;		/**< pointer to the buffer */
	//struct rb_node hb_node;			/**< node in the client's handle rbtree */
	int id;							/**< client-unique id allocated by client->idr */
	int share_id;					/**< unique id for share handle */
	int import_cnt;					/**< the import reference of the ion buffer */
	int32_t import_consume_cnt;		/**< the handle import consume count.*/
};

#if 0
static inline void *ERR_PTR(long error)
{
	return (void *)error;
}


static inline void os_mutex_init(os_mutex_t *mutex)
{
	pthread_mutex_init(&mutex->lock, NULL);
}

static inline void os_mutex_lock(os_mutex_t *mutex)
{
	pthread_mutex_lock(&mutex->lock);
}

static inline void os_mutex_unlock(os_mutex_t *mutex)
{
	pthread_mutex_unlock(&mutex->lock);
}

#define mutex_lock		os_mutex_lock
#define mutex_unlock	os_mutex_unlock
#define mutex_init		os_mutex_init
#endif
/* Use IOMMU stub definitions before SMMU ready */
#define IOMMU_READ	(1 << 0)
#define IOMMU_WRITE	(1 << 1)

/**
 * User can get the ion_dma_buf_data using iommu_map interface,
 * and use iommu_unmap to release its related resource.
 */
/**
 * @struct ion_dma_buf_data
 * @brief defines a ion dma buf using by smmu
 * @NO{S21E04C01I}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct ion_dma_buf_data {
	struct ion_client *client;			/**< back pointer to the ion client */
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct ion_handle *ion_handle;		/**< back pointer to the ion handle */
	//struct dma_buf *dma_buf;			/**< dma buffer in the ion handle */
	//struct dma_buf_attachment *attachment;	/**< dma buffer attachment */
	//struct sg_table *sg_table;			/**< sg table in the dma buffer */
	dma_addr_t dma_addr;				/**< mapped dma address */
	uint64_t len;
};

static inline int32_t ion_iommu_save_mapping(struct device *dev)
{
	return 0;
}

static inline int32_t ion_iommu_restore_mapping(struct device *dev)
{
	return 0;
}

static inline int32_t hobot_smmu_ste_status_change(struct device *dev, uint32_t flags)
{
	return 0;
}

int32_t ion_client_version(void);
int64_t ion_flag_to_hbmem_flag(uint32_t ion_flag, uint32_t heap_id_mask, int64_t pool_flag, int64_t prot);
uint32_t hbmem_flag_to_ion_flag(int64_t flags, uint32_t *heap_id_mask, int32_t *port);
struct ion_client *ion_client_create(struct ion_device *dev, const char *name);
//struct ion_client *ion_client_create(struct ion_device *dev, struct smmu_client *p_smmu_client, const char *name);
void ion_client_destroy(struct ion_client *client);
struct ion_handle *ion_alloc(struct ion_client *client, size_t len, size_t align, unsigned int heap_id_mask,
			     unsigned int flags);
int ion_phys(struct ion_client *client, int handle_id, phys_addr_t *addr, size_t *len);
void *ion_map_kernel(struct ion_client *client, struct ion_handle *handle);
struct ion_handle *ion_import_dma_buf(struct ion_client *client, int fd);
int ion_share_dma_buf_fd(struct ion_client *client, struct ion_handle *handle);
struct ion_handle *ion_import_dma_buf_with_shareid(struct ion_client *client, int32_t share_id);
int32_t ion_check_in_heap_carveout(phys_addr_t start, size_t size);
void ion_unmap_kernel(struct ion_client *client, struct ion_handle *handle);
void ion_free(struct ion_client *client, struct ion_handle *handle);
struct ion_handle *ion_handle_get_by_id_nolock(struct ion_client *client, int id);
struct ion_device *hobot_ion_get_ion_device(void);
int32_t ion_iommu_map_ion_handle(struct device *dev, struct ion_dma_buf_data *dma,
			struct ion_client *client, struct ion_handle *handle, int32_t iommu_prot);
void ion_iommu_unmap_ion_handle(struct device *dev, struct ion_dma_buf_data *dma);
int32_t ion_iommu_map_ion_phys(struct device *dev, phys_addr_t phys_addr,
			size_t size, dma_addr_t *hb_iova, int32_t iommu_prot);
void ion_iommu_unmap_ion_phys(struct device *dev, dma_addr_t hb_iova, size_t size);
int32_t ion_iommu_map_ion_fd(struct device *dev, struct ion_dma_buf_data *dma,
	struct ion_client *client, int32_t hb_fd, int32_t iommu_prot);
void ion_iommu_unmap_ion_fd(struct device *dev, struct ion_dma_buf_data *dma);
struct smmu_client *smmu_client_create(uint64_t client_dev_info[][2], uint32_t dev_num, uint32_t flags);
void smmu_client_destroy(struct smmu_client *p_smmu_client);
int32_t ion_iommu_reset_mapping(struct device *dev);

int32_t hobot_smmu_map_pages(int32_t sid, uint64_t phys_addr,
		uint64_t vaddr, size_t size, int32_t port);
int32_t hobot_smmu_unmap_pages(int32_t sid, uint64_t vaddr, size_t size);

#ifdef __cplusplus
}
#endif

#endif
