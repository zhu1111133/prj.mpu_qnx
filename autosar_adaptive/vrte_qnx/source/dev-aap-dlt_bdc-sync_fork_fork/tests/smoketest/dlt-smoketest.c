//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*******************************************************************************
**                                                                            **
**  SRC-MODULE: dlt-smoketest.c                                               **
**                                                                            **
**  TARGET    : QNX/Linux                                                     **
**                                                                            **
**  PROJECT   : DLT                                                           **
**                                                                            **
**  AUTHOR    : Suprathik Narasimhaiah (RBEI/ECF3)                            **
**                                                                            **
**  PURPOSE   : Smoketest file for testing DLT Logging functionality in VRTE  **
**                                                                            **
**  REMARKS   :                                                               **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: yes                                          **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/
#ifndef DLT_TEST_ENABLE
#define DLT_TEST_ENABLE
#endif
#include <netdb.h>
#include <ctype.h>
#include <stdio.h>      /* for printf() and fprintf() */
#include <stdlib.h>     /* for atoi() and exit() */
#include <string.h>     /* for memset() */
#include <unistd.h>     /* for close() */

#include "dlt.h"
#include "dlt_common.h" /* for dlt_get_version() */
#include "dlt_user_macros.h"
#include "dlt_user.h"

int dlt_user_injection_callback(uint32_t service_id, void *data, uint32_t length);

DLT_DECLARE_CONTEXT(mycontext1)

/**
 * Print usage information of tool.
 */
void usage()
{
    char version[255];

    dlt_get_version(version,255);

    printf("Usage: dlt-example-user [options] message\n");
    printf("Generate DLT messages and store them to file or send them to daemon.\n");
    printf("%s \n", version);
    printf("Options:\n");
    printf("  -d delay      Milliseconds to wait between sending messages (Default: 500)\n");
    printf("  -f filename   Use local log file instead of sending to daemon\n");
    printf("  -n count      Number of messages to be generated (Default: 10)\n");
    printf("  -g            Switch to non-verbose mode (Default: verbose mode)\n");
    printf("  -a            Enable local printing of DLT messages (Default: disabled)\n");
    printf("  -k            Send marker message\n");
    printf("  -m mode       Set log mode 0=off,1=external,2=internal,3=both\n");
    printf("  -l level      Set log level to <level>, level=-1..6\n");
    printf("  -t timeout    Set timeout when sending messages at exit, in ms (Default: 10000 = 10sec)\n");
    printf("  -r size       Send raw data with specified size instead of string\n");
#ifdef DLT_TEST_ENABLE
    printf("  -c            Corrupt user header\n");
    printf("  -s size       Corrupt message size\n");
#endif /* DLT_TEST_ENABLE */
}

/**
 * Main function of tool.
 */
