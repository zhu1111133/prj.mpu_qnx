/*
 * $QNXLicenseC:
 * Copyright 2010, QNX Software Systems.
 * Copyright 2019, Horizon Robotics, Inc.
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
#include "hobot-j6i2c.h"

#if 0
int32_t hobot_j6i2c_wait_xfer_completion1(hobot_j6i2c_t *dev)
{
    int32_t	intrerr = EOK;

    while (intrerr != ETIMEDOUT) {
        TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_INTR, NULL, &dev->to, NULL);

		intrerr = InterruptWait_r(0, NULL);
		if (intrerr == EOK) {
			return EOK;
		} else if (intrerr == ETIMEDOUT) {
            dev_err(dev,"%s: wait xfer complete timeout\n", __func__);
        }

		dev_err(dev, "%s: wrong interrupt (intrerr = %d)",
				__func__, intrerr);
    }

	return -1;
}

int32_t hobot_j6i2c_wait_xfer_completion(hobot_j6i2c_t *dev)
{
    int32_t	intrerr = EOK;

    while (1) {
		intrerr = InterruptWait_r(0, NULL);
		if (intrerr == EOK)
			return EOK;

		return -1;
    }
}
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hobot_j6i2c_wait_xfer_completion(hobot_j6i2c_t *dev)
{
    int interr;

    do {
        TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_INTR, NULL, &dev->to, NULL);
        interr = InterruptWait(0, NULL);

        if (interr == -1) {
            dev_warn(dev,"%s: InterruptWait Timeout %s\n",
                         __func__, strerror(errno));
            return interr;
        }

        interr = hobot_j6i2c_isr(dev);
        if(interr == EAGAIN) {
            InterruptUnmask((int)dev->irq, dev->intr);
            continue;
        }
        InterruptUnmask((int)dev->irq, dev->intr);
        return EOK;
    } while (1);
}

/** @} */

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL: $ $Rev: $")
#endif
