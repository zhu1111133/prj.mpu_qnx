/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file: hb_shutdown_int.h
 * @
 * @NO{S15E07C01}
 * @ASIL{B}
 */

#ifndef _LIBHB_SHUTDOWN_HB_SHUTDOWN_INT_H
#define _LIBHB_SHUTDOWN_HB_SHUTDOWN_INT_H

#define HAM_INITRC_LINE_MAX (256UL)
#define HAM_PID_MAX (128UL)
#define HAM_SERVICE_NAME_MAX (64UL)

struct ham_service_name {
	char name[HAM_SERVICE_NAME_MAX];
};

int ham_get_service_list(struct ham_service_name *service_name, uint64_t num_max);
int32_t hb_shutdown_notify_system(void);

#endif /* _LIBHB_SHUTDOWN_HB_SHUTDOWN_INT_H */
