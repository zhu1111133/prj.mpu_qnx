/**
 * @file hobot_mipi_csi_stl.h
 *
 * @NO{S10E03C03}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

#ifndef __HOBOT_MIPI_CSI_STL_OS_H__
#define __HOBOT_MIPI_CSI_STL_OS_H__ /* PRQA S 0603 */ /* header file macro */
#if defined (__linux__)
#include <linux/bitmap.h>
#include <linux/types.h>
#include <linux/device.h>
#include <linux/hobot_diag.h>
#elif defined (__QNX__)
#include "hobot_diag.h"

#endif

#endif /* __HOBOT_MIPI_CSI_STL_OS_H__ */
