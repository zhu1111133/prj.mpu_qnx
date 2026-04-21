/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hobot_remoteproc.h
 *
 * @NO{S05E05C01}
 * @ASIL{B}
 */
#ifndef HOBOT_VDSP_REMOTEPROC_H
#define HOBOT_VDSP_REMOTEPROC_H

#define WWDT_DISABLE					(0U)
#define WWDT_ENABLE					(1U)
#define WWDT_DISABLE_STR				("$wdt_off")
#define WWDT_ENABLE_STR					("wdt_on")

#define HEARTBEAT_ENABLE			(1U)
#define HEARTBEAT_DISABLE			(0U)

#define REMOTEPROC_NAME_LEN			(32U)

#define MSG_MODE_ENABLE				(1U)
#define MSG_MODE_DISABLE			(0U)

/**< bootargs is stored at the beginning of the log shm and must be <
 * log_size(which defined in dts)
 */
#define VDSP_BOOTARGS_SIZE (512U)

enum hb_vdsp_notification_type {
	HB_VDSP_NOTIFICATION_OFFLINE    = 0,
	HB_VDSP_NOTIFICATION_RUNNING    = 2,
};

typedef struct hb_vdsp_notification {
	enum hb_vdsp_notification_type type;
	uint32_t msg_mode;
} hb_vdsp_notification_t;

typedef int32_t (*hb_vdsp_notifier)(int32_t dsp_id, struct hb_vdsp_notification *);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp boot
 *
 * @param[in] dsp_id: vdsp id
 * @param[in] timeout: timeout
 * @param[in] total_path: firmware path with name
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_remoteproc_boot_vdsp(int32_t dsp_id, int32_t timeout, const char *total_path);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp boot with msg_mode
 *
 * @param[in] dsp_id: vdsp id
 * @param[in] timeout: timeout
 * @param[in] total_path: firmware path with name
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_remoteproc_boot_vdsp_with_msg_mode(int32_t dsp_id, int32_t timeout, const char *total_path);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp shutdown
 *
 * @param[in] dsp_id: vdsp id
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_remoteproc_shutdown_vdsp(int32_t dsp_id);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp set firmware path
 *
 * @param[in] dsp_id: vdsp id
 * @param[in] path: firmware path
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_rproc_set_vdsp_fwpath(int32_t dsp_id, const char *path);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp set firmware name
 *
 * @param[in] dsp_id: vdsp id
 * @param[in] name: firmware name
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_rproc_set_vdsp_fwname(int32_t dsp_id, const char *name);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp get status
 *
 * @param[in] dsp_id: vdsp id
 * @param[out] status: state of vdsp running
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_remoteproc_get_vdsp_status(int32_t dsp_id, uint32_t *status);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp reset
 *
 * @param[in] dsp_id: vdsp id
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_remoteproc_reset_vdsp(int32_t dsp_id);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp stl reset
 *
 * @param[in] dsp_id: vdsp id
 * @param[out] rstcnt: count of vdsp reset
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_remoteproc_stl_reset_vdsp(int32_t dsp_id, uint32_t *rstcnt);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp async boot done
 *
 * @param[in] dsp_id: vdsp id
 *
 * @retval "0": not done
 * @retval "1": done
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_vdsp_char_async_boot_work_done(int32_t dsp_id);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp wait async boot work complete
 *
 * @param[in] dsp_id: vdsp id
 *
 * @retval "0": not done
 * @retval "1": done
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_vdsp_char_wait_async_boot_work(int32_t dsp_id);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief get device_op rpmsg handle
 *
 * @param[in] dsp_id: vdsp id
 *
 * @retval rpmsg_handle: succeed
 * @retval NULL: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct rpmsg_handle *hb_get_rpmsg_handle(int32_t dsp_id);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp wwdt enable or disable
 *
 * @param[in] dsp_id: vdsp id
 * @param[in] enable: enable or disable
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_remoteproc_wwdt_enable(int32_t dsp_id, uint32_t enable);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief vdsp set notifier
 *
 * @param[in] dsp_id: vdsp id
 * @param[in] notifier: notification handler
 *
 * @retval "0": succeed
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hobot_remoteproc_set_notifier(int32_t dsp_id, hb_vdsp_notifier notifier);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief get notification desc string
 *
 * @param[in] notification: notification struct
 *
 * @retval "<string>": notification string
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
const char* hobot_remoteproc_vdsp_notification_str(struct hb_vdsp_notification * notification);

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief get device_op rpmsg handle lock
 *
 * @param[in] dsp_id: vdsp id
 *
 * @retval rpmsg_handle_lock: succeed
 * @retval NULL: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct mutex *hb_get_rpmsg_handle_lock(int32_t dsp_id);

#endif /*HOBOT_VDSP_REMOTEPROC_H*/
