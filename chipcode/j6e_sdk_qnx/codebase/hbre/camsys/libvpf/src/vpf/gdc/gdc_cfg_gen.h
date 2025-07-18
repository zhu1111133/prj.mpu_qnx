//----------------------------------------------------------------------------
//   The confidential and proprietary information contained in this file may
//   only be used by a person authorised under and to the extent permitted
//   by a subsisting licensing agreement from ARM Limited or its affiliates.
//
//          (C) COPYRIGHT [2017] ARM Limited or its affiliates.
//              ALL RIGHTS RESERVED
//
//   This entire notice must be reproduced on all copies of this file
//   and copies of this file may only be made by a person if such person is
//   permitted to do so under the terms of a subsisting license agreement
//   from ARM Limited or its affiliates.
//----------------------------------------------------------------------------
#ifndef HOBOT_GDC_CFG_GEN_H_
#define HOBOT_GDC_CFG_GEN_H_

#ifdef _WIN32
#ifdef libgdc_EXPORTS
#define ARM_GDC_API __declspec(dllexport)
#else
#define ARM_GDC_API __declspec(dllimport)
#endif
#define LIBINIT
#define LIBCLOSE
#else
#define ARM_GDC_API __attribute__((visibility("default")))
#define LIBINIT __attribute__((constructor))
#define LIBCLOSE __attribute__((destructor))
#endif

#include <stdint.h>
#include "hb_gdc_data_info.h"

//---------------------------------------------------------
/**
 * GDC context
 */
struct gdc_t;
typedef struct gdc_t gdc_t;

//---------------------------------------------------------
#ifdef __cplusplus
extern "C" {
#endif
//---------------------------------------------------------
/**
 * Initialize GDC instance.
 * @return gdc instance pointer
 */
ARM_GDC_API gdc_t *gdc_init(void);
//---------------------------------------------------------
/**
 * Calculate GDC transformation
 * @param[in] gdc      instance pointer
 * @param[in] param    pointer to structure with common parameters
 * @param[in] wnd      array of windows parameters
 * @param[in] wnd_num  number of windows
 * @param[out] buffer   memory where to store output binary sequence
 * @param[in] fill_empty    if 1 fill empty space between windows
 * @param[in] fill_colours  array of color values to fill empty space
 * @param[in] ecc  enable or disable ecc config generation
 * @param[in] print_tiles   print resulting tiles in stdout
 * @return size of binary sequence in bytes stored in *buffer
 */
ARM_GDC_API uint32_t gdc_calculate(gdc_t *gdc, const param_t *param, const window_t *wnd, uint32_t wnd_num,
				   uint32_t **buffer, int32_t fill_empty, const uint16_t fill_colours[3], ecc_gen_t ecc,
				   int32_t print_tiles);
//---------------------------------------------------------
/** 
 * Cleanup all internals after processing
 * @param[in] gdc  instance pointer
 */
ARM_GDC_API void gdc_cleanup(gdc_t *gdc);
//---------------------------------------------------------
/**
 * Release binary sequence buffer
 * @param[in] gdc     instance pointer
 * @param[in] buffer  memory where output binary sequence was stored by previous call of gdc_calculate
 */
ARM_GDC_API void gdc_release_buffer(gdc_t *gdc, uint32_t *buffer);
//---------------------------------------------------------
/**
 * Calculate grid based on given transformation parameters
 * @param[in] gdc      instance pointer
 * @param[in] param    pointer to structure with common parameters
 * @param[in] wnd      array of windows parameters
 * @param[in] wnd_num  number of windows
 * @param[out] grids   structure where to store the grid
 * @return 0 if success
 */
ARM_GDC_API int32_t gdc_calculate_grid(gdc_t *gdc, const param_t *param, const window_t *wnd, uint32_t wnd_num,
				       grid_t *grids);
//---------------------------------------------------------
/**
 * Parse json layout file to parameters and windows structures
 * @param[in]  buf      array with input json text
 * @param[out] param    common structure
 * @param[out] wnds     array of windows
 * @param[out] wnd_cnt  output number of windows
 * @return  0 if success
 */
ARM_GDC_API int32_t gdc_parse_json(const char *buf, param_t *param, window_t **wnds, uint32_t *wnd_cnt);
//---------------------------------------------------------
/**
 * Clean structures after usage
 * @param wnds[in]     array of windows
 * @param wnd_num[in]  output number of windows
 */
ARM_GDC_API void gdc_parse_json_clean(window_t **wnds, uint32_t wnd_num);
//---------------------------------------------------------
#ifdef __cplusplus
}
#endif
//---------------------------------------------------------
#endif //HOBOT_GDC_CFG_GEN_H_
