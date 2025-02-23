/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#include <errno.h>
#include <ham_restart.h>

/*****************************************************
* process_name 需要监测的进程名
* script_name 启动该进程的命令
******************************************************/
int ham_server_restart(char *process_name, char *script_name)
{

	char path[64] = {0};
    #define env "/sbin"
    if(access("/proc/ham",F_OK) != 0) {
        fprintf(stderr, "ham not start, quit! %s \n", process_name);
        return -1;
    }

    sprintf(path, "%s/%s", env, script_name);

	fprintf(stderr, "rc_ham: path: %s %s\n", process_name, path);
    ham_entity_t *ehdl;
    ham_condition_t *chdl;
    ham_action_t *ahdl;

    ham_connect(0);

    ehdl = ham_attach_self(process_name, 0, 0, 0, 0);
    if (NULL != ehdl) {
        chdl = ham_condition(ehdl, CONDDEATH, "death", HREARMAFTERRESTART);
        if (NULL != chdl) {
            ahdl = ham_action_restart(chdl, "restart", path, HREARMAFTERRESTART);
            if (NULL == ahdl) {
                ham_condition_handle_free(chdl);
                fprintf(stderr, "add action failed.\n");
            }
        } else {
            fprintf(stderr, "add condition failed.\n");
        }
    } else {
        fprintf(stderr, "ham_attach_self failed.\n");
        return -1;
    }

    ham_disconnect(0);

    return EOK;
}

/**********************************
return val:
       0: ham not start or stop successfully
	   -1 : error
**********************************/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int ham_server_stop(void)
{
	int ret = 0;

    if (access("/proc/ham",F_OK) != 0) {
        fprintf(stderr, " ==ham server== not start\n");
    	return -1;
	}

	ret = system("hamctrl -stop");
	fprintf(stderr, "==ham server== stop ham\n");
	return ret;
}
