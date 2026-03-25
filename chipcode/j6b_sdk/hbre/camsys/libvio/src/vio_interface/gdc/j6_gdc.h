//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef J6_VPM_GDC_GDC_H_
#define J6_VPM_GDC_GDC_H_

#include "hb_utils.h"
#include "hb_vpm_buffer_mgr.h"
#include "hb_mem_mgr.h"
#include "hb_gdc_cfg.h"
#include "gdc_cfg.h"

/**
 * @def GDC0_DEVICE_NAME
 * gdc driver node device name
 * @NO{S09E06C01U}
 */

#define GDC0_DEVICE_NAME "/dev/gdc0"

#define GDC_NV_INPUT_PLANE 2u /**< gdc input plane count  @NO{S09E06C01U} */
#define MAX_GDC_OUTPUT_WIDTH 3840 /**< gdc max output width @NO{S09E06C01U}*/
#define MAX_GDC_OUTPUT_HEIGHT 2160 /**< gdc max output height @NO{S09E06C01U}*/
#define BINARY_ALLOC_SIZE ((uint64_t)64 * (uint64_t)1024 * (uint64_t)(sizeof(uint32_t))) /**< gdc binary alloc max size  @NO{S09E06C01U} */



/**
 * @enum GDC_ROTATE_E
 * GDC rotation value @NO{S09E06C01U}
 */
enum GDC_ROTATE_E { GDC_ROTATE_0 = 0, GDC_ROTATE_90 = 90, GDC_ROTATE_180 = 180, GDC_ROTATE_270 = 270 };

/**
 * @struct vcs_gdc_info_s
 * @brief Define the struct of vio service gdc information
 * @NO{S09E06C01U}
 */

typedef struct vcs_gdc_info_s {
	int32_t gdc_buf_num; /**< gdc output buffer number. */
	int32_t gdc_fbbuf_num; /**< gdc input buffer number. */
	address_info_t gdc[HB_VIO_GDC_BUFF_MAX_NUM]; /**< gdc output buffer address information. */
	address_info_t gdc_fb[HB_VIO_GDC_FB_BUFF_MAX_NUM]; /**< gdc input buffer address information. */
	hb_mem_graphic_buf_t gdc_paddr[HB_VIO_GDC_BUFF_MAX_NUM]; //gdc dst paddr
	hb_mem_graphic_buf_t fb_gdc_paddr[HB_VIO_GDC_FB_BUFF_MAX_NUM]; //gdc fb base paddr
} vcs_gdc_info_t;

/**
 * @struct gdc_binary_s
 * @brief Define the struct of gdc binary
 * @NO{S09E06C01U}
 */
typedef struct gdc_binary_s {
	int32_t fd; /**< gdc file description. */
	char *vaddr; /**< gdc binary virtual address. */
	uint64_t config_paddr; /**< gdc binary physical Address. */
	uint64_t config_size; /**< gdc binary config size in 32bit. */
} gdc_binary_t;

/**
 * @struct gdc_entity_s
 * @brief Define the struct of gdc entity
 * @NO{S09E06C01U}
 */

typedef struct gdc_entity_s {
	uint32_t pipeline_id; /**< pipeline id. */
	hbn_vnode_handle_t gdc_vnode_fd; /**< gdc file description. */
	gdc_binary_t gdc_bin; /**< gdc binary control struct. */
	gdc_cfg_t cfg; /**< gdc config struct. */
	gdc_settings_t gdc_set;
	buffer_mgr_t *fb_buffer_mgr; /**< gdc input buffer manager. */
	pthread_mutex_t mutex; /**< gdc mutex control. */
} gdc_entity_t;

gdc_entity_t *gdc_entity_create(uint32_t pipeline_id);
void gdc_entity_destroy(gdc_entity_t *handle); //no need return value for check
int32_t gdc_entity_parser_config(const cJSON *root, gdc_cfg_t *cfg);
int32_t gdc_entity_init(gdc_entity_t *handle);
int32_t gdc_entity_deinit(gdc_entity_t *handle);
int32_t gdc_update_binary(gdc_entity_t *handle, const char *cfg_buf, uint64_t cfg_size);
int32_t gdc_process_wrapper(gdc_entity_t *gdc_handle, const gdc_config_t *user_gdc_cfg, const hb_vio_buffer_t *src_buf,
			    hb_vio_buffer_t *dst_buf, int32_t rotate, int32_t adv_user);
int32_t gdc_entity_put_buf(const gdc_entity_t *handle, const hb_vio_buffer_t *buf);
int32_t gdc_entity_get_buf(const gdc_entity_t *handle, VIO_DATA_TYPE_E data_type, void *data);
int32_t gdc_buf_info_attach(const gdc_entity_t *gdc_handle, vcs_gdc_info_t *gdc_buf_info);

#endif //J6_VPM_GDC_GDC_H_
