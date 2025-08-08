/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/***************************************************************************
 *	> File Name: hb_apbtimer_qnx.c
 *	> Author: bian.wu
 *	> Mail: bian.wu@horizon.cc
 *	> Created Time: 2024-10-04
 *	> Func: HOBOT pps driver
 **************************************************************************/
/**
 * @file hb-pps-linux.c
 *
 * @NO{S17E04C02}
 * @ASIL{B}
 */

#include "hobot-pps.h"

extern int32_t hobot_pps_probe(struct platform_device *pdev);
extern int32_t hobot_pps_remove(struct platform_device *pdev);

static const struct of_device_id hobot_pps_dt_ids[] = {
	{ .compatible = "hobot-pps", },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, hobot_pps_dt_ids);/*PRQA S 0605*/

static struct platform_driver hobot_pps_driver = {
	.probe		= hobot_pps_probe,
	.remove		= hobot_pps_remove,
	.driver		= {
		.name	= HOBOT_PPS_NAME,
		.of_match_table	= hobot_pps_dt_ids,
	},
};

module_platform_driver(hobot_pps_driver);/*PRQA S 0307,0605*/
MODULE_AUTHOR("James Nuss <jamesnuss@nanometrics.ca>");
MODULE_DESCRIPTION("Use AP_SYNC and GPS_PPS pin as PPS source");
MODULE_LICENSE("GPL");
MODULE_VERSION("1.0.0");