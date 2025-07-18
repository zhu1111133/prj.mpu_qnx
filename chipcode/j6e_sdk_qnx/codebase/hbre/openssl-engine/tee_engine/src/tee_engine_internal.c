/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file tee_engine_internal.c
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */

#include "tee_engine_internal.h"

static int tee_engine_err_cb(const char *str, size_t len, void *u)
{
	Log_Error("%.*s", (int)len, str);
	return 0;
}

void tee_engine_print_openssl_errors(void)
{
	ERR_print_errors_fp(stderr);
	ERR_print_errors_cb(tee_engine_err_cb, NULL);
}

