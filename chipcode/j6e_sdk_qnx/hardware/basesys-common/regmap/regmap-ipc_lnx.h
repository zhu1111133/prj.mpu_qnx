/**
 * @file regmap-ipc_lnx.h
 *
 * @NO{S18E15C01}
 *
 * @ASIL{D}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <linux/err.h>
#include <linux/of.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/regmap.h>
#include <linux/slab.h>
#include <linux/of_address.h>
#include <linux/platform_device.h>

#include "internal.h"


int regmap_ipc_probe(struct platform_device *pdev);

