#ifndef _WATCHDOG_H
#define _WATCHDOG_H

#include <sys/ioctl.h>
#include <sys/types.h>
#include <devctl.h>

#ifdef __cplusplus
extern "C"
{
#endif

#define WATCHDOG_IOCTL_BASE    'W'


#define WDIOC_GETSTATUS         _IOR(WATCHDOG_IOCTL_BASE, 1, int32_t)
#define WDIOC_GETBOOTSTATUS     _IOR(WATCHDOG_IOCTL_BASE, 2, int32_t)
#define WDIOC_GETTEMP           _IOR(WATCHDOG_IOCTL_BASE, 3, int32_t)
#define WDIOC_SETOPTIONS        _IOW(WATCHDOG_IOCTL_BASE, 4, int32_t)
#define WDIOC_KEEPALIVE         _IOR(WATCHDOG_IOCTL_BASE, 5, int32_t)
#define WDIOC_SETTIMEOUT        _IOWR(WATCHDOG_IOCTL_BASE, 6, int32_t)
#define WDIOC_GETTIMEOUT        _IOR(WATCHDOG_IOCTL_BASE, 7, int32_t)
#define WDIOC_SETPRETIMEOUT     _IOWR(WATCHDOG_IOCTL_BASE, 8, int32_t)
#define WDIOC_GETPRETIMEOUT     _IOR(WATCHDOG_IOCTL_BASE, 9, int32_t)
#define WDIOC_GETTIMELEFT       _IOR(WATCHDOG_IOCTL_BASE, 10, int32_t)


// values for WDIOC_SETOPTIONS command
#define WDIOS_DISABLECARD    0x0001    // Turn off the watchdog timer 
#define WDIOS_ENABLECARD     0x0002    // Turn on the watchdog timer 

// default name for this device: /dev/watchdog 
#define WATCHDOG_DEVICE "/dev/watchdog"

#ifdef __cplusplus
}
#endif 

#endif // _WATCHDOG_H 
