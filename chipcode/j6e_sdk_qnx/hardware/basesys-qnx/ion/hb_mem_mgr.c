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
#include "hb_mem_log.h"
//#include <rcheck/malloc.h>

//#define TAG "[HbmemMain]"

static void parse_options(int argc, char *argv[])
{
	int c;
	static const char short_options[] = "t:s:m:c:";

	while ((c = getopt(argc, argv, short_options)) != -1) {
		switch (c) {
			case 'm':
				break;
			case 's':
				break;
			case 'c':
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

	parse_options(argc, argv);

	mem_server = hb_mem_server_init();
	if (mem_server == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to initialize Hbmem server.\n",
			TAG, __FUNCTION__, __LINE__);
		return -EIO;
	}

	return EOK;
}

