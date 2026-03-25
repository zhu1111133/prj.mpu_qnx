/*
 * Copyright (c) 2024, BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */
#include <stdio.h>
#include <errno.h>
#include <stdarg.h>
#include <sys/slog2.h>
#include <sys/slogcodes.h>
#include "slogf.h"

static slog2_buffer_t buffer_handle;
int dwc_dma_slog2_init(void)
{
	static int init = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!init) {
		slog2_buffer_set_config_t buffer_config;
		const char * const buffer_set_name = "pdma_lib";
		const char * const buffer_name = "pdma_lib_buffer";
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		buffer_config.buffer_set_name = (char *)buffer_set_name;
		buffer_config.num_buffers = 1;
		buffer_config.verbosity_level = SLOG2_INFO;
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		buffer_config.buffer_config[0].buffer_name = (char *)buffer_name;
		buffer_config.buffer_config[0].num_pages = 8;
		if (slog2_register (&buffer_config, &buffer_handle, 0) == -1) {
			//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
			fprintf (stderr, "In %s, unable to register slog2 buffer!\n", __func__);
			return (-1);
		}
		init = 1;
	}
	return (0);
}

int dwc_dma_slogf(const unsigned char severity, const char* const fmt, ...)
{
	int status;
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list arg;
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start (arg, fmt);
	status = vslog2f (buffer_handle, 0, severity, fmt, arg);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end (arg);
	return (status);
}
