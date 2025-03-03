#include <stdio.h>
#include <stdlib.h>

#define VDSP_BOOT_MODE_SYNC			(-1)
#define VDSP_BOOT_MODE_ASYNC		(0)

#define HB_VDSP_OK					(0)

enum rproc_state {
	RPROC_OFFLINE	= 0,
	RPROC_SUSPENDED	= 1,
	RPROC_RUNNING	= 2,
	RPROC_CRASHED	= 3,
	RPROC_DELETED	= 4,
	RPROC_DETACHED	= 5,
	RPROC_RUNNING_INDEPENDENT = 6,
	RPROC_LAST	= 7,
};

enum test_param {
	SYNC_TEST			= 0,
	ASYNC_TEST			= 1,
	RESET_TEST			= 2,
	SET_PATHNAME_TEST	= 3,
	ONLY_RESET	        = 4,
    ONLY_STOP	        = 5,
	ONLY_START	        = 6,
	TEST_MAX			= 7,
};




int acore_lib_test_func(int argc, char *argv[]);
