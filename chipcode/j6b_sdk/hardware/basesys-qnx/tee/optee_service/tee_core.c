#include <stdio.h>
#include <tee_types.h>
#include <errno.h>
#include <linux/align.h>
#include <linux/genalloc.h>


#include <string.h>
#include <fcntl.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <sys/mman.h>
#include <hw/inout.h>


#include "optee_private.h"
#include <tee_drv.h>
#include "tee_private.h"
#include <asm/arm-smccc.h>
#include <sys/procmgr.h>
#include "tee_shm_pool.h"
#include "optee_smc.h"

