/**
 * @file bpu.h
 *
 * @NO{S04E02C01U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __BPU_H__
#define __BPU_H__
#define QH_LOG_USER_CONTEXT_NAME "bpu"
#define SOC_J6 1
#include "uapi/bpu.h"
#include "osal.h"
#include "bpu_iova.h"
#include "bpu_debug.h"

#ifdef __linux__
#include <linux/cdev.h>
	#include "../ion/ion.h"
#elif defined __QNX__
#include "utils/osdep_qnx.h"
#include "ion.h"
#define CONFIG_ION_READY 1
#ifdef ENABLE_QNX_SMMU
#define CONFIG_SMMU_READY 1
#endif
#endif

#define ALL_CORE_MASK	(0xFFFFFFFFu)
#define PERSENT		(100u)
#define SECTOMS		(1000u)
#define SECTOUS		(1000000u)
#define SECTONS		(1000000000u)

/* user priority high bit to confirm bind task mode */
#define USER_PRIO_MASK (0x7FFFFFFFu)

/* must be a power of 2 */
#define BPU_CORE_RECORE_NUM		(64)

#define BYPASS_TASK_TYEP		(0x0004)

#define USER_RANDOM_SHIFT		(32u)
#define USER_MASK				(0xFFFFFFFFu)
#define BPU_MAX_ID_NUM			(1024u)

#ifdef __QNX__
#define BPU_DIV_ROUND_UP(n, d) (((n) + (d) - 1) / (d))
#endif

struct bpu_core;
//struct bpu_hw_task;

/**
 * @struct bpu_task
 * Define bpu task struct in kernel space
 * bpu_task use in bpu driver, to transfer the bpu task,
 * information can be used for status and debug, for
 * example, process_time from end_point - start_point.
 * @NO{S04E02C01}
 *
 * @var bpu_task::info
 * user_bpu_task which from userspace
 * bpu_task::hw_id
 * the task task id which record for bpu hardware
 * bpu_task::task_data
 * raw bpu task data which parsed from user task
 * bpu_task::g_id
 * group pointer which record in driver
 * bpu_task::user_id
 * user id which identify diff file user
 * bpu_task::index
 * record the index of bpu hw fifo when set in
 * bpu_task::bind
 * if true, hw tasks which in bpu_task need bind
 * set to hardware, can't be split by priority policy
 * bpu_task::start_point
 * record time point when set to kernel
 * bpu_task::end_point
 * record time point when bpu process done
 */
struct bpu_task {
	osal_list_head_t list;
	struct user_bpu_task info;

	uint32_t hw_id;

	void *task_data;

	uint32_t g_id;

	uint64_t user_id;

	uint32_t index;

	bool bind;

	int64_t start_point;
	int64_t end_point;

	uint32_t done_comp_inited;
	osal_complete_t done_comp;

#ifdef __QNX__
	int32_t reserved[10];
#endif
};

/**
 * @struct bpu_task_group
 * Define bpu task group struct in kernel space
 * bpu task bind the bpu task group to store some information about task's group
 * @NO{S04E02C01}
 *
 * @var bpu_task_group::node
 * list node which will store in framework
 * @var bpu_task_group::id
 * group id
 * @var bpu_task_group::proportion
 * group running ratio proportion which set from user
 * @var bpu_task_group::spin_lock
 * to protect information record about group
 * @var bpu_task_group::p_run_time
 * to record group tasks process time in statistical period
 */
struct bpu_task_group {
	osal_list_head_t list;
	uint32_t id;
	uint64_t user_id;
	int32_t proportion;

	osal_spinlock_t spin_lock;

	uint64_t p_run_time;
};

/**
 * @struct bpu_user_map
 * Define bpu user map list node to record map memorys
 * @NO{S04E02C01}
 *
 * @var bpu_user_map::list
 * list node which will store in user
 * @var bpu_user_map::map_data
 * the map data wich need to record
 */
