#include <stdio.h>      /* for printf() and fprintf() */
#include <float.h>
#include <stdlib.h>     /* for atoi(), abort() */
#include <string.h>     /* for memset() */

#include "dlt.h"

#define LOG_DELAY       200 * 1000
#define NUM_LOG_MSGS    10

int test_01(int);
void test_log_message(char *text, int num, DltLogLevelType ll);

/* Context declaration.. */
DltContext context;

void usage()
{
    char version[255];

    dlt_get_version(version, 255);

    printf("Usage: dlt-test-logstorage [options]\n");
    printf("Test logstorage application by sending messages.\n");
    printf("%s \n", version);
    printf("Options:\n");
    printf("    Default: %d messages are sent for each level (FATAL, ERROR, WARN)\n", (int) NUM_LOG_MSGS);
    printf("    -n <number>   Number of messages to be sent for each level\n");
}

/**
   * Main function of tool.
    */
int main(int argc, char* argv[])
{
    int num = NUM_LOG_MSGS;
    int c;
    char *nvalue = 0;

    while((c = getopt(argc, argv, "n:")) != -1)
    {
        switch (c)
        {
            case 'n':
            {
                nvalue = optarg;
                break;
            }
            default:
            {
                usage();
                return -1;
            }
        }
    }

    if(nvalue)
        num = atoi(nvalue);

    /* Register APP */
    dlt_register_app("DLST","DLT log storage Test");

    /* Register CONTEXTS... */
    dlt_register_context(&context,"TEST","Information context");

    printf("========================DLT log storage Test============================\n");

    test_01(num);

    printf("=====================================================================\n");
    return 0;
}

/* Test setting of log level in application on plugin of external device */
int test_01(int num)
{
    int i;

    /* Tests starting */
    printf("test_01 starting\n");
    printf("test_01: Sending log messages with level : \n");
    printf("         FATAL\n");
    printf("         ERROR\n");
    printf("         WARN\n");

    printf("test_01: Check DLT viewer\n");
    printf("test_01: Log messages with FATAL, ERROR should be seen\n");
    printf("test_01: Connect USB to TARGET\n");

    for(i = 1; i <= num; i++)
    {
        printf("Send log message  %d\n",i);

        test_log_message("DLT Log Storage Test", i, DLT_LOG_FATAL);
        test_log_message("DLT Log Storage Test", i, DLT_LOG_ERROR);
        test_log_message("DLT Log Storage Test", i, DLT_LOG_WARN);

        usleep(LOG_DELAY);
    }
    printf("test_01: Remove  USB from TARGET\n");
    printf("test_01: Open log file stored in USB using DLT viewer\n");

    return 0;
}

void test_log_message(char *text, int num, DltLogLevelType ll)
{
    DltContextData contextData;

    if (text == NULL)
        return;

    if (dlt_user_log_write_start(&context, &contextData, ll) > 0) {
        dlt_user_log_write_string(&contextData, text);
        dlt_user_log_write_int(&contextData, num);
        dlt_user_log_write_finish(&contextData);
    }

    return;
}
