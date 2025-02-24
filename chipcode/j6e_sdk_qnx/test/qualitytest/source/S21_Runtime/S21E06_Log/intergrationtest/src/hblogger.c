#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <unistd.h>
#include <errno.h>
#include <logging.h>

#define TAG "hblogger"
#define TAG_1024 "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
#define TAG_1025 "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
#define MAX_MESSAGE_LENGTH ((size_t)8192)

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
	char api_buf[2048] = {0};

	printf("libalog api test start ...\n");
	pr_info("libalog api test start ...");

	// 直接调用pr_err，fmt为1字节
	pr_info("直接调用pr_err，fmt为1字节");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1] = 0;
	pr_err("%s", api_buf);

	// 直接调用pr_err，fmt最大字节1024
	pr_info("直接调用pr_err，fmt最大字节1024");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1024] = 0;
	pr_err("%s", api_buf);

	// 直接调用pr_err，fmt超最大字节1025
	pr_info("直接调用pr_err，fmt超最大字节1025");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1025] = 0;
	pr_err("%s", api_buf);

	// 直接调用pr_err，fmt为空
	pr_info("直接调用pr_err，fmt为空");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[0] = 0;
	pr_err("%s", api_buf);

	// 直接调用pr_fatal_with_tag，tag和fmt均传入最小字节
	pr_info("直接调用pr_fatal_with_tag，tag和fmt均传入最小字节");
	pr_fatal_with_tag("A", "A");

	// 直接调用pr_fatal_with_tag，tag和fmt均传入最大字节1024
	pr_info("直接调用pr_fatal_with_tag，tag和fmt均传入最大字节1024");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1024] = 0;
	pr_fatal_with_tag(TAG_1024, "%s", api_buf);

	// 直接调用pr_fatal_with_tag，tag传入最小字节，fmt传入最大字节
	pr_info("直接调用pr_fatal_with_tag，tag传入最小字节，fmt传入最大字节");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1024] = 0;
	pr_fatal_with_tag("A", "%s", api_buf);

	// 直接调用pr_fatal_with_tag，tag传入超最大字节限制1025，fmt传入正常参数
	pr_info("直接调用pr_fatal_with_tag，tag传入超最大字节限制1025，fmt传入正常参数");
	pr_fatal_with_tag(TAG_1025, "A");

	// 直接调用pr_fatal_with_tag，tag传入参数为空，fmt传入正常参数
	pr_info("直接调用pr_fatal_with_tag，tag传入参数为空，fmt传入正常参数");
	pr_fatal_with_tag("", "A");

	// 直接调用pr_fatal_with_tag，fmt传入超最大字节限制1025，tag传入正常参数
	pr_info("直接调用pr_fatal_with_tag，fmt传入超最大字节限制1025，tag传入正常参数");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1025] = 0;
	pr_fatal_with_tag("A", "%s", api_buf);

	// 直接调用pr_fatal_with_tag，fmt传入参数为空，tag传入正常参数
	pr_info("直接调用pr_fatal_with_tag，fmt传入参数为空，tag传入正常参数");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[0] = 0;
	pr_fatal_with_tag("A", "%s", api_buf);

	// 直接调用pr_fatal_with_tag，tag和fmt均传入超最大字节限制1025
	pr_info("直接调用pr_fatal_with_tag，tag和fmt均传入超最大字节限制1025");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[1025] = 0;
	pr_fatal_with_tag(TAG_1025, "%s", api_buf);

	// 直接调用pr_fatal_with_tag，tag和fmt均传入为空
	pr_info("直接调用pr_fatal_with_tag，tag和fmt均传入为空");
	memset(api_buf, 'A', sizeof(api_buf));
	api_buf[0] = 0;
	pr_fatal_with_tag("", "%s", api_buf);

	pr_info("libalog api test success");
	printf("libalog api test success\n");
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
