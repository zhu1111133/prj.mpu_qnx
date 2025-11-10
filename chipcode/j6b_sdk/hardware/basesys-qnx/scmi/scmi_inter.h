/**
 * @file scmi_inter.h
 *
 * @NO{S15E01C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2024 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef _BASESYS_QNX_SCMI_SCMI_INTER_H
#define _BASESYS_QNX_SCMI_SCMI_INTER_H

#include "./common/include/hb_scmi.h"

#define SCMI_DUMP_SIZE_CLOCK (0x8000) // 32K
#define SCMI_DUMP_SIZE_POWER (4096)
#define SCMI_DUMP_SIZE_PERF (4096)
#define SCMI_DUMP_SIZE_SENSOR (4096)
#define SCMI_DUMP_SIZE_RESET (4096)

typedef int (*scmi_setup_callback)(struct hb_scmi_server *scmi_server);

extern struct hb_scmi_server *scmi_smc_server;
extern struct hb_scmi_server *scmi_mb_server;

int scmi_server_init(const char *dev_name, const char *compatible, scmi_setup_callback callback);
void *scmi_smc_main(void *args);
void *scmi_mb_main(void *args);
int scmi_debugfs_create(void);

size_t scmi_proto_clock_dump(struct scmi_protocol *proto, char *buf, char *name);
size_t scmi_proto_power_dump(struct scmi_protocol *proto, char *buf, char *name);
size_t scmi_proto_perf_dump(struct scmi_protocol *proto, char *buf, char *name);
size_t scmi_proto_sensors_dump(struct scmi_protocol *proto, char *buf, char *name);
size_t scmi_proto_reset_dump(struct scmi_protocol *proto, char *buf, char *name);


#endif /* _BASESYS_QNX_SCMI_SCMI_INTER_H */