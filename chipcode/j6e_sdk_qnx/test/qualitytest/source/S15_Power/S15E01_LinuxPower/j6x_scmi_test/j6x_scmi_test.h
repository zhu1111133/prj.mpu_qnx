#ifndef _J6X_SCMI_TEST_H
#define _J6X_SCMI_TEST_H

#include <linux/scmi_protocol.h>
#include "protocols.h"

typedef struct _scmi_test_pro_cmd_info {
	uint32_t cmd_id;
	char *cmd_name;
} scmi_test_pro_cmd_info;

typedef struct _scmi_test_pro_info {
	uint32_t pro_id;
	char *pro_name;
	scmi_test_pro_cmd_info *cmd_info;
	uint32_t cmd_num;
	struct scmi_device *sdev;
	const void *ops;
	struct scmi_protocol_handle *ph;
	uint32_t test_dev_id;
} scmi_test_pro_info;

#define BASE_DISCOVER_VENDOR (0x3U)
#define BASE_DISCOVER_SUB_VENDOR (0x4U)
#define BASE_DISCOVER_IMPLEMENT_VERSION (0x5U)
#define BASE_DISCOVER_LIST_PROTOCOLS (0x6U)
#define BASE_DISCOVER_AGENT (0x7U)
#define BASE_NOTIFY_ERRORS (0x8U)
#define BASE_SET_DEVICE_PERMISSIONS (0x9U)
#define BASE_SET_PROTOCOL_PERMISSIONS (0xaU)
#define BASE_RESET_AGENT_CONFIGURATION (0xbU)
/*
static scmi_test_pro_cmd_info base_cmd_info[] = {
	{ (uint32_t)PROTOCOL_VERSION, "PROTOCOL_VERSION" },
	{ (uint32_t)PROTOCOL_ATTRIBUTES, "PROTOCOL_ATTRIBUTES" },
	{ BASE_DISCOVER_VENDOR, "BASE_DISCOVER_VENDOR" },
	{ BASE_DISCOVER_SUB_VENDOR, "BASE_DISCOVER_SUB_VENDOR" },
	{ BASE_DISCOVER_IMPLEMENT_VERSION, "BASE_DISCOVER_IMPLEMENT_VERSION" },
	{ BASE_DISCOVER_LIST_PROTOCOLS, "BASE_DISCOVER_LIST_PROTOCOLS" },
	{ BASE_DISCOVER_AGENT, "BASE_DISCOVER_AGENT" },
};
 */
#define POWER_DOMAIN_ATTRIBUTES (0x3U)
#define POWER_STATE_SET (0x4U)
#define POWER_STATE_GET (0x5U)
#define POWER_STATE_NOTIFY (0x6U)
#define POWER_DOMAIN_NAME_GET (0x8U)

static scmi_test_pro_cmd_info pwr_cmd_info[] = {
	{ (uint32_t)PROTOCOL_VERSION, "PROTOCOL_VERSION" },
	{ (uint32_t)PROTOCOL_ATTRIBUTES, "PROTOCOL_ATTRIBUTES" },
	{ POWER_DOMAIN_ATTRIBUTES, "POWER_DOMAIN_ATTRIBUTES" },
	{ POWER_STATE_SET, "POWER_STATE_SET" },
	{ POWER_STATE_GET, "POWER_STATE_GET" },
};

#define SYS_POWER_STATE_SET (0x3U)
#define SYS_POWER_STATE_GET (0x4U)

static scmi_test_pro_cmd_info syspower_cmd_info[] = {
	{ (uint32_t)PROTOCOL_VERSION, "PROTOCOL_VERSION" },
	{ (uint32_t)PROTOCOL_ATTRIBUTES, "PROTOCOL_ATTRIBUTES" },
	{ SYS_POWER_STATE_SET, "SYS_POWER_STATE_SET" },
	{ SYS_POWER_STATE_GET, "SYS_POWER_STATE_GET" },
};

#define PERF_DOMAIN_ATTRIBUTES (0x3U)
#define PERF_DESCRIBE_LEVELS (0x4U)
#define PERF_LIMITS_SET (0x5U)
#define PERF_LIMITS_GET (0x6U)
#define PERF_LEVEL_SET (0x7U)
#define PERF_LEVEL_GET (0x8U)
#define PERF_NOTIFY_LIMITS (0x9U)
#define PERF_NOTIFY_LEVEL (0xaU)
#define PERF_DESCRIBE_FASTCHANNEL (0xbU)
#define PERF_DOMAIN_NAME_GET (0xcU)

