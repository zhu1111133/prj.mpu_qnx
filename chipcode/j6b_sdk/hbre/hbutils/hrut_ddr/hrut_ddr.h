//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#include <stdint.h>
#include <pthread.h>
#include <stdio.h>
#include <stdbool.h>

#define PORTS_PER_SYS 1

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define PORTS_READ_CNT_J6B (3)
/* 3 ports: 1st can specify master, 2nd only or cam, * 3rd only for mcu */
#define PORTS_FIXED_CNT (2)
#endif

typedef struct ddr_monitor_sample {
	unsigned int period;
	unsigned int num;
} ddr_monitor_sample_t;

#define TYPE_NAME 8
#define PG_MAP_PATH "/sys/class/boardinfo/pg_map"
#define BIT_26_MASK (1U << 26)

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	#define DDR_MONITOR_CNT (16)
	#define RW_DATA_BL (1U)
	typedef enum port {
		TYPE_SLC,
		TYPE_VDO,
		TYPE_CAM,
		TYPE_CPE0,
		TYPE_CPE1,
		TYPE_CPE2,
		TYPE_CPE3,
		TYPE_CPELITE,
		TYPE_IDU,
		TYPE_GPU,
		TYPE_VDSP,
		TYPE_PERI,
		TYPE_HIS,
		TYPE_SRAM,
		TYPE_BPU_PART0,
		TYPE_BPU_PART1,
		TYPE_BPU_PART2,
		TYPE_MCU,
		TYPE_CPU,
		TYPE_SECLAND,
		TYPE_CNT,
		TYPE_NONE,
		TYPE_NOT_SINGLE
	} port_t;
	const unsigned int g_port_id_range[] = {
	0x0000, 0x1510, 0x5B20, 0x2620, 0x2E28, 0x3630, 0x3E38, 0x4840, 0x5B5A,0x6160, 0x6F68,
	0x7C71, 0x9F90, 0xABA0, 0xCDB0,  0x7574, 0x8F78, 0xDFD0,  0xFFEA, 0x0401,
	};

	const char g_ports_name[TYPE_CNT + 1][TYPE_NAME] = {
		"slc", "vdo",  "cam",  "cpe0",	  "cpe1",
		"cpe2", "cpe3", "cpelite", "idu", "gpu", "vdsp",
		"peri", "his", "sram", "bpu_p0", "bpu_p1", "bpu_p2",  "mcu",
		"cpu",  "secland", "rr_all"
	};
	// read and write
	const float g_bl[TYPE_CNT][2] = {
		{2,2},
		{2,2},
		{6.28, 3.19},
		{6.28, 3.19},
		{6.28, 3.19},
		{6.28, 3.19},
		{6.28, 3.19},
		{6.28, 3.19},
		{6.28, 3.19},
		{2, 2},
		{4,4},
		{2,2},
		{2,2},
		{8,8},
		{8,8},
		{8,8},
		{8,8},
		{2,2},
		{2,2},
		{2,2},
	};
	typedef enum bl_type{
		BL_READ,
		BL_WRITE,
	} bl_type_t;
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	#define DDR_MONITOR_CNT (2)
	#define RW_DATA_BL (1)
	typedef enum port {
		TYPE_VDSP,
		TYPE_PERI,
		TYPE_NOC,
		TYPE_BPU,
		TYPE_CPU,
		TYPE_HSM,
		TYPE_CNT,
		TYPE_NONE,
		TYPE_NOT_SINGLE
	} port_t;

	const unsigned int g_port_id_range[TYPE_CNT] = {
		0x6D68, 0x7571, 0xA1A0,
		0xB1B0, 0xFFF0, 0x0304
	};

	const float g_bl[TYPE_CNT][2] = {
		{2,2},
		{2,2},
		{2,2},
		{4,4},
		{2,2},
		{2,2},
	};

	const char g_ports_name[TYPE_CNT+1][TYPE_NAME] = {
		"vdsp", "peri", "noc",
		"bpu", "cpu",  "hsm", "rr_all"
	};

	const char g_fixed_ports_name[PORTS_FIXED_CNT][TYPE_NAME] = {
		"vision", "mcu"
	};

	typedef enum bl_type{
		BL_READ,
		BL_WRITE,
	} bl_type_t;
