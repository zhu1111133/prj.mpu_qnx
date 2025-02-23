
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <string.h>
#include <sys/shutdown.h>

static void usage(void)
{
	printf("\n" \
	"hb_reboot - shutdown the system\n\n" \
	"hb_reboot [options]\n" \
	"Options:\n" \
	"-S type  Shutdown type. Type: system|reboot (default:reboot).\n" \
	"-v       Verbose.\n");
}

int main(int argc, char **argv)
{
	int32_t ret = 0;
	uint32_t flags = 0;
	const char *reboot_type = "reboot";
	int32_t type = 0;
	int ch = 0;

	/* For poweroff command. */
	if (strcmp(argv[0], "poweroff") == 0) {
		reboot_type = "system";
	}

	while ((ch = getopt(argc, argv, "S:v")) != -1) {
                switch(ch) {
                case 'S':
                        reboot_type = optarg;
                        break;
                case 'v':
                        flags |= FLAG_VERY_VERBOSE;
                        break;
                case '?':
                default:
                        usage();
			return -EINVAL;
                }
	}
	
	if (!strcmp(reboot_type, "system")) {
		type = SHUTDOWN_SYSTEM;
	} else if (!strcmp(reboot_type, "reboot")) {
		type = SHUTDOWN_REBOOT;
	} else {
		usage();
		return -EINVAL;
	}

	shutdown_system(type, flags);

	return ret;
}
