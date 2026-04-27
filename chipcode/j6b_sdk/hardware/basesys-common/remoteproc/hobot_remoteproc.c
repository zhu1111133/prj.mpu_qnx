/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hobot_remoteproc.c
 *
 * @NO{S05E05C01}
 * @ASIL{B}
 */
#if defined __linux__
#include <linux/platform_device.h>
#include <linux/of_platform.h>
#include <linux/of_address.h>
#include <linux/dma-mapping.h>
#include <linux/interrupt.h>
#include <linux/clk.h>
#include <linux/clk-provider.h>
#include <linux/proc_fs.h>
#include <linux/fs.h>
#include <linux/seq_file.h>
#include <linux/delay.h>
#include <linux/hwspinlock.h>
#include <linux/remoteproc.h>
#include <linux/mailbox_client.h>
#include <linux/mailbox_controller.h>
#include <linux/path.h>
#include <linux/namei.h>
#include <linux/regmap.h>
#include <linux/pm_runtime.h>
#include <linux/reset.h>
#include <linux/mfd/syscon-ipc.h>
#include <linux/kfifo.h>
#include "hobot_rpmsg.h"
#include "hobot_remoteproc.h"
#include "remoteproc_internal.h"
#include "mbox_platform.h"
#include "hobot-irq-router.h"
#include <linux/kthread.h>
#include <linux/hobot_diag.h>
#include <syscon/syscon-tee.h>
#include <linux/ktime.h>
#include "hb_hwspinlock_reset.h"
#endif

#if defined __QNX__
#include <osal.h>
#include <mbox_os.h>
#include <ipc_os.h>
#include <regmap.h>
#include <hobot_diag.h>
#include <hobot_rpmsg.h>
#include <hobot_remoteproc_compat_qnx.h>
#include <hobot-irq-router.h>
#include <remoteproc/remoteproc.h>
#include <remoteproc/firmware.h>
#if defined CONFIG_HOBOT_VDSP_STL
#include <hobot_diag.h>
#include <hobot_diag_id.h>
#endif
#include <osal.h>
#include "hobot_remoteproc.h"
#include "of_fdt_int.h"
#include "hb_powman.h"
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
// to support boot multi(0/1) vdsp core with one fw
#define CONFIG_HOBOT_VDSP_CUSTOM_LOAD 1
#endif

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define IRQ_ROUTER_SUBSYS ROUTER_NOCSYS_ENUM
#define HOBOT_VDSP_PWAIT_OFFSET		(0x68U)
#else
#define IRQ_ROUTER_SUBSYS ROUTER_CPUSYS_ENUM
#endif

#if defined __QNX__
#define CONFIG_HOBOT_VDSP_FEATURE_INTR_VERIFY
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define VDSP_SW_TRIG_ROUTE_ID_DEFAULT (0)
#else
#define VDSP_SW_TRIG_ROUTE_ID_DEFAULT (3)
#endif
#endif

#define HB_REMOTEPROC_DRV_VERSION "1.0.0"
#define HB_DSP_FW_COMP_MAJOR 1
#define HB_DSP_FW_COMP_MINOR 4

#define VDSP0_DEV_IDX				(0)
#define VDSP1_DEV_IDX				(1)

#define AON_SRAM_VDSP_FCHM_ERR_DISABLED_VAL	(0xdeadbeef)
#define AON_SRAM_VDSP_FCHM_ERR_EN_VAL		(0xbeefdead)
#define VDSP_FCHM_ERR_EN_TIMEOUT_COUNT		(10)
#define VDSP_FCHM_ERR_EN_TIMEOUT_TIME_MS	(10)
#define VDSP_TIMEOUT_ERR			(65535)

#define VDSP_RPMSG_CONNECT_TIMEOUT_MS		(rpmsg_connect_timeout_ms)
#define VDSP_SLEEP_TIMEOUT			(2000)
#define VDSP_COREDUMP_TIMEOUT			(500)
#define VDSP_RESET_COUNT_TIMEOUT		(10000)
#define VDSP_RPMSG_RECV_TIMEOUT		(500)

#define VDSP_BOOT_MODE_SYNC			(-1)
#define VDSP_BOOT_MODE_ASYNC			(0)

#define VDSP_PATH_SIZE				(256U)
#define VDSP_PATHNAME_SIZE			(512U)

#define MAX_R_INDEX_NUM				(16U)
/**< mbox wait time for ack*/
#define MBOX_TIMEOUT				(VDSP_COREDUMP_TIMEOUT)
/**< mbox sync & sleep wait ack*/
#define MBOX_TRANS_FLAGS			(0x1U)
#define RPMSG_SIZE				(32U)

#define VDSP_CORE_RESET_ASSERT			(1U)
#define VDSP_CORE_RESET_DEASSERT		(0U)

#define VDSP_CLK_ENABLE				(1U)
#define VDSP_CLK_DISABLE			(0U)

#define VDSP_CTRL_FIFO_ITEM_CNT			(5U)
#define VDSP_STL_RESET_WAIT_TIMEOUT 		(5000U)

#define VDSP_SYSREG_SOFT_RST_OFFSET		(4U)
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define VDSP_SYSREG_SOFT_RST_DEFAULT		(0xffff)
#define VDSP_SYSREG_SOFT_RST_RELEASE		(0x0)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define VDSP_SYSREG_SOFT_RST_DEFAULT		(0x9)
#define VDSP_SYSREG_SOFT_RST_RELEASE		(0x8)
#endif
#define VDSP_RPMSG_VRING_RX_SIZE		(0x200) // rx ring size = 16 * 32

/* l2 fchm err code */
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP
#define ERR_CODE_WWDT_RESETREQ_ERR		(18U)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define ERR_CODE_WWDT_RESETREQ_ERR		(28U)
#else
#define ERR_CODE_WWDT_RESETREQ_ERR		(14U)
#endif

/**< vdsp heartbeat */
#define VDSP_HEARTBEAT_CTRL_TIMEOUT		(200)   // unit: ms
#define VDSP_HEARTBEAT_INTERVAL_DEFAULT		(100)  // unit: ms
#define VDSP_HEARTBEAT_LOST_CNT_LIMIT_DEFAULT	(7)
#define VDSP_HEARTBEAT_TIMEOUT_DEFAULT \
	((VDSP_HEARTBEAT_INTERVAL_DEFAULT) * (VDSP_HEARTBEAT_LOST_CNT_LIMIT_DEFAULT))

/**< vdsp bootdata */
#define VDSP_BOOTDATA_MAGIC (0xCCDDEEFFU)
#define VDSP_BOOTDATA_VERSION (0x02U)
#define VDSP_BOOT_TIMESYNC_CNT (10)
#define TIMESYNC_RETRY_LIMIT (10) // retry count limit
#define TIMESYNC_LATENCY_OFFSET (5000ll) //  offset, unit: ns
#define TIMESYNC_LATENCY_DEFALUT (8000ll) //  default, unit: ns

enum ipi_reason_type {
	IPI_REASON_RPMSG = 0x1u,
	IPI_REASON_DIAG_ERR = 0x2u,
	IPI_REASON_DIAG_HANDLE_STATUS = 0x4u,
	IPI_REASON_GPIO_MAP = 0x8u,
	IPI_REASON_BOOT_SYNC = 0x10u,
	IPI_REASON_LOG = 0x20u,
	IPI_REASON_DSP0_WDG = 0x40u,
	IPI_REASON_DSP1_WDG = 0x80u,
	IPI_REASON_SPI_BYPASS = 0x100u,
	IPI_REASON_DEBUG_CODE = 0x200u,
};

enum reserve_mem_type {
	RESERVE_MEM_TYPE_DDR  = 0,
	RESERVE_MEM_TYPE_IRAM0  = 1,
	RESERVE_MEM_TYPE_DRAM0  = 2,
	RESERVE_MEM_TYPE_DRAM1  = 3,
	RESERVE_MEM_TYPE_MAX  = 4,
};

enum vdsp_drv_timesync_type {
	VDSP_DRV_TIMESYNC_TYPE_MONOTIME = 0,
	VDSP_DRV_TIMESYNC_TYPE_BOOTTIME = 1,
};

/**
 * @enum timesync_ctrl_type
 * Define the descriptor of timesync ctrl type.
 * @NO{S05E05C01}
 */
enum timesync_ctrl_type {
	TIMESYNC_FORCE_UPDATE	= 0,	/**< force update time*/
	TIMESYNC_WAIT_UPDATE	= 1,	/**< wait timesync update notify*/
	TIMESYNC_DONE_UPDATE	= 2,	/**< timesync update done*/
	TIMESYNC_NONE		= 3,	/**< no timesync*/
};

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
enum vdsp_clk_type {
	VDSP_CLK_TYPE_BASE,
	VDSP_CLK_TYPE_MAX,
};
#endif

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct log_readindex_addr_pid {
	int32_t read_pid;
	uint32_t read_index;
};

struct debug_statistics {
	int32_t irq_handler_count;
};
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct rproc_ipc_ops {
	int32_t (*interrupt_judge)(void *priv);
	void (*trigger_interrupt)(void *priv);
	void (*clear_interrupt)(void *priv);
	void (*start_remoteproc)(void *priv);
	void (*release_remoteproc)(void *priv);
	void (*pre_load_remoteproc)(void *priv);
	void (*pre_stop_remoteproc)(void *priv);
	void (*unprepare_remoteproc)(void *priv);
};

enum vdsp_ctrl_cmd {
	E_VDSP_CTRL_CMD_NONE = 0,
	E_VDSP_CTRL_CMD_BOOT,
	E_VDSP_CTRL_CMD_SHUTDOWN,
	E_VDSP_CTRL_CMD_RESET,
	E_VDSP_CTRL_CMD_COREDUMP,
	E_VDSP_CTRL_CMD_STL_RESET,
};

struct vdsp_ctrl_evt_t {
	enum vdsp_ctrl_cmd ctrl_cmd;
	uint32_t seq;
	ktime_t create_time;
	ktime_t do_begin_time;
	ktime_t do_end_time;
	void *priv_data;
	uint32_t param1;
};

// heartbeat
enum vdsp_heartbeat_diag_state {
	E_HEARTBEAT_DIAG_STATE_NORMAL = 0,
	E_HEARTBEAT_DIAG_STATE_LOST = 1,
};

struct vdsp_heartbeat_t {
	bool enable;
	uint8_t stopping;
	struct mutex lock;
	char rpmsg_srvname[32];
	struct rpmsg_handle *heartbeat_rpmsg_handle;
	struct task_struct *heartbeat_task;
	uint32_t heartbeat_cnt_latest_recv;
	uint32_t heartbeat_cnt_lost;
	enum vdsp_heartbeat_diag_state diag_state;
};

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
struct vdsp_litemmu_fusa_wa_t {
	uint32_t litemmu_fusa_wa_flag;
	uint32_t vdsp_core_litemmu_addr;
	uint32_t vdsp_idma_litemmu_addr;
	uint32_t mask_offset;
	uint32_t status_offset;
	uint32_t pwd_offset;
	uint32_t mask_bits;
	uint32_t default_pwd;
	uint32_t enable_pwd;
	void __iomem *core_litemmu_addr;
	void __iomem *idma_litemmu_addr;
};
#endif

/**
 * @struct hobot_rproc_vdsp_pdata
 * @brief Define hobot remote processor private data struct
 * @NO{S05E05C01}
 */
struct hobot_rproc_vdsp_pdata {
	struct rproc *hbrproc;				/*rproc handle*/
	int32_t device_index;				/*dev index*/
	char *fwpathname;				/* vdsp firmware path & name */
	void __iomem *mem_reserved[RESERVE_MEM_TYPE_MAX];/*vdsp reserve mem*/
	u32 mem_reserved_size[RESERVE_MEM_TYPE_MAX];	/*vdsp reserve mem size*/

	int32_t irq_wwdt_early_reset;			/*wwdt early reset irq number*/
	int32_t is_wwdt_enable;				/*wwdt early reset irq flag*/
	int32_t irq_sw0_trig_int;			/*vdspsys trig cpu irq number*/
	int32_t irq_sw0_trig_int_mismatch;		/*vdspsys trig cpu irq mismatch fusa report flag*/
	uint32_t irq_sw_trig_route_id;			/*vdspsys trig irq route number*/
	struct reset_control *vdsp_rst;			/*reset*/
	struct clk *dsp_clk;				/*vdsp clk*/
	uint32_t clock_max_freq;			/*vdsp max clock freq*/
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	uint32_t clock_low_freq;			/*vdsp low clock freq*/
#endif
	struct mbox_client mclient_boot;		/*vdsp mbox client for boot sync*/
	struct mbox_chan *mchan_boot;			/*vdsp mbox channel for boot sync*/
	struct mbox_client mclient_rpmsg;		/*vdsp mbox client for rpmsg*/
	struct mbox_chan *mchan_rpmsg;			/*vdsp mbox channel for rpmsg*/
	struct mbox_client mclient_log;			/*vdsp mbox client for log*/
	struct mbox_chan *mchan_log;			/*vdsp mbox channel for log*/
#ifdef __linux__
	spinlock_t rpmsg_kick_lock;			/*vdsp mbox kick lock for rpmsg*/
#else
	osal_spinlock_t rpmsg_kick_lock;			/*vdsp mbox kick lock for rpmsg*/
#endif
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct rproc_ipc_ops ipc_ops;			/*ipc memory operations*/

	uint32_t vdsp_iram0_map_addr;			/*vdsp reserve mem: iram*/
	uint32_t vdsp_iram0_size;			/*vdsp reserve mem: iram size*/
	uint32_t vdsp_dram0_map_addr;			/*vdsp reserve mem: dram0*/
	uint32_t vdsp_dram0_size;			/*vdsp reserve mem: dram0 size*/
	uint32_t vdsp_dram1_map_addr;			/*vdsp reserve mem: dram1*/
	uint32_t vdsp_dram1_size;			/*vdsp reserve mem: dram1 size*/
	uint32_t vdsp_ddr_addr;				/*vdsp reserve mem: ddr*/
	uint32_t vdsp_ddr_size;				/*vdsp reserve mem: ddr size*/

	uint32_t should_stop;				/*work stop identification*/
	uint32_t fix_map_mode;				/*whether use fix map mode*/

	struct rpmsg_handle *vdsp_dev_handle;		/*rpmsg handler for vdsp*_device_op*/
	struct mutex vdsp_dev_handle_lock;			/*rpmsg handler lock for vdsp*_device_op*/
	char vdsp_device_server[32];			/*server name for vdsp*_device_op*/

#ifdef CONFIG_HOBOT_VDSP_STL
	struct rpmsg_handle *vdsp_diag_handle;		/*rpmsg handler for vdsp*_acore_diag_errcode*/
	struct task_struct *diag_task_vdsp;	/*thread for vdsp*_acore_diag_errcode*/
	char vdsp_diag_server[32];			/*server name for vdsp*_acore_diag_errcode*/
	char vdsp_diag_threadname[32];			/*thread name for vdsp*_acore_diag_errcode*/
#endif

	struct workqueue_struct *wq_vdsp_ctrl;		/*vdsp ctrl: singlethread workqueue*/
	struct work_struct work_vdsp_ctrl;		/*vdsp ctrl: work*/
	wait_queue_head_t vdsp_ctrl_evt_fifo_event_queue;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	DECLARE_KFIFO(vdsp_ctrl_evt_fifo, struct vdsp_ctrl_evt_t, roundup_pow_of_two(VDSP_CTRL_FIFO_ITEM_CNT));
	struct ratelimit_state reset_ratelimit_state;

	struct mutex mutex_boot;			/*boot mutex*/
	uint32_t boot_state;				/*boot state*/
	int32_t wait_timeout;				/*boot timeout*/
	struct completion completion_boot;		/*sync between interrupt & boot work*/
	struct work_struct work_async_boot;		/*boot async work*/
	struct workqueue_struct *wq_async_boot;		/*boot async singlethread workqueue*/
	struct completion completion_async_poll;	/*sync between boot async work & vdsp poll*/
	int32_t async_boot_running_flag;			/*boot async flag*/

	struct completion completion_vdspsleep;		/* vdsp sleep sync to acore */

	void __iomem *log_addr_va;			/*log: share mem virtual address*/
	u32 log_size;					/*log: share mem size*/
	struct hwspinlock *shm_log_lock;		/*log: share mem hwspinlock*/
	uint32_t shm_log_use_hwspin;			/*log: share mem hwspinlock use flag*/
	struct mutex mutex_log_read;			/*log: read mutex*/
	struct completion completion_log;		/*log: sync between vdsp log & log show*/
	atomic_long_t log_write_index;			/*log: write index*/
	struct log_readindex_addr_pid r_index_array[MAX_R_INDEX_NUM]; /*log: read index array*/
#ifdef __linux__
	spinlock_t r_index_lock;			/*log: read index lock*/
#else
	osal_spinlock_t r_index_lock;			/*log: read index lock*/
#endif

	struct proc_dir_entry *top_entry;		/*proc filesystem top entry*/
	struct proc_dir_entry *info_entry;		/*proc filesystem info entry*/
	struct proc_dir_entry *statistics_entry;	/*proc filesystem statistics entry*/
	struct debug_statistics statistics;		/*debug statistics info*/

	struct regmap *vdsp_regmap;			/*regmap handled*/
	uint32_t cvsysapb_reg_regoffset_clk_gate_en;	/*sysapb clk_gate_en register offset*/
	uint32_t cvsysapb_reg_value_clk_gate_en;	/*sysapb clk_gate_en default value*/
	uint32_t cvsysapb_reg_regoffset_altresetvec;	/*sysapb altresetvec register offset*/
	uint32_t cvsysapb_reg_value_altresetvec;	/*sysapb altresetvec default value*/
	uint32_t cvsysapb_reg_regoffset_ctl_status;	/*sysapb ctl_status register offset*/
	uint32_t cvsysapb_reg_value_ctl_status;		/*sysapb ctl_status default value*/
	uint32_t cvsysapb_reg_bitoffset_ctl_runstall;	/*sysapb ctl_status runstall bit offset*/

	void __iomem *cvsysapb_fchm_reg_va_vdsp;	/*sysapb-fchm register base virtual address*/
	void __iomem *cvsysapb_erm_reg_va_vdsp;		/*sysapb-erm register base virtual address*/
	uint16_t module_id;				/*vdsp stl module id*/
	uint32_t vdsp_boot_flag;			/*vdsp boot flag*/
	uint32_t vdsp_is_stop_flag;			/*vdsp is stop flag*/
	uint32_t vdsp_coredump_flag;			/*vdsp is coredump flag*/
	uint32_t vdsp_started_by_user;			/*vdsp ctrl by user flag*/

	//stl
	uint32_t reset_count;				/*reset count for stl*/
	int64_t reset_fisrt_timeinms;			/*reset first time in ms for stl*/
	int64_t reset_current_timeinms;			/*reset current time in ms for stl*/

	struct vdsp_heartbeat_t vdsp_heartbeat;

	uint32_t ctrl_evt_seq;
	struct completion completion_ctrl;

	// notify support
	hb_vdsp_notifier vdsp_notifier;

	// pm
	bool stopped_by_pm;

	// ipc
	u32 ipc_rpmsg_pa;

	// store msg_mode request to fw bootargs
	uint32_t msg_mode_request;
	struct mutex mutex_msg_mode;

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	struct vdsp_litemmu_fusa_wa_t fusa_wa_data;
#endif
#ifdef __QNX__
	struct hb_powman *powman;
#endif
};

struct vdsp_time {
	uint32_t sec;
	uint32_t usec;
};

/**
 * Define the event struct of timesync
 */
typedef union timesync_event {
	uint32_t data[NUM_DATA];
	struct {
		union {
			uint32_t enable_flag;
			struct {
				uint32_t systime_enable_flag :1;
				uint32_t boottime_enable_flag :1;
				uint32_t monotime_enable_flag :1;
				uint32_t timesync_ctrl_flag :2;
			};
		};
		uint32_t systime_sec;
		uint32_t systime_nsec;
		uint32_t systime_diff;
		union {
			struct vdsp_time boottime;
			struct vdsp_time monotime;
		};
	};
}timesync_event;

struct vdsp_boot_data {
	uint32_t magic_code;
	uint32_t version;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	uint8_t boot_args[VDSP_BOOTARGS_SIZE];
	timesync_event ts;
};

#ifdef CONFIG_HOBOT_VDSP_STL
struct diag_vdsp_info {
	uint16_t vdsp_id;
	uint16_t event_id;
};
#endif

static struct hobot_rproc_vdsp_pdata *g_vdsp0_pdata = NULL;
static struct hobot_rproc_vdsp_pdata *g_vdsp1_pdata = NULL;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static bool autoboot __read_mostly;

static ktime_t g_timesync_avg_latency = TIMESYNC_LATENCY_DEFALUT;

//power domain debug
static bool rpm_enable = (bool)true;
module_param(rpm_enable, bool, 0444);
MODULE_PARM_DESC(rpm_enable, "enable runtime pm support");
// = vdsp wdt timeout(1s) + wdt isr handle cost(reserve 500ms)
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int rpmsg_connect_timeout_ms = 1500;
module_param(rpmsg_connect_timeout_ms, int, 0644);
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static bool fw_compitable_check = (bool)false;
module_param(fw_compitable_check, bool, 0644);
MODULE_PARM_DESC(fw_compitable_check, "fw version compitable check enable flag");

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
char vdsp_bootargs[VDSP_BOOTARGS_SIZE];
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
module_param_string(bootargs, vdsp_bootargs, sizeof(vdsp_bootargs), 0644);

// control heartbeat policy on/off
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
bool g_heartbeat_enable = (bool)false;
// control heartbeat reset vdsp on/off
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static bool g_heartbeat_need_reset = (bool)true;
// heartbeat interval
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t g_heartbeat_interval = VDSP_HEARTBEAT_INTERVAL_DEFAULT;
// heartbeat lost cnt limit
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t g_heartbeat_lost_cnt_limit = VDSP_HEARTBEAT_LOST_CNT_LIMIT_DEFAULT;
// reset ratelimit
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static bool g_reset_ratelimit_enable = (bool)false;

module_param_named(heartbeat_enable, g_heartbeat_enable, bool, 0644);
#if 0
module_param_named(heartbeat_need_reset, g_heartbeat_need_reset, bool, 0644);
module_param_named(heartbeat_interval, g_heartbeat_interval, uint, 0644);
module_param_named(heartbeat_lost_cnt_limit, g_heartbeat_lost_cnt_limit, uint, 0644);
module_param_named(reset_ratelimit_enable, g_reset_ratelimit_enable, bool, 0644);
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static enum vdsp_drv_timesync_type g_drv_timesync_type = VDSP_DRV_TIMESYNC_TYPE_MONOTIME;
module_param_named(timesync_type, g_drv_timesync_type, uint, 0644);

static int32_t hobot_remoteproc_shutdown_vdsp_nolock(int32_t dsp_id);
static int32_t vdsp_wait_ipc_connect(struct rproc *rproc_vdsp);
static int32_t hb_rpmsg_disconnect_server_close(struct rpmsg_handle *handle);
static int32_t hb_rpmsg_disconnect_server_free(struct rpmsg_handle *handle);
static int32_t hobot_remoteproc_boot_vdsp_common(int32_t dsp_id, int32_t timeout, const char *total_path);