static scmi_test_pro_cmd_info perf_cmd_info[] = {
	{ (uint32_t)PROTOCOL_VERSION, "PROTOCOL_VERSION" },
	{ (uint32_t)PROTOCOL_ATTRIBUTES, "PROTOCOL_ATTRIBUTES" },
	{ PERF_DOMAIN_ATTRIBUTES, "PERF_DOMAIN_ATTRIBUTES" },
	{ PERF_DESCRIBE_LEVELS, "PERF_DESCRIBE_LEVELS" },
	{ PERF_LIMITS_SET, "PERF_LIMITS_SET" },
	{ PERF_LIMITS_GET, "PERF_LIMITS_GET" },
	{ PERF_LEVEL_SET, "PERF_LEVEL_SET" },
	{ PERF_LEVEL_GET, "PERF_LEVEL_GET" },
};

#define CLOCK_ATTRIBUTES (0x3U)
#define CLOCK_DESCRIBE_RATES (0x4U)
#define CLOCK_RATE_SET (0x5U)
#define CLOCK_RATE_GET (0x6U)
#define CLOCK_CONFIG_SET (0x7U)
#define CLOCK_NAME_GET (0x8U)
#define CLOCK_RATE_NOTIFY (0x9U)
#define CLOCK_RATE_CHANGE_REQUESTED_NOTIFY (0xAU)

static scmi_test_pro_cmd_info clk_cmd_info[] = {
	{ (uint32_t)PROTOCOL_VERSION, "PROTOCOL_VERSION" },
	{ (uint32_t)PROTOCOL_ATTRIBUTES, "PROTOCOL_ATTRIBUTES" },
	{ CLOCK_ATTRIBUTES, "CLOCK_ATTRIBUTES" },
	{ CLOCK_DESCRIBE_RATES, "CLOCK_DESCRIBE_RATES" },
	{ CLOCK_RATE_SET, "CLOCK_RATE_SET" },
	{ CLOCK_RATE_GET, "CLOCK_RATE_GET" },
	{ CLOCK_CONFIG_SET, "CLOCK_CONFIG_SET" },
};

#define SENSOR_DESCRIPTION_GET (0x3U)
#define SENSOR_TRIP_POINT_NOTIFY (0x4U)
#define SENSOR_TRIP_POINT_CONFIG (0x5U)
#define SENSOR_READING_GET (0x6U)
#define SENSOR_AXIS_DESCRIPTION_GET (0x7U)
#define SENSOR_LIST_UPDATE_INTERVALS (0x8U)
#define SENSOR_CONFIG_GET (0x9U)
#define SENSOR_CONFIG_SET (0xAU)
#define SENSOR_CONTINUOUS_UPDATE_NOTIFY (0xBU)
#define SENSOR_NAME_GET (0xCU)
#define SENSOR_AXIS_NAME_GET (0xDU)

static scmi_test_pro_cmd_info sensor_cmd_info[] = {
	{ (uint32_t)PROTOCOL_VERSION, "PROTOCOL_VERSION" },
	{ (uint32_t)PROTOCOL_ATTRIBUTES, "PROTOCOL_ATTRIBUTES" },
	{ SENSOR_DESCRIPTION_GET, "SENSOR_DESCRIPTION_GET" },
	{ SENSOR_TRIP_POINT_NOTIFY, "SENSOR_TRIP_POINT_NOTIFY" },
	{ SENSOR_TRIP_POINT_CONFIG, "SENSOR_TRIP_POINT_CONFIG" },
	{ SENSOR_READING_GET, "SENSOR_READING_GET" },
};

#define RESET_DOMAIN_ATTRIBUTES (0x3U)
#define RESET (0x4U)
#define RESET_NOTIFY (0x5U)
#define RESET_DOMAIN_NAME_GET (0x6U)

static scmi_test_pro_cmd_info reset_cmd_info[] = {
	{ (uint32_t)PROTOCOL_VERSION, "PROTOCOL_VERSION" },
	{ (uint32_t)PROTOCOL_ATTRIBUTES, "PROTOCOL_ATTRIBUTES" },
	{ RESET_DOMAIN_ATTRIBUTES, "RESET_DOMAIN_ATTRIBUTES" },
	{ RESET, "RESET" },
};

#define VOLTAGE_DOMAIN_ATTRIBUTES (0x3U)
#define VOLTAGE_DESCRIBE_LEVELS (0x4U)
#define VOLTAGE_CONFIG_SET (0x5U)
#define VOLTAGE_CONFIG_GET (0x6U)
#define VOLTAGE_LEVEL_SET (0x7U)
#define VOLTAGE_LEVEL_GET (0x8U)
#define VOLTAGE_DOMAIN_NAME_GET (0x9U)

