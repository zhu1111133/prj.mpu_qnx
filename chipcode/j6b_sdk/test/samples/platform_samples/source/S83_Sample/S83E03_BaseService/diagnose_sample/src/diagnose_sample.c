/*************************************************************************
 *
 * Copyright(C) 2024-2024, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/

#include <libgen.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>
#include <time.h>
#include "diaglib.h"
#include <unistd.h>
static void help_info(void)
{
    (void)fprintf(stderr,
        "  -F <function num> Based on parameter selection function  (Range:1~2)\n"
        "        1:  --Send event \n"
        "              #Example: /app/sample/S83_Sample/S83E03_BaseService/diagnose_sample/bin/diagnose_sample -F 1 -m 8191 -e 1 -t 2  \n"
        "        2:  --Send event with payload\n"
        "              #Example: /app/sample/S83_Sample/S83E03_BaseService/diagnose_sample/bin/diagnose_sample -F 2 -m 8191 -e 1 -t 2 -n 1\n"
        "  -m  :Module_id  (Range:0x1FFF~0xFFFF)\n"
        "  -e  :Event_id  (Range:1~56)\n"
        "  -n  :Send number (Range:1~more)\n"
        "  -t  :Event_status  (Range:1~2)\n"
        "        1:  --EventStaSuccess\n"
        "        2:  --EventStaFail\n"
);
}

static void usage(char *progname)
{
    (void)fprintf(stderr,
        "\npara: %s [options]\n\n"
        "  -F <function num> Based on parameter selection function  (Range:1~2)\n"
        "        1:  --Send event \n"
        "              #Example: /app/sample/S83_Sample/S83E03_BaseService/diagnose_sample/bin/diagnose_sample -F 1 -m 8191 -e 1 -t 2  \n"
        "        2:  --Send event with payload\n"
        "              #Example: /app/sample/S83_Sample/S83E03_BaseService/diagnose_sample/bin/diagnose_sample -F 2 -m 8191 -e 1 -t 2 -n 1\n"
        "  -m  :Module_id  (Range:0x1FFF~0xFFFF)\n"
        "  -e  :Event_id  (Range:1~56)\n"
        "  -n  :Send number (Range:1~more)\n"
        "  -t  :Event_status  (Range:1~2)\n"
        "        1:  --EventStaSuccess\n"
        "        2:  --EventStaFail\n",
        progname);
}


int main(int argc, char **argv)
{
    uint8_t payload[MAX_PAYLOAD_SIZE] = { 0 };
    int32_t func_arg = 0;
    uint16_t module_id = 0;
    uint16_t event_id = 0;
    uint8_t event_status = 0;
    int32_t num = 1;
    int param_fail = 0;
    int32_t ret = 0;
    int32_t i = 0;
    int32_t j = 0;
    int32_t opt;

    for (j = 0; j < 4; ++j) {
        payload[j] = j;
    }

    for (int i = 1; i < argc; ++i) {
         if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
             help_info();
             return 0;
         }
    }

    char *optstring = (char *)"m:e:t:F:n:";
    while ((opt = getopt(argc, argv, optstring)) != -1) {
        switch(opt) {
            case 'm':
                module_id = (uint16_t)atoi(optarg);
                break;
            case 'e':
                event_id = (uint16_t)atoi(optarg);
                break;
            case 't':
                event_status = (uint16_t)atoi(optarg);
                break;
            case 'n':
                num = (int32_t)atoi(optarg);
                break;
            case 'F':
                func_arg = (uint8_t)atoi(optarg);
                if (func_arg == 1) {
                    printf("SEND EVENT!\n");
                } else if (func_arg == 2) {
                    printf("SEND EVENT WITH PAYLOAD!\n");
                } else {
                    printf("wrong para, please check!\n");
                    usage(argv[0]);
                    return -1;
                }
                break;
            default:
                param_fail = 1;
                usage(argv[0]);
                break;
            }
    }
    if (param_fail) {
        printf("param need to check!\n");
        return -1;
    }
    switch (func_arg) {
    case 1:
        for (i = 1; i <= num; i++) {
            ret = hb_diag_send_event(module_id, event_id, event_status);
            if (ret) {
                break;
            }
            usleep(10000);
        }
        break;

    case 2:
        for (i = 1; i <= num; i++) {
            ret = hb_diag_send_event_payload(module_id, event_id, event_status, payload);
            if (ret) {
                break;
            }
            usleep(10000);
        }
        break;

    default:
        printf("[diagnose_sample]wrong func arg:%d!\n", func_arg);
        break;
    }

    return ret;
}
