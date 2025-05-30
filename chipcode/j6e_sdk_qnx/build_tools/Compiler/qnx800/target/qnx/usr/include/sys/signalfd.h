/*
 * $QNXLicenseC:
 * Copyright 2019, QNX Software Systems. All Rights Reserved.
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

#if !defined(SIGNALFD_H)
#define SIGNALFD_H

#include <sys/neutrino.h>
#include <fcntl.h>
#include <stdint.h>

#define SFD_CLOEXEC	O_CLOEXEC
#define SFD_NONBLOCK	O_NONBLOCK

struct signalfd_siginfo {
	uint32_t ssi_signo;    /* Signal number */
	int32_t  ssi_errno;    /* Error number (unused) */
	int32_t  ssi_code;     /* Signal code */
	uint32_t ssi_pid;      /* PID of sender */
	uint32_t ssi_uid;      /* Real UID of sender */
	int32_t  ssi_fd;       /* File descriptor (SIGIO) */
	uint32_t ssi_tid;      /* Kernel timer ID (POSIX timers) */
	uint32_t ssi_band;     /* Band event (SIGIO) */
	uint32_t ssi_overrun;  /* POSIX timer overrun count */
	uint32_t ssi_trapno;   /* Trap number that caused signal */
	int32_t  ssi_status;   /* Exit status or signal (SIGCHLD) */
	int32_t  ssi_int;      /* Integer sent by sigqueue(3) */
	uint64_t ssi_ptr;      /* Pointer sent by sigqueue(3) */
	uint64_t ssi_utime;    /* User CPU time consumed (SIGCHLD) */
	uint64_t ssi_stime;    /* System CPU time consumed
							 (SIGCHLD) */
	uint64_t ssi_addr;     /* Address that generated signal
							 (for hardware-generated signals) */
	uint16_t ssi_addr_lsb; /* Least significant bit of address
							 (SIGBUS; since Linux 2.6.37) */
	uint8_t  pad[46];     /* Pad size to 128 bytes (allow for
							 additional fields in the future) */
};

int signalfd(int fd, const sigset_t *mask, int flags);

int signalfd_server_info_acquire(int *chid, int *attach_id);
void signalfd_server_info_release();

#endif

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL: http://svn.ott.qnx.com/product/graphics/branches/release-4.x.x/lib/signalfd/public/sys/signalfd.h $ $Rev: 915985 $")
#endif