struct bpu_user_map {
	struct list_head list;
#ifdef __linux__
	struct ion_dma_buf_data host_dma;
	struct ion_dma_buf_data device_dma;
#endif
	struct bpu_iommu_map map_data;
	void *handle;
};

/**
 * @struct bpu_user
 * struct to store user in kernel, ceate when file open.
 * @NO{S04E02C01}
 *
 * @var bpu_user::node
 * list node which will store in framework
 * @var bpu_user::version
 * for user version check
 * @var bpu_user::id
 * user id
 * @var bpu_user::is_alive
 * record the user alive status
 * @var bpu_user::running_task_num
 * record the user running task number
 * @var bpu_user::poll_wait
 * for vfs poll
 * @var bpu_user::spin_lock
 * to protect operations of the user
 * @var bpu_user::m_lock
 * to protect operations of the user
 * @var bpu_user::no_task_comp
 * for user not task running
 * @var bpu_user::update
 * for userspace trigger user poll
 * @var bpu_user::done_task_fifo
 * fifo to store user's tasks which has been process done
 * @var bpu_user::id_bitmap
 * for store the user use bitmap infomation
 * @var bpu_user::p_run_time
 * to record user tasks process time in statistical period
 * @var bpu_user::free_map_memory
 * memory for free map recored
 * @var bpu_user::free_maps
 * to provice free mem map space
 * @var bpu_user::mem_maps
 * to record all mem map by the user
 * @var bpu_user::host
 * to store bpu framework or bpu core
 */
struct bpu_user {
	osal_list_head_t list;
	uint64_t version;
	uint64_t id;
	uint16_t is_alive;
	int32_t running_task_num;
#ifdef __linux__
	osal_waitqueue_t poll_wait;
#else
	iofunc_notify_t notify[3];
#endif
	osal_spinlock_t spin_lock;

	osal_mutex_t m_lock;
	osal_complete_t no_task_comp;

	int32_t update;

	osal_fifo_t done_task_fifo;

	/* use to record id which user use for release when user release */
	uint64_t *id_bitmap;

	uint64_t p_run_time;
	struct bpu_user_map *free_map_memory;
	struct list_head free_maps;
	struct list_head mem_maps;

	void *host;
};

struct bpu_core_mem {
	void *addr;
	size_t size;
	uint64_t phy_addr;
	int32_t use_cnt;
	uint64_t os_iova_addr;
	int32_t os_map_cnt;
	uint64_t device_iova_addr;
	int32_t device_map_cnt;
	uint64_t reserved;
#ifdef __QNX__
	uint32_t share_id;
	int32_t fd;
#endif
};

#ifdef __QNX__
struct qnx_osdev {
	dispatch_t *dpp;
	thread_pool_t *tpp;
	resmgr_io_funcs_t io_funcs;
	resmgr_attr_t resmgr_attr;
	resmgr_connect_funcs_t connect_funcs;
	iofunc_attr_t iofunc_attr;
	int32_t link_id;
	pthread_t io_thd;
};
#endif
/**
 * @struct bpu
 * bpu framework structure
 * In bpu framework, Any BPU core, any user, any group
 * can be accessed via a struct BPU.
 * @NO{S04E02C01}
 *
 * @var bpu::devt
 * bpu device no
 * @var bpu::c_dev
 * bpu device cdev
 * @var bpu::name
 * bpu device name
 * @var bpu::dev_class
 * bpu device class
 * @var bpu::dev
 * bpu device
 * @var bpu::open_counter
 * record bpu framework dev file open number
 * @var bpu::sched_timer
 * timer for bpu framework scheduling policy
 * @var bpu::extra_ops
 * extended callback pointer
 * @var bpu::m_lock
 * lock to protect framework
 * @var bpu::spin_lock
 * lock to protect framework
 * @var bpu::core_list
 * list for recording registed bpu cores
 * @var bpu::user_list
 * list for recording users
 * @var bpu::group_list
 * list for recording groups
 * @var bpu::user_spin_lock
 * lock to protect users add/del/user
 * @var bpu::group_spin_lock
 * lock to protect group list add/del/user
 * @var bpu::slow_task_time
 * record slowest task time in priod of time
 * @var bpu::sched_seed
 * use the value to adjust sched time
 * @var bpu::stat_reset_count
 * used for statistical approach
 * @var bpu::id_bitmap
 * for store bpu id bitmap pointer which for create unique id
 * @var bpu::id_info_mem
 * the memory for store id infomations
 * @var bpu::bus
 * for os sys bus
 * @var bpu::sched_spin_lock
 * lock to protect bpu sched resource
 * @var bpu::ratio
 * record bpu framework running ratio
 */
