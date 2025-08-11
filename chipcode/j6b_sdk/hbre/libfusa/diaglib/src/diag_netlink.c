/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include "logging.h"
#include "diag_lib_internal.h"
#if 0

static void array_to_diag_msg(struct diag_msg *msg, const uint8_t *data)
{
    uint8_t i;

    if ((msg == NULL) || (data == NULL)) {
        pr_err("invalid input parameter\n");
        return;
    }
    msg->header.msg_type = data[0];
    msg->header.msg_len = ((uint16_t)data[1] << 8) | (uint16_t)data[2];
    msg->header.checksum = ((uint32_t)data[3] << 24) |
                           ((uint32_t)data[4] << 16) |
                           ((uint32_t)data[5] << 8) |
                           (uint32_t)data[6];
    msg->data.module_id = ((uint16_t)data[7] << 8) | (uint16_t)data[8];
    msg->data.event_id = ((uint16_t)data[9] << 8) | (uint16_t)data[10];
    msg->data.event_sta = data[11];
    msg->data.event_level = data[12];
    msg->data.sec = ((uint32_t)data[13] << 24) |
                    ((uint32_t)data[14] << 16) |
                    ((uint32_t)data[15] << 8) |
                    (uint32_t)data[16];
    msg->data.msec = ((uint16_t)data[17] << 8) | (uint16_t)data[18];
    for (i = 0; i < ENV_NETLINK_SIZE; i++) {
        msg->data.payload[i] = data[19 + i];
    }
}

int32_t diaglib_netlink_init(void)
{
    struct sockaddr_nl addr;
    int32_t sockfd;
    int32_t ret;
    int32_t one = 1;

    /* socket create */
    sockfd = socket((int32_t)AF_NETLINK, (int32_t)SOCK_RAW, (int32_t)NETLINK_DIAG);
    if (sockfd < 0) {
        pr_err("socket create fail: %s\n", strerror(errno));
        return -1;
    }
    /* socket setting */
    if (setsockopt((int32_t)sockfd, (int32_t)SOL_SOCKET, (int32_t)SO_REUSEADDR, (void *)&one, sizeof(one)) < 0) {
        pr_err("setsockopt error: %s\n", strerror(errno));
        ret = close(sockfd);
        return -1;
    }

    /* sockaddr_nl initialize */
    memset(&addr, 0, sizeof(struct sockaddr_nl));
    addr.nl_family = AF_NETLINK;
    addr.nl_pid = NETLINK_PORT;
    addr.nl_groups = NETLINK_GROUP;

    /* bind socket */
    ret = bind(sockfd, (struct sockaddr *)&addr, sizeof(addr));
    if (ret < 0) {
        pr_err("netlink bind error: %s\n", strerror(errno));
        ret = close(sockfd);
        return -1;
    }
    return sockfd;
}

int32_t diaglib_netlink_deinit(int32_t sockfd)
{
    int32_t ret;

    ret = close(sockfd);
    if (ret < 0) {
        pr_err("netlink socket close fail: %s\n", strerror(errno));
        return -1;
    }
    return 0;
}

int32_t diaglib_netlink_recv_msg(int32_t sockfd)
{
    struct netlink_msg nl_msg;
    struct diag_msg kernel_msg;
    struct sockaddr_nl addr;
    socklen_t len;
    int32_t ret;
    ssize_t cnt;

    len = sizeof(struct sockaddr_nl);
    memset(&nl_msg, 0, sizeof(struct netlink_msg));
    /* receive message from kernel */
    cnt = recvfrom(sockfd, &nl_msg, sizeof(struct netlink_msg), 0, (struct sockaddr *)&addr, &len);
    if (cnt < 0) {
        pr_err("netlink recefrom error: %s\n", strerror(errno));
        return -1;
    }
    //array_to_diag_msg(&kernel_msg, nl_msg.data);
    return 0;
}
#endif
