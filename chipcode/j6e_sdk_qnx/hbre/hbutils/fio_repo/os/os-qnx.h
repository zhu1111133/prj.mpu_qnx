#ifndef FIO_OS_QNX_H
#define FIO_OS_QNX_H


#define	FIO_OS	os_qnx
#define FIO_NO_HAVE_SHM_H
#define FIO_USE_GENERIC_INIT_RANDOM_STATE
#define OS_MAP_ANON		MAP_ANON
#define SA_RESTART              0
#include <stdint.h>
#include <stdlib.h>
#include <stdarg.h>
#include <signal.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/dcmd_blk.h>
#include <sys/iomsg.h>
#include "../file.h"
#include "../oslib/asprintf.h"

typedef uint16_t __u16;
typedef uint8_t __u8;
typedef uint32_t __u32;
typedef uint64_t __u64;

#define FIO_OS_DIRECTIO
static inline int fio_set_odirect(struct fio_file *f)
{
	struct fs_directio		dio;

	memset(&dio, 0, sizeof dio);
	dio.flags = _IO_FLAG_RD;
	if (devctl(f->fd, DCMD_FSYS_DIRECT_IO, &dio, sizeof dio, 0) == EOK)
	{
		/* Direct I/O is supported. */
		return 0;
	}
	else
		return errno;
}

static inline int blockdev_size(struct fio_file *f, unsigned long long *bytes)
{
	*bytes = 10737418240*2; //at least 10Gb
	return 0;
}

static inline int blockdev_invalidate_cache(struct fio_file *f)
{
	return ENOTSUP;
}

static inline unsigned long long os_phys_mem(void)
{
	long pagesize, pages;

	pagesize = sysconf(_SC_PAGESIZE);
	pages = sysconf(_SC_PHYS_PAGES);
	if (pages == -1 || pagesize == -1)
		return 0;

	return (unsigned long long) pages * (unsigned long long) pagesize;
}


#endif
