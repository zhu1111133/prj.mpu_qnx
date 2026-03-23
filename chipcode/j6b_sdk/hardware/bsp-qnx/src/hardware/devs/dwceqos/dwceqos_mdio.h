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

#ifndef	__DWCEQOS_MDIO_H__
#define	__DWCEQOS_MDIO_H__

struct dwceqos_mdio_softc {
	device_t 			dev;
	device_t			parent_dev;
	struct mtx			mdio_mtx;
	struct resource			*res;
	phandle_t			xref;
};
#endif /* __DWCEQOS_MDIO_H__ */
