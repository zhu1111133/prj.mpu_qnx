//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file vdsp_ioctl.h
 *
 * @NO{S05E06C01I}
 * @ASIL{B}
 */

#ifndef VDSP_IOCTL_H
#define VDSP_IOCTL_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define VDSP_DEVICE_NAME				"/dev/vdsp"

#define VDSP_PATH_BUF_SIZE				(256)
#define VDSP_PATHNAME_BUF_SIZE				(512)

#define VDSP_IOCTL_MAGIC				(68U)
#define VDSP_IOCTL_START_VDSP				_IOWR(VDSP_IOCTL_MAGIC, 1U, struct libvdsp_info_ctl)
#define VDSP_IOCTL_STOP_VDSP				_IOWR(VDSP_IOCTL_MAGIC, 2U, struct libvdsp_info_ctl)
#define VDSP_IOCTL_GET_VDSP_STATUS			_IOWR(VDSP_IOCTL_MAGIC, 3U, struct libvdsp_info_ctl)
#define VDSP_IOCTL_RESET_VDSP				_IOWR(VDSP_IOCTL_MAGIC, 4U, struct libvdsp_info_ctl)
#define VDSP_IOCTL_SET_FIRMWARE_PATH			_IOWR(VDSP_IOCTL_MAGIC, 5U, struct libvdsp_info_ctl)
#define VDSP_IOCTL_SET_FIRMWARE_NAME			_IOWR(VDSP_IOCTL_MAGIC, 6U, struct libvdsp_info_ctl)
#define VDSP_IOCTL_MEM_ALLOC				_IOWR(VDSP_IOCTL_MAGIC, 7U, struct libvdsp_info_smmu_data)
#define VDSP_IOCTL_MEM_FREE				_IOWR(VDSP_IOCTL_MAGIC, 8U, struct libvdsp_info_smmu_data)
#define VDSP_IOCTL_MMU_MAP				_IOWR(VDSP_IOCTL_MAGIC, 9U, struct libvdsp_info_smmu_data)
#define VDSP_IOCTL_MMU_UNMAP				_IOWR(VDSP_IOCTL_MAGIC, 10U, struct libvdsp_info_smmu_data)
#define VDSP_IOCTL_GET_VERSION_INFO			_IOWR(VDSP_IOCTL_MAGIC, 11U, struct libvdsp_info_version_data)
#ifdef CONFIG_HOBOT_VDSP_STL
#define VDSP_IOCTL_STL_RESET_VDSP			_IOWR(VDSP_IOCTL_MAGIC, 12U, struct vdsp_stl_info_ctl)
#endif
#define VDSP_IOCTL_START_VDSP_WITH_MSG_MODE		_IOWR(VDSP_IOCTL_MAGIC, 13U, struct libvdsp_info_ctl)
#define VDSP_IOCTL_MSG_STATUS_GET			_IOWR(VDSP_IOCTL_MAGIC, 14U, int32_t)
#define VDSP_IOCTL_MSG_CONNECTION_CREATE		_IOWR(VDSP_IOCTL_MAGIC, 15U, int32_t)
#define VDSP_IOCTL_MSG_CONNECTION_DESTROY		_IOWR(VDSP_IOCTL_MAGIC, 16U, int32_t)
#define VDSP_IOCTL_MSG_SEND				_IOWR(VDSP_IOCTL_MAGIC, 17U, struct vdsp_msg_hdr)
#define VDSP_IOCTL_MSG_RECV				_IOWR(VDSP_IOCTL_MAGIC, 18U, struct vdsp_msg_hdr)

/**
 * @struct libvdsp_info_version_data
 * Define the descriptor of version info data.
 * @NO{S05E06C01I}
 */
struct libvdsp_info_version_data {
	uint32_t major;			/* the major version number*/
	uint32_t minor;			/* the minor version number.*/
};

/**
 * @struct libvdsp_info_ctl
 * Define the vdsp info struct.
 * @NO{S05E06C01I}
 */
struct libvdsp_info_ctl {
	int32_t dsp_id;			/* dsp id */
	int32_t timeout;		/* boot timeout */
	uint32_t status;		/* vdsp run status */
#if defined __QNX__
	char pathname[VDSP_PATHNAME_BUF_SIZE];
#else
	const char *pathname;		/* vdsp firmware path & name */
#endif
	int32_t pathnamelen;		/* vdsp firmware path & name length */
};

/**
 * @struct libvdsp_info_smmu_data
 * Define the vdsp smmu info struct.
 * @NO{S05E06C01I}
 */
struct libvdsp_info_smmu_data {
	int32_t dsp_id;			/* dsp id */
	int32_t smmufd;			/* hbmem buf file descriptor */
	uint64_t va;			/* hbmem buffer virtual address */
	uint64_t size;			/* hbmem buffer size */
	uint64_t smmuiova;			/* smmu map buffer virtual address */
};

struct vdsp_msg_hdr {
	union {
		uint32_t header[6];
		struct {
			uint32_t vdsp_id;
			uint32_t cid;
			uint32_t seq;
			uint32_t payload_size;
			int32_t timeout;
			union {
				uint32_t flags;
			};
		};
	};
	uint8_t payload[0];
};

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /*VDSP_IOCTL_H*/
