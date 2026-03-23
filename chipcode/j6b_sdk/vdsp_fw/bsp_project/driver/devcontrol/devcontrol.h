/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2024, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file devcontrol.h
 */
#ifndef DEVCONTROL_H
#define DEVCONTROL_H

#include "hb_rpmsg_interface.h"

#ifdef __cplusplus
extern "C" {
#endif

struct devcontrol_cxt {
    rpmsg_handle *handle;
    char *recvbuf;
};

int32_t devctl_start();

#ifdef __cplusplus
}
#endif

#endif /* DEVCONTROL_H */
