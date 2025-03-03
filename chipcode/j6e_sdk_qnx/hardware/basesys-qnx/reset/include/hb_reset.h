#ifndef _HB_RESET_H
#define _HB_RESET_H

#include <stdint.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/procmgr.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <hw/inout.h>

#include "include/reset_driver.h"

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

struct hb_reset_server {
	os_dev_t dev;
	struct j6x_reset_data *data;
};

struct hb_reset_attr{
	struct _iofunc_attr attr_base;
	struct hb_reset_server *reset_server;
};

int j6x_reset_probe(struct platform_device *pdev);
int32_t j6x_reset_remove(struct j6x_reset_data *data);

#endif