#ifdef __QNX__
static int32_t hobot_rproc_vdsp_resume(struct device *dev);
static int32_t hobot_rproc_vdsp_suspend(struct device *dev);
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct hb_powman_pm_ops remoteproc_pm_ops = {
	.suspend = hobot_rproc_vdsp_suspend,
	.resume = hobot_rproc_vdsp_resume,
};
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static void hobot_disable_litemmu_fusa(struct hobot_rproc_vdsp_pdata *pdata);
static void hobot_enable_litemmu_fusa(struct hobot_rproc_vdsp_pdata *pdata);
#endif
/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief get vdsp private data
 *
 * @param[in] dsp_id: vdsp id
 *
 * @retval hobot_rproc_vdsp_pdata: succeed
 * @retval NULL: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct hobot_rproc_vdsp_pdata * get_vdsp_pdata(int32_t dsp_id)
{
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	if (VDSP0_DEV_IDX == dsp_id) {
		pdata = g_vdsp0_pdata;
	} else if (VDSP1_DEV_IDX == dsp_id) {
		pdata = g_vdsp1_pdata;
	} else {
		pr_err("%s vdsp id is wrong, dsp_id = %d.\n", __func__, dsp_id);
	}

	return pdata;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_remoteproc_set_notifier(int32_t dsp_id, hb_vdsp_notifier notifier)
{
	int32_t ret = -EINVAL;

	struct hobot_rproc_vdsp_pdata *pdata = get_vdsp_pdata(dsp_id);
	if (NULL != pdata) {
		pdata->vdsp_notifier = notifier;
		ret = 0;
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_remoteproc_set_notifier);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
const char* hobot_remoteproc_vdsp_notification_str(struct hb_vdsp_notification *notification)
{
	uint64_t i = 0;
	const char *type_str = "unknown";

	const struct {
		enum hb_vdsp_notification_type type;
		const char *type_str;
	} tbl [] = {
		{HB_VDSP_NOTIFICATION_OFFLINE, "offline"},
		{HB_VDSP_NOTIFICATION_RUNNING, "running"},
	};
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (; i < ARRAY_SIZE(tbl); i++) {
		if (tbl[i].type == notification->type) {
			type_str = tbl[i].type_str;
			break;
		}
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (i == ARRAY_SIZE(tbl)) {
		pr_warn("unsupport notification type:%d\n", notification->type);
	}

	return type_str;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_remoteproc_vdsp_notification_str);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief get device_op rpmsg handle
 *
 * @param[in] dsp_id: vdsp id
 *
 * @retval rpmsg_handle: succeed
 * @retval NULL: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct rpmsg_handle *hb_get_rpmsg_handle(int32_t dsp_id)
{
	struct rpmsg_handle *localphandle = NULL;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s vdsp%d pdata is NULL\n", __func__, dsp_id);
		return NULL;
	}

	localphandle = pdata->vdsp_dev_handle;

	return localphandle;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_get_rpmsg_handle);/*PRQA S 0307*//*kernel macro*/

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct mutex *hb_get_rpmsg_handle_lock(int32_t dsp_id)
{
	struct mutex *localphandle_lock = NULL;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s vdsp%d pdata is NULL\n", __func__, dsp_id);
		return NULL;
	}

	localphandle_lock = &pdata->vdsp_dev_handle_lock;

	return localphandle_lock;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_get_rpmsg_handle_lock);

static int32_t proc_info_show(struct seq_file *m, void *v)
{
	struct hobot_rproc_vdsp_pdata *pdata =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_rproc_vdsp_pdata *)(m->private);

	seq_printf(m, "vdsp%d_info\n", pdata->device_index);
	seq_printf(m, "fix_map_mode = %d\n", pdata->fix_map_mode);
	seq_printf(m, "irq_wwdt_early_reset = %d\n", pdata->irq_wwdt_early_reset);

	return 0;
}

static ssize_t proc_info_write(struct file *pfile, const char __user *buffer,
size_t count, loff_t *ppos)
{
	// do nothing, prevent modifing hobot_rproc_pdata

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return count;
}

static int32_t proc_info_open(struct inode *pinode, struct file *pfile)
{
	return single_open(pfile, proc_info_show, pde_data(pinode));
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct proc_ops hbrproc_info_ops = {
//	.owner = THIS_MODULE,
	.proc_open = proc_info_open,
	.proc_read = seq_read,
	.proc_write = proc_info_write,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

static int32_t proc_statistics_show(struct seq_file *m, void *v)
{
	struct hobot_rproc_vdsp_pdata *pdata =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_rproc_vdsp_pdata *)(m->private);

	seq_printf(m, "vdsp%d_statistics\n", pdata->device_index);
	seq_printf(m, "irq_handler_count = %d\n",
	pdata->statistics.irq_handler_count);

	return 0;
}

static ssize_t proc_statistics_write(struct file *pfile,
const char __user *buffer, size_t count, loff_t *ppos)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	(((struct seq_file *)pfile->private_data)->private);

	memset(&pdata->statistics, 0, sizeof(pdata->statistics));

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	return count;
}

