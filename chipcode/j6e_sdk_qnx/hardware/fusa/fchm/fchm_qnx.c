#include <osal.h>
#include "l1_fchm_driver.h"
#include "l2_fchm_driver.h"

#include "fchm_qnx.h"

extern int32_t load_fchm_res_init(struct platform_device *pdev);

int32_t l2_fchm(void)
{
    struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "hobot,l2_fchm", l2_fchm_probe);
	if (pdev == NULL) {
		osal_pr_err("load_fchm_thread hobot,fchm_resourcen failed\n");
        return -1;;
	}
	
    return 0;
}


int32_t l1_fchm(void)
{
    struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "hobot,l1_fchm", l1_fchm_probe);
	if (pdev == NULL) {
		osal_pr_err("load_fchm_thread hobot,fchm_resourcen failed\n");
        return -1;
	}
    return 0;
}

int32_t load_fchm(void)
{
    struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "hobot,fchm_resource", load_fchm_res_init);
	if (pdev == NULL) {
		osal_pr_err("load_fchm_thread hobot,fchm_resourcen failed\n");
        return -1;
	}

    return 0;
}