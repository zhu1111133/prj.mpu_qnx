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
 * @file hobot_mipi_dev_ops.c
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */

#define osdev_name	"TX"
/* mipi-csi-tx in ide */
#include "hb_mipi_csi_device_ops.h"

#include "hobot_mipi_csi.h"
#include "hobot_mipi_dev_ops.h"

/**
 * @struct mipi_ddev_s
 * mipi csi device operation struct
 * @NO{S10E03C01}
 */
struct mipi_ddev_s {
	struct mipi_mdev_s          mdev;
	struct device	            tx_dev;
	struct mipi_csi_dev_priv_s *priv;
};

/**
 * @var g_ddev
 * covert the global struct of csi tx device
 */
static struct mipi_ddev_s g_ddev[MIPI_DEV_MAX_NUM];

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device init all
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
static int32_t hobot_mipi_dev_init(void)
{
	struct mipi_ddev_s *ddev;
	struct mipi_mdev_s *mdev;
	uint32_t i;

	memset (&g_ddev, 0, sizeof(g_ddev));

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < ARRAY_SIZE(g_ddev); i++) {
		ddev = &g_ddev[i];
		mdev = &ddev->mdev;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		mdev->port = i;
		mdev->osdev.devno = i;
		osal_mutex_init(&mdev->user.open_mutex);
	}

	return 0;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device exit all
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void hobot_mipi_dev_exit(void)
{
	struct mipi_ddev_s *ddev;
	uint32_t i;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < ARRAY_SIZE(g_ddev); i++) {
		ddev = &g_ddev[i];
		if (ddev->priv != NULL)  {
			(void)mipi_csi_dev_unregister(ddev->priv);
			ddev->priv = NULL;
		}
	}
	return;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device sturct get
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
static int32_t hobot_mipi_dev_mdev_get(int32_t port, struct mipi_mdev_s **pmdev)
{
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (((uint32_t)port >= ARRAY_SIZE(g_ddev)) || (pmdev == NULL))
		return -EINVAL;
	*pmdev = &g_ddev[(uint32_t)port].mdev;

	return 0;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device operation init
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t hobot_mipi_dev_ops_init(struct mipi_mdev_s *mdev, struct mipi_dev_cfg_s *cfg)
{
	struct mipi_ddev_s *ddev;
	struct os_dev *dev;
	struct mipi_csi_dev_priv_s *priv;
	struct mipi_csi_dev_cfg_t *tx_cfg;
	int32_t ret = 0, i;

	if ((mdev == NULL) || (cfg == NULL))
		return -EINVAL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ddev = container_of(mdev, struct mipi_ddev_s, mdev);
	dev = &mdev->osdev;
	priv = ddev->priv;
	if ((priv == NULL) || (priv->ops.init == NULL)) {
		mipi_err(dev, "priv %pK ops init NULL invalid\n", priv);
		return -ENODEV;
	}
	tx_cfg = &priv->cfg;

	/* config set */
	tx_cfg->enable = 1U;
	tx_cfg->lanes = cfg->lane;
	tx_cfg->fps = cfg->fps;
	tx_cfg->datatype = cfg->datatype;
	tx_cfg->bpp = mipi_datatype2bpp(cfg->datatype);
	// tx_cfg->mclk = cfg->mclk;
	tx_cfg->mipiclk = cfg->mipiclk;
	tx_cfg->width = cfg->width;
	tx_cfg->height = cfg->height;
	tx_cfg->linelenth = cfg->linelenth;
	tx_cfg->framelenth = cfg->framelenth;
	tx_cfg->settle = cfg->settle;
	tx_cfg->ipi_lines = cfg->ipi_lines;
	tx_cfg->channel_num = cfg->channel_num;
	for (i = 0; i < MIPIDEV_CHANNEL_NUM; i++)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		tx_cfg->channel_sel[i] = cfg->channel_sel[i];
	if (cfg->vpg == 0U) {
		tx_cfg->vpg = 0U;
		tx_cfg->vpg_mode = 0U;
		tx_cfg->vpg_hsyncpkt_en = 0U;
	} else {
		tx_cfg->vpg = 1U;
		tx_cfg->vpg_mode = ((cfg->vpg & 0x2U) != 0U) ? 1U : 0U;
		tx_cfg->vpg_hsyncpkt_en = ((cfg->vpg & 0x100U) != 0U) ? 1U : 0U;
		tx_cfg->channel_sel[0] = (uint8_t)((cfg->vpg >> 3U) & 0x1FU);
	}
	tx_cfg->lpclk_mode = 1U;

	mipi_info(dev, "init begin\n");
	mipi_info(dev, "dphy %dMbps/%dlane: bpp %d settle %d\n",
		tx_cfg->mipiclk, tx_cfg->lanes,
		tx_cfg->bpp, tx_cfg->settle);
	if ((tx_cfg->ipi_lines > 0U) || (tx_cfg->vpg > 0U) || (cfg->idi_enable == 0U)) {
		mipi_info(dev, "%d lane %dx%d %dfps datatype 0x%02x\n",
			tx_cfg->lanes, tx_cfg->width, tx_cfg->height,
			tx_cfg->fps, tx_cfg->datatype);
		mipi_info(dev, "linelenth: %d, framelenth: %d, ipi_lines: %d\n",
			tx_cfg->linelenth, tx_cfg->framelenth,
			tx_cfg->ipi_lines);
		mipi_info(dev, "%d ipi vc %d,%d,%d,%d%s\n",
			tx_cfg->channel_num, tx_cfg->channel_sel[0],
			tx_cfg->channel_sel[1], tx_cfg->channel_sel[2],
			tx_cfg->channel_sel[3], (tx_cfg->vpg != 0U) ? " vpg" :"");
	}
	if (cfg->idi_enable != 0U){
		mipi_info(dev, "idi bypass rx%d vc_mask 0x%x\n",
			cfg->rx_select, cfg->vc_mask);
		if (cfg->frameid_enable != 0U) {
			for (i = 0; i < 4; i++) {
				tx_cfg->frmid_val[i] = cfg->frameid_vc[i];
			}
			mipi_info(dev, "frame id enable %d,%d,%d,%d\n",
				cfg->frameid_vc[0], cfg->frameid_vc[1],
				cfg->frameid_vc[2], cfg->frameid_vc[3]);
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		tx_cfg->idi_enable = cfg->idi_enable;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		tx_cfg->rx_select = cfg->rx_select;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		tx_cfg->vc_mask = cfg->vc_mask;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		tx_cfg->frmid_enable = cfg->frameid_enable;
	}
	ret = priv->ops.init(mdev->port, priv->regs, NULL, tx_cfg);
	if (ret < 0) {
		mipi_err(dev, "csi tx init failed %d\n", ret);
	}
	mipi_info(dev, "init end\n");

	return ret;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device operation start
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
static int32_t hobot_mipi_dev_ops_start(struct mipi_mdev_s *mdev)
{
	struct mipi_ddev_s *ddev;
	struct os_dev *dev;
	struct mipi_csi_dev_priv_s *priv;
	int32_t ret = 0;

	if (mdev == NULL)
		return -EINVAL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ddev = container_of(mdev, struct mipi_ddev_s, mdev);
	dev = &mdev->osdev;
	priv = ddev->priv;
	if ((priv == NULL) || (priv->ops.start == NULL)) {
		mipi_err(dev, "priv %pK ops start NULL invalid\n", priv);
		return -ENODEV;
	}

	ret = priv->ops.start(mdev->port, priv->regs, &priv->cfg);
	if (ret < 0) {
		mipi_err(dev, "csi tx start failed %d\n", ret);
	}

	return ret;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device operation stop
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
static int32_t hobot_mipi_dev_ops_stop(struct mipi_mdev_s *mdev)
{
	struct mipi_ddev_s *ddev;
	struct os_dev *dev;
	struct mipi_csi_dev_priv_s *priv;
	int32_t ret = 0;

	if (mdev == NULL)
		return -EINVAL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ddev = container_of(mdev, struct mipi_ddev_s, mdev);
	dev = &mdev->osdev;
	priv = ddev->priv;
	if ((priv == NULL) || (priv->ops.stop == NULL)) {
		mipi_err(dev, "priv %pK ops stop NULL invalid\n", priv);
		return -ENODEV;
	}

	ret = priv->ops.stop(mdev->port, priv->regs);
	if (ret < 0) {
		mipi_err(dev, "csi tx stop failed %d\n", ret);
	}

	return ret;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device operation deinit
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
static int32_t hobot_mipi_dev_ops_deinit(struct mipi_mdev_s *mdev)
{
	struct mipi_ddev_s *ddev;
	struct os_dev *dev;
	struct mipi_csi_dev_priv_s *priv;
	int32_t ret = 0;

	if (mdev == NULL)
		return -EINVAL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ddev = container_of(mdev, struct mipi_ddev_s, mdev);
	dev = &mdev->osdev;
	priv = ddev->priv;
	if ((priv == NULL) || (priv->ops.deinit == NULL)) {
		mipi_err(dev, "priv %pK ops deinit NULL invalid\n", priv);
		return -ENODEV;
	}

	ret = priv->ops.deinit(mdev->port, priv->regs);
	if (ret < 0) {
		mipi_err(dev, "csi tx deinit failed %d\n", ret);
	}

	return ret;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device open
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
static int32_t hobot_mipi_dev_ops_open(struct mipi_mdev_s *mdev)
{
	struct mipi_ddev_s *ddev;
	struct os_dev *dev;
	int32_t ret = 0;

	if (mdev == NULL)
		return -EINVAL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ddev = container_of(mdev, struct mipi_ddev_s, mdev);
	dev = &mdev->osdev;
	ddev->priv = mipi_csi_dev_register(mdev->port, &ddev->tx_dev);
	if (IS_ERR_OR_NULL(ddev->priv)) {
		ddev->priv = NULL;
		mipi_err(dev, "csi dev register failed\n");
			ret = -EBUSY;
	}

	return ret;
}

/**
 * @NO{S10E03C01}
 * @ASIL{B}
 * @brief mipi dev(tx) device close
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
static int32_t hobot_mipi_dev_ops_close(struct mipi_mdev_s *mdev)
{
	struct mipi_ddev_s *ddev;
	struct mipi_dev_user_s *userptr;
	struct os_dev *dev;
	int32_t ret = 0;

	if (mdev == NULL)
		return -EINVAL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ddev = container_of(mdev, struct mipi_ddev_s, mdev);
	dev = &mdev->osdev;
	userptr = &mdev->user;

	(void)mipi_csi_dev_unregister(ddev->priv);
	ddev->priv = NULL;

	return ret;
}

/**
 * mipi dev(tx) driverr ops for csi
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct mdev_csi_ops_s mipi_dev_csi_ops = {
	.mdev_get = hobot_mipi_dev_mdev_get,
	.init = hobot_mipi_dev_ops_init,
	.start = hobot_mipi_dev_ops_start,
	.stop = hobot_mipi_dev_ops_stop,
	.deinit = hobot_mipi_dev_ops_deinit,
	.open = hobot_mipi_dev_ops_open,
	.close = hobot_mipi_dev_ops_close,
	.end_magic = MDEV_CSI_OPS_END_MAGIC,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
DECLARE_VIO_CALLBACK_OPS(mipi_dev_csi_cops, MDEV_CSI_OPS_END_MAGIC, &mipi_dev_csi_ops);

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi dev(tx) driver init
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t __init hobot_mipi_dev_module_init(void)
{
	int32_t ret;

	ret = hobot_mipi_dev_init();
	if (ret < 0) {
		mipi_info(NULL, "init dev failed %d\n", ret);
		return ret;
	}

	ret = vio_register_callback_ops(&cb_mipi_dev_csi_cops, MDEV_COP_MODULE, MDEV_COPT_CSI);
	if (ret < 0) {
		mipi_err(NULL, "mipidev csi cops register failed %d\n", ret);
		return ret;
	}

	mipi_info(NULL, "init %d dev done\n", MIPI_DEV_MAX_NUM);
	return ret;
}

/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi dev(tx) driver exit
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @senign
 */
 //coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void __exit hobot_mipi_dev_module_exit(void)
{
	vio_unregister_callback_ops(MDEV_COP_MODULE, MDEV_COPT_CSI);

	hobot_mipi_dev_exit();

	mipi_info(NULL, "exit %d dev done\n", MIPI_DEV_MAX_NUM);

	return;
}
#ifdef __linux__
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
late_initcall_sync(hobot_mipi_dev_module_init); /* PRQA S 0605 */ /* late_initcall_sync macro */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
module_exit(hobot_mipi_dev_module_exit); /* PRQA S 0605 */ /* module_exit macro */
MODULE_LICENSE("GPL"); /* PRQA S ALL */ /* linux macro */
MODULE_AUTHOR("Lan Mingang <mingang.lan@horizon.ai>"); /* PRQA S ALL */ /* linux macro */
MODULE_DESCRIPTION("HOBOT MIPI DEV Driver"); /* PRQA S ALL */ /* linux macro */
#endif