static int32_t proc_statistics_open(struct inode *pinode, struct file *pfile)
{
	return single_open(pfile, proc_statistics_show, pde_data(pinode));
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct proc_ops hbrproc_statistics_ops = {
//	.owner = THIS_MODULE,
	.proc_open = proc_statistics_open,
	.proc_read = seq_read,
	.proc_write = proc_statistics_write,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp proc init
 *
 * @param[in] pdev: platform device
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int32_t proc_node_init(struct platform_device *pdev)
{
	struct hobot_rproc_vdsp_pdata *pdata =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_rproc_vdsp_pdata *)(pdev->dev.driver_data);
	char str_proc_name[VDSP_PATH_SIZE] = {0};

	(void)snprintf(str_proc_name, sizeof(str_proc_name), "vdsp%d", pdata->device_index);
	// make top_entry
	pdata->top_entry = proc_mkdir(str_proc_name, NULL);
	if (NULL == pdata->top_entry) {
		dev_err(&pdev->dev, "vdsp%d create top_entry error\n", pdata->device_index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_create_top_entry;
	}

	// make info entry
	pdata->info_entry = proc_create_data("info", 0777,
	pdata->top_entry, &hbrproc_info_ops, pdata);
	if (NULL == pdata->info_entry) {
		dev_err(&pdev->dev, "vdsp%d create info_entry error\n", pdata->device_index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_create_info_entry;
	}

	// make statistics entry
	pdata->statistics_entry = proc_create_data("statistics", 0777,
	pdata->top_entry, &hbrproc_statistics_ops, pdata);
	if (NULL == pdata->statistics_entry) {
		dev_err(&pdev->dev, "vdsp%d create statistics_entry error\n", pdata->device_index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_create_statistics_entry;
	}

	return 0;

err_create_statistics_entry:
	remove_proc_entry("info", pdata->top_entry);
err_create_info_entry:
	remove_proc_entry(str_proc_name, NULL);
err_create_top_entry:
	return -EINVAL;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp proc deinit
 *
 * @param[in] pdev: platform device
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void proc_node_deinit(struct platform_device *pdev)
{
	struct hobot_rproc_vdsp_pdata *pdata =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_rproc_vdsp_pdata *)(pdev->dev.driver_data);
	char str_proc_name[VDSP_PATH_SIZE] = {0};

	(void)snprintf(str_proc_name, sizeof(str_proc_name), "vdsp%d", pdata->device_index);

	remove_proc_entry("statistics", pdata->top_entry);
	remove_proc_entry("info", pdata->top_entry);
	remove_proc_entry(str_proc_name, NULL);
}

static const char* vdsp_ctrl_cmd_to_str(enum vdsp_ctrl_cmd ctrl_cmd)
{
	static const struct {
		enum vdsp_ctrl_cmd cmd;
		const char *str;
	} tbl[] = {
		{E_VDSP_CTRL_CMD_NONE, "none"},
		{E_VDSP_CTRL_CMD_BOOT, "boot"},
		{E_VDSP_CTRL_CMD_SHUTDOWN, "shutdown"},
		{E_VDSP_CTRL_CMD_RESET, "reset"},
		{E_VDSP_CTRL_CMD_COREDUMP, "coredump"},
		{E_VDSP_CTRL_CMD_STL_RESET, "stl_reset"},
	};

	const char *ret = "unknown";
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (uint32_t i = 0; i < ARRAY_SIZE(tbl); i++) {
		if (tbl[i].cmd == ctrl_cmd) {
			ret = tbl[i].str;
			break;
		}
	}

	return ret;
}

static int32_t hobot_remoteproc_vdsp_ctrl_evt_in(
	struct hobot_rproc_vdsp_pdata *pdata, struct vdsp_ctrl_evt_t *evt)
{
	int32_t ret = 0;
	struct device *dev = &pdata->hbrproc->dev;
	wait_queue_head_t *evt_q = &pdata->vdsp_ctrl_evt_fifo_event_queue;
	uint32_t avail;

	spin_lock(&evt_q->lock);
	evt->seq = pdata->ctrl_evt_seq++;
	evt->create_time = ktime_get_boottime();
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	avail = kfifo_avail(&pdata->vdsp_ctrl_evt_fifo);

	if (avail < 1u) {
		ret = -1;
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
		kfifo_in(&pdata->vdsp_ctrl_evt_fifo, evt, 1);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		wake_up_locked(&pdata->vdsp_ctrl_evt_fifo_event_queue);
	}

	spin_unlock(&evt_q->lock);

	if (-1 == ret) {
		dev_err(dev, "ctrl cmd fifo is full\n");
	} else {
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		dev_dbg(dev, "vdsp ctrl put event seq:%d ctrl_cmd:%d(%s) avail:%d ctime:%lld.%03llds\n",
			evt->seq, evt->ctrl_cmd, vdsp_ctrl_cmd_to_str(evt->ctrl_cmd), avail,
			ktime_to_ms(evt->create_time) / 1000ll, ktime_to_ms(evt->create_time) % 1000ll);
	}

	return ret;
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t hobot_remoteproc_vdsp_ctrl_evt_out(
	struct hobot_rproc_vdsp_pdata *pdata, struct vdsp_ctrl_evt_t *evt)
{
	int32_t ret = 0;
	int32_t rc = 0;
	struct device *dev = &pdata->hbrproc->dev;
	wait_queue_head_t *evt_q = &pdata->vdsp_ctrl_evt_fifo_event_queue;

	spin_lock(&evt_q->lock);

	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_13_6_violation:SUPPRESS], ## violation reason SYSSW_V_13.6_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	rc = wait_event_interruptible_locked(
		pdata->vdsp_ctrl_evt_fifo_event_queue, (!kfifo_is_empty(&pdata->vdsp_ctrl_evt_fifo)));

	if (rc < 0) {
		ret = -1;
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		if (1u != kfifo_out(&pdata->vdsp_ctrl_evt_fifo, evt, 1u)) {
			ret = -2;
		}
	}

	spin_unlock(&evt_q->lock);

	if (-1 == ret) {
		dev_warn(dev, "wait vdsp ctrl event interrupted rc:%d\n", rc);
	}
	if (-2 == ret) {
		dev_err(dev, "kfifo_out failed rc:%d\n", rc);
	}

	return ret;
}

// heartbeat
static void vdsp_heartbeat_report_diag(struct hobot_rproc_vdsp_pdata *pdata, bool fail)
{
	int32_t ret;
	int32_t dsp_id = pdata->device_index;
	struct device *dev = &pdata->hbrproc->dev;
	uint16_t module_id[2] = {(uint16_t)ModuleId_Vdsp0, (uint16_t)ModuleId_Vdsp1};
	uint16_t event_id[2] = {(uint16_t)EventId_LostHeartErr, (uint16_t)EventId_LostHeartErr};
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
	struct diag_payload_t {
		uint32_t cnt_recv;
	} *diag_payload = (struct diag_payload_t*)&payload[0];

	diag_payload->cnt_recv = pdata->vdsp_heartbeat.heartbeat_cnt_latest_recv;
	ret = diag_send_event_software_payload(module_id[dsp_id], event_id[dsp_id],
		(uint8_t)NCF_LEVEL, (uint8_t)(fail ? EventStaFail : EventStaSuccess), payload);
	if (ret < 0) {
		dev_err(dev, "heartbeat diag_send_event_software_payload failed ret:%d\n", ret);
	}
}

static int32_t vdsp_heartbeat_rpmsgsend_enable_request(
	struct hobot_rproc_vdsp_pdata *pdata, uint8_t state)
{
	int32_t ret;
	struct device *dev = &pdata->hbrproc->dev;

	char send_msg[RPMSG_SIZE] = {};

	(void)snprintf(send_msg, sizeof(send_msg), "$heartbeat_enable_set %d %d", state, g_heartbeat_interval);
	ret = hb_rpmsg_send(pdata->vdsp_dev_handle, send_msg, (int32_t)sizeof(send_msg));
	if (ret < 0) {
		dev_err(dev, "rpmsg_send %s ret:%d\n", send_msg, ret);
		ret = -EFAULT;
	}

	return ret;
}

static int32_t vdsp_heartbeat_rpmsg_server_start(struct hobot_rproc_vdsp_pdata *pdata)
{
	int32_t ret = 0;
	int32_t ret_buf = 0;
	struct device *dev = &pdata->hbrproc->dev;

	mutex_lock(&pdata->vdsp_dev_handle_lock);
	(void)vdsp_heartbeat_rpmsgsend_enable_request(pdata, 1);
	ret = hb_rpmsg_recv_timeout(pdata->vdsp_dev_handle,
			(char *)&ret_buf, (int32_t)sizeof(ret_buf), VDSP_HEARTBEAT_CTRL_TIMEOUT);
	mutex_unlock(&pdata->vdsp_dev_handle_lock);
	if (ret < 0) {
		dev_err(dev, "heartbeat enable recv failed ret:%d\n", ret);
	} else {
		dev_info(dev, "heartbeat enable recv ret:%d\n", ret);
	}

	return ret;
}

static int32_t vdsp_heartbeat_rpmsg_server_stop(struct hobot_rproc_vdsp_pdata *pdata)
{
	int32_t ret = 0;
	struct device *dev = &pdata->hbrproc->dev;

	mutex_lock(&pdata->vdsp_dev_handle_lock);
	ret = vdsp_heartbeat_rpmsgsend_enable_request(pdata, 0);
	mutex_unlock(&pdata->vdsp_dev_handle_lock);
	if (ret < 0) {
		dev_err(dev, "heartbeat disable failed ret:%d\n", ret);
	}

	return ret;
}

static int32_t vdsp_heartbeat_connect_to_vdsp(struct hobot_rproc_vdsp_pdata *pdata)
{
	int32_t ret = 0;
	struct device *dev = &pdata->hbrproc->dev;
	struct vdsp_heartbeat_t *vdsp_heartbeat = &pdata->vdsp_heartbeat;
	const char *heartbeat_rpmsg_srvname = vdsp_heartbeat->rpmsg_srvname;

	mutex_lock(&vdsp_heartbeat->lock);

	(void)vdsp_heartbeat_rpmsg_server_start(pdata);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = hb_rpmsg_connect_server(heartbeat_rpmsg_srvname,
		RPMSG_F_BLOCK, VDSP_RPMSG_CONNECT_TIMEOUT_MS, &vdsp_heartbeat->heartbeat_rpmsg_handle);

	if (ret < 0) {
		dev_err(dev, "connect rpmsg server:%s failed ret:%d\n", heartbeat_rpmsg_srvname, ret);
	} else {
		dev_info(dev, "connect rpmsg server:%s done\n", heartbeat_rpmsg_srvname);
	}

	mutex_unlock(&vdsp_heartbeat->lock);

	return ret;
}

static int32_t vdsp_heartbeat_disconnect_to_vdsp(struct hobot_rproc_vdsp_pdata *pdata, uint8_t need_notify)
{
	int32_t ret = 0;
	struct vdsp_heartbeat_t *vdsp_heartbeat = &pdata->vdsp_heartbeat;

	mutex_lock(&vdsp_heartbeat->lock);

	if ((0u == vdsp_heartbeat->stopping) && (NULL != vdsp_heartbeat->heartbeat_rpmsg_handle)) {
		(void)hb_rpmsg_disconnect_server(vdsp_heartbeat->heartbeat_rpmsg_handle);
		vdsp_heartbeat->heartbeat_rpmsg_handle = NULL;
	}

	if (0u != need_notify) {
		ret = vdsp_heartbeat_rpmsg_server_stop(pdata);
	}

	mutex_unlock(&vdsp_heartbeat->lock);

	return ret;
}

static void  vdsp_heartbeat_diag_state_set(
	struct hobot_rproc_vdsp_pdata *pdata, enum vdsp_heartbeat_diag_state diag_state)
{
	struct device *dev = &pdata->hbrproc->dev;
	struct vdsp_heartbeat_t *heartbeat = &pdata->vdsp_heartbeat;

	if (diag_state == heartbeat->diag_state) {
		return;
	}

	heartbeat->diag_state = diag_state;
	vdsp_heartbeat_report_diag(pdata, (diag_state == E_HEARTBEAT_DIAG_STATE_LOST));
	if (g_heartbeat_need_reset && (E_HEARTBEAT_DIAG_STATE_LOST == diag_state)) {
		dev_warn(dev, "vdsp reset due to heartbeat lost\n");
		struct vdsp_ctrl_evt_t ctrl_evt = {E_VDSP_CTRL_CMD_RESET};
		hobot_remoteproc_vdsp_ctrl_evt_in(pdata, &ctrl_evt);
	}
}

static int32_t vdsp_heartbeat_run_policy(struct hobot_rproc_vdsp_pdata *pdata)
{
	int ret = 0;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	struct device *dev = &pdata->hbrproc->dev;
	struct vdsp_heartbeat_t *heartbeat = &pdata->vdsp_heartbeat;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	uint32_t cnt_latest_recv = heartbeat->heartbeat_cnt_latest_recv;
	uint32_t cnt_lost = heartbeat->heartbeat_cnt_lost;

	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(dev, "heartbeat cnt_lost:%d cnt_latest_recv:%d\n", cnt_lost, cnt_latest_recv);
	if (cnt_lost >= g_heartbeat_lost_cnt_limit) {
		vdsp_heartbeat_diag_state_set(pdata, E_HEARTBEAT_DIAG_STATE_LOST);
		ret = -1;
	} else {
		vdsp_heartbeat_diag_state_set(pdata, E_HEARTBEAT_DIAG_STATE_NORMAL);
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_LEVEL_01
static int32_t vdsp_heartbeat_thread_func(void *arg)
{
	int32_t ret;
	uint32_t heartbeat_cnt;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)arg;
	struct device *dev = &pdata->hbrproc->dev;
	struct vdsp_heartbeat_t *heartbeat = &pdata->vdsp_heartbeat;
	uint8_t skip_heartbeat_disconnect = 0u;
	uint8_t hearbeat_exit = 0u;

	dev_info(dev, "heartbeat thread started\n");

	ret = vdsp_heartbeat_connect_to_vdsp(pdata);
	if (ret < 0) {
		hearbeat_exit = 1u;
		skip_heartbeat_disconnect = 1u;
	}

	heartbeat->heartbeat_cnt_latest_recv = 0;
	heartbeat->heartbeat_cnt_lost = 0;

	while ((0u == hearbeat_exit) && !kthread_should_stop()) {
		ret = hb_rpmsg_recv_timeout(heartbeat->heartbeat_rpmsg_handle,
			(char *)&heartbeat_cnt, (int32_t)sizeof(heartbeat_cnt), (int32_t)g_heartbeat_interval);
		if (RPMSG_ERR_NOT_START_SERVER == ret) {
			dev_warn(dev, "heartbeart rpmsg_recv ret:%d\n", ret);
			skip_heartbeat_disconnect = 1u;
			hearbeat_exit = 1u;
		} else if (RPMSG_ERR_TIMEOUT == ret) {
			heartbeat->heartbeat_cnt_lost++;
			//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			dev_dbg(dev, "heartbeat rpmsg_recv ret:%d(%s) lost cnt(%d), latest(%d)\n",
				ret, hb_rpmsg_error_message(ret),
				heartbeat->heartbeat_cnt_lost, heartbeat->heartbeat_cnt_latest_recv);
			ret = vdsp_heartbeat_run_policy(pdata);
			if (ret < 0) {
				hearbeat_exit = 1u;
				dev_info(dev, "heartbeat lost thread will exit\n");
			}
		} else if (RPMSG_ERR_SIGNAL_STOP == ret) {
			hearbeat_exit = 1u;
		} else if (ret < 0) {
			dev_warn(dev, "heartbeart unsupport handling ret:%d\n", ret);
			hearbeat_exit = 1u;
		} else {
			heartbeat->heartbeat_cnt_lost = 0;
			heartbeat->heartbeat_cnt_latest_recv = heartbeat_cnt;
			vdsp_heartbeat_run_policy(pdata);
		}
	}

	if (0u == skip_heartbeat_disconnect) {
		(void)vdsp_heartbeat_disconnect_to_vdsp(pdata, 1u);
	}

	dev_info(dev, "heartbeat thread exit\n");

	return 0;
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_LEVEL_01
static int32_t vdsp_heartbeat_start(struct hobot_rproc_vdsp_pdata *pdata)
{
	int32_t ret = 0;
	struct task_struct *heartbeat_task;
	struct device *dev = &pdata->hbrproc->dev;
	struct vdsp_heartbeat_t *vdsp_heartbeat = &pdata->vdsp_heartbeat;

	mutex_lock(&vdsp_heartbeat->lock);

	if (NULL == vdsp_heartbeat->heartbeat_task) {
		heartbeat_task = kthread_run(
			vdsp_heartbeat_thread_func, pdata, "vdsp%d_Heartbeat", pdata->device_index);
		if (IS_ERR(heartbeat_task)) {
			dev_err(dev, "heartbeat create thread failed\n");
			ret = -EFAULT;
		} else {
			get_task_struct(heartbeat_task);
			vdsp_heartbeat->heartbeat_task = heartbeat_task;
		}
	} else {
		dev_warn(dev, "heartbeat thread is running\n");
	}

	mutex_unlock(&vdsp_heartbeat->lock);

	return ret;
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t vdsp_heartbeat_stop(struct hobot_rproc_vdsp_pdata *pdata)
{
	struct task_struct *heartbeat_task;
	struct device *dev = &pdata->hbrproc->dev;
	struct vdsp_heartbeat_t *vdsp_heartbeat = &pdata->vdsp_heartbeat;

	mutex_lock(&vdsp_heartbeat->lock);

	heartbeat_task = vdsp_heartbeat->heartbeat_task;

	if (NULL != heartbeat_task) {
		if (NULL != vdsp_heartbeat->heartbeat_rpmsg_handle) {
			dev_info(dev, "heartbeat disconnect rpmsg handle\n");
			(void)hb_rpmsg_disconnect_server_close(vdsp_heartbeat->heartbeat_rpmsg_handle);
		}

		dev_info(dev, "heartbeat thread(state:%d) start to stop\n", heartbeat_task->__state);
		vdsp_heartbeat->stopping = 1u;
#ifdef __linux__
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (task_is_running(heartbeat_task) || (TASK_NORMAL & heartbeat_task->__state))
#endif
		{

			dev_info(dev, "wait heartbeat thread stop\n");
			mutex_unlock(&vdsp_heartbeat->lock);
			(void)kthread_stop(heartbeat_task);
			mutex_lock(&vdsp_heartbeat->lock);
		}
		put_task_struct(heartbeat_task);
		vdsp_heartbeat->stopping = 0u;
		vdsp_heartbeat->heartbeat_task = NULL;
		dev_info(dev, "heartbeat thread stopped\n");

		if (NULL != vdsp_heartbeat->heartbeat_rpmsg_handle) {
			(void)hb_rpmsg_disconnect_server_free(vdsp_heartbeat->heartbeat_rpmsg_handle);
			vdsp_heartbeat->heartbeat_rpmsg_handle = NULL;
		}
	} else {
		dev_warn(dev, "heartbeat thread is not running\n");
	}

	mutex_unlock(&vdsp_heartbeat->lock);

	return 0;
}

static void vdsp_heartbeat_init(struct hobot_rproc_vdsp_pdata *pdata)
{
	struct vdsp_heartbeat_t *heartbeat = &pdata->vdsp_heartbeat;

	memset(heartbeat, 0, sizeof(*heartbeat));
	(void)snprintf(pdata->vdsp_heartbeat.rpmsg_srvname, sizeof(pdata->vdsp_heartbeat.rpmsg_srvname),
		"dcore%d_acore_heart", pdata->device_index);
	mutex_init(&heartbeat->lock);
	heartbeat->diag_state = E_HEARTBEAT_DIAG_STATE_NORMAL;
}

static void vdsp_heartbeat_deinit(struct hobot_rproc_vdsp_pdata *pdata)
{
	struct vdsp_heartbeat_t *heartbeat = &pdata->vdsp_heartbeat;

	heartbeat->diag_state = E_HEARTBEAT_DIAG_STATE_NORMAL;
	mutex_destroy(&(pdata->vdsp_heartbeat.lock));
}

static void coredump_path_fmt(int32_t dsp_id, char *str, size_t size, enum reserve_mem_type type, struct tm *localtm)
{
	uint64_t i = 0;
	const char *type_str = "unknown";

	const struct {
		enum reserve_mem_type type;
		const char *type_str;
	} tbl[] = {
		{RESERVE_MEM_TYPE_DDR, "ddr"},
		{RESERVE_MEM_TYPE_IRAM0, "iram"},
		{RESERVE_MEM_TYPE_DRAM0, "dram0"},
		{RESERVE_MEM_TYPE_DRAM1, "dram1"},
	};
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (; i < ARRAY_SIZE(tbl); i++) {
		if (tbl[i].type == type) {
			type_str = tbl[i].type_str;
			break;
		}
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (i == ARRAY_SIZE(tbl)) {
		pr_warn("vdsp%d coredump_path_fmt with unsupport type:%d\n", dsp_id, type);
	}

	(void)snprintf(str, size,
		"/log/coredump/vdsp%01d_%s_%04ld-%02d-%02d-%02d-%02d-%02d.hex",
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		dsp_id, type_str, (long)(localtm->tm_year+1900), localtm->tm_mon+1, localtm->tm_mday,
		localtm->tm_hour, localtm->tm_min, localtm->tm_sec);
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static void hobot_remoteproc_coredump_process(struct hobot_rproc_vdsp_pdata *pdata)
{
	struct file *fp[RESERVE_MEM_TYPE_MAX];
	struct timespec64 localcurrent_time;/*PRQA S 3334*/
	struct tm localtm;
	char file_name[RESERVE_MEM_TYPE_MAX][VDSP_PATH_SIZE];
	loff_t pos;
	int32_t ret;
	uint32_t i;
	ssize_t wsize;
	int32_t dsp_id = pdata->device_index;

	//ioremap iram dram0 dram1
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	pdata->mem_reserved[RESERVE_MEM_TYPE_IRAM0] = ioremap_np(pdata->vdsp_iram0_map_addr,
		pdata->vdsp_iram0_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	pdata->mem_reserved[RESERVE_MEM_TYPE_DRAM0] = ioremap_np(pdata->vdsp_dram0_map_addr,
		pdata->vdsp_dram0_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	pdata->mem_reserved[RESERVE_MEM_TYPE_DRAM1] = ioremap_np(pdata->vdsp_dram1_map_addr,
		pdata->vdsp_dram1_size);
	if ((pdata->mem_reserved[RESERVE_MEM_TYPE_IRAM0] == NULL)
		|| (pdata->mem_reserved[RESERVE_MEM_TYPE_DRAM0] == NULL)
		|| (pdata->mem_reserved[RESERVE_MEM_TYPE_DRAM1] == NULL)) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		dev_err(&pdata->hbrproc->dev, "vdsp%d ioremap reserved tcm 0x%llx 0x%llx 0x%llx error\n", dsp_id,
			(uint64_t)pdata->mem_reserved[RESERVE_MEM_TYPE_IRAM0],
			(uint64_t)pdata->mem_reserved[RESERVE_MEM_TYPE_DRAM0],
			(uint64_t)pdata->mem_reserved[RESERVE_MEM_TYPE_DRAM1]);
		return;
	}
	pdata->mem_reserved_size[RESERVE_MEM_TYPE_IRAM0] = pdata->vdsp_iram0_size;
	pdata->mem_reserved_size[RESERVE_MEM_TYPE_DRAM0] = pdata->vdsp_dram0_size;
	pdata->mem_reserved_size[RESERVE_MEM_TYPE_DRAM1] = pdata->vdsp_dram1_size;

	ktime_get_real_ts64(&localcurrent_time);
	time64_to_tm(localcurrent_time.tv_sec, 0, &localtm);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = RESERVE_MEM_TYPE_DDR; i < RESERVE_MEM_TYPE_MAX; i++) {
		coredump_path_fmt(dsp_id, file_name[i], sizeof(file_name[i]), i, &localtm);
		dev_info(&pdata->hbrproc->dev, "vdsp%d coredump to %s,index is %d\n",
			dsp_id, file_name[i], i);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		fp[i] = filp_open(file_name[i], O_CREAT | O_TRUNC | O_WRONLY, S_IWUSR | S_IRUSR);
		if (IS_ERR(fp[i])) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			ret = PTR_ERR(fp[i]);/*PRQA S 4460*/
			dev_err(&pdata->hbrproc->dev, "vdsp%d filep_open open failed,err = %d\n", dsp_id, ret);
			return;
		}

		pos = fp[i]->f_pos;
		wsize = kernel_write(fp[i], pdata->mem_reserved[i],
			pdata->mem_reserved_size[i], &pos);
		fp[i]->f_pos = pos;
		dev_info(&pdata->hbrproc->dev, "vdsp%d wwdt-coredump:kernel_write wsize:%ld, pos:%lld\n",
			dsp_id, wsize, pos);

		filp_close(fp[i], NULL);
	}
	for (i = (uint32_t)RESERVE_MEM_TYPE_IRAM0; i < (uint32_t)RESERVE_MEM_TYPE_MAX; i++) {
		iounmap(pdata->mem_reserved[i]);
	}
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static void hobot_remoteproc_vdsp_ctrl_coredump(struct hobot_rproc_vdsp_pdata *pdata)
{
	struct device *dev = &pdata->hbrproc->dev;
	int32_t dsp_id = pdata->device_index;
	uint32_t status = (uint32_t)RPROC_OFFLINE;

	dev_info(&pdata->hbrproc->dev, "vdsp%d get a crash event, need coredump\n", dsp_id);

	mutex_lock(&pdata->mutex_boot);

	pdata->vdsp_coredump_flag = 1;

	(void)hobot_remoteproc_get_vdsp_status(dsp_id, &status);
	if (status == ((uint32_t)RPROC_RUNNING)) {
		hobot_remoteproc_coredump_process(pdata);
		dev_warn(dev, "vdsp%d will be shutdown due to wwdt-coredump\n", dsp_id);
		(void)hobot_remoteproc_shutdown_vdsp_nolock(dsp_id);
	} else {
		dev_warn(dev, "vdsp%d skip coredump process due to not running\n", dsp_id);
	}

	pdata->vdsp_coredump_flag = 0;
	pdata->vdsp_is_stop_flag = 1;
	complete(&pdata->completion_boot);

	mutex_unlock(&pdata->mutex_boot);

	// reset move to stl handle
	// (void)hobot_remoteproc_reset_vdsp(dsp_id);
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static void hobot_remoteproc_vdsp_ctrl_reset(struct hobot_rproc_vdsp_pdata *pdata)
{
	int32_t ret;
	int32_t dsp_id = pdata->device_index;
	struct device *dev = &pdata->hbrproc->dev;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (g_reset_ratelimit_enable && !__ratelimit(&pdata->reset_ratelimit_state)) {
		dev_warn(dev, "vdsp reset ratelimited interval(%d) burst(%d)\n",
			pdata->reset_ratelimit_state.interval, pdata->reset_ratelimit_state.burst);
		return;
	}

	mutex_lock(&pdata->mutex_boot);

	dev_info(dev, "vdsp reset begin\n");

	do {
		if (0u == pdata->vdsp_started_by_user) {
			dev_warn(dev, "vdsp not started by user will skip reset\n");
			break;
		}

		if ((uint32_t)RPROC_RUNNING == pdata->boot_state) {
			(void)hobot_remoteproc_shutdown_vdsp_nolock(dsp_id);
		} else {
			dev_info(dev, "vdsp not running skip shutdown, boot_state:%d\n", pdata->boot_state);
		}

		dev_info(dev, "vdsp reset boot starting\n");
		ret = rproc_boot(pdata->hbrproc);
		if (ret < 0) {
			dev_err(dev, "vdsp reset rproc_boot failed ret:%d\n", ret);
			break;
		}
		ret = vdsp_wait_ipc_connect(pdata->hbrproc);
		if (ret < 0) {
			dev_err(dev, "vdsp reset vdsp_wait_ipc_connect failed ret:%d\n", ret);
			rproc_shutdown(pdata->hbrproc);
			break;
		}
	} while(0);

	dev_info(dev, "vdsp reset end\n");

	mutex_unlock(&pdata->mutex_boot);
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static void hobot_remoteproc_vdsp_ctrl_stl_boot(struct hobot_rproc_vdsp_pdata *pdata)
{
	int32_t ret = 0;
	struct device *dev = &pdata->hbrproc->dev;

	mutex_lock(&pdata->mutex_boot);

	do {
		if (0u == pdata->vdsp_started_by_user) {
			dev_warn(dev, "vdsp not started by user will skip stl boot\n");
			break;
		}

		if ((uint32_t)RPROC_RUNNING == pdata->boot_state) {
			dev_info(dev, "vdsp is running skip boot, boot_state:%d\n", pdata->boot_state);
			break;
		}
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		dev_dbg(dev, "stl reset vdsp boot begin\n");
		// only need boot at here, because of stl reset action always happended after coredump
		// and already shutdown by coredump handling.
		ret = rproc_boot(pdata->hbrproc);
		if (ret < 0) {
			dev_err(dev, "stl reset vdsp rproc_boot failed ret:%d\n", ret);
			break;
		}
		ret = vdsp_wait_ipc_connect(pdata->hbrproc);
		if (ret < 0) {
			dev_err(dev, "stl reset vdsp vdsp_wait_ipc_connect failed ret:%d\n", ret);
			rproc_shutdown(pdata->hbrproc);
			break;
		}
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		dev_dbg(dev, "stl reset vdsp boot end\n");
	} while(0);

	mutex_unlock(&pdata->mutex_boot);
}

static void hobot_remoteproc_vdsp_ctrl_stl_handle(struct hobot_rproc_vdsp_pdata *pdata, uint32_t err_code)
{
	if (ERR_CODE_WWDT_RESETREQ_ERR == err_code) {
		hobot_remoteproc_vdsp_ctrl_stl_boot(pdata);
	} else {
		hobot_remoteproc_vdsp_ctrl_reset(pdata);
	}
}

static int32_t hobot_remoteproc_vdsp_notify(
	struct hobot_rproc_vdsp_pdata *pdata, enum hb_vdsp_notification_type type)
{
	int32_t ret = 0;
	struct device *dev = &pdata->hbrproc->dev;

	if (NULL != pdata->vdsp_notifier) {
		struct hb_vdsp_notification notification = {
			.type = type,
			.msg_mode = pdata->msg_mode_request,
		};
		ret = pdata->vdsp_notifier(pdata->device_index, &notification);
		if (0 != ret) {
			dev_warn(dev, "vdsp_notifier handle type(%d) failed with ret:%d\n", type, ret);
		}
	} else {
		dev_warn(dev, "vdsp_notifier is NULL when notify type(%d)\n", type);
	}

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static void hobot_remoteproc_vdsp_ctrl_work(struct work_struct *work)
{
	struct hobot_rproc_vdsp_pdata *pdata =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		container_of(work, struct hobot_rproc_vdsp_pdata, work_vdsp_ctrl);/*PRQA S 2810, 0497*/
	int32_t dsp_id = pdata->device_index;
	struct device *dev = &pdata->hbrproc->dev;
	struct vdsp_ctrl_evt_t ctrl_evt = {E_VDSP_CTRL_CMD_NONE};
	struct vdsp_ctrl_evt_t last_ctrl_evt;
	ktime_t cost_time;

	while (1) {
		last_ctrl_evt = ctrl_evt;
		if (hobot_remoteproc_vdsp_ctrl_evt_out(pdata, &ctrl_evt) < 0) {
			dev_warn(dev, "vdsp ctrl worker break\n");
			break;
		}
		ctrl_evt.do_begin_time = ktime_get_boottime();

		if (pdata->should_stop) {
			dev_info(dev, "%s vdsp%d work over\n", __func__, dsp_id);
			break;
		}

		dev_info(dev, "+ vdsp ctrl work thread get event seq:%d ctrl_cmd:%d(%s) ctime:%lld.%03llds begin\n",
			ctrl_evt.seq, ctrl_evt.ctrl_cmd, vdsp_ctrl_cmd_to_str(ctrl_evt.ctrl_cmd),
			ktime_to_ms(ctrl_evt.create_time) / 1000ll, ktime_to_ms(ctrl_evt.create_time) % 1000ll);

		switch (ctrl_evt.ctrl_cmd) {
		case E_VDSP_CTRL_CMD_STL_RESET: {
			mutex_lock(&(pdata->mutex_msg_mode));
			hobot_remoteproc_vdsp_ctrl_stl_handle(pdata, ctrl_evt.param1);
			mutex_unlock(&(pdata->mutex_msg_mode));
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			complete((struct completion*)ctrl_evt.priv_data);
			break;
		}
		case E_VDSP_CTRL_CMD_RESET: {
			if (((last_ctrl_evt.ctrl_cmd == E_VDSP_CTRL_CMD_RESET) || (last_ctrl_evt.ctrl_cmd == E_VDSP_CTRL_CMD_STL_RESET))
				&& ((last_ctrl_evt.do_begin_time < ctrl_evt.create_time) && (ctrl_evt.create_time < last_ctrl_evt.do_end_time))) {
				dev_warn(dev, "skip coredump due to it created while last ctrl_cmd:%d(%s) handling\n",
					last_ctrl_evt.ctrl_cmd, vdsp_ctrl_cmd_to_str(last_ctrl_evt.ctrl_cmd));
			} else {
				hobot_remoteproc_vdsp_ctrl_coredump(pdata);
			}
			mutex_lock(&(pdata->mutex_msg_mode));
			hobot_remoteproc_vdsp_ctrl_reset(pdata);
			mutex_unlock(&(pdata->mutex_msg_mode));
			break;
		}
		case E_VDSP_CTRL_CMD_COREDUMP: {
			if (((last_ctrl_evt.ctrl_cmd == E_VDSP_CTRL_CMD_RESET) || (last_ctrl_evt.ctrl_cmd == E_VDSP_CTRL_CMD_STL_RESET))
				&& ((last_ctrl_evt.do_begin_time < ctrl_evt.create_time) && (ctrl_evt.create_time < last_ctrl_evt.do_end_time))) {
				dev_warn(dev, "skip coredump due to it created while last ctrl_cmd:%d(%s) handling\n",
					last_ctrl_evt.ctrl_cmd, vdsp_ctrl_cmd_to_str(last_ctrl_evt.ctrl_cmd));
			} else {
				hobot_remoteproc_vdsp_ctrl_coredump(pdata);
			}
			break;
		}
		default:
			dev_warn(dev, "ignore ctrl_cmd:%d\n", ctrl_evt.ctrl_cmd);
			break;
		}

		ctrl_evt.do_end_time = ktime_get_boottime();
		cost_time = ctrl_evt.do_end_time - ctrl_evt.create_time;
		dev_info(dev, "- vdsp ctrl work thread event seq:%d ctrl_cmd:%d(%s) cost_time:%lldms end\n",
			ctrl_evt.seq, ctrl_evt.ctrl_cmd, vdsp_ctrl_cmd_to_str(ctrl_evt.ctrl_cmd), ktime_to_ms(cost_time));
	}
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief enable vdsp clk
 *
 * @param[in] pdata: vdsp private data
 * @param[in] en: 1-enable, 0-disable
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int32_t dsp_clk_enable(struct hobot_rproc_vdsp_pdata *pdata, uint32_t en)
{
	int32_t ret = 0;
	uint16_t dsp_id;

	if (NULL == pdata) {
		pr_err("vdsp dsp_clk_enable param invalid pdata is NULL\n");
		return -EINVAL;
	}

	dsp_id = (uint16_t)pdata->device_index;

	if (NULL == pdata->dsp_clk) {
		pr_err("vdsp%d param invalid pdata->dsp_clk is NULL\n", dsp_id);
		return -EINVAL;
	}

	if (VDSP_CLK_DISABLE == en) {
		clk_disable_unprepare(pdata->dsp_clk);
	}

	if (VDSP_CLK_ENABLE == en) {
		ret = clk_prepare_enable(pdata->dsp_clk);
		if (ret < 0) {
			dev_err(&pdata->hbrproc->dev, "vdsp%d clk_prepare_enable failed\n", dsp_id);
			return ret;
		}
	}

	return ret;
}

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static void hobot_remoteproc_switch_vdsp_clk_type(
	struct hobot_rproc_vdsp_pdata *pdata, enum vdsp_clk_type type)
{
	int32_t ret = 0;
	struct device *dev = &pdata->hbrproc->dev;

	dev_info(dev, "vdsp clk switch to type:%d\n", type);

	switch (type) {
	case VDSP_CLK_TYPE_BASE:
		ret = clk_set_rate(pdata->dsp_clk, pdata->clock_low_freq);
		break;
	case VDSP_CLK_TYPE_MAX:
		ret = clk_set_rate(pdata->dsp_clk, pdata->clock_max_freq);
		break;
	default:
		dev_err(dev, "invalid type:%d\n", type);
		break;
	}

	if (ret) {
		dev_err(dev, "vdsp clk switch to type:%d error\n", type);
	}
}
#endif

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_LEVEL_01
static int32_t vdsp_core_reset(struct hobot_rproc_vdsp_pdata *pdata, int32_t assert)
{
	int32_t ret = 0;
	int32_t dsp_id = pdata->device_index;

	if (NULL == pdata->vdsp_rst) {
		pr_err("vdsp%d param invalid pdata->vdsp_rst is NULL\n", dsp_id);
		return -EINVAL;
	}

	if ((int32_t)VDSP_CORE_RESET_ASSERT == assert) {
		ret = reset_control_assert(pdata->vdsp_rst);
		if (ret < 0) {
			dev_err(&pdata->hbrproc->dev, "vdsp%d core reset assert failed\n", dsp_id);
			return ret;
		}
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		dev_dbg(&pdata->hbrproc->dev, "vdsp%d core reset assert pass\n", dsp_id);
	}
	if ((int32_t)VDSP_CORE_RESET_DEASSERT == assert) {
		ret = reset_control_deassert(pdata->vdsp_rst);
		if (ret < 0) {
			dev_err(&pdata->hbrproc->dev, "vdsp%d core reset deassert failed\n", dsp_id);
			return ret;
		}
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		dev_dbg(&pdata->hbrproc->dev, "vdsp%d core reset deassert pass\n", pdata->device_index);
	}

	return ret;
}

static uint32_t s64_2_u32(s64 v)
{
	return (uint32_t)v;
}

static void vdsp_build_timesync_event(timesync_event *ts_evt, ktime_t offset, enum timesync_ctrl_type ctrl_flag)
{
	enum vdsp_drv_timesync_type type = g_drv_timesync_type;

	if (VDSP_DRV_TIMESYNC_TYPE_BOOTTIME == type) {
		ktime_t boottime;
		boottime = ktime_get_boottime();
		ts_evt->boottime_enable_flag = 1;
		ts_evt->boottime.sec = s64_2_u32(ktime_to_ms(boottime) / 1000ll);
		ts_evt->boottime.usec = s64_2_u32(ktime_to_us(boottime) % 1000000ll);
	}

	if (VDSP_DRV_TIMESYNC_TYPE_MONOTIME == type) {
		ts_evt->boottime_enable_flag = 1;
		ts_evt->monotime_enable_flag = 1;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		ts_evt->timesync_ctrl_flag = (uint32_t)ctrl_flag;
		switch (ctrl_flag) {
		case TIMESYNC_FORCE_UPDATE :
		case TIMESYNC_WAIT_UPDATE :
		case TIMESYNC_NONE : {
			ktime_t monotime;
			monotime = ktime_add(ktime_get_raw(), offset);
			monotime = ktime_add(monotime, 500ll); // rounding off
			ts_evt->monotime.sec = s64_2_u32(ktime_to_ms(monotime) / 1000ll);
			ts_evt->monotime.usec = s64_2_u32(ktime_to_us(monotime) % 1000000ll);
			break;
		}
		case TIMESYNC_DONE_UPDATE : {
			ts_evt->monotime.usec = s64_2_u32(ktime_to_us(offset));
                    	break;
		}
		default :
                    	pr_warn("ctrl_flag[%d] is unexpected value\n", ctrl_flag);
			//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
			break;
		}
	}
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t timesync_send_message(struct hobot_rproc_vdsp_pdata *pdata, uint32_t * msg)
{
#ifdef __QNX__
	int32_t ret = 0;
	struct device *dev = &pdata->hbrproc->dev;

	ret = mbox_send_message(pdata->mchan_boot, msg);
	if (ret < 0) {
		dev_warn(dev, "[vdsp%d] timesync msg send ret:%d\n", pdata->device_index, ret);
	}

	return ret;
#else
	int32_t ret = 0;
	bool tx_block = pdata->mclient_boot.tx_block;
	struct device *dev = &pdata->hbrproc->dev;

	pdata->mclient_boot.tx_block = false;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = hb_mbox_cfg_trans_flags(pdata->mchan_boot, (int32_t)(MBOX_SYNC_TRANS | MBOX_SPIN_WAIT));
	if (ret < 0) {
		dev_warn(dev, "[vdsp%d] timesync msg cfg ret:%d\n", pdata->device_index, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto ret_cfg;
	}

	ret = mbox_send_message(pdata->mchan_boot, msg);
	if (ret < 0) {
		dev_warn(dev, "[vdsp%d] timesync msg send ret:%d\n", pdata->device_index, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto ret_tx;
	}

	ret = mbox_flush(pdata->mchan_boot, 1u);
	if (ret < 0) {
		dev_warn(dev, "[vdsp%d] timesync msg flush ret:%d\n", pdata->device_index, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto ret_tx;
	}

ret_tx:
	(void)hb_mbox_cfg_trans_flags(pdata->mchan_boot, (int32_t)MBOX_TRANS_FLAGS);
ret_cfg:
	pdata->mclient_boot.tx_block = tx_block;

	return ret;
#endif
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static void timesync_avg_latency_update(struct hobot_rproc_vdsp_pdata *pdata)
{
	int32_t ret = 0;
	ktime_t sta_ts, end_ts;
	ktime_t total_ts = 0ll, avg_ts = 0ll;
	ktime_t latency_arry[VDSP_BOOT_TIMESYNC_CNT] = {0ll,};
	timesync_event ts_evt = { 0 };
	ktime_t vaild_cnt = 0ll;
	struct device *dev = &pdata->hbrproc->dev;

	vdsp_build_timesync_event(&ts_evt, 0ll, TIMESYNC_NONE);
	for (int32_t i = 0; i < VDSP_BOOT_TIMESYNC_CNT; i++) {
		sta_ts = ktime_get_raw();
		ret = timesync_send_message(pdata, (uint32_t *)&ts_evt);
		if (ret < 0) {
			dev_warn(dev, "[vdsp%d] timesync send ret:%d\n", pdata->device_index, ret);
			return;
		}
		end_ts = ktime_get_raw();
		latency_arry[i] = ktime_sub(end_ts, sta_ts);
	}

	for (int32_t i = 0; i < VDSP_BOOT_TIMESYNC_CNT; i++) {
		total_ts = ktime_add(latency_arry[i], total_ts);
	}

	avg_ts = total_ts / (ktime_t)VDSP_BOOT_TIMESYNC_CNT;
	total_ts = 0ll;
	for (int32_t i = 0; i < VDSP_BOOT_TIMESYNC_CNT; i++) {
		if (latency_arry[i] <= avg_ts) {
			total_ts = ktime_add(latency_arry[i], total_ts);
			vaild_cnt = ktime_add(vaild_cnt, 1ll);
		}
	}

	if (vaild_cnt == 0ll) {
		dev_warn(dev, "[vdsp%d] timesync no update latency, lantency: %lld ns\n",
			pdata->device_index, g_timesync_avg_latency);
		return;
	}

	g_timesync_avg_latency = total_ts / vaild_cnt;

	// for debug
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dev_dbg(dev, "[vdsp%d] timesync update latency success, lantency: %lld ns\n",
		pdata->device_index, g_timesync_avg_latency);
	for (int32_t i = 0; i < VDSP_BOOT_TIMESYNC_CNT; i++) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		dev_dbg(dev, "[vdsp%d] timesync update latency arry[%d]: %lld ns\n",
			pdata->device_index, i, latency_arry[i]);
	}
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static void timesync_vdsp_timestamp_update(struct hobot_rproc_vdsp_pdata *pdata, timesync_event *evt)
{
	int32_t ret = 0;
	ktime_t sta_ts = 0ll, end_ts = 0ll;
	timesync_event ts_evt = { 0 };
	timesync_event *p_ts_evt = (evt != NULL ? evt : &ts_evt);
	int32_t retry_cnt = TIMESYNC_RETRY_LIMIT;
	struct device *dev = &pdata->hbrproc->dev;

	while (retry_cnt--) {
		sta_ts = ktime_get_raw();
		vdsp_build_timesync_event(p_ts_evt, 0ll, TIMESYNC_WAIT_UPDATE);
		ret = timesync_send_message(pdata, (uint32_t *)p_ts_evt);
		if (ret < 0) {
			dev_warn(dev, "[vdsp%d] timesync send ret:%d\n", pdata->device_index, ret);
			break;
		}
		end_ts = ktime_get_raw();
		if (ktime_sub(end_ts, sta_ts) <= ktime_add(g_timesync_avg_latency, TIMESYNC_LATENCY_OFFSET)) {
			vdsp_build_timesync_event(p_ts_evt, ktime_sub(end_ts, sta_ts), TIMESYNC_DONE_UPDATE);
			ret = timesync_send_message(pdata, (uint32_t *)p_ts_evt);
			if (ret < 0) {
				dev_warn(dev, "[vdsp%d] timesync send ret:%d\n", pdata->device_index, ret);
			}
			break;
		}

		osal_usleep(100); //sleep
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		dev_dbg(dev, "[vdsp%d] timesync retry cnt:%d, delay:%lld avg:%lld invalid ts: [%7u.%06u]\n",
			pdata->device_index, TIMESYNC_RETRY_LIMIT - retry_cnt,
			ktime_sub(end_ts, sta_ts), g_timesync_avg_latency,
			p_ts_evt->monotime.sec, p_ts_evt->monotime.usec);
	}

	if (retry_cnt < 0) {
		vdsp_build_timesync_event(p_ts_evt,  g_timesync_avg_latency, TIMESYNC_FORCE_UPDATE);
		(void)timesync_send_message(pdata, (uint32_t *)p_ts_evt);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		dev_dbg(dev, "[vdsp%d] timesync retry cnt out of limit:%d, delay:%lld>avg:%lld\n",
			pdata->device_index, TIMESYNC_RETRY_LIMIT,
			ktime_sub(end_ts, sta_ts), g_timesync_avg_latency);
	}

	//for debug
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	dev_dbg(dev, "[vdsp%d] timesync retry cnt:%d, delay:%lld avg:%lld valid ts: [%7u.%06u]\n",
		pdata->device_index, TIMESYNC_RETRY_LIMIT - retry_cnt,
		ktime_sub(end_ts, sta_ts), g_timesync_avg_latency,
		p_ts_evt->monotime.sec, p_ts_evt->monotime.usec);
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp timesync
 *
 * @param[in] dev: device
 * @param[in] second: second
 * @param[in] nanosec: nanosec
 * @param[in] diff: sync diff
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_timesync(struct device *dev, u32 second, u32 nanosec, u32 diff)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct rproc *localrproc = container_of(dev, struct rproc, dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata = localrproc->priv;
	timesync_event ts_evt = { 0 };

	mutex_lock(&(pdata->mutex_boot));

	if (pdata->vdsp_is_stop_flag != 1u) {
		ts_evt.systime_enable_flag = 1;
		ts_evt.systime_sec = second;
		ts_evt.systime_nsec = nanosec;
		ts_evt.systime_diff = diff;
		timesync_vdsp_timestamp_update(pdata, &ts_evt);
	} else {
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		dev_dbg(&pdata->hbrproc->dev, "[vdsp%d] entry waiti, cannot send timesync msg.\n",
						pdata->device_index);
	}

	mutex_unlock(&(pdata->mutex_boot));
}

static void *log_memcpy(void *dest, void *src, uint32_t num)
{
	char *pdest = NULL;
	char *psrc = NULL;

	if ((dest == NULL) ||(src == NULL) || (0ULL == num)) {
		pr_err("%s: param is invalid\n", __func__);
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	pdest =(char *)dest;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	psrc =(char *)src;
	while (num --) {
		*pdest = *psrc;
		pdest++;
		psrc++;
	}
	return (void *)dest;
}

static void get_read_index_by_euid(struct hobot_rproc_vdsp_pdata *pdata,
	int32_t parampid,uint32_t *r_i)
{
	uint32_t i = 0;
	struct log_readindex_addr_pid *r_index_p;
	r_index_p=pdata->r_index_array;

	for (i=0;i<MAX_R_INDEX_NUM;i++) {
		if (r_index_p[i].read_pid==parampid) {
			*r_i=r_index_p[i].read_index;
			return;
		}
	}

	spin_lock(&(pdata->r_index_lock));
	for (i=0;i<MAX_R_INDEX_NUM;i++) {
		if (r_index_p[i].read_pid==0) {
			r_index_p[i].read_pid=parampid;
			*r_i=r_index_p[i].read_index;
			spin_unlock(&(pdata->r_index_lock));
			return;
		}
	}
	spin_unlock(&(pdata->r_index_lock));

	*r_i = r_index_p[MAX_R_INDEX_NUM-1U].read_index;
}

static void set_read_index_by_euid(struct hobot_rproc_vdsp_pdata *pdata,
	int32_t parampid,uint32_t r_i)
{
	uint32_t i;
	struct log_readindex_addr_pid *r_index_p;
	r_index_p=pdata->r_index_array;

	for (i=0;i<MAX_R_INDEX_NUM;i++) {
		if (r_index_p[i].read_pid==parampid) {
			r_index_p[i].read_index=r_i;
			break;
		}
	}
	if (i==MAX_R_INDEX_NUM) {
		r_index_p[MAX_R_INDEX_NUM-1U].read_index = r_i;
	}
}

static void clr_euid_by_euid(struct hobot_rproc_vdsp_pdata *pdata,int32_t parampid)
{
	uint32_t i;
	struct log_readindex_addr_pid *r_index_p;
	r_index_p=pdata->r_index_array;

	for (i=0;i<MAX_R_INDEX_NUM;i++) {
		if (r_index_p[i].read_pid==parampid) {
			r_index_p[i].read_pid=0;
			r_index_p[i].read_index=0;
			break;
		}
	}
}

static void hobot_log_clear_readindexs(struct hobot_rproc_vdsp_pdata *pdata)
{
	uint32_t i;
	spin_lock(&(pdata->r_index_lock));
	atomic_long_set(&pdata->log_write_index, 0);
	for (i=0; i < MAX_R_INDEX_NUM; i++) {
		pdata->r_index_array[i].read_index = 0;
	}
	spin_unlock(&(pdata->r_index_lock));
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static uint32_t hobot_log_consume(
	void __iomem *log_addr_va, uint32_t log_size, uint32_t read_index, uint32_t write_index, char *buf, uint32_t buf_size)
{
	uint32_t copy_size1 = 0;
	uint32_t copy_size2 = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	char *log_addr = (char *)log_addr_va;

	if (read_index > write_index) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		copy_size1 = min(log_size - read_index, buf_size);
		if (copy_size1 < buf_size) {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
			copy_size2 = min(write_index, buf_size - copy_size1);
		}
	} else {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
		copy_size1 = min(write_index - read_index, buf_size);
	}

	if (0u != copy_size1) {
		log_memcpy(&buf[0], &log_addr[read_index], copy_size1);
	}

	if (0u != copy_size2) {
		log_memcpy(&buf[copy_size1], &log_addr[0], copy_size2);
	}

	return copy_size1 + copy_size2;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief show vdsp log
 *
 * @param[in] dev: device
 * @param[in] attr: device attribute
 * @param[in] buf: log buffer
 *
 * @retval >0: log length
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t hobot_log_show(struct device *dev, struct device_attribute *attr,
	char *buf)
{
	uint32_t write_index=0;
	uint32_t read_index=0;
	uint32_t len=0;
	void __iomem *log_addr_va;
	uint32_t log_size;
	int32_t ret;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	unsigned long flags;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct rproc *localrproc = container_of(dev, struct rproc, dev);/*PRQA S 2810, 0497*/
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = localrproc->priv;

	log_addr_va = pdata->log_addr_va;
	log_size = pdata->log_size;

	current->flags |= (uint32_t)PF_NOFREEZE;

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	for (;;) {
		write_index = (uint32_t)atomic_long_read(&pdata->log_write_index) % log_size;
		get_read_index_by_euid(pdata, current->pid, &read_index);
		if (write_index != read_index) {
			break;
		}

#if defined __QNX__
		return 0;
#else
		if (signal_pending(current)) {
			clr_euid_by_euid(pdata, current->pid);
			//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			dev_dbg(dev, "%s: signal_pending\n", __func__);
			return -EINTR;
		}
		if ((ret = wait_for_completion_interruptible(&pdata->completion_log)) < 0) {
			clr_euid_by_euid(pdata, current->pid);
			//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			dev_dbg(dev, "wait_for_completion_interruptible ret %d\n", ret);
			return -EINTR;
		}
#endif
	}

	ret = mutex_lock_interruptible(&(pdata->mutex_log_read));
	if (ret) {
		clr_euid_by_euid(pdata, current->pid);
		pr_err("%s: mutex_lock_interruptible mutex_log_read failed\n", __func__);
		return -EINVAL;
	}

	if (pdata->shm_log_use_hwspin) {
		ret = hwspin_trylock_irqsave(pdata->shm_log_lock, &flags);
		if (ret != 0) {
			mutex_unlock(&(pdata->mutex_log_read));
			dev_err(dev, "%s: trylock error!!\n", __func__);
			clr_euid_by_euid(pdata,current->pid);
			return -EINVAL;
		}
	}

	len = hobot_log_consume(log_addr_va, log_size, read_index, write_index, buf, (uint32_t)PAGE_SIZE - 1u);

	if (pdata->shm_log_use_hwspin) {
		hwspin_unlock_irqrestore(pdata->shm_log_lock, &flags);
	}
	mutex_unlock(&(pdata->mutex_log_read));

	set_read_index_by_euid(pdata, current->pid, (read_index + len) % log_size);

	if (signal_pending(current)) {
		clr_euid_by_euid(pdata,current->pid);
	}

	if (log_size==len) {
		len-=1U;
	}

	return (int32_t)len;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp rproc start
 *
 * @param[in] rproc: rproc struct
 *
 * @retval 0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_vdsp_rproc_start(struct rproc *localrproc)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = localrproc->priv;

	pdata->ipc_ops.start_remoteproc(pdata);

	return 0;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp rproc stop
 *
 * @param[in] rproc: rproc struct
 *
 * @retval 0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_vdsp_rproc_stop(struct rproc *localrproc)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = localrproc->priv;

	pdata->ipc_ops.release_remoteproc(pdata);

	return 0;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp rproc kick interrupt
 *
 * @param[in] rproc: rproc struct
 *
 * @retval 0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_vdsp_rproc_kick(struct rproc *localrproc, int32_t vqid)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = localrproc->priv;

	pdata->ipc_ops.trigger_interrupt(pdata);
}

static void *hobot_vdsp_rproc_da_to_va(struct rproc *localrproc, u64 da,
	size_t len, bool *is_iomem)
{
	struct rproc_mem_entry *mem = NULL;
	void *va = NULL;

	// find suitable mem entry
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	list_for_each_entry(mem, &localrproc->mappings, node) {
		u64 offset_u64 = da - mem->da;
		int32_t offset = (int32_t)offset_u64;

		if (offset < 0)
			continue;

		if ((size_t)offset + len > mem->len)
			continue;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		va = mem->va + offset;
		break;
	}

	if (NULL != is_iomem)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		*is_iomem = true;

	dev_info(&localrproc->dev, "convert: 0x%llx --> 0x%pK\n", da, va);
	return va;
}

static void vdsp_build_boot_data(struct hobot_rproc_vdsp_pdata *pdata)
{
	int32_t len = 0;
	struct device *dev = &pdata->hbrproc->dev;
	struct vdsp_boot_data boot_data;
	timesync_event *ts = &boot_data.ts;
	memset(&boot_data, 0, sizeof(boot_data));

	boot_data.magic_code = VDSP_BOOTDATA_MAGIC;
	boot_data.version = VDSP_BOOTDATA_VERSION;
	len += snprintf(&boot_data.boot_args[len], VDSP_BOOTARGS_SIZE-(size_t)len, "boottime=1");
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	len += snprintf(&boot_data.boot_args[len], VDSP_BOOTARGS_SIZE-(size_t)len, " clk=%lld", clk_get_rate(pdata->dsp_clk));
#endif
	len += snprintf(&boot_data.boot_args[len], VDSP_BOOTARGS_SIZE-(size_t)len, " %s", vdsp_bootargs);
	if (MSG_MODE_DISABLE != pdata->msg_mode_request) {
		len += snprintf(&boot_data.boot_args[len], VDSP_BOOTARGS_SIZE-(size_t)len, " vdsp%d.msgmode=1", pdata->device_index);
	}
	if (len >= (int32_t)VDSP_BOOTARGS_SIZE) {
		dev_warn(dev, "boot_args be truncated\n");
	}

	vdsp_build_timesync_event(ts, 0ll, TIMESYNC_FORCE_UPDATE);

	// reuse log shm
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct vdsp_boot_data* boot_data_fw = (struct vdsp_boot_data*)pdata->log_addr_va;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	memcpy_toio(boot_data_fw, &boot_data, sizeof(boot_data));

	dev_info(dev, "boot_args:'%s', ts:%d.%06d +0x%x\n", boot_data.boot_args,
		ts->monotime.sec, ts->monotime.usec, ts->enable_flag);
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp rproc pre load
 *
 * @param[in] rproc: rproc struct
 *
 * @retval 0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_vdsp_rproc_pre_load(struct rproc *localrproc)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = localrproc->priv;
	// struct rproc_mem_entry *mem = NULL;

	pdata->ipc_ops.pre_load_remoteproc(pdata);
#ifdef CONFIG_VDSP_NEED_DEBUG
	// clear sram
	list_for_each_entry(mem, &localrproc->mappings, node)/*PRQA S 2810, 0497*/
		if (mem->da ==  pdata->vdsp_ddr_addr)
			memset_io(mem->va, 0, mem->len);
#endif

	return 0;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp rproc pre stop
 *
 * @param[in] rproc: rproc struct
 *
 * @retval 0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_vdsp_rproc_pre_stop(struct rproc *localrproc)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = localrproc->priv;

	pdata->ipc_ops.pre_stop_remoteproc(pdata);

	return 0;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp rproc unprepare
 *
 * @param[in] rproc: rproc struct
 *
 * @retval 0: success
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_vdsp_rproc_unprepare(struct rproc *localrproc)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = localrproc->priv;

	pdata->ipc_ops.unprepare_remoteproc(pdata);

	return 0;
}

#ifdef CONFIG_HOBOT_VDSP_CUSTOM_LOAD
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static void hobot_vdsp_rproc_elf_load_rsc_table_post(struct rproc *rproc, const struct firmware *fw)
{
	struct device *dev = &rproc->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)rproc->priv;
	uint32_t tcm_pa = pdata->vdsp_dram0_map_addr;
	uint32_t ddr_pa = pdata->vdsp_ddr_addr;

	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	for (uint32_t i = 0; i < rproc->table_ptr->num; i++) {
		uint32_t offset = rproc->table_ptr->offset[i];
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		struct fw_rsc_hdr *hdr = (struct fw_rsc_hdr *)((void *)rproc->table_ptr + offset);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		void *ptr = (void *)((void *)hdr + sizeof(*hdr));
		if ((uint32_t)RSC_DEVMEM == hdr->type) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			struct fw_rsc_devmem *rsc = (struct fw_rsc_devmem *)ptr;
			if (0 == strcmp(rsc->name, "ddr devmem")) {
				rsc->pa = ddr_pa;
			} else if (0 == strcmp(rsc->name, "tcm devmem")) {
				rsc->pa = tcm_pa;
			} else {
				dev_err(dev, "unsupport rsc: type(%d)\n", hdr->type);
			}
		} else if ((uint32_t)RSC_VDEV == hdr->type) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			struct fw_rsc_vdev *rsc = (struct fw_rsc_vdev *)ptr;
			//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
			for (uint32_t j = 0; j < rsc->num_of_vrings; j++) {
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				rsc->vring[j].da = pdata->ipc_rpmsg_pa + j * VDSP_RPMSG_VRING_RX_SIZE;
				dev_info(dev, "%s vring[%d]->da:0x%x\n", __func__, j, rsc->vring[j].da);
			}
		} else {
			//
		}
	}
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int hobot_vdsp_rproc_elf_load_rsc_table(struct rproc *rproc, const struct firmware *fw)
{
	int ret;

	ret = rproc_elf_load_rsc_table(rproc, fw);
	if (ret) {
		dev_info(&rproc->dev, "No resource table in elf\n");
	} else {
		(void)hobot_vdsp_rproc_elf_load_rsc_table_post(rproc, fw);
	}

	return ret;
}
#endif

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct rproc_ops hobot_vdsp_rproc_ops = {
	.start = hobot_vdsp_rproc_start,
	.stop = hobot_vdsp_rproc_stop,
	.kick = hobot_vdsp_rproc_kick,
	.da_to_va = hobot_vdsp_rproc_da_to_va,
	.prepare = hobot_vdsp_rproc_pre_load,
	// .pre_load = hobot_vdsp_rproc_pre_load,
	.unprepare = hobot_vdsp_rproc_unprepare,
	.pre_stop = hobot_vdsp_rproc_pre_stop,
	.log = hobot_log_show,
	.timesync = hobot_timesync,
#ifdef CONFIG_HOBOT_VDSP_CUSTOM_LOAD
	.load = rproc_elf_load_segments,
	.parse_fw = hobot_vdsp_rproc_elf_load_rsc_table,
	.find_loaded_rsc_table = rproc_elf_find_loaded_rsc_table,
	.sanity_check = rproc_elf_sanity_check,
//	.get_chksum = rproc_elf_get_chksum,
	.get_boot_addr = rproc_elf_get_boot_addr
#endif
};

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp judge interrupt
 *
 * @param[in] priv: device private data
 *
 * @retval ret: int reason
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t vdsp_interrupt_judge(void *priv)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)priv;

	(void)dev_info(&pdata->hbrproc->dev, "[vdsp%d] interrupt judge\n",
					pdata->device_index);
	return ret;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp trigger interrupt
 *
 * @param[in] priv: device private data
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static void vdsp_trigger_interrupt(void *priv)
{
	int32_t ret = 0;
	uint32_t tmp_data[NUM_DATA] = {0, 0, 0, 0, 0, 0, NUM_DATA};

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)priv;

	if (pdata->vdsp_is_stop_flag != 1u) {
		/* This lock is to ensure the serial execution of mbox_send_message and mbox_chan_txdone functions,
		 * so that chan->active_req is not set to NULL at the same time when multithreading occurs,
		 * avoiding a loss of msg_submit.
		 * This lock is only used for rpmsg asynchronous mode, synchronous mode is prohibited.*/
		spin_lock(&(pdata->rpmsg_kick_lock));
		ret = mbox_send_message(pdata->mchan_rpmsg, tmp_data);
		if (ret < 0) {
			(void)dev_err(&pdata->hbrproc->dev, "[vdsp%d] mailbox notify failed: %d\n",
						pdata->device_index, ret);
			spin_unlock(&(pdata->rpmsg_kick_lock));
			return;
		}
		mbox_chan_txdone(pdata->mchan_rpmsg, 0);
		spin_unlock(&(pdata->rpmsg_kick_lock));
	} else {
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		dev_dbg(&pdata->hbrproc->dev, "[vdsp%d] entry waiti, cannot send trig msg.\n",
						pdata->device_index);
	}
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp clear interrupt
 *
 * @param[in] priv: device private data
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void vdsp_clear_interrupt(void *priv)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)priv;

	(void)dev_info(&pdata->hbrproc->dev, "[vdsp%d] clear interrupt\n",
					pdata->device_index);
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp start
 *
 * @param[in] priv: device private data
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void vdsp_start_remoteproc(void *priv)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)priv;
	// uint32_t count = 0;
	// struct diag_event event = {0};
	uint32_t val = 0;

	// Ensure to run vdsp before and as close run as possible, vdsp ccount++ after release run stall
	vdsp_build_boot_data(pdata);

	//vdsp0_RunStall = 0
	regmap_read(pdata->vdsp_regmap, pdata->cvsysapb_reg_regoffset_ctl_status, &val);
	val &= ~((uint32_t)0x1u << pdata->cvsysapb_reg_bitoffset_ctl_runstall);
	regmap_write(pdata->vdsp_regmap, pdata->cvsysapb_reg_regoffset_ctl_status, val);
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(&pdata->hbrproc->dev, "%s vdsp%d regmap start runstall\n", __func__, pdata->device_index);

#ifdef CONFIG_VDSP_NEED_DEBUG
	//set mcore to enable fchm
	writel(AON_SRAM_VDSP_FCHM_ERR_EN_VAL, pdata->cvsysapb_fchm_reg_va_vdsp);
	while (0 != readl(pdata->cvsysapb_fchm_reg_va_vdsp)) {
		count++;
		if (count > (uint32_t)VDSP_FCHM_ERR_EN_TIMEOUT_COUNT) {
			event.module_id = pdata->module_id;
			event.event_id = (uint16_t)EventIdParityCheckErr;
			event.event_prio = (uint8_t)DiagMsgLevel3;
			event.event_sta = (uint8_t)DiagEventStaFail;
			event.fchm_err_code = (uint16_t)VDSP_TIMEOUT_ERR;
			if (0 != diagnose_send_event(&event)) {
				(void)dev_err(&pdata->hbrproc->dev, "[vdsp%d] diagnose message send failed\n",
					pdata->device_index);
			}
		}
		msleep(VDSP_FCHM_ERR_EN_TIMEOUT_TIME_MS);
	}
#endif
	pdata->vdsp_boot_flag = 1U;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp release
 *
 * @param[in] priv: device private data
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void vdsp_release_remoteproc(void *priv)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)priv;
#ifdef CONFIG_VDSP_NEED_DEBUG
	uint32_t val, count = 0;
	struct diag_event event = {0};

	//mask fchm vdsp parithmetic err_en
	writel(AON_SRAM_VDSP_FCHM_ERR_DISABLED_VAL, pdata->cvsysapb_fchm_reg_va_vdsp);
	while (0 != readl(pdata->cvsysapb_fchm_reg_va_vdsp)) {
		count++;
		if (count > (uint32_t)VDSP_FCHM_ERR_EN_TIMEOUT_COUNT) {
			event.module_id = pdata->module_id;
			event.event_id = (uint16_t)EventIdParityCheckErr;
			event.event_prio = (uint8_t)DiagMsgLevel3;
			event.event_sta = (uint8_t)DiagEventStaFail;
			event.fchm_err_code = (uint16_t)VDSP_TIMEOUT_ERR;
			if (0 != diagnose_send_event(&event)) {
				(void)dev_err(&pdata->hbrproc->dev, "[vdsp%d] diagnose message send failed\n",
					pdata->device_index);
			}
		}
		msleep(VDSP_FCHM_ERR_EN_TIMEOUT_TIME_MS);
	}
#endif
	regmap_write_bits(pdata->vdsp_regmap, pdata->cvsysapb_reg_regoffset_ctl_status, 0x1, 0x1);
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(&pdata->hbrproc->dev, "%s vdsp%d regmap stop runstall\n",
		__func__, pdata->device_index);
	msleep(10);
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp unprepare
 *
 * @param[in] priv: device private data
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static void vdsp_unprepare_remoteproc(void *priv)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)priv;
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	dev_dbg(&pdata->hbrproc->dev, "%s vdsp%d reset assert\n",
			__func__, pdata->device_index);

	mutex_lock(&(pdata->mutex_log_read));
	//reset
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	hobot_disable_litemmu_fusa(pdata);
	hobot_remoteproc_switch_vdsp_clk_type(pdata, VDSP_CLK_TYPE_BASE);
#endif
	vdsp_core_reset(pdata, (int32_t)VDSP_CORE_RESET_ASSERT);
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	hobot_remoteproc_switch_vdsp_clk_type(pdata, VDSP_CLK_TYPE_MAX);
	hobot_enable_litemmu_fusa(pdata);
#endif
	if (pdata->shm_log_use_hwspin) {
#ifdef __QNX__
		(void)hb_hwspinlock_reset(pdata->shm_log_lock->lock_id);
#else
		(void)hb_hwspinlock_reset(pdata->shm_log_lock);
#endif
	}
	mutex_unlock(&(pdata->mutex_log_read));
	msleep(10);

	if (WWDT_DISABLE == (uint32_t)pdata->is_wwdt_enable) {
		pdata->is_wwdt_enable = (int32_t)WWDT_ENABLE;
		osal_enable_irq((uint32_t)pdata->irq_wwdt_early_reset);
		dev_info(&pdata->hbrproc->dev, "vdsp%d wwdt-irq-%d enable\n",
			pdata->device_index, pdata->irq_wwdt_early_reset);
	}

#ifdef CONFIG_VDSP_NEED_DEBUG
	//clear erm flag
	val = readl(pdata->cvsysapb_erm_reg_va_vdsp);
	writel(val&0x1, pdata->cvsysapb_erm_reg_va_vdsp);

#endif
	pdata->vdsp_boot_flag = 0U;
	(void)hobot_remoteproc_vdsp_notify(pdata, HB_VDSP_NOTIFICATION_OFFLINE);
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp pre load
 *
 * @param[in] priv: device private data
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_LEVEL_01
static void vdsp_pre_load_remoteproc(void *priv)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)priv;

	hobot_log_clear_readindexs(pdata);

	regmap_write(pdata->vdsp_regmap, pdata->cvsysapb_reg_regoffset_clk_gate_en,
		pdata->cvsysapb_reg_value_clk_gate_en);
	regmap_write(pdata->vdsp_regmap, pdata->cvsysapb_reg_regoffset_ctl_status,
		pdata->cvsysapb_reg_value_ctl_status);
	regmap_write(pdata->vdsp_regmap, pdata->cvsysapb_reg_regoffset_altresetvec,
		pdata->cvsysapb_reg_value_altresetvec);
#if (defined CONFIG_ARCH_HOBOT_SOC_SIGIP) || (defined CONFIG_ARCH_HOBOT_SOC_SIGIB)
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	hobot_disable_litemmu_fusa(pdata);
	hobot_remoteproc_switch_vdsp_clk_type(pdata, VDSP_CLK_TYPE_BASE);
#endif
	regmap_write(pdata->vdsp_regmap, VDSP_SYSREG_SOFT_RST_OFFSET, VDSP_SYSREG_SOFT_RST_DEFAULT);
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	hobot_remoteproc_switch_vdsp_clk_type(pdata, VDSP_CLK_TYPE_MAX);
	hobot_enable_litemmu_fusa(pdata);
#endif
	regmap_write(pdata->vdsp_regmap, VDSP_SYSREG_SOFT_RST_OFFSET, VDSP_SYSREG_SOFT_RST_RELEASE);
#endif
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(&pdata->hbrproc->dev, "%s vdsp%d regmap preload clk + stl + altresetvec\n",
		__func__, pdata->device_index);

	msleep(10);
	//release vdsp reset
	vdsp_core_reset(pdata, (int32_t)VDSP_CORE_RESET_DEASSERT);
	pdata->vdsp_is_stop_flag = 0;
	//sleep wait for vdsp vdsp load
	msleep(50);
	reinit_completion(&pdata->completion_boot);
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(&pdata->hbrproc->dev, "%s vdsp%d reinit_completion completion_boot\n", __func__, pdata->device_index);
}

static int32_t hb_rpmsg_disconnect_server_close(struct rpmsg_handle *handle)
{
#if defined __QNX__
	return rpmsg_chrdev_flush(handle->fp, 0);
#else
	int32_t ret = filp_close(handle->fp, NULL);
	return ret;
#endif
}

static int32_t hb_rpmsg_disconnect_server_free(struct rpmsg_handle *handle)
{
	handle->fp = NULL;
	handle->magic = 0u;
	kfree((void *)handle);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int32_t hobot_remoteproc_vdsp_wwdt_request(struct hobot_rproc_vdsp_pdata *pdata, uint32_t enable)
{
	int32_t ret = 0;
	char send_buf[RPMSG_SIZE] = {0};
	char recv_buf[RPMSG_SIZE] = {0};
	struct device *dev = &pdata->hbrproc->dev;

	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(dev, "send request wwdt_enable(%d)\n", enable);

	if (1u == pdata->vdsp_coredump_flag || 1u == pdata->vdsp_is_stop_flag) {
		dev_info(dev, "skip send wwdt request, vdsp_coredump_flag:%d vdsp_is_stop_flag:%d\n",
			 pdata->vdsp_coredump_flag, pdata->vdsp_is_stop_flag);
		return 0;
	}

	if (NULL != pdata->vdsp_dev_handle) {
		(void)snprintf(send_buf, sizeof(send_buf), "%s", (WWDT_ENABLE == enable) ? WWDT_ENABLE_STR : WWDT_DISABLE_STR);
		mutex_lock(&pdata->vdsp_dev_handle_lock);
		ret = hb_rpmsg_send(pdata->vdsp_dev_handle, send_buf, (int32_t)sizeof(send_buf));
		if (ret < 0) {
			mutex_unlock(&pdata->vdsp_dev_handle_lock);
			dev_err(dev, "rpmsg_send error[%d]: %s\n",
				ret, hb_rpmsg_error_message(ret));
			return -EFAULT;
		}
		if (WWDT_ENABLE != enable) {
			ret = hb_rpmsg_recv_timeout(pdata->vdsp_dev_handle, (char*)&recv_buf, (int32_t)sizeof(recv_buf), VDSP_RPMSG_RECV_TIMEOUT);
			if (ret < 0) {
				dev_warn(dev, "wait wwdt_enable(%d) reply fail with timeout:%dms, ret:%d\n",
					enable, VDSP_RPMSG_RECV_TIMEOUT, ret);
			} else {
				dev_info(dev, "wait wwdt_enable(%d) reply success\n", enable);
			}
		}
		mutex_unlock(&pdata->vdsp_dev_handle_lock);
	} else {
		ret = -EFAULT;
	}

	return ret;
}

static void hobot_remoteproc_vdsp_wwdt_sysreg_ctrl(struct hobot_rproc_vdsp_pdata *pdata, uint32_t enable)
{
	//vdsp0_Wwdt_extCounterDis
	if (WWDT_ENABLE == enable) {
		regmap_write_bits(pdata->vdsp_regmap, pdata->cvsysapb_reg_regoffset_ctl_status, 0x100, 0x000);
	} else {
		regmap_write_bits(pdata->vdsp_regmap, pdata->cvsysapb_reg_regoffset_ctl_status, 0x100, 0x100);
	}
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hobot_remoteproc_wwdt_enable(int32_t dsp_id, uint32_t enable)
{
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		return -EINVAL;
	}

	(void)hobot_remoteproc_vdsp_wwdt_request(pdata, enable);
	hobot_remoteproc_vdsp_wwdt_sysreg_ctrl(pdata, enable);

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_remoteproc_wwdt_enable);/*PRQA S 0307*//*kernel macro*/

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp pre stop
 *
 * @param[in] priv: device private data
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_LEVEL_01
static void vdsp_rproc_pre_stop(void *priv)
{
	int32_t ret = 0;
	char msg_buf[] = "sleep";
	uint32_t timeout = VDSP_SLEEP_TIMEOUT;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)priv;

	hobot_remoteproc_vdsp_wwdt_sysreg_ctrl(pdata, WWDT_DISABLE);

	if (NULL != pdata->vdsp_dev_handle) {
		if (0u == pdata->vdsp_coredump_flag) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			ret = hb_rpmsg_send(pdata->vdsp_dev_handle, msg_buf, sizeof(msg_buf));
			if (ret < 0) {
				dev_err(&pdata->hbrproc->dev, "vdsp%d rpmsg_send error[%d]: %s\n",
					pdata->device_index, ret, hb_rpmsg_error_message(ret));
				return;
			}
		}
		mutex_lock(&pdata->vdsp_dev_handle_lock);
		hb_rpmsg_disconnect_server(pdata->vdsp_dev_handle);
		pdata->vdsp_dev_handle = NULL;
		mutex_unlock(&pdata->vdsp_dev_handle_lock);
#ifdef CONFIG_HOBOT_VDSP_STL
		(void)hb_rpmsg_disconnect_server_close(pdata->vdsp_diag_handle);
		if (pdata->diag_task_vdsp != NULL) {
			(void)kthread_stop(pdata->diag_task_vdsp);
			pdata->diag_task_vdsp = NULL;
		}
		(void)hb_rpmsg_disconnect_server_free(pdata->vdsp_diag_handle);
		pdata->vdsp_diag_handle = NULL;
#endif
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		dev_dbg(&pdata->hbrproc->dev, "vdsp%d pre_stop wait vdsp.\n", pdata->device_index);
		if (0u == pdata->vdsp_coredump_flag) {
			ret = (int32_t)wait_for_completion_timeout(&pdata->completion_vdspsleep, msecs_to_jiffies(timeout));
			if (ret <= 0) {
				pdata->vdsp_is_stop_flag = 1;
				ret = hobot_irq_router_check_sw_interrupt_status(IRQ_ROUTER_SUBSYS, 0, pdata->irq_sw_trig_route_id);
				dev_err(&pdata->hbrproc->dev, "%s, vdsp%d wait_for_completion_timeout failed, sw_intr status:%d\n",
					__func__, pdata->device_index, ret);
				return;
			}
		}
		dev_info(&pdata->hbrproc->dev, "vdsp%d pre_stop waiti success.\n", pdata->device_index);
		//sleep wait for vdsp waiti
		msleep(10);
	}
	pdata->vdsp_is_stop_flag = 1;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct rproc_ipc_ops hobot_vdsp_ipc_ops = {
	.interrupt_judge = vdsp_interrupt_judge,
	.trigger_interrupt = vdsp_trigger_interrupt,
	.clear_interrupt = vdsp_clear_interrupt,
	.start_remoteproc = vdsp_start_remoteproc,
	.release_remoteproc = vdsp_release_remoteproc,
	.pre_load_remoteproc = vdsp_pre_load_remoteproc,
	.pre_stop_remoteproc = vdsp_rproc_pre_stop,
	.unprepare_remoteproc = vdsp_unprepare_remoteproc,
};

static int32_t hobot_remoteproc_rpmsg_work_cb(int32_t id, void *ptr, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct rproc *localrproc = (struct rproc *)data;

	rproc_vq_interrupt(localrproc, id);

	return 0;
}

#if defined __QNX__
static void vdsp_intr_check_report_diag(struct hobot_rproc_vdsp_pdata *pdata, bool fail)
{
	struct device *dev = &pdata->hbrproc->dev;
	if ((pdata->irq_sw0_trig_int_mismatch != 0) == fail) {
		return;
	}
	pdata->irq_sw0_trig_int_mismatch = (fail ? 1 : 0);

	dev_info(dev, "%s: vdsp%d intr report diag:%d\n",
		__func__, pdata->device_index, pdata->irq_sw0_trig_int_mismatch);

	int32_t dsp_id = pdata->device_index;
	uint16_t module_id[2] = {(uint16_t)ModuleId_Vdsp0, (uint16_t)ModuleId_Vdsp1};
	uint16_t event_id[2] = {(uint16_t)EventId_IrqMismatch, (uint16_t)EventId_IrqMismatch};
	diag_send_event_software(module_id[dsp_id], event_id[dsp_id], (uint8_t)NCF_LEVEL, (uint8_t)(fail ? EventStaFail : EventStaSuccess));
}
#endif

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp swtrig irq handler
 *
 * @param[in] irq: swtrig irq num
 * @param[in] param: swtrig irq param
 *
 * @retval IRQ_NONE: irq not handle
 * @retval IRQ_HANDLED: irq handled
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static irqreturn_t hb_rproc_swtrig_isr(int32_t irq, void *param)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)param;

#if defined __QNX__
#if defined CONFIG_HOBOT_VDSP_FEATURE_INTR_VERIFY
	ret = hobot_irq_router_check_sw_interrupt_status(IRQ_ROUTER_SUBSYS, 0, pdata->irq_sw_trig_route_id);
	if (ret < 0) {
		dev_err(&pdata->hbrproc->dev, "irq router check ret:%d\n", ret);
	} else if (ret != 1) { // irq not triggered
		vdsp_intr_check_report_diag(pdata, true);
	} else {
		vdsp_intr_check_report_diag(pdata, false);
	}
#endif
#endif
	//cpusys(0) register interrupt, use interrupt num <irq_sw_trig_route_id>
	ret = hobot_irq_router_clear_sw_interrupt(IRQ_ROUTER_SUBSYS, 0, pdata->irq_sw_trig_route_id);
	if (ret) {
		dev_err(&pdata->hbrproc->dev, "%s: vdsp%d clear_sw_int failed.\n", __func__, pdata->device_index);
		return IRQ_HANDLED;
	}

	complete(&pdata->completion_vdspsleep);
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(&pdata->hbrproc->dev, "%s: vdsp%d isr.\n", __func__, pdata->device_index);

	return IRQ_HANDLED;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp wwdt early reset irq handler
 *
 * @param[in] irq: wwdt early reset irq num
 * @param[in] param: wwdt early reset irq param
 *
 * @retval IRQ_NONE: irq not handle
 * @retval IRQ_HANDLED: irq handled
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static irqreturn_t hb_rproc_wwdt_early_reset_isr(int32_t irq, void *param)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)param;

	dev_info(&pdata->hbrproc->dev, "%s: vdsp%d wwdt early reset req-%d\n",
		__func__, pdata->device_index, irq);

	osal_disable_irq_nosync((uint32_t)irq);
	pdata->is_wwdt_enable = (int32_t)WWDT_DISABLE;

	struct vdsp_ctrl_evt_t ctrl_evt = {E_VDSP_CTRL_CMD_COREDUMP};
	hobot_remoteproc_vdsp_ctrl_evt_in(pdata, &ctrl_evt);

	return IRQ_HANDLED;
}

static void hobot_rpmsg_handler(struct mbox_client *cl, void *mssg)
{
	struct hobot_rproc_vdsp_pdata *pdata =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_rproc_vdsp_pdata *)dev_get_drvdata(cl->dev);
	struct rproc *hbrproc = pdata->hbrproc;

	if (mutex_lock_interruptible(&hbrproc->lock) != 0) {
		return;
	}
	if (((uint32_t)RPROC_RUNNING == hbrproc->state) || ((uint32_t)RPROC_ATTACHED == hbrproc->state)) {
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		idr_for_each(&(hbrproc->notifyids), hobot_remoteproc_rpmsg_work_cb, hbrproc);
	} else {
		dev_warn(&hbrproc->dev, "vdsp%d is not running/attach, state:%d\n",
			pdata->device_index, hbrproc->state);
	}
	mutex_unlock(&hbrproc->lock);
}

static void hobot_boot_handler(struct mbox_client *cl, void *mssg)
{
	struct hobot_rproc_vdsp_pdata *pdata =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_rproc_vdsp_pdata *)dev_get_drvdata(cl->dev);

	complete(&pdata->completion_boot);
}

static void hobot_log_handler(struct mbox_client *cl, void *mssg)
{
	struct hobot_rproc_vdsp_pdata *pdata =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		(struct hobot_rproc_vdsp_pdata *)dev_get_drvdata(cl->dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	uint32_t *ipcdata = (uint32_t *)mssg;

	atomic_long_set(&pdata->log_write_index, (long)ipcdata[1]);
	complete(&pdata->completion_log);
}

// wait vdsp jump into pwait mode
static void hobot_remoteproc_vdsp_pwait_mode_sync(struct hobot_rproc_vdsp_pdata *pdata)
{
	uint32_t time_max = 1000;  // unit:ms
	uint32_t time_interval = 100;  // unit:ms
	uint32_t cnt = 0;
	do {
		uint32_t val = 0;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		regmap_read(pdata->vdsp_regmap, HOBOT_VDSP_PWAIT_OFFSET, &val);
		// bit6: vdsp*_PWaitMode, 0:Y/1:N
		if (0u == (BIT(0) & val)) {
			break;
		}
#else
		regmap_read(pdata->vdsp_regmap, pdata->cvsysapb_reg_regoffset_ctl_status, &val);
		// bit6: vdsp*_PWaitMode, 0:Y/1:N
		if (0u == (BIT(6) & val)) {
			break;
		}
#endif
		msleep(time_interval);
		cnt++;
		dev_warn(&pdata->hbrproc->dev, "try wait vdsp pwait mode cnt:%d val:0x%x\n", cnt, val);
	} while (cnt * time_interval < time_max);
}

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static void hobot_enable_litemmu_fusa(struct hobot_rproc_vdsp_pdata *pdata)
{
	uint32_t value = 0U;

	if (pdata->fusa_wa_data.litemmu_fusa_wa_flag != 0U) {
		dev_info(&pdata->hbrproc->dev, "ready to enable litemmu fusa registers\n");

		//password enable
		writel(pdata->fusa_wa_data.enable_pwd,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.idma_litemmu_addr + pdata->fusa_wa_data.pwd_offset);
		//clear irq status
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		value = readl(pdata->fusa_wa_data.idma_litemmu_addr + pdata->fusa_wa_data.status_offset);
		dev_dbg(&pdata->hbrproc->dev, "idma_litemmu_addr err status:0x%x\n", value);
		writel(pdata->fusa_wa_data.mask_bits & value,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.idma_litemmu_addr + pdata->fusa_wa_data.status_offset);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		value = readl(pdata->fusa_wa_data.idma_litemmu_addr + pdata->fusa_wa_data.status_offset);
		dev_dbg(&pdata->hbrproc->dev, "idma_litemmu_addr after clear err status:0x%x\n", value);
		//clear mask
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		value = readl(pdata->fusa_wa_data.idma_litemmu_addr + pdata->fusa_wa_data.mask_offset);
		writel((~pdata->fusa_wa_data.mask_bits) & value,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.idma_litemmu_addr + pdata->fusa_wa_data.mask_offset);
		//password disable
		writel(pdata->fusa_wa_data.default_pwd,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.idma_litemmu_addr + pdata->fusa_wa_data.pwd_offset);

		//password enable
		writel(pdata->fusa_wa_data.enable_pwd,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.core_litemmu_addr + pdata->fusa_wa_data.pwd_offset);
		//clear irq status
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		value = readl(pdata->fusa_wa_data.core_litemmu_addr + pdata->fusa_wa_data.status_offset);
		dev_dbg(&pdata->hbrproc->dev, "core_litemmu_addr err status:0x%x\n", value);
		writel(pdata->fusa_wa_data.mask_bits & value,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.core_litemmu_addr + pdata->fusa_wa_data.status_offset);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		value = readl(pdata->fusa_wa_data.core_litemmu_addr + pdata->fusa_wa_data.status_offset);
		dev_dbg(&pdata->hbrproc->dev, "core_litemmu_addr after clear err status:0x%x\n", value);
		//clear mask
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		value = readl(pdata->fusa_wa_data.core_litemmu_addr + pdata->fusa_wa_data.mask_offset);
		writel((~pdata->fusa_wa_data.mask_bits) & value,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.core_litemmu_addr + pdata->fusa_wa_data.mask_offset);
		//password disable
		writel(pdata->fusa_wa_data.default_pwd,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.core_litemmu_addr + pdata->fusa_wa_data.pwd_offset);
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static void hobot_disable_litemmu_fusa(struct hobot_rproc_vdsp_pdata *pdata)
{
	uint32_t value = 0U;

	if (pdata->fusa_wa_data.litemmu_fusa_wa_flag != 0U) {
		dev_info(&pdata->hbrproc->dev, "ready to disable litemmu fusa registers\n");

		//password enable
		writel(pdata->fusa_wa_data.enable_pwd,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.core_litemmu_addr + pdata->fusa_wa_data.pwd_offset);
		//mask interrupt
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		value = readl(pdata->fusa_wa_data.core_litemmu_addr + pdata->fusa_wa_data.mask_offset);
		writel(pdata->fusa_wa_data.mask_bits | value,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.core_litemmu_addr + pdata->fusa_wa_data.mask_offset);
		//password disable
		writel(pdata->fusa_wa_data.default_pwd,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.core_litemmu_addr + pdata->fusa_wa_data.pwd_offset);

		writel(pdata->fusa_wa_data.enable_pwd,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.idma_litemmu_addr + pdata->fusa_wa_data.pwd_offset);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		value = readl(pdata->fusa_wa_data.idma_litemmu_addr + pdata->fusa_wa_data.mask_offset);
		writel(pdata->fusa_wa_data.mask_bits | value,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.idma_litemmu_addr + pdata->fusa_wa_data.mask_offset);
		writel(pdata->fusa_wa_data.default_pwd,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
				pdata->fusa_wa_data.idma_litemmu_addr + pdata->fusa_wa_data.pwd_offset);
	}
}
#endif

static int32_t hobot_remoteproc_shutdown_vdsp_nolock(int32_t dsp_id)
{
	int32_t ret = 0;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;
	struct rproc *prproc = NULL;

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s: vdsp%d pdata is NULL\n", __func__, dsp_id);
		return -EINVAL;
	}

	prproc = pdata->hbrproc;

	if ((prproc->state == (uint32_t)RPROC_OFFLINE) || (1 == pdata->async_boot_running_flag)) {
		dev_warn(&prproc->dev, "%s: vdsp%d boot_state:%d async_boot_running_flag:%d\n",
			__func__, dsp_id, pdata->boot_state, pdata->async_boot_running_flag);
		return -EINVAL;
	}

	if (pdata->vdsp_heartbeat.enable) {
		(void)vdsp_heartbeat_stop(pdata);
	}

	(void)hobot_remoteproc_vdsp_wwdt_request(pdata, WWDT_DISABLE);
	ret = rproc_shutdown(prproc);
	if (ret != 0) {
		hobot_remoteproc_vdsp_wwdt_sysreg_ctrl(pdata, WWDT_DISABLE);
	}
	pdata->boot_state = (uint32_t)RPROC_OFFLINE;

	return ret;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp shutdown
 *
 * @param[in] dsp_id: vdsp id
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hobot_remoteproc_shutdown_vdsp(int32_t dsp_id)
{
	int32_t ret;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;
	struct rproc *prproc = NULL;

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s: vdsp%d pdata is NULL\n", __func__, dsp_id);
		return -EINVAL;
	}

	prproc = pdata->hbrproc;

	ret = mutex_lock_interruptible(&(pdata->mutex_boot));
	if (ret) {
		dev_err(&prproc->dev, "%s vdsp%d mutex_lock_interruptible mutex_boot failed\n",
			__func__, dsp_id);
		return -EINVAL;
	}

	ret = hobot_remoteproc_shutdown_vdsp_nolock(dsp_id);
	pdata->vdsp_started_by_user = 0;

	mutex_unlock(&(pdata->mutex_boot));

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_remoteproc_shutdown_vdsp);/*PRQA S 0307*//*kernel macro*/

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp get status
 *
 * @param[in] dsp_id: vdsp id
 * @param[out] status: state of vdsp running
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hobot_remoteproc_get_vdsp_status(int32_t dsp_id, uint32_t* status)
{
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s vdsp%d pdata is NULL\n", __func__, dsp_id);
		return -EINVAL;
	}

	if (NULL == status) {
		dev_err(&pdata->hbrproc->dev, "vdsp%d rproc or status is NULL\n", dsp_id);
		return -EINVAL;
	}

	*status = pdata->boot_state;

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_remoteproc_get_vdsp_status);/*PRQA S 0307*//*kernel macro*/

#ifdef CONFIG_HOBOT_VDSP_STL
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_LEVEL_01
static int32_t diag_vdsp_thread(void *arg)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)arg;
	struct device *localdev = &pdata->hbrproc->dev;
	struct diag_vdsp_info vdsp_recv;
	uint16_t module_id[2] = {(uint16_t)ModuleId_Vdsp0, (uint16_t)ModuleId_Vdsp1};
	uint16_t event_id[2] = {(uint16_t)EventId_Vdsp0SoftErr, (uint16_t)EventId_Vdsp1SoftErr};
	uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
	dev_info(localdev, "%s vdsp%d start\n", __func__, pdata->device_index);

	while (!kthread_should_stop()) {
		ret = hb_rpmsg_recv(pdata->vdsp_diag_handle, (char *)&vdsp_recv, (int32_t)sizeof(vdsp_recv));

		if (ret < 0) {
			dev_warn(localdev, "vdsp%d rpmsg_recv ret[%d]: %s\n",
				pdata->device_index, ret, hb_rpmsg_error_message(ret));
			break;
		} else {
			//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			dev_dbg(localdev, "vdsp%d recv STL event_id: 0x%04x.\n",
				pdata->device_index, vdsp_recv.event_id);
			if (vdsp_recv.vdsp_id != (uint16_t)pdata->device_index) {
				dev_warn(localdev, "vdsp%d is not match with vdsp_id-%d event_id:0x%04x.\n",
					pdata->device_index, vdsp_recv.vdsp_id, vdsp_recv.event_id);
			}
			payload[0] = (uint8_t)vdsp_recv.event_id;
			ret = diag_send_event_software_payload(module_id[pdata->device_index],
				event_id[pdata->device_index], (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, payload);
			if (ret < 0) {
				dev_err(localdev, "[%s, %d] vdsp%d diag_send_event_software_payload failed ret = %d",
					__func__, __LINE__, pdata->device_index, ret);
				return -1;
			}
		}

		msleep_interruptible(1000);
	}

	dev_info(localdev, "%s vdsp%d end\n", __func__, pdata->device_index);
	return ret;
}
#endif

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp wait ipc connect
 *
 * @param[in] rproc_vdsp: struct rproc
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_LEVEL_01
static int32_t vdsp_wait_ipc_connect(struct rproc *rproc_vdsp)
{
	int32_t ret;
	int32_t rpmsg_connect_timeout = VDSP_RPMSG_CONNECT_TIMEOUT_MS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hobot_rproc_vdsp_pdata *pdata = rproc_vdsp->priv;
	int32_t dsp_id = pdata->device_index;

	if (!(0 < pdata->wait_timeout && pdata->wait_timeout <= VDSP_RPMSG_CONNECT_TIMEOUT_MS)) {
		pdata->wait_timeout = VDSP_RPMSG_CONNECT_TIMEOUT_MS;
	}

	dev_info(&rproc_vdsp->dev, "%s, vdsp%d wait boot start\n", __func__, dsp_id);

	ret = (int32_t)wait_for_completion_timeout(
		&pdata->completion_boot, msecs_to_jiffies((unsigned int)pdata->wait_timeout));
	if (ret == 0) {
		dev_err(&rproc_vdsp->dev, "%s, vdsp%d wait boot timeout\n", __func__, dsp_id);
		return -ETIMEDOUT;
	} else {
		dev_info(&rproc_vdsp->dev, "%s, vdsp%d wait boot completion, ret:%d vdsp_is_stop_flag:%d\n",
			__func__, dsp_id, ret, pdata->vdsp_is_stop_flag);
		if (1u == pdata->vdsp_is_stop_flag) {
			dev_warn(&rproc_vdsp->dev, "wait ipc connect failed\n");
			return -EFAULT;
		}
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = hb_rpmsg_connect_server((const char *)pdata->vdsp_device_server, RPMSG_F_BLOCK,
		rpmsg_connect_timeout, &(pdata->vdsp_dev_handle));
	if (ret < 0) {
		dev_err(&rproc_vdsp->dev, "%s, vdsp%d device server error %d\n", __func__, dsp_id, ret);
		return ret;
	}
	dev_info(&rproc_vdsp->dev, "%s, vdsp%d device server success %d\n", __func__, dsp_id, ret);

#ifdef CONFIG_HOBOT_VDSP_STL
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = hb_rpmsg_connect_server((const char *)pdata->vdsp_diag_server, RPMSG_F_BLOCK,
		0, &(pdata->vdsp_diag_handle));
	if (ret < 0) {
		dev_err(&rproc_vdsp->dev, "%s, vdsp%d diag server connect error %d\n", __func__, dsp_id, ret);
		hb_rpmsg_disconnect_server(pdata->vdsp_dev_handle);
		pdata->vdsp_dev_handle = NULL;
		return ret;
	}
	dev_info(&rproc_vdsp->dev, "%s, vdsp%d diag server success %d\n", __func__, dsp_id, ret);

	pdata->diag_task_vdsp = kthread_run(diag_vdsp_thread, pdata, pdata->vdsp_diag_threadname);
	if (IS_ERR(pdata->diag_task_vdsp)) {
		dev_err(&rproc_vdsp->dev, "%s, vdsp%d diag thread creat failed: %ld.\n",
			__func__, dsp_id, PTR_ERR(pdata->diag_task_vdsp));
		hb_rpmsg_disconnect_server(pdata->vdsp_dev_handle);
		pdata->vdsp_dev_handle = NULL;
		hb_rpmsg_disconnect_server(pdata->vdsp_diag_handle);
		pdata->vdsp_diag_handle = NULL;
		return ret;
	}
#endif

	timesync_avg_latency_update(pdata);
	timesync_vdsp_timestamp_update(pdata, NULL);
	pdata->boot_state = (uint32_t)RPROC_RUNNING;

	// only start to assign enable flag, avoid be changed during runtime
	pdata->vdsp_heartbeat.enable = g_heartbeat_enable;
	if (pdata->vdsp_heartbeat.enable) {
		(void)vdsp_heartbeat_start(pdata);
	}

	ret = hobot_remoteproc_vdsp_notify(pdata, HB_VDSP_NOTIFICATION_RUNNING);
	if (0 != ret) {
		dev_err(&rproc_vdsp->dev, "vdsp boot notify failed will shutdown\n");
		(void)hobot_remoteproc_shutdown_vdsp_nolock(pdata->device_index);
		return ret;
	}

	return 0;
}

/**
 * refs from rproc_handle_version: only for vdsp fw version check
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int32_t hb_vdsp_check_fw_version(struct rproc *rp)
{
	int32_t ret = 0;
	char *ver[3];
	char fw_version[64];
	char *pversion = fw_version;
	long dsp_fw_major_version = 0;
	long dsp_fw_minor_version = 0;
	const int dsp_fw_major_version_offset = 7;  // VDSP_MAJOR_VERSION_OFFSET
	uint32_t i;

	(void)strncpy(fw_version, rp->version.version, sizeof(fw_version));
	// example: VDSP0_V1.3.1_20240812155305_debug
	pversion = &pversion[dsp_fw_major_version_offset];

	dev_info(&rp->dev, "compatible version:>=%d.%d.*, fw_version:%s, check-flag:%d\n",
		HB_DSP_FW_COMP_MAJOR, HB_DSP_FW_COMP_MINOR, fw_version, fw_compitable_check);

	if (!fw_compitable_check) {
		return 0;
	}

	// split version string
	for (i = 0; i < sizeof(ver)/sizeof(ver[0]) - 1u; ++i) {
		ver[i] = strsep(&pversion, ".");
	}
	dsp_fw_major_version = simple_strtol(ver[0], NULL, 10);
	dsp_fw_minor_version = simple_strtol(ver[1], NULL, 10);

	if (dsp_fw_major_version < HB_DSP_FW_COMP_MAJOR) {
		dev_err(&rp->dev, "Incompatible major version: %ld<%d\n", dsp_fw_major_version, HB_DSP_FW_COMP_MAJOR);
		ret = -EINVAL;
	} else if (dsp_fw_major_version == HB_DSP_FW_COMP_MAJOR) {
		if (dsp_fw_minor_version < HB_DSP_FW_COMP_MINOR) {
			dev_err(&rp->dev, "Incompatible minor version: %ld<%d\n", dsp_fw_minor_version, HB_DSP_FW_COMP_MINOR);
			ret = -EINVAL;
		}
	} else {
		dev_info(&rp->dev, "vdsp fw version check pass\n");
	}

	return ret;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp async boot work handler
 *
 * @param[in] work: work
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_LEVEL_01
static void vdsp_async_boot_work_handler(struct work_struct *work)
{
	int32_t ret = 0;
	int32_t dsp_id = 0;
	struct hobot_rproc_vdsp_pdata *pdata =
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	container_of(work, struct hobot_rproc_vdsp_pdata, work_async_boot);/*PRQA S 2810, 0497*/

	dsp_id = pdata->device_index;

	ret = mutex_lock_interruptible(&(pdata->mutex_boot));
	if (ret) {
		dev_err(&pdata->hbrproc->dev, "%s vdsp%d lock failed , ret = %d\n", __func__, dsp_id, ret);
		pdata->async_boot_running_flag = 0;
		complete(&pdata->completion_async_poll);
		return;
	}

	ret = rproc_boot(pdata->hbrproc);
	if (ret < 0) {
		dev_err(&pdata->hbrproc->dev, "%s vdsp%d rproc_boot failed\n", __func__, dsp_id);
		pdata->async_boot_running_flag = 0;
		complete(&pdata->completion_async_poll);
		mutex_unlock(&(pdata->mutex_boot));
		return;
	}

	ret = hb_vdsp_check_fw_version(pdata->hbrproc);
	if (ret < 0) {
		dev_err(&pdata->hbrproc->dev, "%s vdsp%d check_fw_version failed\n", __func__, dsp_id);
		rproc_shutdown(pdata->hbrproc);
		pdata->async_boot_running_flag = 0;
		complete(&pdata->completion_async_poll);
		mutex_unlock(&(pdata->mutex_boot));
		return;
	}

	ret = vdsp_wait_ipc_connect(pdata->hbrproc);
	if (ret) {
		dev_err(&pdata->hbrproc->dev, "%s vdsp%d vdsp_wait_ipc_connect failed\n",
			__func__, dsp_id);
		rproc_shutdown(pdata->hbrproc);
		pdata->async_boot_running_flag = 0;
		complete(&pdata->completion_async_poll);
		mutex_unlock(&(pdata->mutex_boot));
		return;
	}

	pdata->async_boot_running_flag = 0;
	complete(&pdata->completion_async_poll);

	mutex_unlock(&(pdata->mutex_boot));
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp parse path and name
 *
 * @param[in] total_path: firmware path with name
 * @param[out] firmware_name: firmware name
 * @param[out] firmware_path: firmware path
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int32_t parse_vdsp_name(const char *total_path, char* firmware_name,
	char* firmware_path)
{
	int32_t ret = -1;
	char *last_slash = NULL;
	int32_t pathlen = 0;
	int32_t namelen = 0;

	last_slash = strrchr(total_path, (int32_t)'/');
	if (NULL != last_slash) {
		pathlen = (int32_t)(last_slash - total_path);
		if (pathlen >= (int32_t)VDSP_PATH_SIZE) {
			pr_err("%s: fw path length-%d overflow %d\n", __func__, pathlen, VDSP_PATH_SIZE);
			return -E2BIG;
		}
		if (pathlen < 1) {
			pr_err("%s: total_path-%s is only path\n", __func__, total_path);
			return -EINVAL;
		}

		namelen = (int32_t)strlen(total_path) - pathlen - 1;
		if (namelen >= (int32_t)VDSP_PATH_SIZE) {
			pr_err("%s: fw name length-%d overflow %d\n", __func__, namelen, VDSP_PATH_SIZE);
			return -E2BIG;
		}

		strncpy(firmware_path, total_path, (size_t)pathlen);
		firmware_path[pathlen] = '\0';

		if (namelen > 0) {
#if defined __QNX__
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			strncpy(firmware_name, last_slash+1, VDSP_PATH_SIZE - 1u);
#else
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			strncpy(firmware_name, last_slash+1, strlen(last_slash+1) + 1U);
#endif
		}

		ret = 0;
	} else {
		pr_err("%s: total_path-%s invalid\n", __func__, total_path);
		return -EINVAL;
	}

	return ret;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp reset
 *
 * @param[in] dsp_id: vdsp id
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hobot_remoteproc_reset_vdsp(int32_t dsp_id)
{
	int32_t ret = 0;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s vdsp%d pdata is NULL\n", __func__, dsp_id);
		return -EINVAL;
	}

	mutex_lock(&(pdata->mutex_msg_mode));
	(void)hobot_remoteproc_shutdown_vdsp(dsp_id);

	ret = hobot_remoteproc_boot_vdsp_common(dsp_id, VDSP_BOOT_MODE_SYNC, NULL);
	mutex_unlock(&(pdata->mutex_msg_mode));
	if (ret < 0) {
		pr_err("%s vdsp%d boot error, ret =%d\n", __func__, dsp_id, ret);
		return -EFAULT;
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_remoteproc_reset_vdsp);/*PRQA S 0307*//*kernel function*/

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp boot
 *
 * @param[in] dsp_id: vdsp id
 * @param[in] timeout: timeout
 * @param[in] total_path: firmware path with name
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
static int32_t hobot_remoteproc_boot_vdsp_common(int32_t dsp_id, int32_t timeout, const char *total_path)
{
	int32_t ret = 0;
	char firmware_name[VDSP_PATH_SIZE] = {0};
	char firmware_path[VDSP_PATH_SIZE] = {0};
	struct path localpath;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s vdsp%d pdata is NULL\n", __func__, dsp_id);
		return -EINVAL;
	}

	pdata->wait_timeout = timeout;

	if (NULL != total_path && total_path[0] != '\0') {
		ret = parse_vdsp_name(total_path, firmware_name, firmware_path);
		if (0 == ret) {
			ret = hb_rproc_set_vdsp_fwpath(dsp_id, firmware_path);
			if (ret < 0) {
				dev_err(&pdata->hbrproc->dev, "%s vdsp%d set path-%s failed.\n",
					__func__, dsp_id, firmware_path);
				return -EINVAL;
			}
			if (strlen(firmware_name) > 0U) {
				ret = hb_rproc_set_vdsp_fwname(dsp_id, firmware_name);
				if (ret < 0) {
					dev_err(&pdata->hbrproc->dev, "%s vdsp%d set name-%s failed.\n",
						__func__, dsp_id, firmware_name);
					return -EINVAL;
				}
			}
		}
	}
	/* check fw exist */
	ret = hb_get_fw_path(firmware_path);
	if (ret < 0) {
		dev_err(&pdata->hbrproc->dev, "vdsp%d hb_get_fw_path is failed\n", dsp_id);
		return -EINVAL;
	}
	(void)memset(pdata->fwpathname, 0x00, VDSP_PATHNAME_SIZE);
	(void)snprintf(pdata->fwpathname, VDSP_PATHNAME_SIZE, "%s/%s", firmware_path, pdata->hbrproc->firmware);
	ret = kern_path(pdata->fwpathname, LOOKUP_FOLLOW, &localpath);
	if (ret != 0) {
		dev_err(&pdata->hbrproc->dev, "vdsp%d %s is not exist\n", dsp_id, pdata->fwpathname);
		return -EINVAL;
	}
	path_put(&localpath);

	ret = mutex_lock_interruptible(&(pdata->mutex_boot));
	if (ret < 0) {
		dev_err(&pdata->hbrproc->dev, "%s vdsp%d, lock failed, ret = %d\n", __func__, dsp_id, ret);
		return ret;
	}

	if ((pdata->boot_state == (uint32_t)RPROC_RUNNING) || (1 == pdata->async_boot_running_flag)) {
		dev_err(&pdata->hbrproc->dev, "%s vdsp%d boot failed, already running\n", __func__, dsp_id);
		mutex_unlock(&(pdata->mutex_boot));
		return -ETXTBSY;
	}

	if (VDSP_BOOT_MODE_ASYNC == timeout) {
		pdata->async_boot_running_flag = 1;
		queue_work(pdata->wq_async_boot, &(pdata->work_async_boot));
	} else {
		ret = rproc_boot(pdata->hbrproc);
		if (ret < 0) {
			dev_err(&pdata->hbrproc->dev, "%s vdsp%d rproc_boot failed\n", __func__, dsp_id);
			mutex_unlock(&(pdata->mutex_boot));
			return ret;
		}
		ret = hb_vdsp_check_fw_version(pdata->hbrproc);
		if (ret < 0) {
			dev_err(&pdata->hbrproc->dev, "%s vdsp%d check_fw_version failed\n", __func__, dsp_id);
			rproc_shutdown(pdata->hbrproc);
			mutex_unlock(&(pdata->mutex_boot));
			return ret;
		}
		ret = vdsp_wait_ipc_connect(pdata->hbrproc);
		if (ret < 0) {
			dev_err(&pdata->hbrproc->dev, "%s vdsp%d wait_ipc_connect failed\n", __func__, dsp_id);
			rproc_shutdown(pdata->hbrproc);
			mutex_unlock(&(pdata->mutex_boot));
			return ret;
		}
	}
	pdata->vdsp_started_by_user = 1;
	mutex_unlock(&(pdata->mutex_boot));

	return ret;
}

static inline void update_msg_mode(uint32_t new_mode, uint32_t *old_mode, struct hobot_rproc_vdsp_pdata *pdata)
{
	if (old_mode != NULL) {
		*old_mode = pdata->msg_mode_request;
	}
	pdata->msg_mode_request = new_mode;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_remoteproc_boot_vdsp(int32_t dsp_id, int32_t timeout, const char *total_path)
{
	int32_t ret;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;
	uint32_t msg_mode = 0;

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s vdsp%d pdata is NULL\n", __func__, dsp_id);
		return -EINVAL;
	}

	mutex_lock(&(pdata->mutex_msg_mode));
	update_msg_mode(MSG_MODE_DISABLE, &msg_mode, pdata);
	ret = hobot_remoteproc_boot_vdsp_common(dsp_id, timeout, total_path);
	if (ret < 0) {
		update_msg_mode(msg_mode, NULL, pdata);
	}
	mutex_unlock(&(pdata->mutex_msg_mode));

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_remoteproc_boot_vdsp);/*PRQA S 0307*//*kernel macro*/

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hobot_remoteproc_boot_vdsp_with_msg_mode(int32_t dsp_id, int32_t timeout, const char *total_path)
{
	int32_t ret;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;
	uint32_t msg_mode = 0;

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s vdsp%d pdata is NULL\n", __func__, dsp_id);
		return -EINVAL;
	}

	mutex_lock(&(pdata->mutex_msg_mode));
	update_msg_mode(MSG_MODE_ENABLE, &msg_mode, pdata);
	ret = hobot_remoteproc_boot_vdsp_common(dsp_id, timeout, total_path);
	if (ret < 0) {
		update_msg_mode(msg_mode, NULL, pdata);
	}
	mutex_unlock(&(pdata->mutex_msg_mode));

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_remoteproc_boot_vdsp_with_msg_mode);/*PRQA S 0307*//*kernel macro*/

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp async boot done
 *
 * @param[in] dsp_id: vdsp id
 *
 * @retval "0": not done
 * @retval "1": done
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hobot_vdsp_char_async_boot_work_done(int32_t dsp_id)
{
	int32_t ret = 0;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s vdsp%d pdata is NULL\n", __func__, dsp_id);
		return -EINVAL;
	}

	ret = mutex_lock_interruptible(&(pdata->mutex_boot));
	if (ret) {
		dev_err(&pdata->hbrproc->dev, "%s vdsp%d lock failed\n", __func__, dsp_id);
		return -EINVAL;
	}

	if (0 == pdata->async_boot_running_flag) {
		if (pdata->boot_state == (uint32_t)RPROC_RUNNING) {
			ret = 1;
		} else {
			ret = POLLERR;
		}
	}

	mutex_unlock(&(pdata->mutex_boot));

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_vdsp_char_async_boot_work_done);/*PRQA S 0307*//*kernel macro*/

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp wait async boot work complete
 *
 * @param[in] dsp_id: vdsp id
 *
 * @retval "0": not done
 * @retval "1": done
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
int32_t hobot_vdsp_char_wait_async_boot_work(int32_t dsp_id)
{
	int32_t ret = 0;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;
	uint64_t jiffies_timeout;

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s vdsp%d pdata is NULL\n", __func__, dsp_id);
		return -EINVAL;
	}

	jiffies_timeout = msecs_to_jiffies((unsigned int)VDSP_RPMSG_CONNECT_TIMEOUT_MS);
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(&pdata->hbrproc->dev, "%s, vdsp%d wait async boot work\n",
		__func__, dsp_id);

	ret = (int32_t)wait_for_completion_interruptible_timeout(&pdata->completion_async_poll,
		jiffies_timeout);
	if (ret < 0) {
		dev_err(&pdata->hbrproc->dev, "%s, vdsp%d wait async boot work failed, ret = %d\n",
			__func__, dsp_id, ret);
		return -EFAULT;
	} else if (ret == 0) {
		dev_err(&pdata->hbrproc->dev, "%s, vdsp%d wait async boot work timeout, ret = %d\n",
			__func__, dsp_id, ret);
		return -ETIMEDOUT;
	} else {
		//
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_vdsp_char_wait_async_boot_work);/*PRQA S 0307*//*kernel macro*/

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp stl reset
 *
 * @param[in] dsp_id: vdsp id
 * @param[out] rstcnt: count of vdsp reset
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t hobot_remoteproc_stl_reset_vdsp(int32_t dsp_id, uint32_t *reset_info)
{
	int32_t ret = 0;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;
	struct device *dev;
	ktime_t boottimens;
	struct vdsp_ctrl_evt_t ctrl_evt = {};

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s vdsp%d pdata is NULL\n", __func__, dsp_id);
		return -EINVAL;
	}

	dev = &pdata->hbrproc->dev;

	boottimens = ktime_get_boottime();
	pdata->reset_current_timeinms = ktime_to_ms(boottimens);

	dev_info(dev, "stl reset vdsp begin, reason:%d\n", reset_info[1]);

	ctrl_evt.ctrl_cmd = E_VDSP_CTRL_CMD_STL_RESET;
	ctrl_evt.priv_data = &pdata->completion_ctrl;
	ctrl_evt.param1 = reset_info[1];
	hobot_remoteproc_vdsp_ctrl_evt_in(pdata, &ctrl_evt);
	ret = (int32_t)wait_for_completion_timeout(
		&pdata->completion_ctrl, msecs_to_jiffies(VDSP_STL_RESET_WAIT_TIMEOUT));

	//reset count for stl
	if ((pdata->reset_current_timeinms - pdata->reset_fisrt_timeinms) > VDSP_RESET_COUNT_TIMEOUT) {
		pdata->reset_count = 0;
		pdata->reset_fisrt_timeinms = pdata->reset_current_timeinms;
	} else {
		pdata->reset_count++;
	}

	reset_info[0] = pdata->reset_count;

	dev_info(dev, "stl reset count:%d\n", pdata->reset_count);
	if (ret == 0) {
		dev_err(dev, "stl reset vdsp timeout\n");
	} else {
		dev_info(dev, "stl reset vdsp end, cost %dms\n", VDSP_STL_RESET_WAIT_TIMEOUT- jiffies_to_msecs((uint32_t)ret));
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hobot_remoteproc_stl_reset_vdsp);

static void trim_end(char *fwpath)
{
	char *p = strstr(fwpath, "\n");
	if (NULL != p) {
		p[0] = '\0';
	}
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp set firmware path
 *
 * @param[in] dsp_id: vdsp id
 * @param[in] path: firmware path
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hb_rproc_set_vdsp_fwpath(int32_t dsp_id, const char *localpath)
{
	int32_t ret = 0;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;
	char fwpath[VDSP_PATH_SIZE];

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s vdsp%d pdata is NULL\n", __func__, dsp_id);
		return -EINVAL;
	}

	ret = mutex_lock_interruptible(&(pdata->mutex_boot));
	if (ret) {
		dev_err(&pdata->hbrproc->dev, "%s vdsp%d mutex_lock_interruptible failed\n",
			__func__, dsp_id);
		return -EINVAL;
	}

	(void)snprintf(fwpath, sizeof(fwpath), "%s", localpath);
	trim_end(fwpath);
	ret = hb_set_fw_path(fwpath);
	if (ret < 0) {
		dev_err(&pdata->hbrproc->dev, "%s vdsp%d set fw path failed\n", __func__, dsp_id);
		mutex_unlock(&(pdata->mutex_boot));
		return ret;
	}

	mutex_unlock(&(pdata->mutex_boot));

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_rproc_set_vdsp_fwpath);/*PRQA S 0307*//*kernel macro*/

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp set firmware name
 *
 * @param[in] dsp_id: vdsp id
 * @param[in] name: firmware name
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hb_rproc_set_vdsp_fwname(int32_t dsp_id, const char *name)
{
	int32_t ret = 0;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	pdata = get_vdsp_pdata(dsp_id);
	if (NULL == pdata) {
		pr_err("%s vdsp%d pdata is NULL\n", __func__, dsp_id);
		return -EINVAL;
	}

	ret = mutex_lock_interruptible(&(pdata->mutex_boot));
	if (ret) {
		dev_err(&pdata->hbrproc->dev, "%s vdsp%d mutex_lock_interruptible failed\n",
			__func__, dsp_id);
		return -EINVAL;
	}

	ret = rproc_set_firmware(pdata->hbrproc, name);
	if (ret < 0) {
		dev_err(&pdata->hbrproc->dev, "%s vdsp%d set fw name failed\n", __func__, dsp_id);
		mutex_unlock(&(pdata->mutex_boot));
		return ret;
	}

	mutex_unlock(&(pdata->mutex_boot));

	return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_rproc_set_vdsp_fwname);/*PRQA S 0307*//*kernel macro*/

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp parse reserve mem init
 *
 * @param[in] pdev: platform device
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t parse_reserve_mem(struct platform_device *pdev)
{
	int32_t ret = 0;
	resource_size_t size;
	struct resource vdsp_ddr_reserved;
	struct device_node *dnode;
	struct hobot_rproc_vdsp_pdata *pdata =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		(struct hobot_rproc_vdsp_pdata *)(pdev->dev.driver_data);
	char str_dts_ddr[VDSP_PATH_SIZE] = {0};

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_iram0_map_addr", 0,
	  &(pdata->vdsp_iram0_map_addr));
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get vdsp_iram0_map_addr error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_iram0_map_addr", 1,
	  &(pdata->vdsp_iram0_size));
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get vdsp_iram0_map_addr size error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_dram0_map_addr", 0,
	  &(pdata->vdsp_dram0_map_addr));
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get vdsp_dram0_map_addr error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_dram0_map_addr", 1,
	  &(pdata->vdsp_dram0_size));
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get vdsp_dram0_map_addr size error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_dram1_map_addr", 0,
	  &(pdata->vdsp_dram1_map_addr));
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get vdsp_dram1_map_addr error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_dram1_map_addr", 1,
	  &(pdata->vdsp_dram1_size));
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get vdsp_dram1_map_addr size error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_ddr_addr", 0,
	  &(pdata->vdsp_ddr_addr));
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get vdsp_ddr_addr error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_ddr_addr", 1,
	  &(pdata->vdsp_ddr_size));
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get vdsp_ddr_addr size error\n", pdata->device_index);
		return -EINVAL;
	}

	{
		dnode = of_find_node_by_path("/reserved-memory");
		if (dnode == NULL) {
			dev_err(&pdev->dev, "vdsp%d Hobot can't find reserved mem in memmory dts\n",
				pdata->device_index);
			return -EINVAL;
		}

		(void)snprintf(str_dts_ddr, sizeof(str_dts_ddr), "vdsp%d-ddr", pdata->device_index);
		dnode = of_find_compatible_node(dnode, NULL, str_dts_ddr);
		if (dnode == NULL) {
			dev_err(&pdev->dev, "vdsp%d Hobot can't find ddr mem in memmory dts\n",
				pdata->device_index);
			return -EINVAL;
		}

		//ioremap ddr reserved
		if (0 == of_address_to_resource(dnode, 0, &vdsp_ddr_reserved)) {
			dev_info(&pdev->dev, "vdsp%d ddr Custom mem start 0x%llx, size 0x%llx\n",
				pdata->device_index, vdsp_ddr_reserved.start, resource_size(&vdsp_ddr_reserved));
		} else {
			dev_err(&pdev->dev, "vdsp%d ddr of_address_to_resource failed!\n", pdata->device_index);
			return -EINVAL;
		}

		size = resource_size(&vdsp_ddr_reserved);

		if (size != pdata->vdsp_ddr_size) {
			dev_err(&pdev->dev, "vdsp%d ddr size config is not match!\n", pdata->device_index);
			return -EINVAL;
		}

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		pdata->mem_reserved[RESERVE_MEM_TYPE_DDR] = ioremap_np(vdsp_ddr_reserved.start, size);
		if (pdata->mem_reserved[RESERVE_MEM_TYPE_DDR] == NULL) {
			dev_err(&pdev->dev, "vdsp%d ioremap reserved ddr error\n", pdata->device_index);
			return -ENOMEM;
		}
		pdata->mem_reserved_size[RESERVE_MEM_TYPE_DDR] = (uint32_t)size;/*PRQA S 4461*/
	}

	return 0;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp parse reserve mem deinit
 *
 * @param[in] pdev: platform device
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void parse_reserve_mem_deinit(struct platform_device *pdev)
{
	struct hobot_rproc_vdsp_pdata *pdata =
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		(struct hobot_rproc_vdsp_pdata *)(pdev->dev.driver_data);

	if (NULL != pdata->mem_reserved[RESERVE_MEM_TYPE_DDR]) {
		iounmap(pdata->mem_reserved[RESERVE_MEM_TYPE_DDR]);
	}
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp ipc interrupt init
 *
 * @param[in] pdev: platform device
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t ipc_interrupt_init(struct platform_device *pdev)
{
	int32_t ret = 0;
	u32 log_addr = 0;
	u32 log_size = 0;
	u32 shm_log_lock_id = 0;
	u32 cvsysapb_fchm_reg_va_vdsp = 0;
	u32 cvsysapb_fchm_reg_va_vdsp_rang = 0;
	u32 cvsysapb_erm_reg_va_vdsp = 0;
	u32 cvsysapb_erm_reg_va_vdsp_rang = 0;
	struct device_node *np;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)(
	pdev->dev.driver_data);
	int32_t dsp_id = pdata->device_index;

	ret = of_property_read_u32(pdev->dev.of_node, "clock_max_freq",
	  &(pdata->clock_max_freq));
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get clock_max_freq error\n", dsp_id);
		return -EINVAL;
	}

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	ret = of_property_read_u32(pdev->dev.of_node, "clock_low_freq",
	  &(pdata->clock_low_freq));
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get clock_low_freq error\n", dsp_id);
		return -EINVAL;
	}
