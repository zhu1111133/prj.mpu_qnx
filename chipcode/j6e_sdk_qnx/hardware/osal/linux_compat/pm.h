#ifndef _LINUX_COMPAT_PM_H
#define _LINUX_COMPAT_PM_H

#include <stdbool.h>
#include "osal_atomic.h"
#include "osal_spinlock.h"

/*
 * Device run-time power management status.
 *
 * These status labels are used internally by the PM core to indicate the
 * current status of a device with respect to the PM core operations.  They do
 * not reflect the actual power state of the device or its status as seen by the
 * driver.
 *
 * RPM_ACTIVE		Device is fully operational.  Indicates that the device
 *			bus type's ->runtime_resume() callback has completed
 *			successfully.
 *
 * RPM_SUSPENDED	Device bus type's ->runtime_suspend() callback has
 *			completed successfully.  The device is regarded as
 *			suspended.
 *
 * RPM_RESUMING		Device bus type's ->runtime_resume() callback is being
 *			executed.
 *
 * RPM_SUSPENDING	Device bus type's ->runtime_suspend() callback is being
 *			executed.
 */

enum rpm_status {
	RPM_INVALID = -1,
	RPM_ACTIVE = 0,
	RPM_RESUMING,
	RPM_SUSPENDED,
	RPM_SUSPENDING,
};

struct dev_pm_info {
    bool pd_available;
    unsigned int pd_fd;
    int32_t pd_id;
    osal_atomic_t		usage_count;
    unsigned int		disable_depth;
    osal_spinlock_t     lock;
    enum rpm_status		runtime_status;
};

#endif