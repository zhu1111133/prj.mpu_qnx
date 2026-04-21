/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * Probe display subsystem components
 * @file hb_ide_drv.c
 *
 * @NO{S12E01C02}
 * @ASIL{B}
 *
 */
#include <linux/of_graph.h>
#include <linux/component.h>
#include <linux/version.h>

#include <drm/drm_of.h>
#include <drm/drm_crtc.h>
#include <drm/drm_crtc_helper.h>
#include <drm/drm_probe_helper.h>
#include <drm/drm_fb_helper.h>
#include <drm/drm_print.h>

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 5, 0)
#include <drm/drm_drv.h>
#include <drm/drm_file.h>
#include <drm/drm_prime.h>
#include <drm/drm_vblank.h>
#include <drm/drm_ioctl.h>
#include <drm/drm_fourcc.h>
#include <drm/drm_debugfs.h>
#endif

#include "hb_ide_drv.h"
#include "hb_idu_fb.h"
#include "hb_idu_gem.h"
#include "hb_idu_plane.h"
#include "hb_idu_crtc.h"
#include "idu/hb_idu_drv.h"
#include "mipi-csi-tx/hb_mipi_csi_tx_drv.h"
#include "mipi-csi-tx/hb_mipi_csi_device_ops.h"
#include "mipi-tx-dphy/hb_mipi_tx_dphy_drv.h"
#include "hobot-panel/hb_mipi_csi_host_panel.h"
#ifdef CONFIG_HOBOT_DRM_MIPI_DSI
#include "mipi-dsi/hb_mipi_dsi_host_drv.h"
#include "mipi-dsi/hb_mipi_dsi_host_ops.h"
#endif
#include "hb_ide_wrapper_drv.h"

#define DRV_NAME "hobot-drm"
#define DRV_DESC "Horizon Journey SoC Chipset6 DRM driver"
#define DRV_DATE "20230512"
#define DRV_VERSTION "1.0.0"
#define DRV_MAJOR 1
#define DRV_MINOR 0
#define DRV_PATCHLEVEL 0
#define DEBUG

#ifdef CONFIG_DEBUG_FS
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t hb_debugfs_planes_show(struct seq_file *s, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct drm_info_node *info_node = (struct drm_info_node *)s->private;
	struct drm_device *dev = info_node->minor->dev;
	struct drm_plane *plane;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	list_for_each_entry(plane, &dev->mode_config.plane_list, head) {
		struct drm_plane_state *state = plane->state;
		struct hb_plane_state *plane_state = to_hb_plane_state(state);

		seq_printf(s, "plane[%u]: %s\n", plane->base.id, plane->name);
		seq_printf(s, "\tcrtc = %s\n",
			   state->crtc != NULL ? state->crtc->name : "(null)");
		seq_printf(s, "\tcrtc id = %u\n",
			   state->crtc != NULL ? state->crtc->base.id : 0U);
		seq_printf(s, "\tcrtc-pos = " DRM_RECT_FMT "\n",
			   DRM_RECT_ARG(&plane_state->status.dest));
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		seq_printf(s, "\tsrc-pos = " DRM_RECT_FP_FMT "\n",
			   DRM_RECT_FP_ARG(&plane_state->status.src));
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,10,59)
		seq_printf(s, "\tformat = %s\n",
			   state->fb ? plane_state->status.format_name.str :
				       "(null)");
#endif
		seq_printf(s, "\trotation = 0x%x\n", state->rotation);
		seq_printf(s, "\ttiling = %u\n", plane_state->status.tile_mode);

		seq_puts(s, "\n");
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static struct drm_info_list hb_debugfs_list[] = {
	{ "planes", hb_debugfs_planes_show, 0, NULL },
};

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 8, 0)
static void hb_debugfs_init(struct drm_minor *minor)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	drm_debugfs_create_files(hb_debugfs_list, ARRAY_SIZE(hb_debugfs_list),
				 minor->debugfs_root, minor);
}
#else
static int32_t hb_debugfs_init(struct drm_minor *minor)
{
	struct drm_device *dev = minor->dev;
	int32_t ret;

	ret = drm_debugfs_create_files(hb_debugfs_list,
					ARRAY_SIZE(hb_debugfs_list),
					minor->debugfs_root, minor);
	if (ret)
		dev_err(dev->dev, "could not install hb_debugfs_list.\n");

	return ret;
}
#endif
#endif

