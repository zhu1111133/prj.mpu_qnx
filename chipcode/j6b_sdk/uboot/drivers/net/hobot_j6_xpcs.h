#ifndef __HOBOT_J6_XPCS__
#define __HOBOT_J6_XPCS__
/*
 * Copyright (c) 2023, HORIZON.AI  CORPORATION.
 *
 * SPDX-License-Identifier: GPL-2.0
 *
 */



//void hobot_hsis_init(void * hsis_base, void * xpcs_base, void * pcie_phy_apb_base);
//int hobot_xpcs_phy_boot(void *pcie_phy_apb_base, void *eth_phy_apb_base);
#ifdef CONFIG_HOBOT_J6E
int hobot_config_xpcs(void * xpcs_base);

int hobot_get_xpcs_link(void * xpcs_base);

#else
int hobot_config_sgmii(void * xpcs_base, bool combophy);

int hobot_get_xpcs_link(void * xpcs_base, phy_interface_t interface);
#endif
int hobot_xpcs_autoneg_config(void * xpcs_base);

#endif