struct bpu {
#ifdef __linux__
	dev_t devt;
	struct cdev c_dev;
	char *name;
	struct class dev_class;
	struct device *dev;
#endif
#ifdef __QNX__
	struct device *dev;
	struct qnx_osdev osdev;
#endif
	osal_atomic_t open_counter;

	osal_timer_t sched_timer;
	struct bpu_extra_ops *extra_ops;

	osal_mutex_t m_lock;
	osal_spinlock_t spin_lock;

	osal_list_head_t core_list;

	osal_list_head_t user_list;
	osal_list_head_t group_list;
	osal_spinlock_t user_spin_lock;
	osal_spinlock_t group_spin_lock;

	uint64_t slow_task_time;

	uint32_t sched_seed;
	uint32_t stat_reset_count;
	osal_spinlock_t sched_spin_lock;

	uint64_t *id_bitmap;
	struct bpu_core_mem id_info_mem;
	struct bpu_core_mem fw_range;
	void *mem_client;

	struct bus_type *bus;

	uint32_t ratio;

	struct bpu_iova_domain *domain;
};

/**
 * @def BPU_HW_IO_VERSION
 * the bpu framework support hw io version
 */
#define BPU_HW_IO_VERSION	(0xFFFF0002)
/**
 * @def MAX_HW_FIFO_NUM
 * The max bpu hw fifo number
 */
#define MAX_HW_FIFO_NUM	(8)
/**
 * @def MAX_HW_FIFO_CAP
 * The max bpu hw fifo capacity
 */
#define MAX_HW_FIFO_CAP	(1024)

/**
 * @struct bpu_core_hw_inst_t
 * struct for store resource about bpu hardware
 * @NO{S04E02C01}
 *
 * @var bpu_core_hw_inst_t::hw_io_ver
 * the bpu hw io version
 * @var bpu_core_hw_inst_t::index
 * the bpu core index
 * @var bpu_core_hw_inst_t::host
 * store host pointer, as the bpu core
 * @var bpu_core_hw_inst_t::base
 * the bpu hw reg base address
 * @var bpu_core_hw_inst_t::task_base
 * the address to put bpu task data
 * @var bpu_core_hw_inst_t::task_phy_base
 * the phy address to put bpu task data
 * @var bpu_core_hw_inst_t::task_range_size
 * the range size fo put bpu task data
 * @var bpu_core_hw_inst_t::task_buf_limit
 * the max number for bpu hw buffer bpu task
 * @var bpu_core_hw_inst_t::hw_prio_en
 * if enable bpu hardware priority
 * @var bpu_core_hw_inst_t::burst_len
 * for user set burst length
 * @var bpu_core_hw_inst_t::vm_thres
 * for user set bpu core vm thres
 * @var bpu_core_hw_inst_t::arch_magic
 * for to store bpu core arch maigc number
 * @var bpu_core_hw_inst_t::is_sim
 * for if bpu core simulator
 * @var bpu_core_hw_inst_t::reserved
 * reserved
 */
