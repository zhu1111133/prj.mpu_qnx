#ifndef _OSAL_LINUX_COMPAT_IOCTL_H
#define _OSAL_LINUX_COMPAT_IOCTL_H


#define _IOC_NRSHIFT    0
#define _IOC_NRBITS		8
#define _IOC_TYPEBITS   8

#define _IOC_NRMASK ((1 << _IOC_NRBITS)-1)

#ifdef __QNX__
#include <ioctl.h>
#define _IOC_SIZE(cmd) IOCPARM_LEN(cmd)
#define _IOC_TYPE(cmd) IOCGROUP(cmd)
#endif
#define _IOC_NR(nr)     (((nr) >> _IOC_NRSHIFT) & _IOC_NRMASK)

#endif /* _OSAL_LINUX_COMPAT_IOCTL_H */

