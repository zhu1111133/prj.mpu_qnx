#include "calib_chardev.h"
#include "iq_ctrl.h"
#include "hobot_sensor_ops.h"

extern struct calib_dev_s calib_dev_ctx;
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int sen_get_buffer_handle(calib_buf_t *share_info, int32_t pid)
{
	int32_t rc = 0;
	uint32_t flow_id = share_info->flow_id;
	int32_t mem_size = share_info->mem_size;
	uint32_t port_flag =  (uint32_t)PROT_READ | (uint32_t)PROT_WRITE;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	calib_dev_ctx.share_buf[flow_id].shm_fd = shm_open(SHM_ANON, O_RDWR | O_CREAT | O_TRUNC, 0600);
	if (calib_dev_ctx.share_buf[flow_id].shm_fd < 0) {
		sen_err(NULL, "%s shm_open error \n", __func__);
		rc = -EBADFD;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto err;
	}
	ftruncate(calib_dev_ctx.share_buf[flow_id].shm_fd, mem_size);
	calib_dev_ctx.share_buf[flow_id].mem_size = mem_size;

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	calib_dev_ctx.share_buf[flow_id].buffer = mmap(NULL, (size_t)mem_size, (int32_t)port_flag, MAP_SHARED,
					calib_dev_ctx.share_buf[flow_id].shm_fd, 0);
	if (calib_dev_ctx.share_buf[flow_id].buffer == NULL) {
		sen_err(NULL, "%s sen mmap error \n", __func__);
		rc = -ENOMEM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto map_err;
	}
	rc = shm_create_handle(calib_dev_ctx.share_buf[flow_id].shm_fd, pid, O_RDWR,
			&calib_dev_ctx.share_buf[flow_id].handle, 0);
	if (rc != 0) {
		sen_err(NULL, "Error: shm_create_handle error pid %d .", pid);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto create_handle_err;
	}
	share_info->handle = (int64_t)calib_dev_ctx.share_buf[flow_id].handle;

	return rc;

create_handle_err:
	munmap(calib_dev_ctx.share_buf[flow_id].buffer, (size_t)mem_size);
map_err:
	close(calib_dev_ctx.share_buf[flow_id].shm_fd);
err:
	return rc;
}

int sen_put_buffer_handle(calib_buf_t *share_info)
{
	int32_t rc = 0;
	uint32_t flow_id = share_info->flow_id;

	munmap(calib_dev_ctx.share_buf[flow_id].buffer, (size_t)calib_dev_ctx.share_buf[flow_id].mem_size);
	shm_delete_handle(calib_dev_ctx.share_buf[flow_id].handle);
	close(calib_dev_ctx.share_buf[flow_id].shm_fd);

	return rc;
}