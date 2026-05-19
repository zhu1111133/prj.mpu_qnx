#ifndef HB_BL31_CONFIG_H
#define HB_BL31_CONFIG_H

#include <stdlib.h>
#include <stdint.h>

#define HB_CONF_MAGIC (0xdeadbeef00000000ULL | sizeof(hb_bl31_config_t))

typedef struct conf_header {
	uint64_t magic;
	char conf_version[64];
	size_t size;
} conf_header_t;

/* type level1 */
typedef enum conf_top_level {
	conf_none = 0U,
	conf_pinctrl,
	conf_uart,
	conf_gic,
	conf_scmi,
	conf_pmu,
	conf_mem_scan,
	conf_firewall,
	conf_clock,
	conf_pwr_recovery,
	conf_reboot_mode,
	conf_reboot_reason,
	conf_regmap,
	conf_scmi_server,
	conf_suspend_mode,
	conf_int_router,
	top_level_num,
} conf_top_level_t;

#define CONF_INVAILD                                             0xFFFFFFFFU
#define CONF_TYPE_TPD                                            0x0U
#define CONF_TYPE_RAW                                            0x1U
#define CONF_TYPE(_type, _sub_type)                              (((_type) << 16U) | (_sub_type))

#define CONF_PINCTRL "pinctrl_conf"

#define CONF_UART "uart_conf"
#define CONF_UART_TYPE_BASE                                      0x0U
#define CONF_UART_TYPE_FREQUENCY                                 0x1U
#define CONF_UART_TYPE_BAUDRATE                                  0x2U
#define CONF_UART_TYPE_IS_LOG_ENABLED                            0x3U

#define CONF_GIC "gic_conf"
#define CONF_GIC_TYPE_GICD_BASE                                  0x0U
#define CONF_GIC_TYPE_GICR_BASE                                  0x1U
#define CONF_GIC_TYPE_RDISTIF_NUM                                0x2U

#define CONF_SCMI "scmi_conf"
#define CONF_SCMI_TYPE_MCUSRAM_BASE                              0x0U
#define CONF_SCMI_TYPE_MCUSRAM_SIZE                              0x1U
#define CONF_SCMI_TYPE_IPC_BASE                                  0x2U
#define CONF_SCMI_TYPE_IPC_IDX                                   0x3U
#define CONF_SCMI_TYPE_MBX_TIMEOUT                               0x4U

#define CONF_PMU "PMU_conf"
#define CONF_PMU_TYPE_CPUPMU_BASE                                0x0U
#define CONF_PMU_TYPE_PMU_VERSION                                0x1U
#define CONF_PMU_TYPE_PMU_TYPE                                   0x2U
#define CONF_PMU_TYPE_TOP_PMU_BASE                               0x3U
#define CONF_PMU_TYPE_CHIP_TOP_RST_REG                           0x4U
#define CONF_PMU_TYPE_CHIP_TOP_RST_BIT                           0x5U
#define CONF_PMU_TYPE_CPU_BASE                                   0x6U
#define CONF_PMU_TYPE_FCHM_BASE                                  0x7U
#define CONF_PMU_TYPE_FCHM_REG_FAULT_EN                          0x8U
#define CONF_PMU_TYPE_FCHM_REG_FAULT                             0x9U

#define CONF_MEM_SCAN "mem_scan_conf"
#define CONF_MEM_SCAN_TYPE_NONE                                  0x0U
#define CONF_MEM_SCAN_TYPE_SYSTEMADDR                            0x1U
#define CONF_MEM_SCAN_TYPE_RESERVEADDR                           0x2U

#define CONF_MEM_SCAN_TYPE_RANGE_START                           0x0U
#define CONF_MEM_SCAN_TYPE_RANGE_END                             0x1U

#define CONF_FIREWALL "firewall_conf"
#define CONF_FIREWALL_TYPE_NONE                                  0x0U
#define CONF_FIREWALL_TYPE_INSTANCES                             0x1U
#define CONF_FIREWALL_TYPE_SYS_INFO_REG                          0x2U

