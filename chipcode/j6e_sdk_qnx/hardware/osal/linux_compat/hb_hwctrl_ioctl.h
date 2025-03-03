#ifndef _HB_HWCTRL_IOCTL_H_INCLUDED
#define _HB_HWCTRL_IOCTL_H_INCLUDED

#include <stdint.h>
#include <stdbool.h>
#include <sys/ioctl.h>

#define SCMI_MB_DEV "/dev/scmi_mb"
#define SCMI_SMC_DEV "/dev/scmi_smc"
#define RESET_DEV "/dev/hb_reset"

enum hb_hwctrl_clk_cmd {
	HB_HWCTRL_CLK_CMD_ENABLE,
	HB_HWCTRL_CLK_CMD_DISABLE,
	HB_HWCTRL_CLK_CMD_GET_RATE,
	HB_HWCTRL_CLK_CMD_SET_RATE,
	HB_HWCTRL_CLK_CMD_ROUND_RATE,
};

struct hb_hwctrl_clk_setting {
	uint32_t id;
	enum hb_hwctrl_clk_cmd cmd;
	uint64_t rate;
};

enum hb_hwctrl_reset_cmd {
	HB_HWCTRL_RESET_CMD_RESET,
	HB_HWCTRL_RESET_CMD_ASSERT,
	HB_HWCTRL_RESET_CMD_DEASSERT,
};

struct hb_hwctrl_reset_setting {
	uint32_t id;
	enum hb_hwctrl_reset_cmd cmd;
};

enum hb_hwctrl_pd_cmd {
	HB_HWCTRL_PD_CMD_ON,
	HB_HWCTRL_PD_CMD_OFF,
};

struct hb_hwctrl_pd_setting {
	uint32_t id;
	enum hb_hwctrl_pd_cmd cmd;
};

enum hb_hwctrl_perf_cmd {
	HB_HWCTRL_PERF_CMD_GET_RATE,
	HB_HWCTRL_PERF_CMD_SET_RATE,
//	HB_HWCTRL_PERF_CMD_DOM_ID,
//	HB_HWCTRL_PERF_CMD_OPP_ADD,
};

struct hb_hwctrl_perf_setting {
	uint32_t domain_id;
	uint64_t rate;
	bool poll;
	enum hb_hwctrl_perf_cmd cmd;
};

enum hb_hwctrl_sensor_cmd {
	HB_HWCTRL_SENSOR_CMD_VALUE_GET,
};

struct hb_hwctrl_sensor_setting {
	uint32_t sensor_id;
	uint64_t value;
	enum hb_hwctrl_sensor_cmd cmd;
};

#define HB_HWCTRL_IOC_MAGIC 'H'

#define HB_HWCTRL_CLOCK_CFG	_IOWR(HB_HWCTRL_IOC_MAGIC, 0, struct hb_hwctrl_clk_setting)
#define HB_HWCTRL_RESET_CFG	_IOWR(HB_HWCTRL_IOC_MAGIC, 1, struct hb_hwctrl_reset_setting)
#define HB_HWCTRL_PD_CFG	_IOWR(HB_HWCTRL_IOC_MAGIC, 2, struct hb_hwctrl_pd_setting)
#define HB_HWCTRL_PERF_CFG	_IOWR(HB_HWCTRL_IOC_MAGIC, 3, struct hb_hwctrl_perf_setting)
#define HB_HWCTRL_SENSOR_CFG	_IOWR(HB_HWCTRL_IOC_MAGIC, 4, struct hb_hwctrl_sensor_setting)

#endif