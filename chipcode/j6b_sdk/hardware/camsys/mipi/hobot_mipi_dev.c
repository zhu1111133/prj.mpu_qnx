/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

/**
 * @file hobot_mipi_dev.c
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */

#define osdev_name	"TX"

#include "hobot_mipi_csi.h"
#include "hobot_mipi_dev_ops.h"

/**
 * @var dummy_ok
 * dummy is ok if no mipidev insmod
 */
static uint32_t dummy_ok = 0;
//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
osal_module_param(dummy_ok, uint, 0644);

/**
 * @var g_mdev_dummy
 * covert the global struct of csi tx device dummy
 */
static struct mipi_mdev_s g_mdev_dummy[MIPI_DEV_MAX_NUM];

/**
 * @var g_mdev_cops
 * the cops point for mipidev driver for csi
 */
static struct vio_callback_ops *g_mdev_cops;

#define mdev_csi_op(ops) (((struct mdev_csi_ops_s *)(g_mdev_cops->cops))->ops)
#define mdev_csi_op_isvalid(ops) \
		((g_mdev_cops != NULL) && (g_mdev_cops->cops != NULL) && \
		 (mdev_csi_op(ops) != NULL)) \
/**
 * @def mdev_op
 * covert mipidev csi driver operation
 */
#define mdev_op(ops, ...) \
	({ \
		int32_t retval = -EFAULT; \
		if (mdev_csi_op_isvalid(ops)) \
			retval = mdev_csi_op(ops)(__VA_ARGS__); \
		retval; \
	})

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device sturct get
 *
 * @param[in] port: mipi dev(tx) device port index
 *
 * @return !NULL:mipi dev struct point, NULL:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static struct mipi_mdev_s *hobot_mipi_dev_mdev(int32_t port)
{
	struct mipi_mdev_s *mdev = NULL;
	int32_t ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	ret = mdev_op(mdev_get, port, &mdev);
	if (ret < 0) {
		return NULL;
	}
	return mdev;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device sturct get as dummy
 *
 * @param[in] port: mipi dev(tx) device port index
 * @param[in] pmdev: mipi dev(tx) device struct pointer to store
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_mipi_dev_dummy_mdev_get(int32_t port, struct mipi_mdev_s **pmdev)
{
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((((uint32_t)port >= ARRAY_SIZE(g_mdev_dummy)) || (pmdev == NULL)) &&
		(dummy_ok == (uint32_t)0))
		return -EINVAL;
	*pmdev = &g_mdev_dummy[port];

	return 0;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device operation init as dummy
 *
 * @param[in] mdev: mipi dev(tx) device struct
 * @param[in] cfg: mipi dev(tx) ioctl cmd arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t hobot_mipi_dev_dummy_init(struct mipi_mdev_s *mdev, struct mipi_dev_cfg_s *cfg)
{
	struct os_dev *dev;

	if (dummy_ok == (uint32_t)0) {
		mipi_err(NULL, "mipidev init fialed not insmod\n");
		return -ENODEV;
	}
	if ((mdev == NULL) || (cfg == NULL))
		return -EINVAL;
	dev = &mdev->osdev;

	/* infor show as dummy */
	mipi_info(dev, "init begin dummy\n");
	mipi_info(dev, "%d lane %dx%d %dfps datatype 0x%02x\n",
		cfg->lane, cfg->width, cfg->height,
		cfg->fps, cfg->datatype);
	mipi_info(dev, "dphy %dMbps/%dlane: settle %d\n",
		cfg->mipiclk, cfg->lane, cfg->settle);
	mipi_info(dev, "linelenth: %d, framelenth: %d, ipi_lines: %d\n",
		cfg->linelenth, cfg->framelenth, cfg->ipi_lines);
	mipi_info(dev, "%d ipi vc %d,%d,%d,%d%s\n",
		cfg->channel_num, cfg->channel_sel[0],
		cfg->channel_sel[1], cfg->channel_sel[2],
		cfg->channel_sel[3], (cfg->vpg != 0U) ? " vpg" :"");
	mipi_info(dev, "init end dummy\n");

	return 0;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device operation start as dummy
 *
 * @param[in] mdev: mipi dev(tx) device struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_mipi_dev_dummy_start(struct mipi_mdev_s *mdev)
{
	struct os_dev *dev;

	if (dummy_ok == (uint32_t)0) {
		mipi_err(NULL, "mipidev start fialed not insmod\n");
		return -ENODEV;
	}
	if (mdev == NULL)
		return -EINVAL;
	dev = &mdev->osdev;

	mipi_info(dev, "start dummy\n");

	return 0;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device operation stop as dummy
 *
 * @param[in] mdev: mipi dev(tx) device struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_mipi_dev_dummy_stop(struct mipi_mdev_s *mdev)
{
	struct os_dev *dev;

	if (dummy_ok == (uint32_t)0) {
		mipi_err(NULL, "mipidev stop fialed not insmod\n");
		return -ENODEV;
	}
	if (mdev == NULL)
		return -EINVAL;
	dev = &mdev->osdev;

	mipi_info(dev, "stop dummy\n");

	return 0;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device operation deinit as dummy
 *
 * @param[in] mdev: mipi dev(tx) device struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_mipi_dev_dummy_deinit(struct mipi_mdev_s *mdev)
{
	struct os_dev *dev;

	if (dummy_ok == (uint32_t)0) {
		mipi_err(NULL, "mipidev deinit fialed not insmod\n");
		return -ENODEV;
	}
	if (mdev == NULL)
		return -EINVAL;
	dev = &mdev->osdev;

	mipi_info(dev, "deinit dummy\n");

	return 0;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device open as dummy
 *
 * @param[in] mdev: mipi dev(tx) device struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_mipi_dev_dummy_open(struct mipi_mdev_s *mdev)
{
	struct os_dev *dev;

	if (dummy_ok == (uint32_t)0) {
		mipi_err(NULL, "mipidev open fialed not insmod\n");
		return -ENODEV;
	}
	if (mdev == NULL)
		return -EINVAL;
	dev = &mdev->osdev;

	mipi_info(dev, "open dummy\n");

	return 0;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device close as dummy
 *
 * @param[in] mdev: mipi dev(tx) device struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_mipi_dev_dummy_close(struct mipi_mdev_s *mdev)
{
	struct os_dev *dev;

	if (dummy_ok == (uint32_t)0) {
		mipi_err(NULL, "mipidev close fialed not insmod\n");
		return -ENODEV;
	}
	if (mdev == NULL)
		return -EINVAL;
	dev = &mdev->osdev;

	mipi_info(dev, "close dummy\n");

	return 0;
}

/**
 * mipi dev(tx) driverr ops for csi as dummy
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct mdev_csi_ops_s mipi_dev_dummy_ops = {
	.mdev_get = hobot_mipi_dev_dummy_mdev_get,
	.init = hobot_mipi_dev_dummy_init,
	.start = hobot_mipi_dev_dummy_start,
	.stop = hobot_mipi_dev_dummy_stop,
	.deinit = hobot_mipi_dev_dummy_deinit,
	.open = hobot_mipi_dev_dummy_open,
	.close = hobot_mipi_dev_dummy_close,
	.end_magic = MDEV_CSI_OPS_END_MAGIC,
};

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device setup init all dummy and get cops
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_mipi_dev_setup_init(void)
{
	struct vio_callback_ops *cops;
	struct mdev_csi_ops_s *ops;
	struct mipi_mdev_s *mdev;
	uint32_t i;

	/* dummy init */
	memset(&g_mdev_dummy, 0, sizeof(g_mdev_dummy));
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < ARRAY_SIZE(g_mdev_dummy); i++) {
		mdev = &g_mdev_dummy[i];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mdev->port = i;
		mdev->osdev.devno = i;
		osal_mutex_init(&mdev->user.open_mutex);
	}
	/* cops get */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_11.5_01
	cops = vio_get_callback_ops(&mipi_dev_dummy_ops, MDEV_COP_MODULE, MDEV_COPT_CSI);
	if ((cops != NULL) && (cops->cops != NULL)) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		ops = (struct mdev_csi_ops_s *)cops->cops;
		if (!(MDEV_CSI_OPS_CHECK_STRICT(ops))) {
			if (!(MDEV_CSI_OPS_CHECK(ops))) {
				mipi_err(NULL, "mipidev csi ops not match error\n");
				cops = NULL;
			} else {
				mipi_info(NULL, "mipidev csi ops maybe not match\n");
			}
		}
	}
	if (cops == NULL)
		return -EFAULT;
	g_mdev_cops = cops;

	return 0;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device setup exit
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_mipi_dev_setup_exit(void)
{
	g_mdev_cops = NULL;

	return 0;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device open do
 *
 * @param[in] mdev: mipi dev(tx) device struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_mipi_dev_open_do(struct mipi_mdev_s *mdev)
{
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct mipi_dev_user_s *user = &mdev->user;
	struct os_dev *dev = &mdev->osdev;
	int32_t ret = 0;

	osal_mutex_lock(&user->open_mutex);
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	mipi_debug(dev, "open as %u\n", user->open_cnt);
	if (user->open_cnt == 0U) {
		osal_mutex_init(&user->mutex);
		user->init_cnt = 0U;
		user->start_cnt = 0U;

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		ret = mdev_op(open, mdev);
		if (ret == 0) {
			osal_mutex_init(&user->mutex);
			user->init_cnt = 0U;
			user->start_cnt = 0U;
		}
	}
	if (ret == 0)
		user->open_cnt++;
	osal_mutex_unlock(&user->open_mutex);

	return ret;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device close do
 *
 * @param[in] mdev: mipi dev(tx) device struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_mipi_dev_close_do(struct mipi_mdev_s *mdev)
{
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct mipi_dev_user_s *user = &mdev->user;
	struct os_dev *dev = &mdev->osdev;
	int32_t ret = 0;

	osal_mutex_lock(&user->open_mutex);
	if (user->open_cnt == 0U) {
		osal_mutex_unlock(&user->open_mutex);
		return 0;
	}
	user->open_cnt--;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	mipi_debug(dev, "close as %u\n", user->open_cnt);
	if (user->open_cnt == 0U) {
		if (user->start_cnt != 0U) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			(void)mdev_op(stop, mdev);
		}
		if (user->init_cnt != 0U) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			(void)mdev_op(deinit, mdev);
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		(void)mdev_op(close, mdev);
	}
	osal_mutex_unlock(&user->open_mutex);

	return ret;
}


/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device ioctl do
 *
 * @param[in] mdev: mipi dev(tx) device struct
 * @param[in] cmd: mipi dev(tx) ioctl cmd
 * @param[in] arg: mipi dev(tx) ioctl cmd arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static mipi_ioc_ret_t hobot_mipi_dev_ioctl_do(struct mipi_mdev_s *mdev, uint32_t cmd, mipi_ioc_arg_t arg)
{
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct mipi_dev_user_s *user = &mdev->user;
	struct os_dev *dev = &mdev->osdev;
	int32_t ret = 0;
	mipi_dev_cfg_t mipi_dev_cfg;

	if (user->open_cnt == 0U) {
		mipi_err(dev, "dev%d not open before ioctl 0x%x\n", mdev->port, cmd);
		return -EACCES;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (_IOC_TYPE(cmd) != MIPIDEVIOC_MAGIC) {
		mipi_err(dev, "dev%d ioc 0x%x maigc not match\n", mdev->port, cmd);
		return -ENOTTY;
	}

	switch (cmd) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case MIPIDEVIOC_INIT:
		if (arg == 0U) {
			mipi_err(dev, "cmd init, arg NULL\n");
			return -EINVAL;
		}
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
		if (mipi_copy_from_app((void *)&mipi_dev_cfg,
			(void __user *)arg, sizeof(mipi_dev_cfg_t)) != 0) {
			//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
			mipi_err(dev, "init error, config %pK from user error\n", (void __user *)arg);
			return -EINVAL;
		}
		osal_mutex_lock(&user->mutex);
		mipi_info(dev, "init cmd: %u %s\n", user->init_cnt,
			(user->init_cnt != 0U) ? "ignore" : "real");
		if (user->init_cnt == 0U)
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			ret = mdev_op(init, mdev, &mipi_dev_cfg);
		if (ret == 0)
			user->init_cnt++;
		osal_mutex_unlock(&user->mutex);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case MIPIDEVIOC_DEINIT:
		osal_mutex_lock(&user->mutex);
		if (user->init_cnt > 0U)
			user->init_cnt--;
		mipi_info(dev, "deinit cmd: %u %s\n", user->init_cnt,
			(user->init_cnt != 0U) ? "ignore" : "real");
		if (user->init_cnt == 0U)
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			mdev_op(deinit, mdev);
		osal_mutex_unlock(&user->mutex);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case MIPIDEVIOC_START:
		osal_mutex_lock(&user->mutex);
		mipi_info(dev, "start cmd: %u %s\n", user->start_cnt,
			(user->start_cnt != 0U) ? "ignore" : "real");
		if (user->start_cnt == 0U)
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			ret = mdev_op(start, mdev);
		if (ret == 0)
			user->start_cnt++;
		osal_mutex_unlock(&user->mutex);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case MIPIDEVIOC_STOP:
		osal_mutex_lock(&user->mutex);
		if (user->start_cnt > 0U)
			user->start_cnt--;
		mipi_info(dev, "stop cmd: %u %s\n", user->start_cnt,
			(user->start_cnt != 0U) ? "ignore" : "real");
		if (user->start_cnt == 0U)
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			mdev_op(stop, mdev);
		osal_mutex_unlock(&user->mutex);
		break;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	case MIPIDEVIOC_SET_BYPASS:
		osal_mutex_lock(&user->mutex);
		osal_mutex_unlock(&user->mutex);
		break;
	default:
		mipi_err(dev, "dev%d ioctl 0x%x - 0x%lx not support\n", mdev->port, cmd, arg);
		ret = -ERANGE;
		break;
	}

	return ret;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device setcb do
 *
 * @param[in] mdev: mipi dev(tx) device struct
 * @param[in] drop_cb: mipi dev(tx) device drop callback func
 * @param[in] int_cb: mipi dev(tx) device interrupt callback func
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hobot_mipi_dev_setcb_do(struct mipi_mdev_s *mdev, MIPI_DROP_CB drop_cb,
	MIPI_INT_CB int_cb, MIPI_RESET_CB reset_cb)
{
	int32_t ret = 0;
	struct os_dev *dev = &mdev->osdev;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	mipi_debug(dev, "setcb do nothing ignore\n");

	return ret;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device sys do
 *
 * @param[in] type: mipi dev(tx) sys type
 * @param[in] sub: mipi dev(tx) sys sub type
 * @param[in] mdev: mipi dev(tx) device struct
 * @param[in] name: mipi dev(tx) sys name string
 * @param[in] name: mipi dev(tx) sys buffer
 * @param[in] name: mipi dev(tx) sys buffer size
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_mipi_dev_sys_do(int32_t type, int32_t sub, struct mipi_mdev_s *mdev,
			       const char *name, char *buf, int32_t count)
{
	int32_t ret = 0;
	struct os_dev *dev = &mdev->osdev;

	mipi_info(dev, "sys %d - %d - %s ignore\n", type, sub, (name != NULL) ? name : "NULL");

	return ret;
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi dev(tx) device open
 *
 * @param[in] index: mipi dev(tx) device index
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mipi_dev_open(int32_t index)
{
	struct mipi_mdev_s *mdev = hobot_mipi_dev_mdev(index);

	if (mdev == NULL) {
		return -EEXIST;
	}

	return hobot_mipi_dev_open_do(mdev);
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi dev(tx) device close
 *
 * @param[in] index: mipi dev(tx) device index
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mipi_dev_close(int32_t index)
{
	struct mipi_mdev_s *mdev = hobot_mipi_dev_mdev(index);

	if (mdev == NULL) {
		return -EEXIST;
	}

	return hobot_mipi_dev_close_do(mdev);
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi dev(tx) device ioctl operation
 *
 * @param[in] index: mipi dev(tx) device index
 * @param[in] cmd: ioctl command
 * @param[in] arg: ioctl arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mipi_dev_ioctl(int32_t index, uint32_t cmd, unsigned long arg)
{
	struct mipi_mdev_s *mdev = hobot_mipi_dev_mdev(index);

	if (mdev == NULL) {
		return -EEXIST;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return hobot_mipi_dev_ioctl_do(mdev, cmd, arg);
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi dev(tx) device callback set
 *
 * @param[in] index: mipi dev(tx) device index
 * @param[in] drop_cb: frame drop callbcak
 * @param[in] int_cb: interrupt callback for error
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mipi_dev_setcb(int32_t index, MIPI_DROP_CB drop_cb,
	MIPI_INT_CB int_cb, MIPI_RESET_CB reset_cb)
{
	struct mipi_mdev_s *mdev = hobot_mipi_dev_mdev(index);

	if (mdev == NULL) {
		return -EEXIST;
	}

	return hobot_mipi_dev_setcb_do(mdev, drop_cb, int_cb, reset_cb);
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi dev(tx) device sys operation
 *
 * @param[in] index: mipi dev(tx) device index
 * @param[in] type: sys operation type
 * @param[in] sub: sys operation sub type show or stroe
 * @param[in] name: sys node name
 * @param[in] buf: info to show or store
 * @param[in] count: buf size

 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mipi_dev_sys(int32_t index, int32_t type, int32_t sub, const char *name, char *buf, int32_t count)
{
	struct mipi_mdev_s *mdev = hobot_mipi_dev_mdev(index);

	if (mdev == NULL) {
		return -EEXIST;
	}

	return hobot_mipi_dev_sys_do(type, sub, mdev, name, buf, count);
}

/**
 * @brief mipi dev driver ops
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct mipi_sub_ops_s mipi_dev_ops = {
	.open = mipi_dev_open,
	.close = mipi_dev_close,
	.ioctl = mipi_dev_ioctl,
	.setcb = mipi_dev_setcb,
	.sys = mipi_dev_sys,
	.osdev = NULL,
};

 /**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi dev(tx) driver setup to probe devices
 *
 * @param[in] tx_ops: tx ops struct to store for csi driver
 *
 * @return >=0:Success and return dev device valid mask, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8_7_04
int32_t hobot_mipi_dev_setup(const struct mipi_sub_ops_s **tx_ops)
{
	int32_t ret = 0;
	uint16_t retval = 0;
	uint16_t i;

	if (tx_ops != NULL) {
		ret = hobot_mipi_dev_setup_init();
		if (ret == 0) {
			for (i = 0; i < (uint16_t)MIPI_DEV_MAX_NUM; i++) {
				retval |= ((uint16_t)0x1 << i);
			}
			*tx_ops = &mipi_dev_ops;
			ret = (int32_t)retval;
		}
	} else {
		hobot_mipi_dev_setup_exit();
	}

	return ret;
}

