//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __HB_VPF_INTER_DATA_H__
#define __HB_VPF_INTER_DATA_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <pthread.h>
#include "hbn_vpf_data_info.h"

#define MAGIC_NUMBER 0x12345678
#define MAX_CHN 8u

#define AUTO_ALLOC_ID -1
#define OTF_CHN 0x1u

#define MAX_MODULE_NUM 16u
#define NODE_NAME_SIZE 16u

#define VNODE_INIT (1u << 0)
#define	VNODE_DEINIT (1u << 1)

typedef enum vpf_attr_type_e {
	SET_ATTR,
	SET_ATTR_EX,
	SET_ICHN_ATTR,
	SET_ICHN_ATTR_EX,
	SET_OCHN_ATTR,
	SET_OCHN_ATTR_EX,
} vpf_attr_type;

struct frame_id_desc {
	uint32_t frame_id; //frame count
	uint64_t timestamps;//readout system count
	uint64_t tv_sec;// readout system time (unit:s)
	uint64_t tv_usec;//readout system time (unit:us)
	uint64_t trig_tv_sec;// lpwm trigger system time (unit:s)
	uint64_t trig_tv_usec;//lpwm trigger system time (unit:us)
};

typedef struct frame_desc_s {
	struct frame_id_desc frameid;
	uint32_t frame_done;
	int32_t bufferindex;
	uint32_t num_planes;
	uint32_t bit_map;
	uint32_t is_contig;
	int32_t ion_id[HBN_LAYER_MAXIMUM][HBN_VIO_BUFFER_MAX_PLANES];
	uint32_t addr_offset[HBN_LAYER_MAXIMUM][HBN_VIO_BUFFER_MAX_PLANES];
	uint32_t crc_value[HBN_VIO_BUFFER_MAX_PLANES];
} frame_desc_t;

typedef struct vnode_buffer_mgr_s {
	int8_t image_group_type;
	uint32_t num_buffers;
	hbn_vnode_image_group_t *image_group;
	hbn_vnode_image_t *image;
	frame_desc_t *frame_desc;
	pthread_mutex_t lock;
} vnode_buffer_mgr_t;

typedef struct vnode_event_fliter_s {
	uint32_t flow_id;
	uint32_t event_fliter;
} vnode_event_fliter_t;

struct vflow_entity_s;
typedef struct vnode_entity_s {
	char name[NODE_NAME_SIZE];
	hb_vnode_type vnode_type;
	uint32_t hw_id;
	int32_t ctx_id;
	int32_t start_status;
	int32_t ichn_fd[MAX_CHN];
	uint8_t ichn_active;
	int32_t ochn_fd[MAX_CHN];
	uint8_t ochn_active;
	uint8_t ichn_init_state;
	uint8_t ochn_init_state;
	uint8_t expand_layer_en;
	vnode_buffer_mgr_t *out_buf_mgr[MAX_CHN];
	vnode_buffer_mgr_t *prev_buf_mgr;
	hbn_vnode_handle_t magic_id;
	uint32_t mode;
	int8_t config_id;
	int8_t image_group;
	struct vflow_entity_s *vflow;
	uint32_t ref_cnt;
	void *priv_data;
	pthread_mutex_t lock;
	int32_t (*vnode_ex_start)(hbn_vnode_handle_t vnode_fd);
	hobot_status (*vnode_start)(struct vnode_entity_s *vnode);
	hobot_status (*vnode_stop)(struct vnode_entity_s *vnode);
	int32_t (*vnode_attr_check)(void *attr, vpf_attr_type attr_type);
	uint32_t vnode_status;
	struct timespec init_timestamps;
	pthread_t cb_thread;
	void (*event_callback)(void *info);
	uint8_t cb_run;
	vnode_event_fliter_t evt_fliter;
	uint32_t time_out;
} vnode_entity_t;

typedef struct vflow_entity_s {
	uint32_t flow_id;
	uint8_t config_id;
	int32_t fd;
	vnode_entity_t *vnode[MAX_MODULE_NUM][HBN_MAX_VNODE_CONFIG];
	hbn_vflow_handle_t magic_id;
	pthread_mutex_t lock;
	struct timespec init_timestamps;
} vflow_entity_t;


typedef struct vbuf_attr_s {
	int32_t format;
	uint32_t planecount;
	uint32_t width;
	uint32_t height;
	uint32_t wstride;
	uint32_t vstride;
} vbuf_attr_t;

struct vbuf_info {
	vbuf_attr_t buf_attr;
	int32_t share_id[HBN_VIO_BUFFER_MAX_PLANES];
	uint64_t planeSize[HBN_VIO_BUFFER_MAX_PLANES];
	uint64_t paddr[HBN_VIO_BUFFER_MAX_PLANES];
	char *addr[HBN_VIO_BUFFER_MAX_PLANES];
};

struct vbuf_group_info {
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t index;
	struct vbuf_info info[HBN_LAYER_MAXIMUM];
	uint32_t bit_map;
	uint32_t is_alloc;
	uint32_t vbuf_type_mask;
	int64_t flags;
	uint32_t is_contig;
	uint32_t buffer_num;
	uint32_t metadata_en;
	uint32_t reserved[6];
};

typedef struct vnode_module_s {
	hb_vnode_type vnode_type;
	char node_name[NODE_NAME_SIZE];
	hbn_vnode_handle_t (*vnode_cfg_init)(void *json_root);
	int32_t (*vnode_open)(vnode_entity_t *vnode);
	int32_t (*vnode_close)(vnode_entity_t *vnode);
	int32_t (*vnode_attr_check)(void *attr, vpf_attr_type attr_type);
} vnode_module_t;

#ifdef __cplusplus
}
#endif
#endif
