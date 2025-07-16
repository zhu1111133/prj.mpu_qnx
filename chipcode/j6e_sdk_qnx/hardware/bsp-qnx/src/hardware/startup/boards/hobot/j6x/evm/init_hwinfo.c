/*
 * Copyright 2024, BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */

#include "startup.h"
#include <hw/hwinfo_private.h>
#include <drvr/hwinfo.h>
#include "board.h"

#include "hobot_board.h"

#include "../hobot_j6e.h"
#include "hw/hwinfo_j6e.h"
#include "aarch64/hobot_j6e.h"

#define PSP_SYSPAGE			lsp.syspage.p

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS]## violation reason SYSSW_V_8.7_04
unsigned hwidev_add_gdc(const char *device_name, hwiattr_vio_t *attr,
            unsigned bus_hwi_off)
{
	unsigned hwi_off = hwidev_add(device_name, (unsigned int)hwi_devclass_GDC, bus_hwi_off);

	if ((hwi_off != HWI_NULL_OFF) && (attr != NULL)) {
		hwitag_add_common(hwi_off, &attr->common);
	}
	return hwi_off;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS]## violation reason SYSSW_V_8.7_04 
unsigned hwidev_add_cim(const char *device_name, hwiattr_vio_t *attr,
            unsigned bus_hwi_off)
{
	unsigned hwi_off = hwidev_add(device_name, (unsigned int)hwi_devclass_CIM, bus_hwi_off);

	if ((hwi_off != HWI_NULL_OFF) && (attr != NULL)) {
		hwitag_add_common(hwi_off, &attr->common);
	}
	return hwi_off;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS]## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS]## violation reason SYSSW_V_8.4_02
unsigned hwidev_add_lpwm(const char *device_name, hwiattr_vio_t *attr,
            unsigned bus_hwi_off)
{
    unsigned hwi_off = hwidev_add(device_name, (unsigned int)hwi_devclass_LPWM, bus_hwi_off);

    if ((hwi_off != HWI_NULL_OFF) && (attr != NULL)) {
        hwitag_add_common(hwi_off, &attr->common);
    }
    return hwi_off;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS]## violation reason SYSSW_V_8.7_04 
unsigned hwidev_add_mipihost(const char *device_name, hwiattr_vio_t *attr,
            unsigned bus_hwi_off)
{
        unsigned hwi_off = hwidev_add(device_name,
                      (unsigned int)hwi_devclass_MIPIHOST,
                      bus_hwi_off);

        if ((hwi_off != HWI_NULL_OFF) && (attr != NULL))
        {
                hwitag_add_common(hwi_off, &attr->common);
#if 0
                unsigned i;
                for (i=0; i < attr->num_clks; i++)
                        hwitag_add_inputclk(hwi_off, 0, 1);
#endif
        }
        return hwi_off;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS]## violation reason SYSSW_V_8.7_04
unsigned hwidev_add_mipidphy(const char *device_name, hwiattr_vio_t *attr,
            unsigned bus_hwi_off)
{
        unsigned hwi_off = hwidev_add(device_name,
                      (unsigned int)hwi_devclass_MIPIDPHY,
                      bus_hwi_off);

        if ((hwi_off != HWI_NULL_OFF) && (attr != NULL))
        {
                hwitag_add_common(hwi_off, &attr->common);
#if 0
                unsigned i;
                for (i=0; i < attr->num_clks; i++)
                        hwitag_add_inputclk(hwi_off, 0, 1);
#endif
        }
        return hwi_off;
}
