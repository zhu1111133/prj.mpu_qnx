//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: vpf_utils.c
 * @
 * @NO{S09E05C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <poll.h>
#include <sys/ioctl.h>
#include "vpf_ioctl.h"
#include "vpf_log.h"
#include "hb_camsys_osal.h"

#if defined __QNX__
#include <sys/neutrino.h>
#include <sys/mman.h>
#include <pthread.h>
#endif

#define VIO_IOC_MAGIC ((uint32_t)'p')

#define VIO_IOC_BIND_CTX _IOWR(VIO_IOC_MAGIC, 0u, int)
#define VIO_IOC_SET_ATTR _IOW(VIO_IOC_MAGIC, 1u, int)
#define VIO_IOC_GET_ATTR _IOWR(VIO_IOC_MAGIC, 2u, int)
#define VIO_IOC_SET_ATTR_EX _IOW(VIO_IOC_MAGIC, 3u, int)
#ifdef __linux__
#define VIO_IOC_GET_ATTR_EX _IOW(VIO_IOC_MAGIC, 4u, int)
#elif defined(__QNX__)
#define VIO_IOC_GET_ATTR_EX _IOWR(VIO_IOC_MAGIC, 4u, int)
#endif

#define VIO_IOC_SET_ICH_ATTR _IOW(VIO_IOC_MAGIC, 5u, int)
#define VIO_IOC_SET_ICH_ATTR_EX _IOW(VIO_IOC_MAGIC, 6u, int)
#define VIO_IOC_GET_ICH_ATTR _IOR(VIO_IOC_MAGIC, 7u, int)
#define VIO_IOC_SET_OCH_ATTR _IOW(VIO_IOC_MAGIC, 8u, int)
#define VIO_IOC_SET_OCH_ATTR_EX _IOW(VIO_IOC_MAGIC, 9u, int)
#define VIO_IOC_GET_OCH_ATTR _IOR(VIO_IOC_MAGIC, 10u, int)
#define VIO_IOC_QUERYBUF _IOWR(VIO_IOC_MAGIC, 11u, int)
#define VIO_IOC_REQBUFS _IOW(VIO_IOC_MAGIC, 12u, int)
#define VIO_IOC_START _IOW(VIO_IOC_MAGIC, 13u, int)
#define VIO_IOC_STOP _IOW(VIO_IOC_MAGIC, 14u, int)
#define VIO_IOC_DQBUF _IOR(VIO_IOC_MAGIC, 15u, int)
#define VIO_IOC_QBUF _IOW(VIO_IOC_MAGIC, 16u, int)
#ifdef __linux__
#define VIO_IOC_SET_CTRL _IOW(VIO_IOC_MAGIC, 17u, int)
#define VIO_IOC_GET_CTRL _IOWR(VIO_IOC_MAGIC, 18u, int)
#elif defined(__QNX__)
#define VIO_IOC_SET_CTRL _IOWR(VIO_IOC_MAGIC, 17u, struct vpf_ext_ctrl)
#define VIO_IOC_GET_CTRL _IOWR(VIO_IOC_MAGIC, 18u, struct vpf_ext_ctrl)
#endif
#define VIO_IOC_FLUSH_FRAME _IO(VIO_IOC_MAGIC, 19u)
#define VIO_IOC_SET_INTER_ATTR _IOW(VIO_IOC_MAGIC, 20u, int)
#define VIO_IOC_GET_VERSION _IOR(VIO_IOC_MAGIC, 21u, int)
#define VIO_IOC_EVENT_CB    _IOWR(VIO_IOC_MAGIC, 22u, int)
#define VIO_IOC_EVENT_FILTER    _IOW(VIO_IOC_MAGIC, 23u, int)

#define VIO_IOC_BIND_FLOW _IOWR(VIO_IOC_MAGIC, 30u, int)
#define VIO_IOC_BIND_NODE _IOWR(VIO_IOC_MAGIC, 31u, int)
#define VIO_IOC_ADD_NODE _IOW(VIO_IOC_MAGIC, 32u, int)
#define VIO_IOC_CHK_HW_STATUS _IO(VIO_IOC_MAGIC, 34u)
#define VIO_IOC_UNBIND_NODE _IOWR(VIO_IOC_MAGIC, 35u, int)
#define VIO_IOC_DEL_NODE _IOW(VIO_IOC_MAGIC, 36u, int)

#define VIO_IOC_DBG_CTRL _IOWR(VIO_IOC_MAGIC, 50u, int)
#define VIO_IOC_SYS_INFO _IOWR(VIO_IOC_MAGIC, 51u, int)

/* debug sys */
#define VIO_DBG_GET_FMGR_STATS 0xf500001
#define VIO_DBG_GET_ACTIVE_CTX 0xf500002
#define VIO_DBG_SET_CTX_ID 0xf500003
#define VIO_DBG_GET_BUF_NUM 0xf500004
#define VIO_DBG_CHK_DMA_OUT 0xf500005
#define VIO_DBG_GET_PATH_INFO 0xf500006

/* timeout time */
#define DEV_POLL_TIMEOUT_DEFAULT 4000 //4000ms
#define DEV_POLL_TIMEOUT_MAX HBN_GETFRAME_TIMEOUT //30000ms

#define DEBUG_BUF_SIZE 3072u

#if defined __QNX__
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief vpf share memory buffer get
 *
 * @param[in] dev_fd: vnode channel fd
 * @param[out] share_buf: vnode share memory buffer
 * @param[in] size: share memory buffer size
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_node_get_shm_buffer(int32_t dev_fd, vpf_shm_buf_t *share_buf, uint32_t size)
{
	int32_t ret = 0;
	struct _server_info info;

	if (share_buf == NULL) {
		ret = -HBN_STATUS_INVALID_NULL_PTR;
		vpf_err("share_buf is null\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	if (size == 0u) {
		share_buf->size = 0;
		return 0;
	}

	if (ConnectServerInfo(0, dev_fd, &info) != dev_fd) {
		vpf_err("get ConnectServerInfo error\n");
		ret = -EBADF;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason  SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	share_buf->shm_fd = shm_open(SHM_ANON, O_RDWR | O_CREAT | O_TRUNC, 0600);
	if (share_buf->shm_fd == -1) {
		ret = -HBN_STATUS_SYSFS_OPEN_FAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	ret = ftruncate(share_buf->shm_fd, (off_t)size);
//coverity[misra_c_2012_rule_4_12_violation:SUPPRESS], ## violation reason  SYSSW_V_4.12_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	share_buf->buf = mmap(NULL, size, (uint32_t)(PROT_READ | PROT_WRITE), MAP_SHARED, share_buf->shm_fd, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_05
	if (share_buf->buf == MAP_FAILED) {
		vpf_err("alloc memory failed.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto mmap_err;
	}
	share_buf->size = (int32_t)size;

	ret = shm_create_handle(share_buf->shm_fd, info.pid, O_RDWR, &share_buf->handle, 0);
	if (ret != 0) {
		vpf_err("shm_create_handle error peer pid %d .\n", info.pid);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto handle_err;
	}
	share_buf->use_shm = 1;

	return ret;

handle_err:
	munmap(share_buf->buf, (size_t)size);
mmap_err:
	close(share_buf->shm_fd);
err:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief vpf share memory buffer put
 *
 * @param[in] share_buf: vnode share memory buffer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_node_put_shm_buffer(vpf_shm_buf_t *share_buf)
{
	int ret = 0;
	if (share_buf->size == 0)
		return 0;
	ret = munmap(share_buf->buf, (size_t)share_buf->size);
	if (ret != 0) {
		vpf_err("share buffer %p munmap error\n", share_buf->buf);
	}

	shm_delete_handle(share_buf->handle);
	share_buf->handle = 0;
	close(share_buf->shm_fd);
	return ret;
}
#endif
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Open /dev/node;
 *
 * @param[in] filename: node name
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_node_open(const char *filename)
{
	int32_t fd;

	fd = open(filename, O_RDWR);
	if (fd < 0)
		vpf_err("node %s open failed.\n", filename);

	return fd;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Close fd;
 *
 * @param[in] fd: vnode channel fd
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void vpf_node_close(int32_t fd)
{
	if (fd > 0)
		close(fd);
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send VIO_IOC_BIND_CTX commad to driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] value: context value pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_bind_ctx(int32_t fd, int32_t *value)
{
	int32_t ret = -1;

	if (fd < 0) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_BIND_CTX, value, sizeof(*value));
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_BIND_CTX (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Set global attribute to driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] alloc_attr: attribute pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_set_attr(int32_t fd, void *attr, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (attr == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_SET_ATTR, attr, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_SET_ATTR (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}
	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get global attribute from driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] alloc_attr: attribute pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_get_attr(int32_t fd, void *attr, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (attr == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_GET_ATTR, attr, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_GET_ATTR (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Set global dynamic attribute to driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] alloc_attr: attribute pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_set_attr_ex(int32_t fd, void *attr, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (attr == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_SET_ATTR_EX, attr, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_SET_ATTR_EX (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get global dynamic attribute from driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] alloc_attr: attribute pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_get_attr_ex(int32_t fd, void *attr, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (attr == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_GET_ATTR_EX, attr, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_GET_ATTR_EX (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send buffer request command to driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] alloc_attr: buffer attribute
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_reqbufs(int32_t fd, void *alloc_attr, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (alloc_attr == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_REQBUFS, alloc_attr, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_REQBUFS (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Query buffer information alloced by driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] buf_info: buf_info pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_querybuf(int32_t fd, void *buf_info, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (buf_info == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_QUERYBUF, buf_info, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_QUERYBUF (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send output channel attribute to driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] attr: attribute pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_set_och_attr(int32_t fd, void *attr, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (attr == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_SET_OCH_ATTR, attr, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_SET_OCH_ATTR (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send output channel dynamic attribute to driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] attr: attribute pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_set_och_attr_ex(int32_t fd, void *attr, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (attr == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_SET_OCH_ATTR_EX, attr, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_SET_OCH_ATTR_EX (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get output channel attribute from driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] attr: attribute pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_get_ochn_attr(int32_t fd, void *attr, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (attr == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_GET_OCH_ATTR, attr, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_GET_OCH_ATTR (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send input channel attribute to driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] attr: attribute pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_set_ich_attr(int32_t fd, void *attr, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (attr == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_SET_ICH_ATTR, attr, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_SET_ICH_ATTR (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send input channel dynamic attribute to driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] attr: attribute pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_set_ich_attr_ex(int32_t fd, void *attr, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (attr == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_SET_ICH_ATTR_EX, attr, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_SET_ICH_ATTR_EX (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get input channel attribute from driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] attr: attribute pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_get_ich_attr(int32_t fd, void *attr, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (attr == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_GET_ICH_ATTR, attr, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_GET_ICH_ATTR (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send internal attribute to driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] attr: attribute pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_set_inter_attr(int32_t fd, void *attr, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (attr == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_SET_INTER_ATTR, attr, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_SET_INTER_ATTR (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send ctrl command;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] ext_ctrl: ctrl command
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_set_ctrl(int32_t fd, void *ext_ctrl, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (ext_ctrl == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_SET_CTRL, ext_ctrl, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_SET_CTRL (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get ctrl information;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] ext_ctrl: ctrl command
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_get_ctrl(int32_t fd, void *ext_ctrl, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (ext_ctrl == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_GET_CTRL, ext_ctrl, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_GET_CTRL (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send debug command;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] ext_ctrl: debug command
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static int32_t vpf_ioc_dbg_ctrl(int32_t fd, void *ext_ctrl, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (ext_ctrl == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_DBG_CTRL, ext_ctrl, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_DBG_CTRL (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			ret, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send start command;
 *
 * @param[in] fd: vnode channel fd
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_start(int32_t fd)
{
	int32_t ret = -1;

	if (fd < 0) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_START, NULL, 0);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_START (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send stop command;
 *
 * @param[in] fd: vnode channel fd
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_stop(int32_t fd)
{
	int32_t ret = -1;

	if (fd < 0) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_STOP, NULL, 0);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_STOP (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Dequeue buffer from driver
 *
 * @param[in] fd: vnode channel fd
 * @param[out] *frameinfo: buffer information
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t vpf_ioc_dqbuf(int32_t fd, frame_desc_t *framedesc)
{
	int32_t ret = -1;

	if ((fd < 0) || (framedesc == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_DQBUF, framedesc, sizeof(*framedesc));
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_DQBUF (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Queue buffer into driver
 *
 * @param[in] fd: vnode channel fd
 * @param[out] framedesc: buffer information
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_qbuf(int32_t fd, frame_desc_t *framedesc)
{
	int32_t ret = -1;

	if ((fd < 0) || (framedesc == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_QBUF, framedesc, sizeof(*framedesc));
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_QBUF (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get error event;
 *
 * @param[in] fd: vnode channel fd;
 * @param[out] data: event pointer;
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_event_callback(int32_t fd, void *data, size_t size)
{
	int32_t ret = -1;

	if ((fd < 0) || (data == NULL)) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_EVENT_CB, data, size);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_EVENT_CB (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Print debug information when timeout;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] id: cmd id
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static void vio_dbg_log_show(int32_t fd, uint32_t id)
{
	int32_t ret;
	char buf[DEBUG_BUF_SIZE] = { 0 };
	vpf_ext_ctrl_t ext_ctrl;

	memset(&ext_ctrl, 0x00, sizeof(struct vpf_ext_ctrl));
	ext_ctrl.id = id;
	ext_ctrl.arg = buf;

#if defined __QNX__
	ext_ctrl.data_size = (int32_t)DEBUG_BUF_SIZE;
	ret = vpf_node_get_shm_buffer(fd, &ext_ctrl.shm_buf, (uint32_t)ext_ctrl.data_size);
	if(ret != 0 ) {
		vpf_err("vpf_node_get_shm_buffer error, %d\n", ret);
		return;
	}
	ext_ctrl.arg = ext_ctrl.shm_buf.buf;
#endif

	ret = vpf_ioc_dbg_ctrl(fd, &ext_ctrl, sizeof(vpf_ext_ctrl_t));
#if defined __linux__
	if (ret < 0)
		return;
	vpf_log("\n%s", buf);
#elif defined __QNX__
	if (ret < 0) {
		vpf_node_put_shm_buffer(&ext_ctrl.shm_buf);
		return;
	}
	vpf_log("\n%s", ext_ctrl.shm_buf.buf);
	vpf_node_put_shm_buffer(&ext_ctrl.shm_buf);
#endif
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief dequeue buffer from driver
 *
 * @param[in] fd: vnode channel fd
 * @param[in] time_out: time out
 * @param[out] *frameinfo: buffer information
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t vio_dev_node_dqbuf_poll(int32_t fd, frame_desc_t *frame_desc, int32_t time_out)
{
	int32_t ret = -1;
	int32_t poll_timeout;
	struct pollfd pfds = { 0 };

	if ((time_out <= 0) || (time_out > DEV_POLL_TIMEOUT_MAX)) {
		poll_timeout = DEV_POLL_TIMEOUT_DEFAULT;
	} else {
		poll_timeout = time_out;
	}

	pfds.fd = fd;
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10_8_01
	pfds.events = (short)((uint16_t)POLLIN | (uint16_t)POLLERR);
	pfds.revents = 0;

	ret = poll(&pfds, 1, poll_timeout);
	if (ret < 0) {
		vpf_err("dev poll err: %d, %s\n", errno, strerror(errno));
		ret = -HBN_STATUS_NODE_POLL_ERROR;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err_exit;
	}
	if (ret == 0) {
		vpf_err("dev poll Timeout(%d): %d, %s\n", poll_timeout, errno, strerror(errno));
		ret = -HBN_STATUS_NODE_POLL_TIMEOUT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (((uint16_t)pfds.revents & (uint16_t)POLLIN) != 0u) {
		ret = vpf_ioc_dqbuf(fd, frame_desc);
		if (ret < 0) {
			ret = -HBN_STATUS_NODE_DEQUE_ERROR;
			vpf_err("vpf_ioc_dqbuf failed\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	} else if (((uint16_t)pfds.revents & (uint16_t)POLLERR) != 0u) {
		ret = -HBN_STATUS_NODE_POLL_FRAME_DROP;
		vpf_err("dev fd(%d) frame drop\n", fd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	} else if (((uint16_t)pfds.revents & (uint16_t)POLLHUP) != 0u) {
		ret = -HBN_STATUS_NODE_POLL_HUP;
		vpf_warn("dev fd(%d) stop\n", fd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err_exit;
	} else {
		ret = -HBN_STATUS_NODE_ILLEGAL_EVENT;
		vpf_err("dev fd(%d) unknow envent\n", fd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	return 0;
err:
	vio_dbg_log_show(fd, VIO_DBG_GET_PATH_INFO);
	vio_dbg_log_show(fd, VIO_DBG_GET_FMGR_STATS);
	vpf_ioc_check_hw_status(fd);
err_exit:
	return ret;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send flush command to make driver clean all complete frames;
 *
 * @param[in] fd: vnode channel fd
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_flush_frame(int32_t fd)
{
	int32_t ret = -1;

	if (fd < 0) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_FLUSH_FRAME, NULL, 0);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_FLUSH_FRAME (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get version from driver;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] version: version pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_get_version(int32_t fd, hbn_version_t *version)
{
	int32_t ret = -1;

	if (fd < 0) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_GET_VERSION, version, sizeof(*version));
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_GET_VERSION (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send bind command to get flow id;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] flow_id: flow_id pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_bind_flow(int32_t fd, uint32_t *flow_id)
{
	int32_t ret = -1;

	if (fd < 0) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_BIND_FLOW, flow_id, sizeof(*flow_id));
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_BIND_FLOW (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send command to add vnode into vio chain;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] flow_id: flow id
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_add_node(int32_t fd, uint32_t flow_id)
{
	int32_t ret = -1;

	if (fd < 0) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_ADD_NODE, &flow_id, sizeof(flow_id));
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_ADD_NODE (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send command to del vnode from vio chain;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] flow_id: flow id
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_del_node(int32_t fd, uint32_t flow_id)
{
	int32_t ret = -1;

	if (fd < 0) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_DEL_NODE, &flow_id, sizeof(flow_id));
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_DEL_NODE (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send bind command to build up binding relationship;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] flow_id: flow id
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_bind_node(int32_t fd, uint32_t bind_flag)
{
	int32_t ret = -1;

	if (fd < 0) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_BIND_NODE, &bind_flag, sizeof(bind_flag));
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_BIND_NODE (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send bind command to build up binding relationship;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] flow_id: flow id
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_set_event_filter(int32_t fd, uint32_t event_filter)
{
	int32_t ret = -1;

	if (fd < 0) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_EVENT_FILTER, &event_filter, sizeof(event_filter));
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_EVENT_FILTER (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send unbind command to destroy binding relationship;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] flow_id: flow id
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vpf_ioc_unbind_node(int32_t fd, uint32_t bind_flag)
{
	int32_t ret = -1;

	if (fd < 0) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_UNBIND_NODE, &bind_flag, sizeof(bind_flag));
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_UNBIND_NODE (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}

/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Get camsys ip information;
 *
 * @param[in] fd: vnode channel fd
 * @param[in] flow_id: flow id
 *
 * @retval zero or one: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 int32_t vpf_ioc_get_sys_info(int32_t fd, void *param, size_t size)
 {
	int32_t ret = -1;

	if (fd < 0) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_SYS_INFO, param, size);
	if (ret < 0) {
		if (errno == EFAULT) {
			vpf_warn("get sys info by ioctl no success(%d - %s)\n", /*PRQA S 1036,4423,1035*/
				errno, strerror(errno));
			return 1;
		}
		vpf_err("failed to ioctl: VIO_IOC_SYS_INFO (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}
	return 0;
 }
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief Send command to get hardware status;
 *
 * @param[in] fd: vnode channel fd
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t vpf_ioc_check_hw_status(int32_t fd)
{
	int32_t ret = -1;

	if (fd < 0) {
		vpf_err("invalid param: %d\n", fd); /*PRQA S 1036,4423,1035*/
		return ret;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(fd, VIO_IOC_CHK_HW_STATUS, NULL, 0);
	if (ret < 0) {
		vpf_err("failed to ioctl: VIO_IOC_CHK_HW_STATUS (%d - %s)\n", /*PRQA S 1036,4423,1035*/
			errno, strerror(errno));
		return ret;
	}

	return 0;
}
