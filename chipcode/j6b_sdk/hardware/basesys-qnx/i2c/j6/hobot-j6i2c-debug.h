/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HOBOT_J6I2C_DEBUG_H_
#define HOBOT_J6I2C_DEBUG_H_

#include <hobot-j6i2c.h>

#define ERR_RELDUMP_ENABLE  (1U)
#define ERR_RELDUMP_DISABLE (0U)
#define pr_info printf

struct i2c_debug_msgs_head {
	uint32_t msgs_len;         /* msgs frame len, include msgs head */
	int32_t msgs_num;         /* msgs_num */
	int32_t msg_err;          /* msg_err */
	uint32_t cmd_err;          /* cmd_err */
	uint32_t abort_source;     /* abort_source */
    ktime_t  timestamp;   /* timestamp */
};

/**
 * hobot_j6i2c_debugfs_init - debugfs init
 * @dev: the data point of hobot_j6i2c_t
 */
int32_t hobot_j6i2c_debugfs_init(hobot_j6i2c_t *dev);

/**
 * hobot_j6i2c_debugfs_remove - debugfs remove
 * @dev: the data point of hobot_j6i2c_t
 */
void hobot_j6i2c_debugfs_remove(hobot_j6i2c_t *dev);

/**
 * hobot_j6i2c_msgs_rel_dump - dump msgs real-time
 * @dev: the data point of hobot_j6i2c_t
 * @err_reldump_flag: set true to enable rel dump when transfers msgs error
 *
 * If reldump_en is true, we can dump i2c msgs real-time by hobot_j6i2c_msgs_rel_dump
 */
void hobot_j6i2c_msgs_rel_dump(hobot_j6i2c_t *dev, uint8_t err_reldump_flag);

/**
 * hobot_j6i2c_msgs_fifo_in - msgs put in fifo
 * @dev: the data point of hobot_j6i2c_t
 */
void hobot_j6i2c_msgs_fifo_in(hobot_j6i2c_t *dev);


#endif