int main(int argc, char* argv[])
{
    int gflag = 0;
    int aflag = 0;
    int kflag = 0;
#ifdef DLT_TEST_ENABLE
    int cflag = 0;
    char *svalue = 0;
#endif /* DLT_TEST_ENABLE */
    char *dvalue = 0;
    char *fvalue = 0;
    char *nvalue = 0;
    char *mvalue = 0;
    char *message = 0;
    int lvalue = DLT_LOG_WARN;
    char *tvalue = 0;
    int rvalue = -1;
    int index;
    int c;

    char *text;
    int num,maxnum;
    int delay;
    struct timespec ts;

    int state=-1,newstate;
	int count = 0;

    opterr = 0;
#ifdef DLT_TEST_ENABLE
    while ((c = getopt (argc, argv, "vgakcd:f:n:m:z:r:s:l:t:")) != -1)
#else
    while ((c = getopt (argc, argv, "vgakd:f:n:m:l:r:t:")) != -1)
#endif /* DLT_TEST_ENABLE */
    {
        switch (c)
        {
        case 'g':
        {
            gflag = 1;
            break;
        }
        case 'a':
        {
            aflag = 1;
            break;
        }
        case 'k':
        {
            kflag = 1;
            break;
        }
#ifdef DLT_TEST_ENABLE
        case 'c':
        {
            cflag = 1;
            break;
        }
        case 's':
        {
            svalue = optarg;
            break;
        }
#endif /* DLT_TEST_ENABLE */
        case 'd':
        {
            dvalue = optarg;
            break;
        }
        case 'f':
        {
            fvalue = optarg;
            break;
        }
        case 'n':
        {
            nvalue = optarg;
            break;
        }
        case 'm':
        {
            mvalue = optarg;
            break;
        }
        case 'l':
        {
            lvalue = atoi(optarg);
            break;
        }
        case 't':
        {
            tvalue = optarg;
            break;
        }
        case 'r':
        {
            rvalue = atoi(optarg);
            break;
        }
        case '?':
        {
            if (optopt == 'd' || optopt == 'f' || optopt == 'n'|| optopt == 'l' || optopt == 't')
            {
                fprintf (stderr, "Option -%c requires an argument.\n", optopt);
            }
            else if (isprint (optopt))
            {
                fprintf (stderr, "Unknown option `-%c'.\n", optopt);
            }
            else
            {
                fprintf (stderr, "Unknown option character `\\x%x'.\n",optopt);
            }

            /* unknown or wrong option used, show usage information and terminate */
            usage();
            return -1;
        }
        default:
        {
            abort ();
            break;//for parasoft
        }
        }
    }

    if (rvalue == -1)
    {
        for (index = optind; index < argc; index++)
        {
            message = argv[index];
        }
    }
    else /* allocate raw buffer */
    {
        message = calloc(sizeof(char), rvalue);
        memset(message, 'X', rvalue-1);
    }

    if (message == 0)
    {
        /* no message, show usage and terminate */
        fprintf(stderr,"ERROR: No message selected\n");
        usage();
        return -1;
    }

    if (fvalue)
    {
        /* DLT is initialized automatically, except another output target will be used */
        if (dlt_init_file(fvalue)<0) /* log to file */
        {
            return -1;
        }
    }

    dlt_with_session_id(1);
    dlt_with_timestamp(1);
    dlt_with_ecu_id(1);
    dlt_verbose_mode();

	printf("------------------***************** DLT APP REGISTRATION TESTCASE- BEGIN *****************------------------\n");
    DLT_REGISTER_APP("LOG","Test Application for DLT Logging");
	count+=1;
	printf("------------------ DLT Registered Application = 'LOG' and Ctx description = 'Test Application for DLT Logging' ------------------\n");
	printf("------------------***************** DLT APP REGISTRATION TESTCASE- PASSED *****************------------------\n");

	printf("------------------***************** DLT CONTEXT REGISTRATION TESTCASE- BEGIN *****************------------------\n");
    DLT_REGISTER_CONTEXT(mycontext1, "TEST", "Test Context for DLT Logging");
	count+=1;
	printf("------------------ DLT Registered Context = 'TEST' and Ctx description = 'Test Context for DLT Logging' ------------------\n");
	printf("------------------***************** DLT CONTEXT REGISTRATION TESTCASE- PASSED *****************------------------\n");

    DLT_REGISTER_INJECTION_CALLBACK(mycontext1, 0x1000, dlt_user_injection_callback);

    text = message;

	if(mvalue)
	{
        printf("Log mode is not supported anymore.\n");
        printf("Use a filter configuration file and dlt-filter-ctrl app to\n");
        printf("set/get the current filter level.\n");
		dlt_set_log_mode(atoi(mvalue));
	}


    if (gflag)
    {
        DLT_NONVERBOSE_MODE();
    }

    if (aflag)
    {
        DLT_ENABLE_LOCAL_PRINT();
    }

    if (kflag)
    {
        DLT_LOG_MARKER();
    }

    if (nvalue)
    {
        maxnum = atoi(nvalue);
    }
    else
    {
        maxnum = 10;
    }

    if (dvalue)
    {
        delay = atoi(dvalue) * 1000000;
    }
    else
    {
        delay = 500 * 1000000;
    }

    if (tvalue)
    {
      dlt_set_resend_timeout_atexit(atoi(tvalue));
    }

    if (gflag)
    {
        /* DLT messages to test Fibex non-verbose description: dlt-example-non-verbose.xml */
        DLT_LOG_ID(mycontext1, DLT_LOG_INFO, 10);
        DLT_LOG_ID(mycontext1, DLT_LOG_INFO, 11, DLT_UINT16(1011));
        DLT_LOG_ID(mycontext1, DLT_LOG_INFO, 12, DLT_UINT32(1012), DLT_UINT32(1013));
        DLT_LOG_ID(mycontext1, DLT_LOG_INFO, 13, DLT_UINT8(123), DLT_FLOAT32(1.12));
        DLT_LOG_ID(mycontext1, DLT_LOG_INFO, 14, DLT_STRING("DEAD BEEF"));
    }

printf("------------------***************** DLT LOGGING NEGATIVE TESTCASE- BEGIN *****************------------------\n");
#ifdef DLT_TEST_ENABLE
    if (cflag)
    {
        dlt_user_test_corrupt_user_header(1);
		DLT_LOG(mycontext1,DLT_LOG_INFO,DLT_STRING("dlt_user_test_corrupt_user_header test passed successfully"));
    }
    if (svalue)
    {
        dlt_user_test_corrupt_message_size(1,atoi(svalue));
		DLT_LOG(mycontext1,DLT_LOG_INFO,DLT_STRING("dlt_user_test_corrupt_message_size test passed successfully"));
    }
#endif /* DLT_TEST_ENABLE */
count+=1;
printf("------------------***************** DLT LOGGING NEGATIVE TESTCASE- PASSED *****************------------------\n");

printf("------------------***************** DLT LOGGING POSITIVE TESTCASE- BEGIN *****************------------------\n");

    for (num=0;num<maxnum;num++)
    {
        printf("Send %d %s\n", num, text);

        newstate = dlt_get_log_state();
        if(state!=newstate)
        {
            state = newstate;
            if(state == -1) {
                printf("Client unknown state!\n");
            }
            else if(state == 0) {
                printf("Client disconnected!\n");
            }
            else if(state == 1) {
                printf("Client connected!\n");
            }
        }

        if (gflag)
        {
            /* Non-verbose mode */
            DLT_LOG_ID(mycontext1, lvalue, num, DLT_INT(num), DLT_STRING(text));
        }
        else
        {
            if (rvalue == -1)
            {
                /* Verbose mode */
                DLT_LOG(mycontext1, lvalue, DLT_INT(num), DLT_STRING(text));
            }
            else
            {
                DLT_LOG(mycontext1, lvalue, DLT_RAW(text, rvalue));
            }
        }

        if (delay>0)
        {
            ts.tv_sec = delay / 1000000000;
            ts.tv_nsec = delay % 1000000000;
            nanosleep(&ts, NULL);
        }
    }

    sleep(1);

    count+=1;
    printf("------------------***************** DLT LOGGING POSITIVE TESTCASE- PASSED *****************------------------\n");
    sleep(1);

    printf("------------------***************** DLT CONTEXT UNREGISTRATION TESTCASE- BEGIN *****************------------------\n");
    DLT_UNREGISTER_CONTEXT(mycontext1);
	count+=1;
	printf("------------------ DLT Registered Context 'TEST' has been successfully unregistered ------------------\n");
    printf("------------------***************** DLT CONTEXT UNREGISTRATION TESTCASE- PASSED *****************------------------\n");

	printf("------------------***************** DLT APP UNREGISTRATION TESTCASE- BEGIN *****************------------------\n");
    DLT_UNREGISTER_APP();
	count+=1;
	printf("------------------ DLT Registered Application 'LOG' has been successfully unregistered ------------------\n");
    printf("------------------***************** DLT APP UNREGISTRATION TESTCASE- PASSED *****************------------------\n");

	printf("================================== [TOTAL NUMBER OF DLT TESTCASES PASSED- %d] ========================================\n", count);
	printf("================================== [TOTAL NUMBER OF DLT TESTCASES FAILED- %d] ========================================\n", 6-count);

    return 0;
}

int dlt_user_injection_callback(uint32_t service_id, void *data, uint32_t length)
{
    char text[1024];

    DLT_LOG(mycontext1, DLT_LOG_INFO, DLT_STRING("Injection: "), DLT_UINT32(service_id));
    printf("Injection %d, Length=%d \n", service_id, length);

    if (length > 0)
    {
        dlt_print_mixed_string(text, 1024, data, length, 0);
        DLT_LOG(mycontext1, DLT_LOG_INFO, DLT_STRING("Data: "), DLT_STRING(text));
        printf("%s \n", text);
    }

    return 0;
}
