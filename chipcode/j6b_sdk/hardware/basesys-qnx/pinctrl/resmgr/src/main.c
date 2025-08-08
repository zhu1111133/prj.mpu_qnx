#include <stdint.h>
#include "osal.h"
#include "pinctrl.h"
#include "pinctrl-hobot.h"
#include "core.h"
#include "osal_log_ctx.h"

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int main(int argc, char *argv[])
{
    int32_t ret;
    (void)pinctrl_init();

    ret = pthread_create(NULL, NULL, j6e_pinctrl_init, NULL);
    if (ret != 0) {
        osal_pr_err("pinctrl pthread create failed, ret = %d\n", ret);
        return 0;
    }
    while(1) {
        osal_msleep(10000);
    }
    //coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
    return 0;
}