#endif

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
	#define DDR_MONITOR_CNT (6)
	typedef enum port {
		TYPE_ALL,
		TYPE_VDO,
		TYPE_CAM,
		TYPE_CPE0,
		TYPE_CPE1,
		TYPE_CPELITE,
		TYPE_GPU,
		TYPE_VDSP,
		TYPE_PERI,
		TYPE_HIS,
		TYPE_SRAM,
		TYPE_BPU,
		TYPE_MCU,
		TYPE_TOP,
		TYPE_CPU,
		TYPE_SECLAND,
		TYPE_CNT,
		TYPE_NONE,
		TYPE_NOT_SINGLE
	} port_t;

	const unsigned int g_port_id_range[] = {
		0xFF00, 0x1100, 0x4820, 0x2620, 0x2E28, 0x4640, 0x6060, 0x6D68,
		0x7C70, 0x9C90, 0xA1A0, 0xC9C0, 0xDFD0, 0xE2E0, 0xF7EB, 0x0300,
	};

	const char g_ports_name[TYPE_CNT + 1][TYPE_NAME] = {
		"all", "vdo",  "cam",  "cpe0",	  "cpe1", "cpelite",
		"gpu", "vdsp", "peri", "his",	  "sram", "bpu",
		"mcu", "top",  "cpu",  "secland", "rr_all"
	};
#endif


typedef struct ddr_port_data {
	uint32_t master_rid_cfg; /**< master read cfg */
	uint32_t raddr_tx_num; /**< Read transactions number */
	uint32_t rdata_tx_num; /**< Read data number */
	uint32_t raddr_st_cyc; /**< The accumulated time when write requests are stalled. unit: aclk cycle */
	uint32_t ra2lstrd_lanency;
	/**< For a single read transaction, ra2lstrd is defined as
	* the time from arvalid asserting to receiving the rlast response.
	*/
	uint32_t master_wid_cfg; /**< master write cfg */
	uint32_t waddr_tx_num; /**< Write transactions number */
	uint32_t wdata_tx_num; /**< Write data number */
	uint32_t waddr_st_cyc; /**< The accumulated time when write requests are stalled. unit: aclk cycle */
	uint32_t wa2bresp_latency;
	/**< For a single WRITE transaction, ra2lstrd is defined as
	* the time from awvalid asserting to receiving the bvalid response.
	*/
} port_data_t;

typedef struct monitor_attr {
	/**< Save port data */
	uint32_t enable_status;
	/**< Save ddr perf monitor's enable status */
	uint32_t rd_cmd_tx_num;
	/**< The number of read command */
	uint32_t wr_cmd_tx_num;
	/**< The number of write command */
	uint32_t mwr_cmd_tx_num;
	/**< The number of mask write command */
	uint32_t rdwr_switch_num;
	/**< The number of Read to Write and Write to Read bus-turn-around */
	uint32_t act_cmd_num;
	/**< The number of activitate command */
	uint32_t act_cmd_for_rd_tx_num;
	/**< The number of read activitate command */
	uint32_t war_hazardz_num;
	/**< The number of Write-after-Read collision */
	uint32_t raw_hazard_num;
	/**< The number of Read-after-Write collision */
	uint32_t waw_hazard_num;
	/**< The number of Write-after-Write collision */
	uint32_t precharge_cmd_tx_num;
	/**< the number of Precharge command; */
	uint32_t precharge_cmd_for_rdwr_tx_num;
	/**< The number of Precharge that is issued for Read or Write commands */
	uint32_t dfi_wr_data_cycles_num;
	/**< The number of write data beat transfer on the DFI interface going to DRAM */
	uint32_t dfi_rd_data_cycles_num;
	/**< The number of read data beat transfer on the DFI interface coming from DRAM */
	uint32_t cas_num;
	/**< The number of CAS command that is issued by the controller */
	uint32_t cas_ws_num;
	/**< The number of CAS-WS_RD/CAS-WS_WR/CAS-WS_FS that is issued by the controller */
	uint32_t cas_ws_off_num;
	/**< The number of CAS-WS_OFF that is issued by the controller */
	uint32_t cas_wck_sus_num;
	/**< The number of CAS_WCK_SUSPEND that is issued by the controller */
	uint32_t rfm_num;
	/**< The number of RFM that is issued by the controller */
	uint32_t ie_blk_hazard_num;
	/**< The number of BLock Address collision (Inline ECC) that happens in the controller */
	uint32_t refresh_num;
	/**< The number of Refresh command that is issued by the controller after initialization is complete */
	uint32_t crit_ref_num;
	/**< The number of critical Refresh command that is issued by the controller */
	uint32_t spec_ref_num;
	/**< The number of  speculative Refresh command that is issued by the controller */
	uint32_t bg_diff_num;
	/**< Different bank group number  between two continuous operation through CAM path */
	uint32_t selfref_mode_rank0_num;
	/**< The number of entire duration for which the controller stays in Self-Refresh mode of rank0 */
	uint32_t enter_selfref_rank0_num;
	/**< The number of entry into Self-Refresh mode for rank0 */
	uint32_t selfref_mode_rank1_num;
	/**< The number of entire duration for which the controller stays in Self-Refresh mode of rank1 */
	uint32_t enter_selfref_rank1_num;
	/**< The number of entry into Self-Refresh mode for rank1 */
} monitor_attr_t;

