
#define pr_fmt(fmt) "bpu-main: " fmt

#include <stdio.h>
#include "bpu_core.h"
#include "bpu.h"

#define DIAG_ID	211

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int main(int argc, char *argv[])
{

    pthread_t pth_bpu_core, pth_bpu;
	sem_t sem;
	sem_init(&sem, 0, 0);

	if (pthread_create(&pth_bpu, NULL, bpu_drv_thread, (void *)&sem) != 0) {
		bpu_pr_err("Create bpu drv thread error\n");
		return -1;
	}
	(void)pthread_setname_np(pth_bpu, "bpu_drv_thread");

	if (pthread_create(&pth_bpu_core, NULL, bpu_core_thread, (void *)&sem) != 0) {
		bpu_pr_err("Create bpu core thread error\n");
		return -1;
	}
	(void)pthread_setname_np(pth_bpu_core, "bpu_core_thread");

    pthread_join(pth_bpu_core, NULL);
    pthread_join(pth_bpu, NULL);
	sem_destroy(&sem);

    bpu_pr_err("bpu main exit");
	return 0;
}

