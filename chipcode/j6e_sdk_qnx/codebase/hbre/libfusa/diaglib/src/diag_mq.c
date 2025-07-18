/*
 * Horizon Robotics
 *
 *  Copyright (C) 2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include <errno.h>
#include <string.h>
#include <mqueue.h>
#include <stdio.h>
#include "diag_lib.h"
//#include "diag_lib_internal.h"
#include "logging.h"
#include "diag_lib_osal.h"

static mqd_t inject_mq;
#define  INJECT_MQ_NAME "/inject_mq"

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diaglib_mq_create(void)
{
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    inject_mq = mq_open(INJECT_MQ_NAME, O_RDWR | O_CREAT,
        S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH, NULL);
    if (inject_mq < 0) {
      pr_err("diaglib_mq_create message queue create fail\n");
      return -1;
    }
    return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diaglib_mq_destroy(void)
{
    int32_t ret;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    ret = mq_close(inject_mq);
    if (ret < 0) {
        pr_err("diaglib_mq_destroy message queue close fail\n");
        return -1;
    }
    return 0;
}

static int32_t diaglib_mq_recv_msg(mqd_t mq, struct user_stl_func *stl_info)
{
    struct mq_attr attr;
    size_t msg_len;
    ssize_t cnt;
    int32_t ret;

    ret = mq_getattr(mq, &attr);
    if (ret < 0) {
        pr_err("message queue getattr fail\n");
        return -1;
    }

    /* message len must be greater then or equal to mq_msgsize */
    size_t diag_msg_size = (size_t)sizeof(struct user_stl_func);
    size_t mq_msgsize = (size_t)attr.mq_msgsize;
    msg_len = (mq_msgsize <= diag_msg_size) ? diag_msg_size : mq_msgsize;

    cnt = mq_receive(mq, (char *)stl_info, msg_len, NULL);
    if (cnt < 0) {
        pr_err("message receive fail\n");
        return -1;
    }
    return 0;
}

/*
 * @Description: send message by posix message queue
 * @mq: mq file descriptor
 * @msg: message to be send
 * @return: 0 on success, negative value on failure
 */
static int32_t diaglib_mq_send_msg(mqd_t mq, struct user_stl_func *stl_info)
{
    int32_t ret;

    if (stl_info == NULL) {
        pr_err("diaglib_mq_send_msg invalid input parameter\n");
        return -1;
    }
    ret = mq_send(mq, (char *)stl_info, sizeof(struct user_stl_func), 0);
    if (ret < 0) {
        pr_err("message send fail\n");
        return -1;
    }
    return 0;
}

/*
 * @Description: send message to stl_service
 * @stl_info: message to be send
 * @return: 0 on success, others value on failure
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
int32_t hb_send_inject_err(struct user_stl_func *stl_info)
{
    int32_t ret;

    if (inject_mq <= 0) {
        //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
        ret = diaglib_mq_create();
        if (ret != 0) {
            pr_err("[hb_send_inject_err]create inject_mq error\n");
            return -1;
        }
    }
    //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
    ret = diaglib_mq_send_msg(inject_mq, stl_info);
    if (ret != 0) {
        pr_err("[hb_send_inject_err]diaglib_mq_destroy failed, inject_mq, ret:%d\n", ret);
    }
    return ret;
}

/*
 * @Description: receive message from inject app
 * @stl_info: message buffer pointer to store message to
 * @return: 0 on success, others value on failure
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
int32_t hb_receive_inject_err(struct user_stl_func *stl_info)
{
    int32_t ret;

    if (inject_mq <= 0) {
        ret = diaglib_mq_create();
        if (ret != 0) {
            pr_err("[hb_receive_inject_err]create inject_mq error\n");
            return -1;
        }
    }
    //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
    ret = diaglib_mq_recv_msg(inject_mq, stl_info);
    if (ret != 0) {
        pr_err("[hb_receive_inject_err]diaglib_mq_destroy failed, inject_mq, ret:%d\n", ret);
    }
    return ret;
}