typedef struct bpu_core_hw_inst_t {
	uint32_t hw_io_ver;
	int32_t index;
	void *host;
	void *base;
	uint64_t phy_base;
	uint64_t task_base_handle[MAX_HW_FIFO_NUM];
	void *task_base[MAX_HW_FIFO_NUM];
	uint64_t task_phy_base[MAX_HW_FIFO_NUM];
	uint64_t task_map_base[MAX_HW_FIFO_NUM];
	uint32_t task_range_size;
	int32_t task_buf_limit;
	uint32_t mem_heap_size;
	int32_t hw_prio_en;
	uint32_t burst_len;
	uint32_t vm_thres;
	uint32_t arch_magic;
	uint8_t is_sim;
	struct bpu_core_mem fw_mem;
	struct bpu_core_mem *id_info_mem;
	struct bpu_core_mem *log_mem;
#ifdef __linux__
	struct bpu_core_mem *spu_log_mem;
#endif
	struct bpu_core_mem *trace_mem;
	struct bpu_core_mem *spu_trace_mem;
	uint64_t reserved[8];
} bpu_core_hw_inst_t;

/**
 * @struct bpu_extra_ops
 * extended callback for special function
 * @NO{S04E02C01}
 *
 * @var bpu_extra_ops::driver
 * if need register driver, set the val
 * @var bpu_extra_ops::init
 * init callback for extended ops which call when bpu hardware power/clock on
 * @var bpu_extra_ops::post_init
 * post_init callback for extended ops, call when bpu hardware inited
 * @var bpu_extra_ops::report
 * report callback for extended ops, for report something to extra
 * @var bpu_extra_ops::deinit
 * call when bpu hardware disable (before power/clock off)
 */
struct bpu_extra_ops {
#ifdef __linux__

	struct platform_driver *driver;
#elif __QNX__
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct platform_device *device;
#endif
	/**
	 * init()- call when bpu hardware power/clock on
	 * @dev: could not be null, the extra device
	 *
	 * Return:
	 * * =0				- success
	 * * <0				- error code
	 */
	int32_t (*init)(struct device *dev);
	/**
	 * post_init()- call when bpu hardware inited
	 * @dev: could not be null, the extra device
	 *
	 * Return:
	 * * =0				- success
	 * * <0				- error code
	 */
	int32_t (*post_init)(struct device *dev);
	/**
	 * report()- report info when needed
	 * @dev: could not be null, the extra device
	 * @info: report infomation, which define appoint
	 * @data: report data if have, can be 0
	 * @error: 0,no error; not 0, error happen
	 *
	 * Return:
	 * * =0				- report success
	 * * <0				- error code
	 */
	int32_t (*report)(struct device *dev, uint32_t info, uint64_t data, uint32_t error);
	/**
	 * deinit()- call when bpu hardware disable (before power/clock off)
	 * @dev: could not be null, the extra device
	 */
	void (*deinit)(struct device *dev);

	/**
	 * addition()- Additional operation
	 * @dev: could not be null, the extra device
	 * @arg: Customize arg
	 */
	void (*addition)(struct device *dev, uint32_t arg);
};

/**
 * @enum bpu_arch_t
 * @NO{S04E02C01}
 *
 * @var ARCH_UNKNOWN
 * unknow bpu arch
 * @var ARCH_BERNOULLI
 * bpu bernoulli arch
 * @var ARCH_BAYES
 * bpu bayes arch
 * @var ARCH_B30
 * bpu nash arch
 */

typedef enum bpu_arch_t {
    ARCH_UNKNOWN = 0,
	ARCH_BERNOULLI,
	ARCH_BAYES,
	ARCH_NASH,
	ARCH_MAX,
} bpu_arch_t;

typedef struct {
} bernoulli_feat_t;

typedef bernoulli_feat_t bayes_feat_t;

typedef struct {

} nash_feat_t;

typedef union {
	bernoulli_feat_t bernoulli;
	bayes_feat_t bayes;
	nash_feat_t nash;
} bpu_hw_feat_t;