#endif

	ret = of_property_read_u32_index(pdev->dev.of_node, "log-addr", 0, &log_addr);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get log-addr error\n", dsp_id);
		return -EINVAL;
	}
	ret = of_property_read_u32_index(pdev->dev.of_node, "log-addr", 1, &log_size);

	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get log-size error\n", dsp_id);
		return -EINVAL;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "shm_log_lock_id",
	&shm_log_lock_id);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get shm_log_lock_id error\n", dsp_id);
		return -EINVAL;
	}

	np = of_find_node_by_name(pdev->dev.of_node, "vdsp_tee_regmap");
	if (NULL != np) {
		pdata->vdsp_regmap = syscon_tee_node_to_regmap(np);
		dev_info(&pdev->dev, "vdsp_tee_regmap be found np:%pK vdsp_regmap:%pK\n", np, pdata->vdsp_regmap);
	} else {
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		dev_err(&pdev->dev, "vdsp%d failed to get vdsp_tee_regmap device node\n", dsp_id);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL((void *)pdata->vdsp_regmap)) {
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		dev_err(&pdev->dev, "vdsp%d failed to get regmap %ld\n", dsp_id, PTR_ERR((void *)pdata->vdsp_regmap));
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "cvsysapb_reg_regoffset_value_clk_gate_en", 0,
		&pdata->cvsysapb_reg_regoffset_clk_gate_en);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get cvsysapb_reg_regoffset_clk_gate_en error\n", dsp_id);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "cvsysapb_reg_regoffset_value_clk_gate_en", 1,
		&pdata->cvsysapb_reg_value_clk_gate_en);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get cvsysapb_reg_value_clk_gate_en error\n", dsp_id);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "cvsysapb_reg_regoffset_value_altresetvec", 0,
		&pdata->cvsysapb_reg_regoffset_altresetvec);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get cvsysapb_reg_regoffset_altresetvec error\n", dsp_id);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "cvsysapb_reg_regoffset_value_altresetvec", 1,
		&pdata->cvsysapb_reg_value_altresetvec);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get cvsysapb_reg_value_altresetvec error\n", dsp_id);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "cvsysapb_reg_regoffset_value_ctl_status", 0,
		&pdata->cvsysapb_reg_regoffset_ctl_status);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get cvsysapb_reg_regoffset_ctl_status error\n", dsp_id);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "cvsysapb_reg_regoffset_value_ctl_status", 1,
		&pdata->cvsysapb_reg_value_ctl_status);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get cvsysapb_reg_value_ctl_status error\n", dsp_id);
		return -EINVAL;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "cvsysapb_reg_bitoffset_ctl_status_runstall",
		&pdata->cvsysapb_reg_bitoffset_ctl_runstall);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get cvsysapb_reg_bitoffset_ctl_runstall error\n", dsp_id);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "cvsysapb_fchm_reg_va_vdsp", 0,
	  &cvsysapb_fchm_reg_va_vdsp);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get cvsysapb_fchm_reg_va_vdsp error\n", dsp_id);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "cvsysapb_fchm_reg_va_vdsp", 1,
	  &cvsysapb_fchm_reg_va_vdsp_rang);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get cvsysapb_fchm_reg_va_vdsp_rang error\n", dsp_id);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "cvsysapb_erm_reg_va_vdsp", 0,
	  &cvsysapb_erm_reg_va_vdsp);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get cvsysapb_erm_reg_va_vdsp error\n", dsp_id);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "cvsysapb_erm_reg_va_vdsp", 1,
	  &cvsysapb_erm_reg_va_vdsp_rang);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get cvsysapb_erm_reg_va_vdsp_rang error\n", dsp_id);
		return -EINVAL;
	}

	pdata->log_addr_va = ioremap(log_addr, log_size);
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	dev_dbg(&pdev->dev, "vdsp%d ioremap log_addr 0x%x 0x%x.\n", dsp_id, log_addr, log_size);
	if (NULL == pdata->log_addr_va) {
		dev_err(&pdev->dev, "vdsp%d ioremap log_addr_va error\n", dsp_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_interrupt_init;
	}
	pdata->log_size = log_size;

#ifdef CONFIG_VDSP_NEED_DEBUG
	pdata->cvsysapb_fchm_reg_va_vdsp = ioremap(cvsysapb_fchm_reg_va_vdsp,
		cvsysapb_fchm_reg_va_vdsp_rang);
	if (NULL == pdata->cvsysapb_fchm_reg_va_vdsp) {
		dev_err(&pdev->dev, "vdsp%d ioremap ipi_reason_to_a_va error\n", dsp_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_ioremap_cvsysapb_reg_va_vdsp;
	}
	pdata->cvsysapb_erm_reg_va_vdsp = ioremap(cvsysapb_erm_reg_va_vdsp,
		cvsysapb_erm_reg_va_vdsp_rang);
	if (NULL == pdata->cvsysapb_erm_reg_va_vdsp) {
		dev_err(&pdev->dev, "vdsp%d ioremap ipi_reason_to_a_va error\n", dsp_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_ioremap_cvsysapb_fchm_reg_va_vdsp;
	}
#endif

	pdata->shm_log_lock = devm_hwspin_lock_request_specific(&pdev->dev, shm_log_lock_id);
	if (NULL == pdata->shm_log_lock) {
		dev_err(&pdev->dev, "vdsp%d hwspin_lock_request %d err\n", dsp_id, shm_log_lock_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_ioremap_cvsysapb_erm_reg_va_vdsp;
	} else {
		pdata->shm_log_use_hwspin = 1;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS] ## violation reason SYSSW_V_10.8_01
	pdata->fwpathname = (char *)kzalloc(VDSP_PATHNAME_SIZE, GFP_KERNEL);
	if (NULL == pdata->fwpathname) {
		pr_err("%s vdsp%d Can't alloc fw pathname mem\n", __func__, dsp_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_fwpathname;
	}

	return 0;

err_fwpathname:
	kfree(pdata->fwpathname);
err_ioremap_cvsysapb_erm_reg_va_vdsp:
#ifdef CONFIG_VDSP_NEED_DEBUG
	iounmap(pdata->cvsysapb_erm_reg_va_vdsp);
err_ioremap_cvsysapb_fchm_reg_va_vdsp:
	iounmap(pdata->cvsysapb_fchm_reg_va_vdsp);
err_ioremap_log_addr_va:
#endif
	iounmap(pdata->log_addr_va);
err_interrupt_init:
	return -ENOMEM;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp ipc interrupt deinit
 *
 * @param[in] pdev: platform device
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void ipc_interrupt_deinit(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)(
	pdev->dev.driver_data);

	iounmap(pdata->log_addr_va);
#ifdef CONFIG_VDSP_NEED_DEBUG
	iounmap(pdata->cvsysapb_fchm_reg_va_vdsp);
	iounmap(pdata->cvsysapb_erm_reg_va_vdsp);
#endif
	kfree(pdata->fwpathname);
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp irq init
 *
 * @param[in] pdev: platform device
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t irq_init(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)(
	pdev->dev.driver_data);
	int32_t dsp_id = pdata->device_index;
	char str_vdsp_ctrl_wq[VDSP_PATH_SIZE] = {0};
	char str_vdsp_async_wq[VDSP_PATH_SIZE] = {0};
	int32_t ret = 0;

	pdata->mclient_rpmsg.dev = &(pdev->dev);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pdata->mclient_rpmsg.tx_block = false;
	pdata->mclient_rpmsg.tx_tout = MBOX_TIMEOUT;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pdata->mclient_rpmsg.knows_txdone = false;
	pdata->mclient_rpmsg.rx_callback = hobot_rpmsg_handler;
	pdata->mclient_rpmsg.tx_prepare = NULL;
	pdata->mclient_rpmsg.tx_done = NULL;

	pdata->mchan_rpmsg = mbox_request_channel(&pdata->mclient_rpmsg, 0);
	if (IS_ERR(pdata->mchan_rpmsg)) {
		dev_err(&pdev->dev, "vdsp%d get mailbox channel:rpmsg failed\n", dsp_id);
		return -EFAULT;
	}
	ret = hb_mbox_cfg_trans_flags(pdata->mchan_rpmsg, 0);
	if (ret < 0) {
		mbox_free_channel(pdata->mchan_rpmsg);
		dev_err(&pdev->dev, "vdsp%d cfg mailbox channel:rpmsg failed\n", dsp_id);
		return -EFAULT;
	}

	pdata->mclient_boot.dev = &(pdev->dev);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pdata->mclient_boot.tx_block = true;
	pdata->mclient_boot.tx_tout = MBOX_TIMEOUT;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pdata->mclient_boot.knows_txdone = false;
	pdata->mclient_boot.rx_callback = hobot_boot_handler;
	pdata->mclient_boot.tx_prepare = NULL;
	pdata->mclient_boot.tx_done = NULL;

	pdata->mchan_boot = mbox_request_channel(&pdata->mclient_boot, 1);
	if (IS_ERR(pdata->mchan_boot)) {
		mbox_free_channel(pdata->mchan_rpmsg);
		dev_err(&pdev->dev, "vdsp%d get mailbox channel:boot failed\n", dsp_id);
		return -EFAULT;
	}

	ret = hb_mbox_cfg_trans_flags(pdata->mchan_boot, (int32_t)MBOX_TRANS_FLAGS);
	if (ret < 0) {
		mbox_free_channel(pdata->mchan_rpmsg);
		mbox_free_channel(pdata->mchan_boot);
		dev_err(&pdev->dev, "vdsp%d cfg mailbox channel:boot failed\n", dsp_id);
		return -EFAULT;
	}

	pdata->mclient_log.dev = &(pdev->dev);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pdata->mclient_log.tx_block = true;
	pdata->mclient_log.tx_tout = MBOX_TIMEOUT;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pdata->mclient_log.knows_txdone = false;
	pdata->mclient_log.rx_callback = hobot_log_handler;
	pdata->mclient_log.tx_prepare = NULL;
	pdata->mclient_log.tx_done = NULL;

	pdata->mchan_log = mbox_request_channel(&pdata->mclient_log, 2);
	if (IS_ERR(pdata->mchan_log)) {
		mbox_free_channel(pdata->mchan_rpmsg);
		mbox_free_channel(pdata->mchan_boot);
		dev_err(&pdev->dev, "vdsp%d get mailbox channel:log failed\n", dsp_id);
		return -EFAULT;
	}

	ret = hb_mbox_cfg_trans_flags(pdata->mchan_log, (int32_t)MBOX_TRANS_FLAGS);
	if (ret < 0) {
		dev_err(&pdev->dev, "vdsp%d cfg mailbox channel:log failed\n", dsp_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_irq_init;
	}

	pdata->irq_wwdt_early_reset = platform_get_irq(pdev, 0);
	if (pdata->irq_wwdt_early_reset < 0) {
		dev_err(&pdev->dev, "vdsp%d platform_get_irq irq_wwdt_early_reset error\n", dsp_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_irq_init;
	}

	pdata->irq_sw0_trig_int = platform_get_irq(pdev, 2);
	if (pdata->irq_sw0_trig_int < 0) {
		dev_err(&pdev->dev, "vdsp%d platform_get_irq irq_sw0_trig_int error\n", dsp_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_irq_init;
	}

	(void)snprintf(str_vdsp_ctrl_wq, sizeof(str_vdsp_ctrl_wq), "vdsp%d_ctrl_wq", dsp_id);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	pdata->wq_vdsp_ctrl = create_singlethread_workqueue(str_vdsp_ctrl_wq);
	if (NULL == pdata->wq_vdsp_ctrl) {
		dev_err(&pdev->dev, "create_singlethread_workqueue %s error\n", str_vdsp_ctrl_wq);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_irq_init;
	}

	(void)snprintf(str_vdsp_async_wq, sizeof(str_vdsp_async_wq), "vdsp%d_wq_async_boot", dsp_id);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	pdata->wq_async_boot = create_singlethread_workqueue(str_vdsp_async_wq);
	if (NULL == pdata->wq_async_boot) {
		dev_err(&pdev->dev, "create_singlethread_workqueue %s error\n", str_vdsp_async_wq);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_destroy_wq_coredump;
	}

	init_waitqueue_head(&pdata->vdsp_ctrl_evt_fifo_event_queue);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	INIT_KFIFO(pdata->vdsp_ctrl_evt_fifo);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	INIT_WORK(&(pdata->work_vdsp_ctrl), hobot_remoteproc_vdsp_ctrl_work);
	memset(&pdata->reset_ratelimit_state, 0, sizeof(pdata->reset_ratelimit_state));
#if defined __linux__
	pdata->reset_ratelimit_state.lock = __RAW_SPIN_LOCK_UNLOCKED(pdata->reset_ratelimit_state.lock);
#endif
	pdata->reset_ratelimit_state.interval = 10 * HZ;
	pdata->reset_ratelimit_state.burst = 2;

	init_completion(&pdata->completion_ctrl);

	init_completion(&pdata->completion_boot);
	init_completion(&pdata->completion_async_poll);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	INIT_WORK(&(pdata->work_async_boot), vdsp_async_boot_work_handler);

	init_completion(&pdata->completion_log);
	init_completion(&pdata->completion_vdspsleep);
	pdata->should_stop = 0;
	mutex_init(&(pdata->mutex_log_read));/*PRQA S 3334*//*kernel function*/
	mutex_init(&(pdata->mutex_boot));/*PRQA S 3334*//*kernel function*/
	mutex_init(&(pdata->mutex_msg_mode));
	mutex_init(&(pdata->vdsp_dev_handle_lock));

#ifdef __linux__
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	spin_lock_init(&(pdata->r_index_lock));/*PRQA S 3334*//*kernel function*/
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	spin_lock_init(&(pdata->rpmsg_kick_lock));/*PRQA S 3334*//*kernel function*/
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	osal_spin_init(&(pdata->r_index_lock));/*PRQA S 3334*//*kernel function*/
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	osal_spin_init(&(pdata->rpmsg_kick_lock));/*PRQA S 3334*//*kernel function*/
#endif

	atomic_long_set(&pdata->log_write_index, 0);
	pdata->vdsp_is_stop_flag = 1;
	pdata->reset_count = 0;
	pdata->reset_fisrt_timeinms = 0;
	pdata->reset_current_timeinms = 0;
	pdata->vdsp_coredump_flag = 0;
	pdata->vdsp_started_by_user = 0;

	(void)snprintf(pdata->vdsp_device_server, sizeof(pdata->vdsp_device_server), "dcore%d_device_op", dsp_id);
#ifdef CONFIG_HOBOT_VDSP_STL
	(void)snprintf(pdata->vdsp_diag_server, sizeof(pdata->vdsp_diag_server), "dcore%d_acore_diag_errcode", dsp_id);
	(void)snprintf(pdata->vdsp_diag_threadname, sizeof(pdata->vdsp_diag_threadname), "diag_vdsp%d_diag", dsp_id);
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (queue_work(pdata->wq_vdsp_ctrl, &pdata->work_vdsp_ctrl) == false) {
		dev_err(&pdev->dev, "vdsp%d queue_work vdsp coredump error\n", dsp_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_stop_work_out;
	}

	if (VDSP0_DEV_IDX == dsp_id) {
		ret = devm_request_irq(&pdev->dev, (uint32_t)pdata->irq_wwdt_early_reset,
			hb_rproc_wwdt_early_reset_isr, IRQF_SHARED, "vdsp0_wwdt_irq", pdata);
		if (ret) {
			dev_err(&pdev->dev, "vdsp0 devm_request_irq vdsp0_wwdt_irq error\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_stop_work_out;
		}
	}
	if (VDSP1_DEV_IDX == dsp_id) {
		ret = devm_request_irq(&pdev->dev, (uint32_t)pdata->irq_wwdt_early_reset,
			hb_rproc_wwdt_early_reset_isr, IRQF_SHARED, "vdsp1_wwdt_irq", pdata);
		if (ret) {
			dev_err(&pdev->dev, "vdsp1 devm_request_irq vdsp1_wwdt_irq error\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_stop_work_out;
		}
	}
	pdata->is_wwdt_enable = (int32_t)WWDT_ENABLE;

	if (VDSP0_DEV_IDX == dsp_id) {
		ret = devm_request_irq(&pdev->dev, (uint32_t)pdata->irq_sw0_trig_int, hb_rproc_swtrig_isr,
			IRQF_TRIGGER_HIGH, "vdsp0_sw0trig_irq", pdata);
		if (ret) {
			dev_err(&pdev->dev, "vdsp0 devm_request_irq vdsp0_sw0trig_irq error\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_irq_req;
		}
	}
	if (VDSP1_DEV_IDX == dsp_id) {
		ret = devm_request_irq(&pdev->dev, (uint32_t)pdata->irq_sw0_trig_int, hb_rproc_swtrig_isr,
			IRQF_TRIGGER_HIGH, "vdsp1_sw0trig_irq", pdata);
		if (ret) {
			dev_err(&pdev->dev, "vdsp1 devm_request_irq vdsp1_sw0trig_irq error\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_irq_req;
		}
	}

	ret = of_property_read_u32(pdev->dev.of_node, "irq-sw-trig-route-id", &pdata->irq_sw_trig_route_id);
	if (ret) {
#if defined __QNX__
		pdata->irq_sw_trig_route_id = VDSP_SW_TRIG_ROUTE_ID_DEFAULT;
		dev_info(&pdev->dev, "irq_sw_trig_route_id:%d\n", pdata->irq_sw_trig_route_id);
#else
		dev_err(&pdev->dev, "of get irq-sw-trig-route-id error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_irq_get_id;
#endif
	}

	return 0;

#if defined __linux__
err_irq_get_id:
	devm_free_irq(&pdev->dev, (uint32_t)pdata->irq_sw0_trig_int, pdata);
#endif
err_irq_req:
	devm_free_irq(&pdev->dev, (uint32_t)pdata->irq_wwdt_early_reset, pdata);
err_stop_work_out:
	pdata->should_stop = 1;
	mutex_destroy(&(pdata->mutex_log_read));
	mutex_destroy(&(pdata->mutex_boot));
	mutex_destroy(&(pdata->mutex_msg_mode));
	complete(&pdata->completion_async_poll);
	complete(&pdata->completion_boot);
	complete(&pdata->completion_log);
	complete(&pdata->completion_vdspsleep);
	destroy_workqueue(pdata->wq_async_boot);
err_destroy_wq_coredump:
	destroy_workqueue(pdata->wq_vdsp_ctrl);
err_irq_init:
	mbox_free_channel(pdata->mchan_rpmsg);
	mbox_free_channel(pdata->mchan_boot);
	mbox_free_channel(pdata->mchan_log);
	return -EINVAL;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp irq deinit
 *
 * @param[in] pdev: platform device
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static void irq_deinit(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)(
	pdev->dev.driver_data);

	pdata->should_stop = 1;
	devm_free_irq(&pdev->dev, (uint32_t)pdata->irq_sw0_trig_int, pdata);
	devm_free_irq(&pdev->dev, (uint32_t)pdata->irq_wwdt_early_reset, pdata);
	mutex_destroy(&(pdata->mutex_log_read));
	mutex_destroy(&(pdata->mutex_boot));
	mutex_destroy(&(pdata->mutex_msg_mode));
	complete(&pdata->completion_async_poll);
	complete(&pdata->completion_boot);
	complete(&pdata->completion_log);
	complete(&pdata->completion_vdspsleep);
	destroy_workqueue(pdata->wq_async_boot);
	destroy_workqueue(pdata->wq_vdsp_ctrl);
	mbox_free_channel(pdata->mchan_rpmsg);
	mbox_free_channel(pdata->mchan_boot);
	mbox_free_channel(pdata->mchan_log);
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp parse clk
 *
 * @param[in] pdev: platform device
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t parse_dsp_clk_reset(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)(
		pdev->dev.driver_data);
	char str_clk_name[VDSP_PATH_SIZE] = {0};
	char str_reset_name[VDSP_PATH_SIZE] = {0};
	int32_t ret = 0;
	uint64_t clk_op;
	uint64_t clk_rate;

	(void)snprintf(str_clk_name, sizeof(str_clk_name), "vdsp%d_clk", pdata->device_index);
	pdata->dsp_clk = devm_clk_get(&pdev->dev, str_clk_name);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL((void *)pdata->dsp_clk)) {
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		dev_err(&pdev->dev, "vdsp%d Can't get %s clk:%ld\n",
			pdata->device_index, str_clk_name, PTR_ERR((void *)pdata->dsp_clk));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_clk;
	}

	(void)snprintf(str_reset_name, sizeof(str_reset_name), "vdsp%d_reset", pdata->device_index);
	pdata->vdsp_rst = devm_reset_control_get(&pdev->dev, str_reset_name);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL((void *)pdata->vdsp_rst)) {
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
		dev_err(&pdev->dev, "vdsp%d Can't get core rst\n", pdata->device_index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_clk;
	}

	clk_op = clk_get_rate(pdata->dsp_clk);
	dev_info(&pdev->dev, "%s: vdsp%d rate is %lld\n",
		__func__, pdata->device_index, clk_op);
	if (clk_op != pdata->clock_max_freq) {
		clk_op = pdata->clock_max_freq;

		clk_rate = (uint64_t)clk_round_rate(pdata->dsp_clk, clk_op);
		ret = clk_set_rate(pdata->dsp_clk, clk_rate);
		if (ret) {
			dev_err(&pdev->dev, "%s: vdsp%d set clock rate err!!\n",
				__func__, pdata->device_index);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_clk;
		}

		clk_op = clk_get_rate(pdata->dsp_clk);
		dev_info(&pdev->dev, "%s: vdsp%d set rate is %lld\n",
			__func__, pdata->device_index, clk_op);
	}

	ret = dsp_clk_enable(pdata, VDSP_CLK_ENABLE);
	if (ret < 0) {
		dev_err(&pdev->dev, "%s: vdsp%d VDSP_CLK_ENABLE failed\n",
			__func__, pdata->device_index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_clk;
	}

	return 0;

err_clk:
	pdata->dsp_clk = NULL;
	pdata->vdsp_rst = NULL;

	return -EINVAL;
}

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_06
static int32_t parse_litemmu_fusa_info(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)(
		pdev->dev.driver_data);
	uint32_t vdsp_core_litemmu_addr, vdsp_idma_litemmu_addr;
	uint32_t vdsp_litemmu_fusa_wa_flag = 0;
	uint32_t mask_offset, status_offset, pwd_offset;
	uint32_t default_pwd, enable_pwd;
	uint32_t mask_bits;
	int32_t ret;

	if (!of_property_read_bool(pdev->dev.of_node, "vdsp_litemmu_fusa_wa"))
		return 0;

	ret = of_property_read_u32(pdev->dev.of_node, "vdsp_litemmu_fusa_wa",
								&vdsp_litemmu_fusa_wa_flag);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get vdsp_litemmu_addr error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_litemmu_addr", 0,
								&vdsp_core_litemmu_addr);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get vdsp_core_litemmu_addr error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_litemmu_addr", 1,
								&vdsp_idma_litemmu_addr);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get vdsp_idma_litemmu_addr error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_litemmu_fusa_offset", 0,
								&mask_offset);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get mask_offset error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_litemmu_fusa_offset", 1,
								&status_offset);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get status_offset error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_litemmu_fusa_offset", 2,
								&pwd_offset);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get pwd_offset error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_litemmu_fusa_pwd", 0,
								&default_pwd);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get default_pwd error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32_index(pdev->dev.of_node, "vdsp_litemmu_fusa_pwd", 1,
								&enable_pwd);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get enable_pwd error\n", pdata->device_index);
		return -EINVAL;
	}

	ret = of_property_read_u32(pdev->dev.of_node, "vdsp_litemmu_fusa_mask",
								&mask_bits);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get vdsp_litemmu_fusa_mask error\n", pdata->device_index);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	pdata->fusa_wa_data.core_litemmu_addr = ioremap_np(vdsp_core_litemmu_addr,
		PAGE_SIZE);
	if (pdata->fusa_wa_data.core_litemmu_addr == NULL) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		dev_err(&pdata->hbrproc->dev, "vdsp%d ioremap core_litemmu_addr 0x%llx error\n", pdata->device_index,
			(uint64_t)pdata->fusa_wa_data.core_litemmu_addr);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	pdata->fusa_wa_data.idma_litemmu_addr = ioremap_np(vdsp_idma_litemmu_addr,
		PAGE_SIZE);
	if (pdata->fusa_wa_data.idma_litemmu_addr == NULL) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		dev_err(&pdata->hbrproc->dev, "vdsp%d ioremap idma_litemmu_addr 0x%llx error\n", pdata->device_index,
			(uint64_t)pdata->fusa_wa_data.idma_litemmu_addr);
		iounmap(pdata->fusa_wa_data.core_litemmu_addr);
		return -EFAULT;
	}

	pdata->fusa_wa_data.litemmu_fusa_wa_flag = vdsp_litemmu_fusa_wa_flag;
	pdata->fusa_wa_data.vdsp_core_litemmu_addr = vdsp_core_litemmu_addr;
	pdata->fusa_wa_data.vdsp_idma_litemmu_addr = vdsp_idma_litemmu_addr;
	pdata->fusa_wa_data.mask_offset = mask_offset;
	pdata->fusa_wa_data.status_offset = status_offset;
	pdata->fusa_wa_data.mask_bits = mask_bits;
	pdata->fusa_wa_data.pwd_offset = pwd_offset;
	pdata->fusa_wa_data.default_pwd = default_pwd;
	pdata->fusa_wa_data.enable_pwd = enable_pwd;

	dev_info(&pdata->hbrproc->dev, "Get litemmu fusa information success!\n");
	dev_info(&pdata->hbrproc->dev, "===vdsp_litemmu_fusa_wa_flag:%d!\n", pdata->fusa_wa_data.litemmu_fusa_wa_flag);
	dev_info(&pdata->hbrproc->dev, "===vdsp_core_litemmu_addr:0x%x!\n", pdata->fusa_wa_data.vdsp_core_litemmu_addr);
	dev_info(&pdata->hbrproc->dev, "===vdsp_idma_litemmu_addr:0x%x!\n", pdata->fusa_wa_data.vdsp_idma_litemmu_addr);
	dev_info(&pdata->hbrproc->dev, "===mask_offset:0x%x!\n", pdata->fusa_wa_data.mask_offset);
	dev_info(&pdata->hbrproc->dev, "===status_offset:0x%x!\n", pdata->fusa_wa_data.status_offset);
	dev_info(&pdata->hbrproc->dev, "===mask_bits:0x%x!\n", pdata->fusa_wa_data.mask_bits);
	dev_info(&pdata->hbrproc->dev, "===pwd_offset:0x%x!\n", pdata->fusa_wa_data.pwd_offset);
	dev_info(&pdata->hbrproc->dev, "===default_pwd:0x%x!\n", pdata->fusa_wa_data.default_pwd);
	dev_info(&pdata->hbrproc->dev, "===enable_pwd:0x%x!\n", pdata->fusa_wa_data.enable_pwd);


	return ret;
}

static void parse_litemmu_fusa_info_free(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)(
		pdev->dev.driver_data);

	if (pdata->fusa_wa_data.litemmu_fusa_wa_flag != 0U) {
		iounmap(pdata->fusa_wa_data.idma_litemmu_addr);
		iounmap(pdata->fusa_wa_data.core_litemmu_addr);
	}
}
#endif

static int32_t dsp_parse_ipc_dts_info(struct platform_device *pdev)
{
	int32_t ret = 0;
#if defined __linux__
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata = (struct hobot_rproc_vdsp_pdata *)(pdev->dev.driver_data);

	ret = of_property_read_u32_index(pdev->dev.of_node, "ipc-rpmsg-addr", 0, &pdata->ipc_rpmsg_pa);
	if (ret) {
		dev_err(&pdev->dev, "get ipc-rpmsg-addr error\n");
		ret = -EINVAL;
	}
#endif
	return ret;
}

//vdsp power domain ctrl
static int32_t hobot_remoteproc_runtime_probe(struct platform_device *pdev)
{
	int32_t ret;

	pm_runtime_use_autosuspend(&pdev->dev);

	pm_runtime_set_autosuspend_delay(&pdev->dev, 500);
	ret = pm_runtime_set_active(&pdev->dev);
	if (ret) {
		dev_err(&pdev->dev, "failed to set runtime active\n");
		return ret;
	}
	if (rpm_enable) {
		pm_runtime_enable(&pdev->dev);
	} else {
		pm_runtime_disable(&pdev->dev);
	}

	return ret;
}

static const struct of_device_id hobot_remoteproc_dt_ids[] = {
	{ .compatible = "hobot,remoteproc-vdsp0", },
	{ .compatible = "hobot,remoteproc-vdsp1", },
	{ /* sentinel */ }
};

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp remoteproc probe
 *
 * @param[in] pdev: platform device
 *
 * @retval "0": succeed
 * @retval "-1": failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static int32_t hobot_remoteproc_probe(struct platform_device *pdev)
{
	const struct of_device_id *device_id = NULL;
	int32_t device_index = 0;
	struct rproc *localrproc = NULL;
	struct hobot_rproc_vdsp_pdata *pdata = NULL;
	int32_t ret = 0;
#ifdef __QNX__
	struct hb_powman *powman;
	char name[REMOTEPROC_NAME_LEN];
#endif

	dev_info(&pdev->dev, "%s start\n", __func__);

	ret = hobot_remoteproc_runtime_probe(pdev);
	if (ret < 0) {
		dev_err(&pdev->dev, "failed to init pm runtime\n");
		return ret;
	}
	ret = pm_runtime_get_sync(&pdev->dev);
	if (ret < 0) {
		dev_err(&pdev->dev, "failed to power on\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_probe;
	}

	device_id = of_match_device(hobot_remoteproc_dt_ids, &pdev->dev);
	if (NULL == device_id) {
		dev_err(&pdev->dev, "%s invalid match device\n", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_pm_runtime;
	}

	dev_info(&pdev->dev, "%s %s start\n", __func__, device_id->compatible);

	localrproc = rproc_alloc(&pdev->dev, dev_name(&pdev->dev),
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		&hobot_vdsp_rproc_ops, NULL, sizeof(struct hobot_rproc_vdsp_pdata));
	if (NULL == localrproc) {
		dev_err(&pdev->dev, "%s rproc_alloc error\n", __func__);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_pm_runtime;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	pdata = localrproc->priv;
	pdata->hbrproc = localrproc;

	if (0 == strcmp(device_id->compatible, "hobot,remoteproc-vdsp0")) {
		device_index = VDSP0_DEV_IDX;
#ifdef CONFIG_VDSP_NEED_DEBUG
		pdata->module_id = (uint16_t)ModuleDiag_vdsp0;
#endif
	} else {
		device_index = VDSP1_DEV_IDX;
#ifdef CONFIG_VDSP_NEED_DEBUG
		pdata->module_id = (uint16_t)ModuleDiag_vdsp1;
#endif
	}
	pdata->device_index = device_index;

	platform_set_drvdata(pdev, pdata);

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	ret = parse_litemmu_fusa_info(pdev);
	if (ret < 0) {
		dev_err(&pdev->dev, "vdsp%d parse_litemmu_fusa_info error\n", device_index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_fusa_out;
	}
#endif

	ret = of_property_read_u32(pdev->dev.of_node, "fix-map-mode",
	(uint32_t *)&pdata->fix_map_mode);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d get fix-map-mode error\n", device_index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_rproc_out;
	}
	dev_info(&pdev->dev, "vdsp%d fix_map_mode = %d", device_index, pdata->fix_map_mode);
	localrproc->fix_map_mode = (uint32_t)pdata->fix_map_mode;

	ret = ipc_interrupt_init(pdev);
	if (ret < 0) {
		dev_err(&pdev->dev, "vdsp%d ipc_interrupt_init error\n", device_index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_rproc_out;
	}

	ret = parse_dsp_clk_reset(pdev);
	if (ret < 0) {
		dev_err(&pdev->dev, "vdsp%d parse_dsp_clk_reset error\n", device_index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_ipc_interrupt;
	}

	pdata->ipc_ops = hobot_vdsp_ipc_ops;

	ret = irq_init(pdev);
	if (ret < 0) {
		dev_err(&pdev->dev, "vdsp%d irq_init error\n", device_index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_clk_reset;
	}

	ret = proc_node_init(pdev);
	if (ret < 0) {
		dev_err(&pdev->dev, "vdsp%d proc_node_init error\n", device_index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_ipc_irq;
	}

	ret = parse_reserve_mem(pdev);
	if (ret < 0) {
		dev_err(&pdev->dev, "vdsp%d parse_reserve_mem error\n", device_index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_proc_node;
	}

	pdata->hbrproc->auto_boot = autoboot;

	ret = rproc_add(pdata->hbrproc);
	if (ret) {
		dev_err(&pdev->dev, "vdsp%d rproc_add error\n", device_index);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_mem_reserved;
	}

#ifdef __QNX__
	(void)snprintf(name, REMOTEPROC_NAME_LEN, "hbp_rproc_vdsp%d", device_index);
	powman = hb_powman_register(&pdev->dev, name, (int32_t)HB_PM_PRIORITY_DEVICE_DRIVER_LOWEST + 95, &remoteproc_pm_ops);
	if (IS_ERR_OR_NULL(powman)) {
		dev_err(&pdev->dev, "%s(%d): vdsp%d Failed to register hobot power manangement\n",
				__func__, __LINE__, device_index);
		ret = (int32_t)PTR_ERR(powman);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_proc_add;
	}
	pdata->powman = powman;
#endif

	(void)dsp_parse_ipc_dts_info(pdev);

	vdsp_heartbeat_init(pdata);

	if (device_index == VDSP0_DEV_IDX) {
		g_vdsp0_pdata = pdata;
	}
	if (device_index == VDSP1_DEV_IDX) {
		g_vdsp1_pdata = pdata;
	}

	pdata->boot_state = (uint32_t)RPROC_OFFLINE;

	dev_info(&pdev->dev, "%s vdsp%d Registered successfully\n", __func__, device_index);

	return 0;

#ifdef __QNX__
err_proc_add:
	rproc_del(pdata->hbrproc);
#endif
err_mem_reserved:
	parse_reserve_mem_deinit(pdev);
err_proc_node:
	proc_node_deinit(pdev);
err_ipc_irq:
	irq_deinit(pdev);
err_clk_reset:
	dsp_clk_enable(pdata, VDSP_CLK_DISABLE);
err_ipc_interrupt:
	ipc_interrupt_deinit(pdev);
err_rproc_out:
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	parse_litemmu_fusa_info_free(pdev);
err_fusa_out:
#endif
	rproc_free(pdata->hbrproc);
err_pm_runtime:
	(void)pm_runtime_put_sync(&pdev->dev);
err_probe:
	if (rpm_enable)
		pm_runtime_disable(&pdev->dev);
	pm_runtime_set_suspended(&pdev->dev);

	return -EINVAL;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp remoteproc suspend
 *
 * @param[in] pdev: platform device
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int32_t hobot_rproc_vdsp_suspend(struct device *dev)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata =
		(struct hobot_rproc_vdsp_pdata *)dev_get_drvdata(dev);

	dev_info(dev, "%s vdsp%d.\n", __func__, pdata->device_index);

	mutex_lock(&(pdata->mutex_boot));
	if (pdata->vdsp_boot_flag == 0U) {
		mutex_unlock(&(pdata->mutex_boot));
		return 0;
	}
	mutex_unlock(&(pdata->mutex_boot));

	ret = hobot_remoteproc_shutdown_vdsp(pdata->device_index);
	if (ret < 0) {
		dev_err(dev, "vdsp%d failed shutdown vdsp, sleep and retry.\n", pdata->device_index);
		msleep(10);
		ret = hobot_remoteproc_shutdown_vdsp(pdata->device_index);
		if (ret < 0) {
			dev_err(dev, "vdsp%d failed shutdown vdsp ret-%d, suspend failed.\n",
				pdata->device_index, ret);
			return ret;
		}
	}

	hobot_remoteproc_vdsp_pwait_mode_sync(pdata);

	osal_disable_irq((uint32_t)pdata->irq_wwdt_early_reset);
	osal_disable_irq((uint32_t)pdata->irq_sw0_trig_int);

	ret = dsp_clk_enable(pdata, VDSP_CLK_DISABLE);
	if (ret < 0) {
		dev_err(dev, "%s: vdsp%d VDSP_CLK_DISABLE failed\n",
			__func__, pdata->device_index);
	}

	pm_runtime_put_sync(dev);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pdata->stopped_by_pm = true;

	dev_info(dev, "%s vdsp%d end\n", __func__, pdata->device_index);

	return ret;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp remoteproc resume
 *
 * @param[in] pdev: platform device
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int32_t hobot_rproc_vdsp_resume(struct device *dev)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata =
		(struct hobot_rproc_vdsp_pdata *)dev_get_drvdata(dev);

	dev_info(dev, "%s vdsp%d stopped_by_pm:%d\n", __func__, pdata->device_index, pdata->stopped_by_pm);

	if (pdata->stopped_by_pm != true) {
		return ret;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pdata->stopped_by_pm = false;

	ret = pm_runtime_get_sync(dev);
	if (ret < 0) {
		dev_err(dev, "vdsp%d failed to power on\n", pdata->device_index);
		return ret;
	}

	ret = dsp_clk_enable(pdata, VDSP_CLK_ENABLE);
	if (ret < 0) {
		dev_err(dev, "%s: vdsp%d VDSP_CLK_ENABLE failed\n",
			__func__, pdata->device_index);
		return ret;
	}

	osal_enable_irq((uint32_t)pdata->irq_wwdt_early_reset);
	osal_enable_irq((uint32_t)pdata->irq_sw0_trig_int);

	dev_info(dev, "%s vdsp%d end\n", __func__, pdata->device_index);

	return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
_DEFINE_DEV_PM_OPS(hobot_rproc_vdsp_pm_ops, hobot_rproc_vdsp_suspend, hobot_rproc_vdsp_resume,
                NULL, NULL, NULL);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp remoteproc remove
 *
 * @param[in] pdev: platform device
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_remoteproc_remove(struct platform_device *pdev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata =
		(struct hobot_rproc_vdsp_pdata *)dev_get_drvdata(&pdev->dev);

	vdsp_heartbeat_deinit(pdata);
#ifdef __QNX__
	hb_powman_unregister(pdata->powman);
#endif
	rproc_del(pdata->hbrproc);
	parse_reserve_mem_deinit(pdev);
	proc_node_deinit(pdev);
	irq_deinit(pdev);
	dsp_clk_enable(pdata, VDSP_CLK_DISABLE);
	ipc_interrupt_deinit(pdev);
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	parse_litemmu_fusa_info_free(pdev);
#endif
	rproc_free(pdata->hbrproc);

	pm_runtime_put_sync(&pdev->dev);
	if (rpm_enable)
		pm_runtime_disable(&pdev->dev);
	pm_runtime_set_suspended(&pdev->dev);

	return 0;
}

#if defined __linux__
static void hobot_remoteproc_shutdown(struct platform_device *pdev)
{
	int32_t ret = 0;
	struct device *dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_vdsp_pdata *pdata =
		(struct hobot_rproc_vdsp_pdata *)dev_get_drvdata(&pdev->dev);

	if (pdata->vdsp_boot_flag == 0U) {
		return;
	}

	ret = hobot_remoteproc_shutdown_vdsp(pdata->device_index);
	if (ret < 0) {
		dev_err(dev, "vdsp%d failed shutdown vdsp, sleep and retry.\n", pdata->device_index);
		msleep(10);
		ret = hobot_remoteproc_shutdown_vdsp(pdata->device_index);
		if (ret < 0) {
			dev_err(dev, "vdsp%d failed shutdown vdsp ret-%d, suspend failed.\n",
				pdata->device_index, ret);
			return;
		}
	}

	hobot_remoteproc_vdsp_pwait_mode_sync(pdata);

	osal_disable_irq((uint32_t)pdata->irq_wwdt_early_reset);
	osal_disable_irq((uint32_t)pdata->irq_sw0_trig_int);

	ret = dsp_clk_enable(pdata, VDSP_CLK_DISABLE);
	if (ret < 0) {
		dev_err(dev, "%s: vdsp%d VDSP_CLK_DISABLE failed\n",
			__func__, pdata->device_index);
	}
}
#endif

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct platform_driver hobot_remoteproc_driver = {
	.driver = {
		.owner = THIS_MODULE,
		.name = "hobot-remoteproc-vdsp",
		.of_match_table = hobot_remoteproc_dt_ids,
		.pm	= &hobot_rproc_vdsp_pm_ops,
	},
	.probe = hobot_remoteproc_probe,
	.remove = hobot_remoteproc_remove,
#if defined __linux__
	.shutdown = hobot_remoteproc_shutdown,
#endif
};

#if defined __linux__
/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp remoteproc platform driver register
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t __init hobot_remoteproc_init(void)
{
	int32_t ret = 0;

	pr_info("%s start\n", __func__);

	ret = platform_driver_register(&hobot_remoteproc_driver);
	if (ret)
		pr_info("%s platform_driver_register error\n", __func__);

	pr_info("%s end\n", __func__);

	return ret;
}

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp remoteproc platform driver unregister
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit hobot_remoteproc_exit(void)
{
	platform_driver_unregister(&hobot_remoteproc_driver);
}

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
late_initcall(hobot_remoteproc_init);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS] ## violation reason SYSSW_V_8.5_01
module_exit(hobot_remoteproc_exit);

MODULE_VERSION(HB_REMOTEPROC_DRV_VERSION);
MODULE_DESCRIPTION("Hobot remote processor driver");
MODULE_LICENSE("GPL v2");
#endif
