//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "txser_adapter_diag.h"
#include "camera_log.h"
#include "camera_env.h"
#include "cam_runtime.h"

int32_t txs_adapter_diag_create(void)
{
	int32_t ret = 0;
	camera_global_config_t *cfg = camera_g_cfg();

	if (cfg->diag_disable == 0U)
		cfg->diag_disable = camera_env_get_ulong(CAMENV_DIAG_DISABLE, 0U);
	if ((cfg->diag_disable & CAMERA_DIAG_DISABLE) == 0U)
		cam_diag_create();
	else
		cam_dbg("camera diag disabled\n");

	return ret;
}

int32_t txs_adapter_diag_init(void)
{
	int32_t ret = 0;
	camera_global_config_t *cfg = camera_g_cfg();

	if ((cfg->diag_disable & CAMERA_DIAG_DISABLE) == 0U) {
		ret = cam_diag_init();
		if (ret < 0) {
			cam_err("cam_diag_init error %d\n", ret);
			return ret;
		}
	}

	return ret;
}

int32_t txs_adapter_diag_deinit(void)
{
	int32_t ret = 0;
	camera_global_config_t *cfg = camera_g_cfg();

	if ((cfg->diag_disable & CAMERA_DIAG_DISABLE) == 0U)
		cam_diag_deinit();

	return ret;
}

int32_t txs_adapter_diag_destroy(void)
{
	int32_t ret = 0;
	camera_global_config_t *cfg = camera_g_cfg();

	if ((cfg->diag_disable & CAMERA_DIAG_DISABLE) == 0U)
		cam_diag_destroy();

	return ret;
}
