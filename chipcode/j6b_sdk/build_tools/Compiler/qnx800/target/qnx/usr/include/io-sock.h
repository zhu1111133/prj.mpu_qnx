/*
 * $QNXLicenseC:
 * Copyright 2018, QNX Software Systems. All Rights Reserved.
 *
 * You must obtain a written license from and pay applicable license fees to QNX
 * Software Systems before you may reproduce, modify or distribute this software,
 * or any work that includes all or part of this software.   Free development
 * licenses are available for evaluation and non-commercial purposes.  For more
 * information visit http://licensing.qnx.com or email licensing@qnx.com.
 *
 * This file may contain contributions from others.  Please review this entire
 * file for other proprietary rights or license notices, as well as the QNX
 * Development Suite License Guide at http://licensing.qnx.com/license-guide/
 * for other information.
 * $
 */

#ifndef __IO_SOCK_H_INCLUDED
#define __IO_SOCK_H_INCLUDED

#define IOSOCK_VERSION    1
#define IOSOCK_STRING     "io-sock"

#define IOSOCK_DIAG_SUFFIX "-diag"

#define IOSOCK_DEV_PREFIX "devs-"
#define IOSOCK_DEV_SUFFIX ".so"
#define IOSOCK_MOD_PREFIX "mods-"
#define IOSOCK_MOD_SUFFIX ".so"

#endif /* __IO_SOCK_H_INCLUDED */

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL: http://f27svn.qnx.com/svn/repos/osr/branches/8.0.0/8.0.3/socket-io-sock/public/io-sock/io-sock.h $ $Rev: 3442 $")
#endif