/* Just for WARNING: CPU: 4 PID: 1309 at drivers/gpu/drm/drm_mode_object.c:45 */
static int32_t hb_drm_driver_load(struct drm_device *drm_dev, unsigned long chipset)
{
	return 0;
}

static void hb_drm_driver_unload(struct drm_device *drm_dev)
{
	return;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t ide_drm_open(struct drm_device * drm_dev, struct drm_file *file_priv)
{
	int32_t ret = 0;
	uint32_t i , j;
	struct hb_drm_private *priv;
	struct hb_dc *dc;
	struct hobot_mipi_csi_tx_s *csi_tx;
	struct hobot_mipi_dsi_host_s *dsi_host;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	priv = drm_dev->dev_private;

	if (1 == atomic_read(&drm_dev->open_count)) {
		for (i = 0; i < (uint32_t)DISPLAY_NUM; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			dc = (struct hb_dc *)dev_get_drvdata(priv->idu_dev[i]);
			if (NULL == dc->hw) {
				dc->hw = dc_hw_register(dc->port, dc->dev);
				if (IS_ERR_OR_NULL(dc->hw)) {
					dc->hw = NULL;
					DRM_ERROR("Failed to register DC-%d, Busy\n", i);
					ret = -EBUSY;
					break;
				}
				enable_irq(dc->irq);
			}

			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			csi_tx = (struct hobot_mipi_csi_tx_s*)dev_get_drvdata(priv->csi_tx_dev[i]);
			if (NULL == csi_tx->priv_data) {
				csi_tx->priv_data = mipi_csi_dev_register(csi_tx->port, csi_tx->dev);
				if (IS_ERR_OR_NULL(csi_tx->priv_data)) {
					csi_tx->priv_data = NULL;
					DRM_ERROR("Failed to register csi_tx-%d, Busy\n", i);
					ret = -EBUSY;
					disable_irq(dc->irq);
					dc_hw_unregister(dc->hw);
					break;
				}
			}
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			dsi_host = (struct hobot_mipi_dsi_host_s*)dev_get_drvdata(priv->dsi_host_dev[i]);
			if (NULL == dsi_host->dsi_priv) {
				dsi_host->dsi_priv = hb_mipi_dsi_host_register((int32_t)dsi_host->port, dsi_host->dev);
				if (IS_ERR_OR_NULL(dsi_host->dsi_priv)) {
					dsi_host->dsi_priv = NULL;
					DRM_ERROR("Failed to register dsi_host-%d, Busy\n", i);
					ret = -EBUSY;
					mipi_csi_dev_unregister(csi_tx->priv_data);
					disable_irq(dc->irq);
					dc_hw_unregister(dc->hw);
					break;
				}
			}
		}

		if ((uint32_t)DISPLAY_NUM == i) {
			drm_mode_config_reset(drm_dev);
		} else {
			for (j = 0; j < i; j++) {
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				dc = (struct hb_dc *)dev_get_drvdata(priv->idu_dev[j]);
				dc_hw_unregister(dc->hw);
				dc->hw = NULL;

				disable_irq(dc->irq);
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
				csi_tx = (struct hobot_mipi_csi_tx_s*)dev_get_drvdata(priv->csi_tx_dev[j]);
				mipi_csi_dev_unregister(csi_tx->priv_data);
				csi_tx->priv_data = NULL;
				//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
				dsi_host = (struct hobot_mipi_dsi_host_s*)dev_get_drvdata(priv->dsi_host_dev[j]);
				hb_mipi_dsi_host_unregister(dsi_host->dsi_priv);
				dsi_host->dsi_priv = NULL;
			}
		}
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static void ide_drm_release(struct drm_device * drm_dev, struct drm_file *file_priv)
{
	int32_t ret;
	uint32_t i;
	struct hb_drm_private *priv;
	struct hb_dc *dc;
	struct hobot_mipi_csi_tx_s *csi_tx;
	struct hobot_mipi_dsi_host_s *dsi_host;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	priv = drm_dev->dev_private;

	if (1 == atomic_read(&drm_dev->open_count)) {
		for (i = 0; i < (uint32_t)DISPLAY_NUM; i++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			dc = (struct hb_dc *)dev_get_drvdata(priv->idu_dev[i]);
			disable_irq(dc->irq);

			if (dc->hw->display.enable) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				dc->hw->display.enable = 0;
				dc->hw->func->enable(dc->hw);
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				osal_usleep(1000 * (dc->frame_time_ms * 2));
			}

			ret = dc_hw_soft_reset_rd(dc->hw);
			if (0 != ret) {
				DRM_ERROR("Failed to soft reset rd channel[%d]\n", ret);
			}

			ret = dc_hw_unregister(dc->hw);
			dc->hw = NULL;
			if (0 != ret) {
				DRM_ERROR("Failed to release dc-%d[%d]\n", i, ret);
			}
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			csi_tx = (struct hobot_mipi_csi_tx_s*)dev_get_drvdata(priv->csi_tx_dev[i]);

			if (csi_tx->priv_data->cfg.enable) {
				ret = csi_tx->priv_data->ops.stop(csi_tx->priv_data->port,
							csi_tx->priv_data->regs);
				if (0 != ret) {
					DRM_ERROR("MIPI CSI TX stop failed[%d].\n",ret);
				}
				csi_tx->priv_data->cfg.enable = 0;
			}

			ret = mipi_csi_dev_unregister(csi_tx->priv_data);
			csi_tx->priv_data = NULL;
			if (0 != ret) {
				DRM_ERROR("Failed to release csi_tx-%d[%d]\n", i, ret);
			}
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			dsi_host = (struct hobot_mipi_dsi_host_s*)dev_get_drvdata(priv->dsi_host_dev[i]);

			if (dsi_host->dsi_priv->cfg.enable) {
				ret = dsi_host->dsi_priv->ops.stop(dsi_host->dsi_priv->port, dsi_host->dsi_priv->regs);
				if (0 != ret) {
					DRM_ERROR("MIPI DSI HOST stop failed[%d].\n",ret);
				}
				dsi_host->dsi_priv->cfg.enable = 0;
			}

			ret = hb_mipi_dsi_host_unregister(dsi_host->dsi_priv);
			dsi_host->dsi_priv = NULL;
			if (0 != ret) {
				DRM_ERROR("Failed to release dsi_host-%d[%d]\n", i, ret);
			}

			ret = hb_ide_wrppaer_reset_dpi(i);
			if (0 !=  ret) {
				DRM_ERROR("Failed to reset idu%d dpi (ret = %d).\n", i, ret);
			}
		}
	}

	return;
}

static const struct file_operations fops = {
	.owner = THIS_MODULE,
	.open = drm_open,
	.release = drm_release,
	.unlocked_ioctl = drm_ioctl,
	.compat_ioctl = drm_compat_ioctl,
	.poll = drm_poll,
	.read = drm_read,
	.mmap = hb_gem_mmap,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static struct drm_driver hb_drm_driver = {
	.driver_features = DRIVER_MODESET | DRIVER_ATOMIC | DRIVER_GEM | DRIVER_RENDER,
	.open = ide_drm_open,
	.postclose = ide_drm_release,
	.lastclose = drm_fb_helper_lastclose,
	.load = hb_drm_driver_load,
	.unload = hb_drm_driver_unload,
	.prime_handle_to_fd = drm_gem_prime_handle_to_fd,
	.prime_fd_to_handle = drm_gem_prime_fd_to_handle,
	.gem_prime_import = hb_gem_prime_import,
	.gem_prime_import_sg_table = hb_gem_prime_import_sg_table,
	.gem_prime_mmap = hb_gem_prime_mmap,
	.dumb_create = hb_gem_dumb_create,
#ifdef CONFIG_DEBUG_FS
	.debugfs_init = hb_debugfs_init,
#endif
	.fops = &fops,
	.name = DRV_NAME,
	.desc = DRV_DESC,
	.date = DRV_DATE,
	.major = DRV_MAJOR,
	.minor = DRV_MINOR,
	.patchlevel = DRV_PATCHLEVEL,
};

int32_t hb_drm_update_alignment(struct drm_device *drm_dev,
			uint32_t pitch_align, uint32_t addr_align)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_drm_private *priv = drm_dev->dev_private;

	if (pitch_align > priv->pitch_alignment)
		priv->pitch_alignment = pitch_align;

	if (addr_align > priv->addr_alignment)
		priv->addr_alignment = addr_align;

	return 0;
}

static int32_t hb_drm_bind(struct device *dev)
{
	struct drm_device *drm_dev;
	struct hb_drm_private *priv;
	int32_t ret;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	static uint64_t dma_mask = DMA_BIT_MASK(40);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "Begin bind drm.\n");
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	drm_dev = drm_dev_alloc(&hb_drm_driver, dev);
	if (IS_ERR_OR_NULL(drm_dev)) {
		DRM_DEV_ERROR(dev, "Fail to allocate new DRM device.\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return PTR_ERR(drm_dev);
	}
	dev_set_drvdata(dev, drm_dev);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	priv = devm_kzalloc(drm_dev->dev, sizeof(struct hb_drm_private), GFP_KERNEL);
	if (NULL == priv) {
		DRM_DEV_ERROR(dev, "Fail to malloc struct hb_drm_private.\n");
		ret = -ENOMEM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_put_dev;
	}

	priv->pitch_alignment = 128;
	priv->addr_alignment = 32;
	priv->dma_dev = drm_dev->dev;
	priv->dma_dev->coherent_dma_mask = dma_mask;
	drm_dev->dev_private = priv;

	drm_mode_config_init(drm_dev);

	/* Now try and bind all our sub-components */
	ret = component_bind_all(dev, drm_dev);
	if (ret) {
		DRM_DEV_ERROR(dev, "Fail to bind all components of an aggregate driver, ret %d.\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_mode;
	}

	hb_mode_config_init(drm_dev);

	ret = drm_vblank_init(drm_dev, drm_dev->num_crtcs);
	if (ret) {
		DRM_DEV_ERROR(dev, "Fail to initialize vblank support, ret %d.\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_bind;
	}

	drm_mode_config_reset(drm_dev);
#if IS_ENABLED(CONFIG_DRM_LEGACY)
	drm_dev->irq_enabled = true;
#endif
	drm_kms_helper_poll_init(drm_dev);

	ret = drm_dev_register(drm_dev, 0);
	if (ret) {
		DRM_DEV_ERROR(dev, "Fail to register DRM device, ret %d.\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_helper;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "Complete drm register.\n");

	return 0;

err_helper:
	drm_kms_helper_poll_fini(drm_dev);
err_bind:
	component_unbind_all(drm_dev->dev, drm_dev);
err_mode:
	drm_mode_config_cleanup(drm_dev);
err_put_dev:
	drm_dev->dev_private = NULL;
	dev_set_drvdata(dev, NULL);
	drm_dev_put(drm_dev);
	return ret;
}

static void hb_drm_unbind(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct drm_device *drm_dev = dev_get_drvdata(dev);

	drm_dev_unregister(drm_dev);

	drm_kms_helper_poll_fini(drm_dev);

	component_unbind_all(drm_dev->dev, drm_dev);

	drm_mode_config_cleanup(drm_dev);

	drm_dev->dev_private = NULL;
	dev_set_drvdata(dev, NULL);
	drm_dev_put(drm_dev);
}

static const struct component_master_ops hb_drm_ops = {
	.bind = hb_drm_bind,
	.unbind = hb_drm_unbind,
};

static struct platform_driver *drm_sub_drivers[] = {
	/* panel */
	&csi_host_simple_panel_driver,

	/* put display control driver at start */
	&dc_platform_driver,

	/* connector */

	/* bridge */

	/* dphy */
	&hobot_mipi_tx_dphy_driver,
	/* encoder1 */
	&hobot_mipi_csi_tx_driver,
#ifdef CONFIG_HOBOT_DRM_MIPI_DSI
	/* encoder2 */
	&hobot_mipi_dsi_host_driver,
#endif
};

#define NUM_DRM_DRIVERS \
	(sizeof(drm_sub_drivers) / sizeof(struct platform_driver *))

static int32_t compare_dev(struct device *dev, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return dev == (struct device *)data ? 1 : 0;
}

static struct component_match *hb_drm_match_add(struct device *dev)
{
	struct component_match *match = NULL;
	uint32_t i;

	for (i = 0; i < NUM_DRM_DRIVERS; ++i) {
		struct platform_driver *drv = drm_sub_drivers[i];
		struct device *p = NULL, *d = NULL;
		d = platform_find_device_by_driver(p, &drv->driver);
		while (d != NULL) {
			put_device(p);

			component_match_add(dev, &match, compare_dev, d);
			p = d;
			d = platform_find_device_by_driver(p, &drv->driver);
		}
		put_device(p);
	}

	return match;
}

static int32_t hb_drm_platform_of_probe(struct device *dev)
{
	struct device_node *np = dev->of_node;
	struct device_node *port;
	int32_t i;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	bool found = false;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	DRM_DEV_DEBUG_KMS(dev, "Begin display subsys probe.\n");
	if (NULL == np) {
		DRM_DEV_ERROR(dev, "Device node is NULL.\n");
		return -ENODEV;
	}

	for (i = 0; ;i++) {
		port = of_parse_phandle(np, "ports", i);
		if (NULL == port)
			break;

		if (!of_device_is_available(port->parent)) {
			of_node_put(port);
			continue;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		found = true;

		of_node_put(port);
	}

	if (i == 0) {
		DRM_DEV_ERROR(dev, "Missing 'ports' property\n");
		return -ENODEV;
	}

	if (!found) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		DRM_DEV_DEBUG_KMS(dev, "No available DC found.\n");
		return -ENODEV;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	DRM_DEV_DEBUG_KMS(dev, "Match %d ports.\n", i);

	return 0;
}

static int32_t hb_drm_platform_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct component_match *match;
	int32_t ret;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_INFO("start ide probe.\n");
	ret = hb_drm_platform_of_probe(dev);
	if (ret) {
		DRM_DEV_ERROR(dev, "Fail to probe drm ports.\n");
		return ret;
	}

	match = hb_drm_match_add(dev);
	if (IS_ERR_OR_NULL(match)) {
		DRM_DEV_ERROR(dev, "No match driver.\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return PTR_ERR(match);
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	DRM_DEV_DEBUG_DRIVER(dev, "Device %lu match %ld driver.\n", NUM_DRM_DRIVERS, match->num);

	ret = component_master_add_with_match(dev, &hb_drm_ops, match);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "Bring up component failed, ret %d.\n",ret);
		return ret;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(dev, "Bring up component successfully.\n");

	return ret;
}

static int32_t hb_drm_platform_remove(struct platform_device *pdev)
{
	component_master_del(&pdev->dev, &hb_drm_ops);

	return 0;
}

#ifdef CONFIG_PM_SLEEP
static int32_t hb_drm_suspend(struct device *dev)
{
	int32_t ret = 0;
	int32_t i;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct drm_device *drm = dev_get_drvdata(dev);

	DRM_DEV_INFO(dev, "hb drm suspend Entry.\n");
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < DISPLAY_NUM; i++) {
		(void)dc_hw_fusa_suspend(i);
	}

	if (osal_atomic_read(&drm->open_count) > 0) {
		DRM_ERROR("DRM device open cnt %d, can't suspend\n", osal_atomic_read(&drm->open_count));
		return -EBUSY;
	}

	DRM_DEV_INFO(dev, "hb drm suspend Leave.\n");
	return ret;
}

static int32_t hb_drm_resume(struct device *dev)
{
	int32_t ret = 0;
	int32_t i;
	DRM_DEV_INFO(dev, "hobot drm resume Entry\n");
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (i = 0; i < DISPLAY_NUM; i++) {
		(void)dc_hw_fusa_resume(i);
	}
	DRM_DEV_INFO(dev, "hobot drm resume Leave\n");
	return ret;
}
static SIMPLE_DEV_PM_OPS(hb_drm_pm_ops, hb_drm_suspend, hb_drm_resume);
#endif

static const struct of_device_id hb_drm_dt_ids[] = {
	{
		.compatible = "hobot,hobot-drm-core",
	},
	{ /* sentinel */ },
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, hb_drm_dt_ids);

static struct platform_driver hb_drm_platform_driver = {
	.probe = hb_drm_platform_probe,
	.remove = hb_drm_platform_remove,

	.driver = {
		.name = DRV_NAME,
		.of_match_table = hb_drm_dt_ids,
		.pm = &hb_drm_pm_ops,
	},
};

static int32_t __init hb_drm_init(void)
{
	int32_t ret = 0;
	struct device *dev = NULL; // just for use DRM_DEV_ERROR
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = platform_register_drivers(drm_sub_drivers, NUM_DRM_DRIVERS);

	if (ret) {
		DRM_DEV_ERROR(dev, "Fail to register subdrivers, ret %d.", ret);
		return ret;
	}

	ret = platform_driver_register(&hb_drm_platform_driver);
	if (ret) {
		DRM_DEV_ERROR(dev, "Fail to register DRM driver, ret %d.", ret);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		platform_unregister_drivers(drm_sub_drivers, NUM_DRM_DRIVERS);
	}

	return ret;
}

static void __exit hb_drm_fini(void)
{
	platform_driver_unregister(&hb_drm_platform_driver);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	platform_unregister_drivers(drm_sub_drivers, NUM_DRM_DRIVERS);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
module_init(hb_drm_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
module_exit(hb_drm_fini);

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6,0,0)
MODULE_IMPORT_NS(DMA_BUF);
#endif
MODULE_VERSION(DRV_VERSTION);
MODULE_DESCRIPTION(DRV_DESC);
MODULE_LICENSE("GPL v2");
