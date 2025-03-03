#if !defined(__SBUF_DEV_H__)
#define __SBUF_DEV_H__

#include "sbuf_dev_os.h"

struct sbuf_context {
	struct sbuf_mgr sbuf_mgr;

	osal_mutex_t fops_lock;
	struct class *class;
	int dev_minor_id;
	char dev_name[SBUF_DEV_NAME_LEN];

#ifdef __linux__
	struct cdev ctrl_dev;
#elif defined(__QNX__)
	struct qnx_cdev ctrl_dev;
#endif
	dev_t devno;
	struct device *dev;
	int dev_opened;
	uint8_t dev_inited;

	uint32_t slot_id;
	uint32_t hw_id;
	uint8_t algo_stop;
	sbuf_fsm_t *p_fsm;

	osal_mutex_t idx_set_lock;
	struct sbuf_idx_set idx_set;
	osal_waitqueue_t idx_set_wait_queue;
};

extern struct sbuf_context sbuf_contexts[ISP_IP_MAX][FIRMWARE_SENSOR_NUMBER];
extern struct file_operations sbuf_mgr_fops;

#define IOC_WAKE_UP_CTRL _IO('T', 0)
#define IOC_CALIB_TOTAL_SIZE _IOWR('T', 1, uint32_t)
#define IOC_ISP_VERSION _IOWR('T', 2, struct vio_version_info)
#define IOC_ISP_COMBINE _IOWR('T', 3, isp_combine_t)
#define IOC_ISP_SYNC_AE_INFO _IOWR('T', 4, isp_combine_perfor_t)
#define IOC_ISP_SYNC_AWB_INFO _IOWR('T', 5, isp_combine_perfor_t)
#define IOC_ISP_SYNC_IRIDIX_INFO _IOWR('T', 6, isp_combine_perfor_t)
#define IOC_ISP_MAP_SHARED _IOWR('T', 7, uint64_t)

int sbuf_register_chardev(struct sbuf_context *p_ctx);
void sbuf_config(sbuf_fsm_ptr_t p_fsm);
void sbuf_fsm_init(sbuf_fsm_t *p_fsm);
void sbuf_update_fetched_for_reopen(sbuf_fsm_ptr_t p_fsm);
void sbuf_deinit(sbuf_fsm_ptr_t p_fsm);

void sbuf_update_kf_info(struct sbuf_context *p_ctx);
void sbuf_update_kf_algo_param(struct sbuf_context *p_ctx);
#endif
