#ifndef __BPU_OS_LIBBPU_H__
#define __BPU_OS_LIBBPU_H__

#include <iostream>
#include <vector>
#include <pthread.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <cassert>
#include <map>
#include <stdint.h>
#include <stdlib.h>

#include <hb_bpu.h>
#include <hb_bpu_mem.h>
#include "hbrt4-c/hbrt4-c.h"
#include "hbrt4/hbrt4.hpp"

#include "bpu_os_src.h"
#include "common_utils.h"

int32_t test_bpu_core_init(hb_bpu_core_t &core, uint32_t core_mask,
			   hb_bpu_choose_t method);

int32_t test_bpu_task_process(hb_bpu_task_t        task_handle,
			      hb_task_type_t  task_type,
			      bpu_test_ctx_t *bpu_ctx);

#endif