#define CONF_FIREWALL_TYPE_INS_NONE                              0x0U
#define CONF_FIREWALL_TYPE_INS_BASES                             CONF_TYPE(CONF_TYPE_RAW, 0x1U)
#define CONF_FIREWALL_TYPE_INS_NUM_BASE                          0x2U
#define CONF_FIREWALL_TYPE_INS_RANGE_BASE                        0x3U
#define CONF_FIREWALL_TYPE_INS_RANGE_SIZE                        0x4U
#define CONF_FIREWALL_TYPE_INS_TYPE                              0x5U
#define CONF_FIREWALL_TYPE_INS_SYS_INFO_MASK                     0x6U
#define CONF_FIREWALL_TYPE_INS_DOMAIN_ID                         0x7U
#define CONF_FIREWALL_TYPE_INS_RECOVERY_ID                       0x8U
#define CONF_FIREWALL_TYPE_INS_BYPASS                            0x9U
#define CONF_FIREWALL_TYPE_INS_NUM_REGIONS                       0xAU
#define CONF_FIREWALL_TYPE_INS_NUM_REMAPS                        0xBU
#define CONF_FIREWALL_TYPE_INS_REGIONS                           0xCU
#define CONF_FIREWALL_TYPE_INS_REMAPS                            0xDU

#define CONF_FIREWALL_TYPE_REGION_NONE                           0x0U
#define CONF_FIREWALL_TYPE_REGION_ADDR                           0x1U
#define CONF_FIREWALL_TYPE_REGION_END                            0x2U
#define CONF_FIREWALL_TYPE_REGION_INDEX                          0x3U
#define CONF_FIREWALL_TYPE_REGION_SECURITY_CFG                   0x4U
#define CONF_FIREWALL_TYPE_REGION_MASTER_READ_DISABLE            CONF_TYPE(CONF_TYPE_RAW, 0x5U)
#define CONF_FIREWALL_TYPE_REGION_MASTER_WRITE_DISABLE           CONF_TYPE(CONF_TYPE_RAW, 0x6U)
#define CONF_FIREWALL_TYPE_REGION_BOARDID                        CONF_TYPE(CONF_TYPE_RAW, 0x7U)
#define CONF_FIREWALL_REGION_BOARDID_DEFAULT                     CONF_INVAILD

#define CONF_FIREWALL_TYPE_INS_REMAP_ORI_ID                      0x1U
#define CONF_FIREWALL_TYPE_INS_REMAP_REMAP_ID                    0x2U

#define CONF_CLOCK "clock_conf"
#define CONF_CLOCK_TYPE_NONE                                     0x0U
#define CONF_CLOCK_TYPE_CLOCK_FREQUENCY                          0x1U
#define CONF_CLOCK_TYPE_CLOCK_ID                                 0x2U

/* macro for pwr recovery type */
#define CONF_PWR_RECOVERY "pwr_recovery_conf"
#define CONF_PWR_RECOVERY_TYPE_NONE                              0x0U
#define CONF_PWR_RECOVERY_TYPE_DOMAIN_INFO                       0x1U

#define CONF_PWR_RECOVERY_TYPE_DOMAIN_ID                         0x1U
#define CONF_PWR_RECOVERY_TYPE_DOMAIN_MAP                        0x2U

#define CONF_PWR_RECOVERY_TYPE_DOMAIN_MAP_BASE                   0x1U
#define CONF_PWR_RECOVERY_TYPE_DOMAIN_MAP_SIZE                   0x2U

/* macro for reboot mode */
#define CONF_REBOOT_MODE "reboot_mode_conf"
#define CONF_REBOOT_MODE_TYPE_NONE                               0x0U
#define CONF_REBOOT_MODE_TYPE_VERSION                            0x1U

#define CONF_REBOOT_MODE_TYPE_VERSION_MAJOR                      0x1U
#define CONF_REBOOT_MODE_TYPE_VERSION_MINOR                      0x2U
#define CONF_REBOOT_MODE_TYPE_VERSION_PATCH                      0x3U

/* macro for reboot reason */
#define CONF_REBOOT_REASON "reboot_reason_conf"
#define CONF_REBOOT_REASON_TYPE_NONE                             0x0U
#define CONF_REBOOT_REASON_TYPE_VERSION                          0x1U

#define CONF_REBOOT_REASON_TYPE_VERSION_MAJOR                    0x1U
#define CONF_REBOOT_REASON_TYPE_VERSION_MINOR                    0x2U
#define CONF_REBOOT_REASON_TYPE_VERSION_PATCH                    0x3U

