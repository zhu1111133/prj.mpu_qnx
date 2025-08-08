#include "sbuf_mgr.h"
#include "isp_drv.h"
#include "module_ctrl.h"
#include "isp_vpf_driver.h"
#include "isp_frameid.h"
#include "system_chardev.h"
#include "sbuf_func.h"
#include "qnx_cdev.h"

#if defined(CUR_MOD_NAME)
#undef CUR_MOD_NAME
#define CUR_MOD_NAME LOG_MODULE_SBUF
#else
#define CUR_MOD_NAME LOG_MODULE_SBUF
#endif

static int g_sbuf_channel_major = 0;
static uint32_t g_sbuf_channel_num;

int sbuf_alloc_share_memory_os(struct sbuf_mgr *p_sbuf_mgr)
{
	p_sbuf_mgr->shm_fd = shm_open(SHM_ANON, O_RDWR | O_CREAT | O_TRUNC, 0600);
	if(p_sbuf_mgr->shm_fd < 0) {
		LOG(LOG_CRIT, "[hw%d][slot%d] shm_open failed.", p_sbuf_mgr->hw_id, p_sbuf_mgr->slot_id);
		return -EBADF;
	}
	ftruncate(p_sbuf_mgr->shm_fd, p_sbuf_mgr->len_allocated);
	p_sbuf_mgr->buf_allocated = mmap(NULL, p_sbuf_mgr->len_allocated, PROT_READ | PROT_WRITE, MAP_SHARED, p_sbuf_mgr->shm_fd, 0);
	if (!p_sbuf_mgr->buf_allocated) {
		close(p_sbuf_mgr->shm_fd);
		LOG(LOG_CRIT, "[hw%d][slot%d]Alloc memory failed.", p_sbuf_mgr->hw_id, p_sbuf_mgr->slot_id);
		return -ENOMEM;
	}
	/* Make the used buffer page aligned. */
	//p_sbuf_mgr->buf_used = (void *)(((unsigned long)p_sbuf_mgr->buf_allocated + PAGE_SIZE - 1) & PAGE_MASK);
	p_sbuf_mgr->buf_used = p_sbuf_mgr->buf_allocated;

	LOG(LOG_INFO, "[hw%d][slot%d]sbuf: len_needed: %zu, len_alloc: %u, len_used: %u, page_size: %lu, buf_alloc: %pK, buf_used: %pK.",
	    p_sbuf_mgr->hw_id, p_sbuf_mgr->slot_id, sizeof(struct fw_sbuf), p_sbuf_mgr->len_allocated, p_sbuf_mgr->len_used,
	    PAGE_SIZE, p_sbuf_mgr->buf_allocated, p_sbuf_mgr->buf_used);

	return 0;
}

int32_t sbuf_dev_init(uint32_t hw_id, uint32_t slot_id)
{
	int32_t rc;
	dev_t devno;

	system_memset(&sbuf_contexts[hw_id][slot_id], 0, sizeof(struct sbuf_context));
	rc = snprintf(sbuf_contexts[hw_id][slot_id].dev_name, SBUF_DEV_NAME_LEN, SBUF_DEV_FORMAT, hw_id, slot_id);
	if (rc > SBUF_DEV_NAME_LEN) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: snprintf is failed, ret: %d.", hw_id, slot_id, rc);
	}

	devno = MKDEV(g_sbuf_channel_major, (slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER)));

	sbuf_contexts[hw_id][slot_id].devno = devno;
	sbuf_contexts[hw_id][slot_id].dev_minor_id = slot_id + (hw_id * FIRMWARE_SENSOR_NUMBER);

	sbuf_contexts[hw_id][slot_id].ctrl_dev.io_size = PAGE_SIZE;
	sbuf_contexts[hw_id][slot_id].ctrl_dev.pool_attr.hi_water = 2U;
	rc = qnx_drv_register_ops_unlocked(&sbuf_contexts[hw_id][slot_id].ctrl_dev, sbuf_contexts[hw_id][slot_id].dev_name, devno, &sbuf_mgr_fops);
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error: register ISP sbuf device failed, ret: %d.", hw_id, slot_id, rc);
		return rc;
	}

	sbuf_contexts[hw_id][slot_id].dev_inited = 1;
	g_sbuf_channel_num++;

	LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_init sbuf_context(%s) init OK.\n", hw_id, slot_id, sbuf_contexts[hw_id][slot_id].dev_name);

	return 0;
}

void sbuf_dev_deinit(uint32_t hw_id, uint32_t slot_id)
{
	uint32_t context_number = FIRMWARE_SENSOR_NUMBER;

	if (slot_id >= context_number) {
		LOG(LOG_CRIT, "[hw%d][slot%d]Fatal error: Invalid FW context ID max is: %d.", hw_id, slot_id, context_number - 1);
		return;
	}

	LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_deinit sbuf_context(%s) status(%d) deinit start.",
		hw_id, slot_id, sbuf_contexts[hw_id][slot_id].dev_name, sbuf_contexts[hw_id][slot_id].dev_inited);
	if (sbuf_contexts[hw_id][slot_id].dev_inited) {
		qnx_drv_unregister(&sbuf_contexts[hw_id][slot_id].ctrl_dev);
		sbuf_contexts[hw_id][slot_id].dev_inited = 0;
		g_sbuf_channel_num--;
		LOG_PR_INFO("[hw%d][slot%d]sbuf_dev_deinit	unregister_chrdev_region.g_sbuf_channel_num = %d", hw_id, slot_id, g_sbuf_channel_num);
		if (g_sbuf_channel_num == 0) {
			/* release something */
		}
		LOG_PR_INFO("[hw%d][slot%d]Deinit dev: %s, devno: %d.",
		    hw_id, slot_id,
		    sbuf_contexts[hw_id][slot_id].dev_name,
		    sbuf_contexts[hw_id][slot_id].devno);
	} else {
		LOG(LOG_WARNING, "[hw%d][slot%d]dev not inited, do nothing.", hw_id, slot_id);
	}
}
