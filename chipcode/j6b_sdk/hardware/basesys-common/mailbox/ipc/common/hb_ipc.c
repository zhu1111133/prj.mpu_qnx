/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file hb_ipc.c
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */

#include "ipc_os.h"
#include "hb_ipc_interface.h"

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static inline bool or_shm_cfg(const struct ipc_instance_info *cfg)
{
	return ((cfg->data_local_addr ==  0UL) ||
		(cfg->data_remote_addr == 0UL) ||
		(cfg->ctrl_local_addr == 0UL) ||
		(cfg->ctrl_remote_addr == 0UL) ||
		(cfg->data_size == 0U) ||
		(cfg->ctrl_size == 0U));
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static inline bool and_shm_cfg(const struct ipc_instance_info *cfg)
{
	return ((cfg->data_local_addr == 0UL) &&
		(cfg->data_remote_addr == 0UL) &&
		(cfg->ctrl_local_addr == 0UL) &&
		(cfg->ctrl_remote_addr == 0UL) &&
		(cfg->data_size == 0U) &&
		(cfg->ctrl_size == 0U));
}

static inline void pr_shminfo_err_log(const struct ipc_instance_info *cfg, int32_t instance)
{
	ipc_err("instance[%d] share memory address is NULL or size is 0,\
		data_local_addr 0x%llx, data_remote_addr 0x%llx,\
		ctrl_local_addr 0x%llx, ctrl_remote_addr 0x%llx,\
		data_size %d, ctrl_size %d\n",
		instance,
		(long long unsigned int)cfg->data_local_addr,
		(long long unsigned int)cfg->data_remote_addr,
		(long long unsigned int)cfg->ctrl_local_addr,
		(long long unsigned int)cfg->ctrl_remote_addr,
		cfg->data_size, cfg->ctrl_size);
}

static int32_t check_shm_cfg(const struct ipc_instance_info *cfg, int32_t instance)
{
#if defined(IPC_FREERTOS)
	if (or_shm_cfg(cfg) && (!and_shm_cfg(cfg))) {
		pr_shminfo_err_log(cfg, instance);
		return -EINVAL;
	}
#elif defined(IPC_LINUX_KERNEL) || defined(__QNX__)
	if (ipc_os_check_bpuins(instance)) {
		if (or_shm_cfg(cfg) && (!and_shm_cfg(cfg))) {
			pr_shminfo_err_log(cfg, instance);
			return -EINVAL;
		}
	} else {
		if (!and_shm_cfg(cfg)) {
			pr_shminfo_err_log(cfg, instance);
			return -EINVAL;
		}
	}
#elif defined(IPC_XOS) || defined(IPC_UBOOT)
	if (!and_shm_cfg(cfg)) {
		pr_shminfo_err_log(cfg, instance);
		return -EINVAL;
	}
#endif
	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
static int32_t custom_mode_check_param(const struct ipc_instance_info *cfg, int32_t instance)
{
	struct ipc_channel_info *chan;
	struct ipc_pool_info *pool;
	int32_t i, j;

	if (cfg == NULL) {
		ipc_err("cfg is NULL\n");

		return -EINVAL;
	}

	if (cfg->num_chans <= 0 || cfg->num_chans > MAX_NUM_CHAN_PER_INSTANCE) {
		ipc_err("num_chans %d invalid, out of range (0, %d]\n",
			cfg->num_chans, MAX_NUM_CHAN_PER_INSTANCE);

		return -EINVAL;
	}

	if (check_shm_cfg(cfg, instance)) {
		ipc_err("ipc shm cfg addr error\n");

		return -EINVAL;
	}

	if (cfg->chans == NULL) {
		ipc_err("chans is NULL\n");

		return -EINVAL;
	}

	for (i = 0; i < cfg->num_chans; i++) {
		chan = &cfg->chans[i];
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		ipc_dbg("num_pools %d\n", chan->num_pools);
		if (chan->num_pools <= 0 || chan->num_pools > MAX_NUM_POOL_PER_CHAN) {
			ipc_err("num_pools %d invalid, out of range (0, %d]\n",
				chan->num_pools, MAX_NUM_POOL_PER_CHAN);

			return -EINVAL;
		}

		if (chan->pools == NULL) {
			ipc_err("pools is NULL\n");

			return -EINVAL;
		}

		if (chan->recv_callback == NULL) {
			ipc_err("recv_callback is NULL\n");

			return -EINVAL;
		}

		for (j = 0; j < chan->num_pools; j++) {
			pool = &chan->pools[j];
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			ipc_dbg("num_bufs %d\n", pool->num_bufs);
			if (pool->num_bufs == 0U || (int32_t)pool->num_bufs > MAX_NUM_BUF_PER_POOL) {
				ipc_err("num_bufs %d invalid, out of range (0, %d]\n",
					pool->num_bufs, MAX_NUM_BUF_PER_POOL);

				return -EINVAL;
			}
			if (pool->buf_size == 0U) {
				ipc_err("buf_size %d invalid\n", pool->buf_size);

				return -EINVAL;
			}
		}
	}

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t open_check_param(int32_t instance, const struct ipc_instance_cfg *cfg)
{
	int32_t err;

	if (cfg == NULL) {
		ipc_err("cfg is NULL\n");

		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ipc_dbg("instance %d timeout %d tflags %d mboxidx %d\n",
		instance, cfg->timeout, cfg->trans_flags, cfg->mbox_chan_idx);
	if (instance >= INS_ENABLE_NUM || instance < 0) {
		ipc_err("instance %d invalid, out of range [%d, %d)\n",
			instance, 0, INS_ENABLE_NUM);

		return -EINVAL;
	}

	if (cfg->timeout < 0 || cfg->timeout > MAX_TIMEOUT) {
		ipc_err("timeout %d invalid, out of range [0, %d]\n",
			cfg->timeout, MAX_TIMEOUT);

		return -EINVAL;
	}

	if (cfg->mbox_chan_idx != instance) {
		ipc_err("mbox_chan_idx %d invalid, no equal to instance %d\n",
			cfg->mbox_chan_idx, instance);

		return -EINVAL;
	}

	if (cfg->trans_flags < 0 || cfg->trans_flags >= (int32_t)MAX_TRANS_FLAG) {
		ipc_err("trans flags %d invalid, out of range [0, 0x%x)\n",
			cfg->trans_flags, MAX_TRANS_FLAG);

		return -EINVAL;
	}

	err = custom_mode_check_param(&cfg->custom_cfg, instance);
	if (err != 0) {
		ipc_err("custom mode invalid parameter\n");

		return -EINVAL;
	}

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_ipc_open_instance(int32_t instance, const struct ipc_instance_cfg *cfg)
{
	int32_t err;

	err = open_check_param(instance, cfg);
	if (err != 0) {
		ipc_err("instance %d invalid param: %d\n", instance, err);

		return err;
	}

	err =  ipc_shm_init_instance(instance, cfg);
	if (err != 0) {
		ipc_err("instance %d init failed: %d\n", instance, err);

		return err;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	ipc_dbg("instance %d open success\n", instance);

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_ipc_close_instance(int32_t instance)
{
	if (instance >= INS_ENABLE_NUM || instance < 0) {
		ipc_err("instance %d invalid, out of range [%d, %d)\n",
			instance, 0, INS_ENABLE_NUM);

		return -EINVAL;
	}

	if (ipc_shm_free_instance(instance) < 0) {
		ipc_err("instance %d close failed!\n", instance);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	ipc_dbg("instance %d close success\n", instance);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t  hb_ipc_acquire_buf(int32_t instance, int32_t chan_id, uint64_t size, uint8_t** buf)
{
	if (instance >= INS_ENABLE_NUM || instance < 0 ||
	    chan_id < 0 || chan_id > MAX_NUM_CHAN_PER_INSTANCE) {
		ipc_err("instance %d channel %d invalid\n", instance, chan_id);

		return -EINVAL;
	}

	if (buf == NULL) {
		ipc_err("buf is NULL\n");

		return -EINVAL;
	}

	if (size == 0UL) {
		ipc_err("size %#llx is invalid\n", (long long unsigned int)size);

		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	*buf = (uint8_t *)ipc_shm_acquire_buf(instance, chan_id, size);
	if (*buf == NULL) {
		ipc_err("instance %d channel %d buf acquire failed\n", instance, chan_id);

		return -ENOMEM;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ipc_dbg("instance %d channel %d acquire buffer address: 0x%pK\n",
		instance, chan_id, *buf);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_ipc_release_buf(int32_t instance, int32_t chan_id, const uint8_t *buf)
{
	int32_t err;

	if (instance >= INS_ENABLE_NUM || instance < 0 ||
	    chan_id < 0 || chan_id > MAX_NUM_CHAN_PER_INSTANCE) {
		ipc_err("instance %d channel %d invalid\n", instance, chan_id);

		return -EINVAL;
	}

	if (buf == NULL) {
		ipc_err("buf is NULL\n");

		return -EINVAL;
	}

	err = ipc_shm_release_buf(instance, chan_id, buf);

	if (err != 0) {
		ipc_err("instance %d channel %d buffer release failed: %d\n",
			 instance, chan_id, err);

		return err;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	ipc_dbg("instance %d channel %d buffer release success\n", instance, chan_id);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_ipc_send(int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size)
{
	int32_t err;

	if (instance >= INS_ENABLE_NUM || instance < 0 ||
	    chan_id < 0 || chan_id > MAX_NUM_CHAN_PER_INSTANCE) {
		ipc_err("instance %d channel %d invalid\n", instance, chan_id);

		return -EINVAL;
	}

	if (buf == NULL) {
		ipc_err("buf is NULL\n");

		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	err = ipc_shm_tx(instance, chan_id, buf, size);
	if (err != 0) {
		ipc_err("instance %d channel %d send message failed: %d\n",
			 instance, chan_id, err);

		return err;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	ipc_dbg("instance %d channel %d send message success\n", instance, chan_id);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_ipc_is_remote_ready(int32_t instance)
{
	int32_t err;

	if (instance >= INS_ENABLE_NUM || instance < 0) {
		ipc_err("instance %d invalid, out of range [%d, %d)\n",
			instance, 0, INS_ENABLE_NUM);

		return -EINVAL;
	}

	err = ipc_shm_is_remote_ready(instance);
	if (err == -EAGAIN) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		ipc_dbg("instance %d no ready\n", instance);
	} else if (err != 0) {
		ipc_err("instance %d is invalid\n", instance);
	} else {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		ipc_dbg("instance %d is ready\n", instance);
	}

	return err;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_ipc_poll_instance(int32_t instance)
{
	int32_t count;

	if (instance >= INS_ENABLE_NUM || instance < 0) {
		ipc_err("instance %d invalid, out of range [%d, %d)\n",
			instance, 0, INS_ENABLE_NUM);

		return -EINVAL;
	}

	count = ipc_shm_poll_channels(instance);

	if (count == 0) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		ipc_dbg("instance %d no message\n", instance);
	} else if (count > 0) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		ipc_dbg("instance %d receive messge: %d\n", instance, count);
	} else {
		ipc_err("instance %d receive err: %d\n", instance, count);
	}

	return count;
}
