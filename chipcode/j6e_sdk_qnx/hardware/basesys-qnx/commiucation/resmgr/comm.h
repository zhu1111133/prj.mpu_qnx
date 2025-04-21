#include <stdio.h>
#include <pthread.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/slog2.h>
#include <sys/ioctl.h>

#define SHARE_MEM_BASE (0x0CDD7200)
#define SHARE_MEM_LEN (0x20)

#define DEV_NAME "comm_with_rcore"

#define MAX_MSG_SIZE (4 * 1024)
#define MAX_NAME_LEN (32)

#define LOG_LEVEL SLOG2_INFO

typedef struct qnx_cdev_comm
{
    resmgr_connect_funcs_t co_funcs; /* our connect functions */
    resmgr_io_funcs_t io_funcs;      /* our io functions */
    resmgr_attr_t rattr;             /* our dispatch, resource manager and iofunc variables */
    iofunc_attr_t hdr;               /*handle*/
    dispatch_t *dpp;
    dispatch_context_t *ctp;
    uint32_t id;               /*id when attached */
    iofunc_notify_t notify[3]; /*notification list only used by iofunc_notify*()*/
    uint32_t irq;
    uint32_t version;
    const char *name; /*name as who is embeded in*/
    uint32_t physbase;
    uintptr_t regbase;
    uint32_t regsize;
} qnx_cdev_t;

typedef struct comm_device
{
    struct qnx_cdev_comm cdev;
    void *str;
    uint64_t comm_base;
    char *dev_name;
    uint32_t size;
    slog2_buffer_set_config_t buffer_config;
    slog2_buffer_t buffer_handle[2];
    pthread_mutex_t lock;
} comm_device_t;

/* slog2f()
       - is the SLOWEST (though most convenient) of the slog2 APIs
       - CANNOT be used with interrupts off because va_args handling
         could use interrupts
sample:
slog2f( buffer_handle[0], 0, SLOG2_INFO,
        "Writing a formatted string into the buffer: %s", argv[0] );
*/

#define COMM_LOGE(comm_dev, fmt, ...) slog2f((comm_dev)->buffer_handle[0], 0, SLOG2_ERROR, "[Error] <%s : %d> " fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#define COMM_LOGI(comm_dev, fmt, ...) slog2f((comm_dev)->buffer_handle[1], 0, SLOG2_INFO, "[Info] <%s : %d> " fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#define COMM_LOGD(comm_dev, fmt, ...) slog2f((comm_dev)->buffer_handle[1], 0, SLOG2_DEBUG1, "[Debug] <%s : %d> " fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

/* slog2fa()
      - provides a VERY FAST and INTERRUPT SAFE alternative to slog2f()
      - uses special formatting macros to ensure that va_args does
        NOT trigger interrupt use
sample:
slog2fa( buffer_handle[0], 0, SLOG2_WARNING, "string:%s, some_number:%d",
        SLOG2_FA_STRING( "Hello world" ),
        SLOG2_FA_SIGNED( some_number ),
        SLOG2_FA_END );
 */

#define COMM_SAFETY_LOGE(comm_dev, fmt, ...) slog2fa((comm_dev)->buffer_handle[0], 0, SLOG2_ERROR, "[Error] <%s : %d> " fmt, SLOG2_FA_STRING(__FUNCTION__), SLOG2_FA_SIGNED(__LINE__), ##__VA_ARGS__, SLOG2_FA_END)
#define COMM_SAFETY_LOGI(comm_dev, fmt, ...) slog2fa((comm_dev)->buffer_handle[1], 0, SLOG2_INFO, "[Info] <%s : %d> " fmt, SLOG2_FA_STRING(__FUNCTION__), SLOG2_FA_SIGNED(__LINE__), ##__VA_ARGS__, SLOG2_FA_END)
#define COMM_SAFETY_LOGD(comm_dev, fmt, ...) slog2fa((comm_dev)->buffer_handle[1], 0, SLOG2_DEBUG1, "[Debug] <%s : %d> " fmt, SLOG2_FA_STRING(__FUNCTION__), SLOG2_FA_SIGNED(__LINE__), ##__VA_ARGS__, SLOG2_FA_END)