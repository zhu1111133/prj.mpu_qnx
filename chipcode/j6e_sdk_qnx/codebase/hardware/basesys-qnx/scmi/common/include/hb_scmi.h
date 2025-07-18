#ifndef _HB_SCMI_H
#define _HB_SCMI_H

#include <stdint.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>
#include <osal.h>

#include "scmi_common.h"

typedef struct os_dev {
	dispatch_t *dpp;
	resmgr_attr_t resmgr_attr;
	resmgr_connect_funcs_t connect_funcs;
	resmgr_io_funcs_t io_funcs;
	int32_t id;
	struct sigevent irq_event;
	iofunc_attr_t attr_base;
	bool run_in_irq;
} os_dev_t;

struct hb_scmi_server {
	os_dev_t dev;
	struct scmi_drv *scmi_driver;
};

struct hb_scmi_attr{
	struct _iofunc_attr attr_base;
	struct hb_scmi_server *scmi_server;
};

int scmi_drv_init(struct platform_device *pdev);

#endif