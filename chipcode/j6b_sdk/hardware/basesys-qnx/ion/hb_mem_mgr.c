/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include "ion.h"
#include "osal_log_ctx.h"
#include "hb_mem_log.h"
//#include <rcheck/malloc.h>

//#define TAG "[HbmemMain]"

static uint32_t g_buf_rw_premission = 0U;
static void parse_options(int argc, char *argv[])
{
	int c;
	static const char short_options[] = "t:s:m:c:p:";

	while ((c = getopt(argc, argv, short_options)) != -1) {
		switch ((char)c) {
			case 'm':
				break;
			case 's':
				break;
			case 'c':
				break;
			case 'p':
				//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
				//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
				//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
				errno = 0;
				g_buf_rw_premission = strtol(optarg, NULL, 0);
				if (errno != 0) {
					MEMLOG(ERR, "%s <%s:%d> get g_buf_rw_premission failed (%d)! \n",
						TAG, __FUNCTION__, __LINE__, g_buf_rw_premission);
					g_buf_rw_premission = 0;
				}
				break;
			default:
				MEMLOG(ERR, "%s <%s:%d> Invalid parameters(%c)! \n",
					TAG, __FUNCTION__, __LINE__, c);
				break;
		}
	}
}

int32_t main(int argc, char **argv)
{
	struct hobot_ion * mem_server;

	g_buf_rw_premission = ION_PERMISSION_GROUP_READ_FLAG | ION_PERMISSION_GROUP_WRITE_FLAG | \
		ION_PERMISSION_OTHER_READ_FLAG | ION_PERMISSION_OTHER_WRITE_FLAG | \
		ION_PERMISSION_OWNER_READ_FLAG | ION_PERMISSION_OWNER_WRITE_FLAG;

	parse_options(argc, argv);

	mem_server = hb_mem_server_init(g_buf_rw_premission);
	if (mem_server == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to initialize Hbmem server.\n",
			TAG, __FUNCTION__, __LINE__);
		return -EIO;
	}

	return EOK;
}