/**
 * @struct bpu_hw_ops_t
 * struct for bpu hardware operations
 * @NO{S04E02C01}
 *
 * @var bpu_hw_ops_t::enable
 * enable bpu hardware
 * @var bpu_hw_ops_t::disable
 * disable bpu hardware
 * @var bpu_hw_ops_t::reset
 * reset bpu hardware
 * @var bpu_hw_ops_t::set_clk
 * if set clock need special slow, define the callback
 * @var bpu_hw_ops_t::set_volt
 * if set voltage need special slow, define the callback
 * @var bpu_hw_ops_t::write_task
 * write task data to bpu hardware to process
 * @var bpu_hw_ops_t::read_task
 * read task processed infomation from bpu hardware
 * @var bpu_hw_ops_t::cmd
 * support some misc command for software use bpu hardware
 * @var bpu_hw_ops_t::debug
 * for debug bpu hardware information
 */
typedef struct bpu_hw_ops_t {
	int32_t (*enable)(bpu_core_hw_inst_t *);
	int32_t (*disable)(bpu_core_hw_inst_t *);
	int32_t (*reset)(bpu_core_hw_inst_t *);
	int32_t (*set_clk)(const bpu_core_hw_inst_t *, uint64_t);
	int32_t (*set_volt)(const bpu_core_hw_inst_t *, int32_t);
	int32_t (*write_task)(const bpu_core_hw_inst_t *, struct bpu_task *task, uint32_t);
	int32_t (*read_task)(const bpu_core_hw_inst_t *, uint32_t *, uint32_t *);
	int32_t (*cancel_task)(const bpu_core_hw_inst_t *, struct bpu_task *task);
	int32_t (*cmd)(bpu_core_hw_inst_t *, uint32_t, uint64_t);
	int32_t (*debug)(const bpu_core_hw_inst_t *, bpu_core_fw_debug_t *, void *, uint32_t);
} bpu_hw_ops_t;

/**
 * @struct bpu_hw_io_t
 * struct for bpu hardware io instance
 * @NO{S04E02C01}
 *
 * @var bpu_hw_io_t::version
 * the version of the hw io, if not match with bpu framework, can not use
 * @var bpu_hw_io_t::prio_num
 * the hardware support prio number
 * @var bpu_hw_io_t::prio_offset
 * the bit shift for hw use the prio level
 * @var bpu_hw_io_t::task_version
 * the support bpu task version
 * @var bpu_hw_io_t::task_size
 * the support bpu task data size
 * @var bpu_hw_io_t::task_capacity
 * the capacity of the bpu hw for write bpu task data
 * @var bpu_hw_io_t::task_max
 * the max task id value
 * @var bpu_hw_io_t::arch
 * the bpu hardware architecture
 * @var bpu_hw_io_t::feat
 * the special infomation of diff arch
 * @var bpu_hw_io_t::ops
 * bpu hardware operations
 */
typedef struct bpu_hw_io_t {
	uint32_t version;
	uint16_t prio_num;
	uint16_t prio_offset;
	uint32_t task_version;
	uint32_t task_size;
	uint32_t task_capacity;
	uint32_t task_id_max;
	bpu_arch_t arch;
	bpu_hw_feat_t feat;
	bpu_hw_ops_t ops;
} bpu_hw_io_t;

int32_t bpu_hw_io_register(bpu_hw_io_t *hw_io);
int32_t bpu_hw_io_unregister(bpu_hw_io_t *hw_io);

extern struct bpu *g_bpu;
#ifdef __linux__
extern struct class bpu_class;
#endif

void bpu_task_clear(struct bpu_task *task);
void bpu_task_bypass_clear(struct bpu_task *task);
int32_t bpu_write_with_user(struct bpu_core *core,
			struct bpu_user *user,
			const char __user *buf, size_t len);
int32_t bpu_read_with_user(struct bpu_core *core,
			struct bpu_user *user,
			const char __user *buf, size_t len);

struct bpu_user *bpu_get_user(struct bpu_task *task,
		const osal_list_head_t *user_list);