/* macro for regmap */
#define CONF_REGMAP "regmap_conf"
#define CONF_REGMAP_TYPE_NONE                                    0x0U
#define CONF_REGMAP_TYPE_VERSION                                 0x1U
#define CONF_REGMAP_TYPE_REGMAP                                  0x2U

#define CONF_REGMAP_TYPE_VERSION_MAJOR                           0x1U
#define CONF_REGMAP_TYPE_VERSION_MINOR                           0x2U
#define CONF_REGMAP_TYPE_VERSION_PATCH                           0x3U

#define CONF_REGMAP_TYPE_REGMAP_PERM                             0x1U
#define CONF_REGMAP_TYPE_REGMAP_BASE                             0x2U
#define CONF_REGMAP_TYPE_REGMAP_SIZE                             0x3U
#define CONF_REGMAP_TYPE_REGMAP_PASSWD                           0x4U

/* macro for scmi server */
#define CONF_SCMI_SERVER "scmi_server_conf"
#define CONF_SCMI_SERVER_TYPE_NONE                               0x0U
#define CONF_SCMI_SERVER_TYPE_CHANNEL                            0x1U

#define CONF_SCMI_SERVER_TYPE_CHANNEL_SHM_BASE                   0x1U
#define CONF_SCMI_SERVER_TYPE_CHANNEL_SHM_SIZE                   0x2U

/* macro for suspend mode */
#define CONF_SUSPEND_MODE "suspend_mode_conf"
#define CONF_SUSPEND_MODE_TYPE_NONE                              0x0U
#define CONF_SUSPEND_MODE_TYPE_VERSION                           0x1U

#define CONF_SUSPEND_MODE_TYPE_VERSION_MAJOR                     0x1U
#define CONF_SUSPEND_MODE_TYPE_VERSION_MINOR                     0x2U
#define CONF_SUSPEND_MODE_TYPE_VERSION_PATCH                     0x3U

/* macro for int router */
#define CONF_INT_ROUTER "int_router_conf"
#define CONF_INT_ROUTER_TYPE_NONE                                0x0U
#define CONF_INT_ROUTER_TYPE_SYS_INFO_REG                        0x1U
#define CONF_INT_ROUTER_TYPE_FMU_BASE                            0x2U

typedef struct type_proc {
	uint32_t type;
	uint32_t property;
} tp_t;

/* 8 bytes align */
typedef struct type_proc_data {
	tp_t tp;
	uint32_t data[2];
} tpd_t;

typedef struct hb_bl31_uart_config {
	tp_t header;
	tpd_t base;
	tpd_t clock_frequency;
	tpd_t baudrate;
	tpd_t is_log_enabled;
} hb_bl31_uart_config_t;

typedef struct hb_bl31_gic_config {
	tp_t header;
	tpd_t gicd_base;
	tpd_t gicr_base;
	tpd_t rdistif_num;
} hb_bl31_gic_config_t;

typedef struct hb_bl31_scmi_config {
	tp_t header;
	tpd_t mcusram_for_atf_base;
	tpd_t mcusram_for_atf_size;
	tpd_t ipc_base;
	tpd_t ipc_for_atf_idx;
	tpd_t timeout;
} hb_bl31_scmi_config_t;

typedef struct hb_bl31_pmu_config {
	tp_t header;
	tpd_t cpu_pmu_base;
	tpd_t pmu_version;
	tpd_t pmu_type;
	tpd_t top_pmu_base;
	tpd_t chip_top_rst_reg;
	tpd_t chip_top_rst_bit;
	tpd_t cpu_base;
	tpd_t fchm_base;
	tpd_t fchm_reg_fault_en;
	tpd_t fchm_reg_fault;
} hb_bl31_pmu_config_t;

typedef struct {
	tp_t header;
	tpd_t start;
	tpd_t end;
} Range_tpd_t;

#define MAX_RANGES 200

typedef struct {
	tp_t header;
	Range_tpd_t ranges[MAX_RANGES];
} mem_scan_range_t;

typedef struct hb_bl31_mem_scan_config {
	tp_t header;
	mem_scan_range_t systemaddr;
	mem_scan_range_t reserveaddr;
} hb_bl31_mem_scan_config_t;

#define MFW_DISABLE_NONSEC_READ			0x01U
#define MFW_DISABLE_NONSEC_WRITE		0x02U

