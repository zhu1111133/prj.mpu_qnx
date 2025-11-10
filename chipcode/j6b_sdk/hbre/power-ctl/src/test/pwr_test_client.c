#include <stdio.h>
#include <stdint.h>
#include <unistd.h>

#include <hb_powerctl.h>


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason  SYSSW_V_8.4_02
int32_t hb_pwr_callback(pwr_act_t act, void *arg)
{
    printf("%s, act: %d, arg: %p\n", __func__, act, arg);
    return 0;
}



//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int main(int argc, char *argv[]) {
    struct hb_power_cb_handle *chandle;

    printf("%s: started\n", argv[0]);

    chandle = hb_powerctl_register_notify(hb_pwr_callback, NULL);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS] ## violation reason SYSSW_V_11.9_01
    if (!chandle) {
        perror("failed to register callback");
        return 0;
    }

    sleep(10);
    (void) hb_powerctl_unregister_notify(chandle);

    printf("%s: exited\n", argv[0]);

    return 0;
}
