#define DYNDBG_LOG
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <unistd.h>
#include <errno.h>
#include <logging.h>

#define TAG "hblogger"
#define MAX_MESSAGE_LENGTH ((size_t)8192)

DYNDBG_MODULE_DECLARE(hblogger)

static void usage(void)
{
	printf("Usage: hblogger -m <message> -l <level>\n");
	printf("Options:\n");
	printf("  -m <message>  Specify the message.\n");
	printf("  -l <level>    Specify the level, default info, range: verbose/debug/info/warn/err/fatal.\n");
	printf("  -t            with tag api.\n");
	printf("  -r            with ratelimit api.\n");
	printf("  -i            api test.\n");
	printf("  Set the LOGLEVEL environment(default: 5), export LOGLEVEL=15: output to console, export LOGLEVEL=5: output to alog.\n");
}

static int set_loglevel(void)
{
	const char *loglevel = getenv("LOGLEVEL");

	if (loglevel == NULL) {
		loglevel = "5";
		if (setenv("LOGLEVEL", loglevel, 1) < 0) {
			printf("Unable to setenv loglevel=5 (errno=%d)", errno);
			return -EINVAL;
		}
	}
	return 0;
}

static int hbprint_default(char *message, char *level)
{
	if (level == NULL) {
		pr_info("%s", message);
	} else {
        if (strcmp(level, "verbose") == 0) {
            pr_verbose("%s", message);
        } else if (strcmp(level, "debug") == 0) {
            pr_debug("%s", message);
        } else if (strcmp(level, "info") == 0) {
            pr_info("%s", message);
        } else if (strcmp(level, "warn") == 0) {
            pr_warn("%s", message);
        } else if (strcmp(level, "err") == 0) {
            pr_err("%s", message);
        } else if (strcmp(level, "fatal") == 0) {
            pr_fatal("%s", message);
        } else {
            printf("Unknown level: %s\n", level);
			usage();
			return -1;
        }
    }
	return 0;
}

static int hbprint_tag(char *message, char *level)
{
	if (level == NULL) {
		pr_info_with_tag(TAG, "%s", message);
	} else {
        if (strcmp(level, "verbose") == 0) {
            pr_verbose_with_tag(TAG, "%s", message);
        } else if (strcmp(level, "debug") == 0) {
            pr_debug_with_tag(TAG, "%s", message);
        } else if (strcmp(level, "info") == 0) {
            pr_info_with_tag(TAG, "%s", message);
        } else if (strcmp(level, "warn") == 0) {
            pr_warn_with_tag(TAG, "%s", message);
        } else if (strcmp(level, "err") == 0) {
            pr_err_with_tag(TAG, "%s", message);
        } else if (strcmp(level, "fatal") == 0) {
            pr_fatal_with_tag(TAG, "%s", message);
        } else {
            printf("Unknown level: %s\n", level);
			usage();
			return -1;
        }
    }
	return 0;
}

static int hbprint_ratelimit(char *message, char *level)
{
	if (level == NULL) {
		pr_info_ratelimit(TAG, "%s", message);
	} else {
        if (strcmp(level, "verbose") == 0) {
            pr_verbose_ratelimit(TAG, "%s", message);
        } else if (strcmp(level, "debug") == 0) {
            pr_debug_ratelimit(TAG, "%s", message);
        } else if (strcmp(level, "info") == 0) {
            pr_info_ratelimit(TAG, "%s", message);
        } else if (strcmp(level, "warn") == 0) {
            pr_warn_ratelimit(TAG, "%s", message);
        } else if (strcmp(level, "err") == 0) {
            pr_err_ratelimit(TAG, "%s", message);
        } else if (strcmp(level, "fatal") == 0) {
            pr_fatal_ratelimit(TAG, "%s", message);
        } else {
            printf("Unknown level: %s\n", level);
			usage();
			return -1;
        }
    }
	return 0;
}

static int hbprint(int tag, int rate_limit, char *message, char *level)
{
	if (rate_limit) {
		return hbprint_ratelimit(message, level);
	} else if (tag) {
		return hbprint_tag(message, level);
	} else {
		return hbprint_default(message, level);
	}
}

static int libalog_api_test(void)
{
	pr_verbose("pr_verbose apitest");
	pr_debug("pr_debug apitest");
	pr_info("pr_info apitest");
	pr_warn("pr_warn apitest");
	pr_err("pr_err apitest");
	pr_fatal("pr_fatal apitest");

	pr_verbose_with_tag(TAG, "pr_verbose_with_tag apitest");
	pr_debug_with_tag(TAG, "pr_debug_with_tag apitest");
	pr_info_with_tag(TAG, "pr_info_with_tag apitest");
	pr_warn_with_tag(TAG, "pr_warn_with_tag apitest");
	pr_err_with_tag(TAG, "pr_err_with_tag apitest");
	pr_fatal_with_tag(TAG, "pr_fatal_with_tag apitest");
	return 0;
}

int main(int argc, char *argv[]) {
	int opt = 0;
	int tag = 0;
	int rate_limit = 0;
	int interface_test = 0;
	char message[MAX_MESSAGE_LENGTH];
	char *level = NULL;
	int i = 0;

	memset(message, 0, sizeof(message));

	while ((opt = getopt(argc, argv, "m:l:trih")) != -1) {
		switch ((char)opt) {
			case 'm':
				strncpy(message, optarg, MAX_MESSAGE_LENGTH - (size_t)1);
				break;
			case 'l':
				level = optarg;
				break;
			case 't':
				tag = 1;
				break;
			case 'r':
				rate_limit = 1;
				break;
			case 'i':
				interface_test = 1;
				break;
			case 'h':
			default:
				usage();
				return 0;
		}
	}

	if (set_loglevel())
		return -1;

	/* api test */
	if (interface_test) {
	    return libalog_api_test();
	}

	/* get data from stdin */
	if (message[0] == '\0' && (isatty(fileno(stdin))) == 0){
		char buffer[MAX_MESSAGE_LENGTH];
		while (fgets(buffer, (int)sizeof(buffer), stdin) != NULL) {
			hbprint(tag, rate_limit, buffer, level);
			sleep(1);
		}
		return 0;
	}

	/* if there are arguments, but message is empty, get all arguments */
	if (message[0] == '\0' && argc == 1) {
		usage();
		return -1;
	}
	if (message[0] == '\0') {
		for (i = 1; i < argc; ++i) {
			strncat(message, argv[i], MAX_MESSAGE_LENGTH - strlen(message) - (size_t)1);
			strncat(message, " ", MAX_MESSAGE_LENGTH - strlen(message) - (size_t)1);
		}
	}

	return hbprint(tag, rate_limit, message, level);
}
