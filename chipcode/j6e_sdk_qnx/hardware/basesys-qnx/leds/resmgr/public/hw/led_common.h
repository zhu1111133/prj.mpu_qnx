#ifndef SRC_HARDWARE_j6_RESMGR_PUBLIC_HW_LED_COMMON_j6_H_
#define SRC_HARDWARE_j6_RESMGR_PUBLIC_HW_LED_COMMON_j6_H_

#include <devctl.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <errno.h>


#define LED_NAME "/dev/led"
#define LED_LOGE(fmt, ...)  osal_pr_err("<%s : %d> "fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#define LED_LOGD(fmt, ...)  osal_pr_debug("<%s : %d> "fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#define LED_LOGI(fmt, ...)  osal_pr_info("<%s : %d> "fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)

typedef struct led_common
{
    uint32_t led_num;//led number
    uint32_t val;
} led_common_t;

/* 
 * Define the actual devctl commands
 * there are four flavors of commands
 * __DIOF      Data IO From the driver
 * __DIOT      Data IO To the driver
 * __DIOTF     Data IO To and From the driver
 * __DION      a command with No associated data
 */
#define DCMD_CMD_CODE               200

#define DCMD_LED_REQUEST      \
		__DIOTF(_DCMD_MISC, DCMD_CMD_CODE + 1, led_common_t)
#define DCMD_LED_FREE          \
		__DIOTF(_DCMD_MISC, DCMD_CMD_CODE + 2, led_common_t)
#define DCMD_LED_SET_VALUE          \
	__DIOT(_DCMD_MISC, DCMD_CMD_CODE + 3, led_common_t)
#define DCMD_LED_GET_VALUE       \
	__DIOT(_DCMD_MISC, DCMD_CMD_CODE + 4, led_common_t)
#define DCMD_LED_GET_STATUS      \
	__DIOT(_DCMD_MISC, DCMD_CMD_CODE + 5, led_common_t)

#endif