//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef VPF_OSAL_H__
#define VPF_OSAL_H__
#include <stdlib.h>
#ifndef ENABLE_GCOV
#define osal_static static
#define osal_inline inline
#else
#define osal_static
#define osal_inline
#endif
#include "gdc_cfg_gen.h"
void *osal_malloc(size_t __size);
gdc_t * osal_gdc_init(void);
uint32_t osal_gdc_calculate(gdc_t *gdc, const param_t *param, const window_t *wnd, uint32_t wnd_num,
				   uint32_t **buffer, int32_t fill_empty, const uint16_t fill_colours[3], ecc_gen_t ecc,
				   int32_t print_tiles);
#endif