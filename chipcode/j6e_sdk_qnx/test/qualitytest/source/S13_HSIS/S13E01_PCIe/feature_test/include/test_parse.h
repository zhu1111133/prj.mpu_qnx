#include <unistd.h>
#include "test_pcie.h"

extern uint8_t	g_mode;
extern uint32_t g_number;
extern uint8_t	g_chip;
extern uint8_t	g_topic;
extern uint8_t	g_case;
extern int	g_sync_flag;
extern uint8_t	g_site;
extern uint8_t	g_err;
extern uint8_t  g_fps;
extern float    g_allSize;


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

/**
 * @brief Used to get random size
 */
int random_size(int maxSize);

void memcpy_safety(void *destin, void *source, unsigned n);

#ifdef __cplusplus
}
#endif