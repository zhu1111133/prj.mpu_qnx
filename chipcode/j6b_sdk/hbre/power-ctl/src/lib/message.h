//coverity[misra_c_2012_directive_4_10_violation:SUPPRESS],  ## violation reason SYSSW_V_4.10_01
/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __MESSAGE_H__
#define __MESSAGE_H__
#include <stdint.h>
#include <stdlib.h>

#include "hb_powerctl.h"

static inline char *HB_PWRCTL_SOCKET_PATH(void)
{
    char *path;
    //coverity[misra_c_2012_rule_21_19_violation:SUPPRESS] ## violation reason SYSSW_V_21.19_01
    path = getenv("HB_PWR_CB_SOCKET");
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS] ## violation reason SYSSW_V_11.9_01
    if (path) {
        return path;
    }

    return "/var/lib/hb_pwr_cb.socket";
}

static inline char *HB_PWRCTL_CLIENT_SOCKET_PATH(void)
{
    char *path;

    //coverity[misra_c_2012_rule_21_19_violation:SUPPRESS], ## violation reason SYSSW_V_21.19_01
    path = getenv("HB_PWR_CLIENT_SOCKET");
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    //coverity[misra_c_2012_rule_21_19_violation:SUPPRESS], ## violation reason SYSSW_V_21.19_01
    if (path) {
        return path;
    }

    return "/var/lib/hb_pwr_client.socket";
}

/* For callback */
#define PWR_CB_MAGIC (0xdeeaf015)

#define MAX_ARGS      (5)
#define MAX_ARG_SIZE (20)

struct pwr_notify_msg {
    const uint32_t magic;
    uint32_t num_args;
    char arg[MAX_ARGS][MAX_ARG_SIZE];
};

struct pwr_notify_status {
    const uint32_t status;
};

#endif
