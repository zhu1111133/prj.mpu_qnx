/*
 * $QNXLicenseC:
 * Copyright 2024, QNX Software Systems.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"). You
 * may not reproduce, modify or distribute this software except in
 * compliance with the License. You may obtain a copy of the License
 * at: http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" basis,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */

#ifndef	__HOBOTJ6X_XPCS_H__
#define	__HOBOTJ6X_XPCS_H__

#define SPEED_1000                          1000
#define SPEED_100                           100
#define SPEED_10                            10
#define BIT(n)                              (1UL << (n))
#define XPCS_VR_MII_DIG_STS                 0xE040U
#define VR_MII_DIG_STS_PSEQ_STATE_MASK      0x1cU
#define VR_MII_DIG_STS_PSEQ_STATE           BIT(4)

#define XPCS_VR_MII_DBG_CTRL                0xE014U
#define SR_MII_CTRL_S13                     BIT(13)
#define SR_MII_CTRL_S6                      BIT(6)
#define SR_MII_CTRL_S5                      BIT(5)
#define XPCS_DBG_CTRL_RX_SYNC_CTL           BIT(7)

#define XPCS_VR_MII_AN_CTRL                 0xE004U
#define VR_MII_AN_CTR_PCS_MODE_MASK         0xeU
#define VR_MII_AN_CTR_PCS_MODE              BIT(2)

#define XPCS_SR_MII_CTRL                    0xc000U
#define SR_MII_CTRL_AN_ENABLE               BIT(12)

#define XPCS_SR_MII_STS                     0xc004U
#define XPCS_MII_STS_LINK_STS               BIT(2)

#define ETH_XCPS0_IP_CONFIG                 0x33270000U
#define ETH_XCPS1_IP_CONFIG                 0x332f0000U
#define ETH_XCPS_IP_CONFIG_LEN              0x10000

#define DELAY_MSEC(x) DELAY(1000*x)

struct xpcs_hj6_softc {
	struct resource *res;
	device_t dev;
};
#define	XPCS_READ4(_sc, _reg) \
	bus_read_4((_sc)->res, _reg)
#define	XPCS_WRITE4(_sc, _reg, _val) \
	bus_write_4((_sc)->res, _reg, _val)

#endif /* __HOBOTJ6X_XPCS_H__ */