static scmi_test_pro_cmd_info volt_cmd_info[] = {
	{ (uint32_t)PROTOCOL_VERSION, "PROTOCOL_VERSION" },
	{ (uint32_t)PROTOCOL_ATTRIBUTES, "PROTOCOL_ATTRIBUTES" },
	{ VOLTAGE_DOMAIN_ATTRIBUTES, "VOLTAGE_DOMAIN_ATTRIBUTES" },
	{ VOLTAGE_DESCRIBE_LEVELS, "VOLTAGE_DESCRIBE_LEVELS" },
	{ VOLTAGE_CONFIG_SET, "VOLTAGE_CONFIG_SET" },
	{ VOLTAGE_CONFIG_GET, "VOLTAGE_CONFIG_GET" },
	{ VOLTAGE_LEVEL_SET, "VOLTAGE_LEVEL_SET" },
	{ VOLTAGE_LEVEL_GET, "VOLTAGE_LEVEL_GET" },
};

static scmi_test_pro_info pro_info[] = {
	{ (uint32_t)SCMI_PROTOCOL_POWER, "SCMI_PROTOCOL_POWER", pwr_cmd_info,
	  (uint32_t)ARRAY_SIZE(pwr_cmd_info) },
	{ (uint32_t)SCMI_PROTOCOL_SYSTEM, "SCMI_PROTOCOL_SYSTEM", syspower_cmd_info,
	  (uint32_t)ARRAY_SIZE(syspower_cmd_info) },
	{ (uint32_t)SCMI_PROTOCOL_PERF, "SCMI_PROTOCOL_PERF", perf_cmd_info,
	  (uint32_t)ARRAY_SIZE(perf_cmd_info) },
	{ (uint32_t)SCMI_PROTOCOL_CLOCK, "SCMI_PROTOCOL_CLOCK", clk_cmd_info,
	  (uint32_t)ARRAY_SIZE(clk_cmd_info) },
	{ (uint32_t)SCMI_PROTOCOL_SENSOR, "SCMI_PROTOCOL_SENSOR", sensor_cmd_info,
	  (uint32_t)ARRAY_SIZE(sensor_cmd_info) },
	{ (uint32_t)SCMI_PROTOCOL_RESET, "SCMI_PROTOCOL_RESET", reset_cmd_info,
	  (uint32_t)ARRAY_SIZE(reset_cmd_info) },
	{ (uint32_t)SCMI_PROTOCOL_VOLTAGE, "SCMI_PROTOCOL_VOLTAGE", volt_cmd_info,
	  (uint32_t)ARRAY_SIZE(volt_cmd_info) },
};

#define DEVID(x) (((x) >> 16) & 0xffU)
#define PROID(x) (((x) >> 8) & 0xffU)
#define CMDID(x) ((x) & 0xffU)

struct scmi_power_set_state {
	__le32 flags;
	__le32 domain;
	__le32 state;
};

struct scmi_syspower_set_state {
	__le32 flags;
	__le32 state;
};

struct scmi_msg_perf_describe_levels {
	__le32 domain;
	__le32 level_index;
};

struct scmi_perf_set_limits {
	__le32 domain;
	__le32 max_level;
	__le32 min_level;
};

struct scmi_perf_get_limits {
	__le32 max_level;
	__le32 min_level;
};

struct scmi_perf_set_level {
	__le32 domain;
	__le32 level;
};

struct scmi_msg_clock_describe_rates {
	__le32 id;
	__le32 rate_index;
};

struct scmi_clock_set_rate {
	__le32 flags;
	__le32 id;
	__le32 value_low;
	__le32 value_high;
};

struct scmi_clock_set_config {
	__le32 id;
	__le32 attributes;
};

struct scmi_msg_sensor_request_notify {
	__le32 id;
	__le32 event_control;
};

struct scmi_msg_set_sensor_trip_point {
	__le32 id;
	__le32 event_control;
	__le32 value_low;
	__le32 value_high;
};

struct scmi_msg_sensor_reading_get {
	__le32 id;
	__le32 flags;
};

struct scmi_msg_reset_domain_reset {
	__le32 domain_id;
	__le32 flags;
	__le32 reset_state;
};

struct scmi_msg_cmd_describe_levels {
	__le32 domain_id;
	__le32 level_index;
};

struct scmi_msg_cmd_config_set {
	__le32 domain_id;
	__le32 config;
};

struct scmi_msg_cmd_level_set {
	__le32 domain_id;
	__le32 flags;
	__le32 voltage_level;
};

struct scmi_protocol_instance {
	const struct scmi_handle *handle;
	const struct scmi_protocol *proto;
	void *gid;
	refcount_t users;
	void *priv;
	struct scmi_protocol_handle ph;
};

#endif
