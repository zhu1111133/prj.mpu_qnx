/* Copyright 2006 The Android Open Source Project */

#include <stdio.h>
#include "include/logger.h"
/* #include "include/logd.h" */
#include "include/logprint.h"
/* #include "include/event_tag_map.h" */
#include "include/sockets.h"

namespace android {

/* Global Variables */
static void show_help(const char *cmd)
{
	fprintf(stderr,"Usage: %s [options] [filterspecs]\n", cmd);

	fprintf(stderr, "options include:\n"
		"  -s              Set default filter to silent.\n"
		"                  Like specifying filterspec '*:s'\n"
		"  -f <filename>   Log to file. Default to stdout\n"
		"  -r [<kbytes>]   Rotate log every kbytes. (16 if unspecified). Requires -f\n"
		"  -n <count>      Sets max number of rotated logs to <count>, default 4\n"
		"  -v <format>     Sets the log print format, where <format> is one of:\n\n"
		"                  brief process tag thread raw time threadtime long\n\n"
		"  -c              clear (flush) the entire log and exit\n"
		"  -d              dump the log and then exit (don't block)\n"
		"  -t <count>      print only the most recent <count> lines (implies -d)\n"
		"  -g              get the size of the log's ring buffer and exit\n"
		"  -b <buffer>     Request alternate ring buffer, 'main', 'system', 'radio'\n"
		"                  or 'events'. Multiple -b parameters are allowed and the\n"
		"                  results are interleaved. The default is -b main -b system.\n"
		"  -B              output the log in binary");


	fprintf(stderr,"\nfilterspecs are a series of \n"
		"  <tag>[:priority]\n\n"
		"where <tag> is a log component tag (or * for all) and priority is:\n"
		"  V    Verbose\n"
		"  D    Debug\n"
		"  I    Info\n"
		"  W    Warn\n"
		"  E    Error\n"
		"  F    Fatal\n"
		"  S    Silent (supress all output)\n"
		"\n'*' means '*:d' and <tag> by itself means <tag>:v\n"
		"\nIf not specified on the commandline, filterspec is set from ANDROID_LOG_TAGS.\n"
		"If no filterspec is found, filter defaults to '*:I'\n"
		"\nIf not specified with -v, format is set from ANDROID_PRINTF_LOG\n"
		"or defaults to \"brief\"\n\n");
}

} /* namespace android */

extern "C" void logprint_run_tests(void);

int main(int argc, char *argv[])
{
	printf("\n  logcat test !!!!!!!!!!!!!!!\n");

	if (argc == 2 && 0 == strcmp(argv[1], "--test")) {
		logprint_run_tests();
		exit(0);
	}

	if (argc == 2 && 0 == strcmp(argv[1], "--help")) {
		android::show_help(argv[0]);
		exit(0);
	}

	printf("\n LogV LogD test start!!! \n");

	ALOGV("**************************ALOGV test start***************************");
	ALOGV("**************************1***************************");
	ALOGV("**************************2***************************");
	ALOGV("**************************3***************************");
	ALOGV("**************************4***************************");
	ALOGV("**************************5***************************");
	ALOGV("**************************ALOGV test  end ***************************");

	ALOGD("**************************ALOGV test start***************************");
	ALOGD("**************************1***************************");
	ALOGD("**************************2***************************");
	ALOGD("**************************3***************************");
	ALOGD("**************************4***************************");
	ALOGD("**************************5***************************");
	ALOGD("**************************ALOGV test  end ***************************");

	printf("\n LogV LogD write test success!!! \n");

	return 0;
}

