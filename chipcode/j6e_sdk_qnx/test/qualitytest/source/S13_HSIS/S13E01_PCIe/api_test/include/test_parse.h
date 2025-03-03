#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdint.h>
#include <getopt.h>
#include <string.h>
#include <hb_pcie_hl.h>

#ifndef SUCCESS
#define SUCCESS 0
#endif

#ifndef ERROR
#define ERROR -1
#endif

#ifndef MOUDLE
#define MOUDLE "PCIe_HAL_API"
#endif

#define MaxTopicSize 32
#define MaxBufSize 1 * 1024 * 1024

#ifndef TEST_GLOBAL_A
#define TEST_GLOBAL_A

extern uint8_t	g_mode;
extern uint32_t g_number;
extern uint8_t	g_chip;
extern uint8_t	g_topic;
extern uint8_t	g_case;
extern int	g_sync_flag;
extern uint8_t	g_site;
extern uint8_t	g_err;

#endif // TEST_GLOBAL_A

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief used to print options
 * @param[in] *prog;
 */
void print_usage(const char *prog);

/**
 * @brief used to parse options to run
 * @param[in] *prog: argc
 * @param[in] *prog: *argv[]
 */
void parse_opts(int argc, char *argv[]);

/**
 * @brief Used to get random topic range 0-31
 */
uint8_t random_topic();

#ifdef __cplusplus
}
#endif