#define MASTER_ID_TO_MASK(id)			(1UL << id)

#define HB_FW_MAX_MASTER_REGS      8UL
#define HB_FW_REGION_MAX_BOARDIDS  8U
#define HB_FW_MAX_MASTERS          256U
#define HB_FW_MASTER_DISABLE       0xFFFFFFFFU
#define HB_FW_MASTER_ENABLE        0x0U
#define HB_FW_MAX_ID_REMAP         31U
#define HB_FW_REG_BIT_NUM          32U
#define HB_FIREWALL_REGION_COUNT   64U

#define RECOVERY_IDX_TOP           0U
#define DOMAIN_IDX_INVAILD         0xFFFFFFFFU

#define HB_FIREWALL_MAX_REGS               16U
#define HB_FIREWALL_INSTANCE_MAX_REGIONS   29U
#define PLATFORM_FIREWALL_INSTANCE_MAX     64

/* firewall type */
#define HB_FIREWALL_TYPE_NONE              0U
#define HB_FIREWALL_TYPE_APB               1U
#define HB_FIREWALL_TYPE_AHB               2U
#define HB_FIREWALL_TYPE_AXI               3U

enum hb_fw_master_cfg_type {
	HB_FW_MASTER_CFG_DEFAULT = 0,
	HB_FW_MASTER_CFG_ENABLE  = 1,
	HB_FW_MASTER_CFG_DISABLE = 2
};
typedef enum hb_fw_master_cfg_type hb_fw_master_cfg_t;


typedef struct {
	tp_t header;
	uint32_t master_disable[HB_FW_MAX_MASTER_REGS];
} conf_fw_master_disable_t;

typedef struct {
	tp_t header;
	uint32_t boardid[HB_FW_REGION_MAX_BOARDIDS];
} conf_fw_boardid_t;

/**
 * @brief hb_fw_region
 *
 * @memberof master_read/write_disable
 * master_xx_disable[i] = {
 *     <32~0>, bit value 1: disable, 0: enable
 *     <63~32>,
 *     ......
 *     <255~224>,
 * }
 */
struct conf_firewall_region {
	tp_t header;
	tpd_t region_addr;
	tpd_t region_end;
	tpd_t index;
	tpd_t security_cfg;
	conf_fw_master_disable_t master_read_disable;
	conf_fw_master_disable_t master_write_disable;
	conf_fw_boardid_t boardids;
} __attribute__((__packed__)) __attribute__((__aligned__(sizeof(uint64_t))));

typedef struct conf_firewall_region conf_firewall_region_t;

typedef struct {
	tp_t header;
	conf_firewall_region_t regions[HB_FIREWALL_INSTANCE_MAX_REGIONS];
} conf_fw_region_t;

struct conf_firewall_idremap {
	tp_t header;
	tpd_t ori_id;
	tpd_t remap_id;
};
typedef struct conf_firewall_idremap conf_firewall_idremap_t;

typedef struct {
	tp_t header;
	conf_firewall_idremap_t idremaps[HB_FW_MAX_ID_REMAP];
} conf_fw_idremap_t;

typedef struct {
	tp_t header;
	uintptr_t bases[HB_FIREWALL_MAX_REGS];
} conf_fw_base_t;

struct conf_firewall_instance {
	tp_t header;
	/* public members */
	conf_fw_base_t bases;
	tpd_t num_base;
	tpd_t range_base;
	tpd_t range_size;
	/* type: apb/ahb/axi */
	tpd_t type;
	tpd_t sys_info_mask;

	/* private members */
	tpd_t domain_id;
	tpd_t recovery_id;
	tpd_t bypass;
	tpd_t num_regions;
	tpd_t num_remaps;
	conf_fw_region_t regions;
	conf_fw_idremap_t remaps;
};
typedef struct conf_firewall_instance conf_firewall_instance_t;

typedef struct {
	tp_t header;
	conf_firewall_instance_t instances[PLATFORM_FIREWALL_INSTANCE_MAX];
} conf_fw_instance_t;

typedef struct hb_bl31_firewall_config {
	tp_t header;
	conf_fw_instance_t instances_conf;
	tpd_t sys_info_reg;
} hb_bl31_firewall_config_t;

typedef struct hb_bl31_clock_config {
	tp_t header;
	tpd_t clock_frequency;
	tpd_t clock_id;
} hb_bl31_clock_config_t;