/**
 * bpu_get_task_group() - get native group id from integrated id
 * @raw_id: integrated id
 *
 * value bit choose, group id is low 16bits
 *
 * Return: group id
 */
static inline uint32_t bpu_group_id(uint32_t raw_id)
{
	return raw_id & 0xFFFFu;
}

/**
 * bpu_get_task_group() - get native user id from integrated id
 * @raw_id: integrated id
 *
 * value bit choose, user id is high 16bits
 *
 * Return: user id
 */
static inline uint32_t bpu_group_user(uint32_t raw_id)
{
	return raw_id >> 16u;
}

/* register core apis */
int32_t bpu_core_register(struct bpu_core *core);
void bpu_core_unregister(struct bpu_core *core);
void bpu_core_config_fw_range(struct bpu_core *core);
int32_t bpu_write_task_to_core(struct bpu_core *core,
		struct bpu_task *bpu_task, uint32_t offpos);
bool bpu_core_is_online(const struct bpu_core *core);

/* statusis apis */
uint64_t bpu_get_time_point(void);
uint32_t bpu_ratio(struct bpu *bpu);
uint32_t bpu_task_group_ratio(struct bpu_task_group *group);
uint32_t bpu_user_ratio(struct bpu_user *user);
int32_t bpu_check_task_run_time(struct bpu_core *core,
		struct bpu_task_run_time *task_run_time);
uint64_t bpu_core_bufferd_time(struct bpu_core *core, uint32_t level);
void bpu_core_bufferd_time_notify(struct bpu_core *core, uint32_t level, uint64_t time);
uint64_t bpu_core_last_done_time(struct bpu_core *core);

/* sched apis*/
int32_t bpu_sched_start(struct bpu *bpu);
void bpu_sched_stop(struct bpu *bpu);
void bpu_core_update(struct bpu_core *core, struct bpu_task *task);
uint32_t bpu_core_ratio(struct bpu_core *core);
void bpu_sched_seed_update(void);
int32_t bpu_sched_recover_core(struct bpu_core *core);
int32_t bpu_sched_recover_core_index(int32_t index);
uint64_t bpu_fw_heartbeat_timestamp(int32_t index);

/* ctrl apis */
int32_t bpu_stat_reset(struct bpu *bpu);
#ifdef __linux__
/* bpu state notifier notify */
int32_t bpu_notifier_notify(uint64_t val, void *v);
#endif
int32_t bpu_memory_allocate(size_t size, uint64_t *paddr,
		void **vaddr, uint64_t *handle);
int32_t bpu_memory_free(size_t size, uint64_t paddr,
		void *vaddr, uint64_t handle);

int32_t bpu_iommu_map_ion_fd(struct device *dev, struct ion_dma_buf_data *dma,
	int32_t fd, int32_t iommu_prot);
void bpu_iommu_unmap_ion_fd(struct device *dev, struct ion_dma_buf_data *dma);

uint16_t bpu_core_avl_cap(struct bpu_core *core);

/* sys apis */
int32_t bpu_sys_system_init(struct bpu *bpu);

int32_t bpu_core_create_sys(struct bpu_core *core);
#ifdef __linux__
void bpu_core_discard_sys(struct bpu_core *core);
#else
void bpu_core_discard_sys(const struct bpu_core *core);
#endif
void bpu_core_resume_debug(struct bpu_core *core);
int32_t bpu_core_msg_init(struct bpu_core *core);
void bpu_core_msg_deinit(struct bpu_core *core);


#ifdef __linux__
int32_t bpu_extra_ops_register(struct bpu_extra_ops *ops);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
void bpu_extra_ops_unregister(const struct bpu_extra_ops *ops);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
void bpu_extra_ops_report(struct bpu_core_hw_inst_t *hw_core, uint32_t info, uint64_t data, uint32_t error);

#ifdef CONFIG_FAULT_INJECTION_ATTR
int bpu_core_fault_injection_store(struct device *dev,
		const char *buf, size_t len);
