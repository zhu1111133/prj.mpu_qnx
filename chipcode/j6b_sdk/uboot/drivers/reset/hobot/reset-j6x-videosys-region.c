/*
 * Copyright (C) 2020 Horizon Robotics
 *
 * Zhu Xin <xin01.zhu@horizon.ai>
 *
 * This file is licensed under the terms of the GNU General Public
 * License version 2.  This program is licensed "as is" without any
 * warranty of any kind, whether express or implied.
 *
 */

#include "reset-j6x.h"
#include "dt-bindings/hobot/hobot_j6e_rst.h"

#define VIDEOSYS_BASEADDR (0x36010000)

#define VIDEOSYS_SIZE (0x10000)

DECLARE_J6X_RSDEV(EXTIO_PREI_RST_O, RST_IDX_EXTIO_PREI_RST_O, VIDEOSYS_BASEADDR, VIDEOSYS_SIZE, 0x40, BIT(2), false, 0, NULL);
