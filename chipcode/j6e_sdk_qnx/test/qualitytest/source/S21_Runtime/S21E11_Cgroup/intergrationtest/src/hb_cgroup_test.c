/*************************************************************************
 *
 * Copyright(C) 2023-2023, Horizon Robotics Co., Ltd. All rights reserved
 *
 *************************************************************************/

#include <libgen.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>
#include <time.h>
#include "hb_cgroup.h"

/**
 * @brief check if a string includes only digits
 * @param [in] str     checked str
 * @return 1 on success, 0 means the str includes non-digits
 *
 */
static inline int isdigitstr(char* str)
{
    int ret = 0;

    if (strspn(str, "0123456789") != strlen(str))
        ret = -1;

    return ret;
}

static void loop_for(uint32_t time_s) {
	clock_t current_time;

	current_time = clock();
	while ((clock() - current_time) / CLOCKS_PER_SEC < time_s) {
		/* loop_time s */
	}
}

int main(int argc, char* argv[])
{
    /* commend parameter parse */
    int opt;
    int cpu_rate;
    unsigned int delay_time = 1;
    char const* opt_string = "c:C:t:h";

    while ((opt = getopt(argc, argv, opt_string)) != -1) {
        switch (opt) {
            /* set cpu limit */
            case 'c':
                if (isdigitstr(optarg) < 0) {
                    printf("cpu rate not a digit!\n");
                    return 0;
                }

                cpu_rate = atoi(optarg);
                cpu_limit(cpu_rate);
                break;

            /* set cpu core */
            case 'C':
                cpuset_limit(optarg);
                break;

            /* set delay time */
            case 't':
                delay_time = atoi(optarg);
                break;

            case 'h':
            default:
                printf("\nUsage: %s [OPTION]\n\n", basename(argv[0]));
                printf("  -c  Limit cpu occupancy rate, 1 ~ 100.\n");
                printf("  -C  Limit cpu core 0 ~ 5 for j6e, 0 ~ 13 for j6p.\n");
                printf("  -t  Delay time, 1's default.\n");
                printf("  -h  Show usage.\n");
                printf("\nWithout options, do nothing.\n");
                break;
        }
    }

    loop_for(delay_time);
}