int bpu_core_fault_injection_show(struct device *dev,
		char *buf, size_t len);
#endif

#else

int32_t bpu_extra_ops_register(struct bpu_extra_ops *ops, int (*probe)(struct platform_device *pdev));
#endif
void bpu_sys_system_exit(const struct bpu *bpu);
int32_t bpu_property_read_u32(const struct device_node *np,
		const char *propname,
		u32 *out_value);
struct resource *bpu_get_resource_byname(struct platform_device *dev,
					      const char *name);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
void bpu_extra_ops_unregister(const struct bpu_extra_ops *ops);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
void bpu_extra_ops_report(struct bpu_core_hw_inst_t *hw_core, uint32_t info, uint64_t data, uint32_t bpu_error);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
void *bpu_drv_thread(void *arg);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
void *bpu_core_thread(void *arg);


void bpu_error_report(struct bpu_core *core, uint16_t file_no, uint16_t line_no, const char *fmt, ...);

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS] ## violation reason SYSSW_V_20.10_01
#define bpu_pr_err(fmt, ...) bpu_error_report(NULL, DIAG_ID, __LINE__, pr_fmt(fmt), ##__VA_ARGS__)
#define bpu_dev_err(core, fmt, ...) bpu_error_report((core), DIAG_ID, __LINE__, pr_fmt(fmt), ##__VA_ARGS__)

int bpu_fw_dumpmem(void);

void bpu_core_exception_event(int32_t core_index, uint32_t err_code);



#ifdef __QNX__
#define poll_table struct poll_table_struct
#define LOGLEVEL_ERR 0
struct kobj_attribute {
	struct attribute attr;
	ssize_t (*show)(struct kobject *kobj, struct kobj_attribute *attr,
			char *buf);
	ssize_t (*store)(struct kobject *kobj, struct kobj_attribute *attr,
			 const char *buf, size_t count);
};

static inline int mutex_lock_interruptible(osal_mutex_t *lock)
{
	osal_mutex_lock(lock);
	return 0;
}

static inline int device_add_group(struct device *dev,
					const struct attribute_group *grp)
{
	const struct attribute_group *groups[] = { grp, NULL };

	return  sysfs_create_groups(&dev->kobj, groups);
}

static inline void device_remove_group(struct device *dev,
				       const struct attribute_group *grp)
{
	const struct attribute_group *groups[] = { grp, NULL };

	return sysfs_remove_groups(&dev->kobj, groups);
}
static inline void bus_unregister(struct bus_type *bus)
{
	// printf("$$$$$$ ERROR: %s not implemented\n", __func__);
}
static void inline sysfs_remove_link(struct kobject *kobj, const char *name)
{
	// printf("$$$$$$ ERROR: %s not implemented\n", __func__);
}

struct device *bpu_stl_so_init(void);
unsigned long find_next_zero_bit(const unsigned long *bitmap, unsigned long bits, unsigned long start);
void dev_vprintk_emit(int level, const struct device *dev,
		     const char *fmt, va_list args);
void vprintk_emit(int facility, int level,
			    void* dev_info,
			    const char *fmt, va_list args);
struct file* filp_open(const char *filename, int flags, umode_t mode);
int filp_close(struct file *fp, ...);
ssize_t kernel_write(struct file *fp, const void *buf, size_t count, loff_t *pos);
typedef struct {
	iofunc_notify_t notify[3];
} os_poll_wait_t;
static inline void os_poll_wait_init(os_poll_wait_t *poll_wait)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	IOFUNC_NOTIFY_INIT(poll_wait->notify);
}

static inline void os_poll_wait_wake(os_poll_wait_t *poll_wait)
{
	iofunc_notify_trigger(poll_wait->notify, 1, IOFUNC_NOTIFY_INPUT);
}
void init_default_attr(pthread_attr_t *attr);
#endif

#endif //__BPU_H__