typedef struct monitor_data {
	uint64_t		elapsed_us;
	/**< Pass time to start measure (us) */
	#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	port_data_t		port_data[PORTS_PER_SYS];
	#endif
	#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
	port_data_t		port_data[PORTS_READ_CNT_J6B];
	#endif
	monitor_attr_t 	monitor_attr;
} monitor_data_t;

typedef struct virtual_monitor_data {
	uint64_t		elapsed_time;
	/**< Pass time to start measure (us) */
	port_data_t		port_data[TYPE_CNT];
	monitor_attr_t	monitor_attr;
} virtual_monitor_data_t;

typedef struct thread_data {
	monitor_data_t	*ddr_info;
	int				records_cnt;
	int				ddrmonitor_fd;
	pthread_cond_t	ready;
	pthread_mutex_t	lock;
	int				idx;
	bool			round_robin;
	int times_exit;
} thread_data_t;

struct ddr_perf_mon_sample {
	uint32_t period;
	/**< The sample time interval(us) defined by user, perf monitor will trigger
	* interrupt periodically at this time interval
	*/
	uint32_t count;
	/**< When sample data number bigger than this number, driver will
	* copy samples into user buffer, this number is defined by user.
	*/
};

/**
* @struct ddr_perf_mon_reg
* The offset and value of register to operate
* @NO{S03E05C01}
*/
struct ddr_perf_mon_reg {
	uint32_t offset; /**< The offset of register to operate(from base) */
	uint32_t value; /**< The value of register to write*/
};

/**
* @struct ddr_perf_mon_port_info
* The information of port
* @NO{S03E05C01}
*/
typedef struct ddr_perf_mon_port_info {
	uint32_t idx;
	uint32_t port_start;
	uint32_t port_sel;
	uint32_t read_low_bound;
	uint32_t read_up_bound;
	uint32_t write_low_bound;
	uint32_t write_up_bound;
} ddr_perf_mon_port_info_t;

/**
* @struct ddr_perf_mon_global_info
* The global information of ddr perf monitor
* @NO{S03E05C01}
*/
struct ddr_perf_mon_global_info {
	uint32_t enable;
	struct ddr_perf_mon_sample sample;
};

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
/**
 * @def IOCTL_DDR_MONITOR_REG_READ
 * IOCTL operation for read register
*/
#define IOCTL_DDR_MONITOR_REG_READ _IOR('m', 0, struct ddr_perf_mon_reg)
/**
 * @def IOCTL_DDR_MONITOR_REG_WRITE
 * IOCTL operation for write register
*/
#define IOCTL_DDR_MONITOR_REG_WRITE _IOW('m', 1, struct ddr_perf_mon_reg)
/**
 * @def IOCTL_DDR_MONITOR_CUR_GET
 * IOCTL operation for get current data
*/
#define IOCTL_DDR_MONITOR_CUR_GET _IOR('m', 2, struct ddr_perf_mon_data)
/**
 * @def IOCTL_DDR_MONITOR_SAMPLE_SET
 * IOCTL operation for get current data
*/
#define IOCTL_DDR_MONITOR_SAMPLE_SET _IOW('m', 3, struct ddr_perf_mon_sample)
/**
 * @def IOCTL_DDR_MONITOR_PORT_SET
 * IOCTL operation for set port information
*/
#define IOCTL_DDR_MONITOR_PORT_SET _IOW('m', 4, struct ddr_perf_mon_port_info)
/**
 * @def IOCTL_DDR_MONITOR_PORT_GET
 * IOCTL operation for set port info
*/
#define IOCTL_DDR_MONITOR_PORT_GET _IOWR('m', 5, struct ddr_perf_mon_port_info)
/**
 * @def IOCTL_DDR_MONITOR_START
 * IOCTL operation for start ddr monitor
*/
#define IOCTL_DDR_MONITOR_START _IO('m', 6)
/**
 * @def IOCTL_DDR_MONITOR_STOP
 * IOCTL operation for stop ddr monitor
*/
#define IOCTL_DDR_MONITOR_STOP _IO('m', 7)
/**
 * @def IOCTL_DDR_MONITOR_GLOBAL_GET
 * IOCTL operation for get ddr global status(except port status)
*/
#define IOCTL_DDR_MONITOR_GLOBAL_GET \
	_IOR('m', 8, struct ddr_perf_mon_global_info)