#define HB_PWR_RECOVERY_MAX_DOMAINS (32)
#define HB_PWR_RECOVERY_MAX_MAPS    (32)

typedef struct conf_pwr_recovery_map {
	tp_t header;
	tpd_t base;
	tpd_t size;
} conf_pwr_recovery_map_t;
typedef struct conf_pwr_recovery_map_array {
	tp_t header;
	conf_pwr_recovery_map_t map[HB_PWR_RECOVERY_MAX_MAPS];
} conf_pwr_recovery_map_array_t;
typedef struct conf_pwr_recovery_info {
	tp_t header;
	tpd_t domain_id;
	conf_pwr_recovery_map_array_t maps;
} conf_pwr_recovery_info_t;

typedef struct conf_pwr_recovery_info_array {
	tp_t header;
	conf_pwr_recovery_info_t domain_info[HB_PWR_RECOVERY_MAX_DOMAINS];
} conf_pwr_recovery_info_array_t;
typedef struct hb_bl31_pwr_recovery_config {
	tp_t header;
	conf_pwr_recovery_info_array_t domain_infos;
} hb_bl31_pwr_recovery_config_t;

typedef struct hb_conf_version {
	tp_t header;
	tpd_t major;
	tpd_t minor;
	tpd_t patch;
} hb_conf_version_t;
typedef struct hb_bl31_reboot_mode_config {
	tp_t header;
	hb_conf_version_t conf_version;
} hb_bl31_reboot_mode_config_t;

typedef struct hb_bl31_reboot_reason_config {
	tp_t header;
	hb_conf_version_t conf_version;
} hb_bl31_reboot_reason_config_t;

#define REGMAP_MAXNUM 16U
typedef struct conf_regmap_type {
	tp_t header;
	tpd_t permission;
	tpd_t base;
	tpd_t size;
	tpd_t passwd;
} conf_regmap_t;
typedef struct conf_regmap_array {
	tp_t header;
	conf_regmap_t regmap[REGMAP_MAXNUM];
} conf_regmap_array_t;
typedef struct hb_bl31_regmap_config {
	tp_t header;
	hb_conf_version_t conf_version;
	conf_regmap_array_t regmaps;
} hb_bl31_regmap_config_t;

#define MAX_SCMI_SERVER_CHANNEL 0x2U
typedef struct conf_scmi_server_channel {
	tp_t header;
	tpd_t shm_base;
	tpd_t shm_size;
} conf_scmi_server_channel_t;
typedef struct conf_scmi_server_channels {
	tp_t header;
	conf_scmi_server_channel_t channel[MAX_SCMI_SERVER_CHANNEL];
} conf_scmi_server_channels_t;
typedef struct hb_bl31_scmi_server_config{
	tp_t header;
	conf_scmi_server_channels_t channels;
} hb_bl31_scmi_server_config_t;

typedef struct hb_bl31_suspend_mode_config {
	tp_t header;
	hb_conf_version_t conf_version;
} hb_bl31_suspend_mode_config_t;

typedef struct hb_bl31_int_router_config {
	tp_t header;
	tpd_t sys_info_reg;
	tpd_t fmu_base;
} hb_bl31_int_router_config_t;

typedef struct hb_bl31_config {
	tpd_t pinctrl_conf;
	hb_bl31_uart_config_t uart_conf;
	hb_bl31_gic_config_t gic_conf;
	hb_bl31_scmi_config_t scmi_conf;
	hb_bl31_pmu_config_t pmu_conf;
	hb_bl31_mem_scan_config_t mem_scan_conf;
	hb_bl31_firewall_config_t firewall_conf;
	hb_bl31_clock_config_t clock_conf;
	hb_bl31_pwr_recovery_config_t pwr_recovery_conf;
	hb_bl31_reboot_mode_config_t reboot_mode_conf;
	hb_bl31_reboot_reason_config_t reboot_reason_conf;
	hb_bl31_regmap_config_t regmap_conf;
	hb_bl31_scmi_server_config_t scmi_server_conf;
	hb_bl31_suspend_mode_config_t suspend_mode_conf;
	hb_bl31_int_router_config_t int_router_conf;
} hb_bl31_config_t;

#endif /* HB_BL31_CONFIG_H */