#define MAX_RECORD_CNT 400
#define DEV_NAME 50
#define SHOW_CNT (TYPE_CNT + 3)
#define SHOW_NAME 20
#define DASH_LEN 100
#define SHOW_RAW (TYPE_CNT + 2)
#define RAW_ENTRY_CNT 8
#define RAW_CMD_CNT 11
#define MEM_WIDTH (30)
#define MS_TO_US (1000.0)

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
#define DDR_PERF_INTRODUCTION \
	"\nJ6E SOC, of 3 DDR systems, 2 monitors each SYS, 1 port each monitor\n"
#endif

static char monitor_mem_name[][MEM_WIDTH] = {
	"elapsed_time",
	"enable_status",
	"rd_cmd_tx_num",
	"wr_cmd_tx_num",
	"mwr_cmd_tx_num",
	"rdwr_switch_num",
	"act_cmd_num",
	"act_cmd_for_rd_tx_num",
	"war_hazardz_num",
	"raw_hazard_num",
	"waw_hazard_num",
	"precharge_cmd_tx_num",
	"precharge_cmd_for_rdwr_tx_num",
	"dfi_wr_data_cycles_num",
	"dfi_rd_data_cycles_num",
	"cas_num",
	"cas_ws_num",
	"cas_ws_off_num",
	"cas_wck_sus_num",
	"rfm_num",
	"ie_blk_hazard_num",
	"refresh_num",
	"crit_ref_num",
	"spec_ref_num",
	"bg_diff_num",
	"selfref_mode_rank0_num",
	"enter_selfref_rank0_num",
	"selfref_mode_rank1_num",
	"enter_selfref_rank1_num"
};

static int moni_mem_cnt = sizeof(monitor_mem_name) / MEM_WIDTH;
static char port_mem_name[][MEM_WIDTH] = {
	"master_rid_cfg",   "raddr_tx_num",    "rdata_tx_num", "raddr_st_cyc",
	"ra2lstrd_lanency", "master_wid_cfg",  "waddr_tx_num", "wdata_tx_num",
	"waddr_st_cyc",	    "wa2bresp_latency"
};
static int port_mem_cnt = sizeof(port_mem_name) / MEM_WIDTH;

typedef struct input_config {
	int		device_index; /* -1: multiple but not all , DDR_MONITOR_CNT: all, others: only one*/
	port_t 	port_type;
	int		flag_raw;
	bool	cmd_output;
	bool	csv_output;
	bool	roundrobin;
	bool	devices_enable[DDR_MONITOR_CNT];
	bool	virtual_ports_enable[TYPE_CNT+1];
	int		virt_ports_cnt;
	int		rr_times;
	int		over_all_times;
	bool	real_ports_enabled[TYPE_CNT];
	ddr_monitor_sample_t	sample;
	FILE	*csv_fd;
	char	csv_name[50];
	ddr_perf_mon_port_info_t	port_info_cfg;
} input_config_t;

extern input_config_t g_in_cfg;

#define NAME_WIDTH (30)
#define CELL_WIDTH (12)
static char statics_row_name[][NAME_WIDTH] = {
	"RD Cmd Num",	     "WR Cmd Num",	  "MWR Cmd Num",
	"RDWR Switch Num",   "Act Cmd Num",	  "RAct Cmd Num",
	"WaR Collision Num", "RaW Collision Num", "WaW Collision Num",
	"Precharge Cmd Num", "Precharge RoW Num",
};

static char write_row_name[][NAME_WIDTH] = {
	"WAddr Num", "WData Num", "WStall Num", "Wa2bvalid Latency",
};

static char read_row_name[][NAME_WIDTH] = {
	"RAddr Num", "RData Num", "RStall Num", "Ra2rlast Latency",
};

typedef struct banner_prop {
	char *section_name;
	char (*row_name)[NAME_WIDTH];
	char (*col_name)[NAME_WIDTH];
	uint64_t *cells;
	int cell_rows; /* cnt exclude column name*/
	int cell_cols; /* exclude row name & Total */
	int row_name_width;
	int cell_width;
	int is_raw;
	int need_total;
} banner_prop_t;
