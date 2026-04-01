/*   Copyright (C) 2018 Horizon Inc.
 *
 *    This program is free software; you can redistribute it and/or modify
 *    it under the terms of the GNU General Public License as published by
 *    the Free Software Foundation; either version 2 of the License, or
 *    (at your option) any later version.
 *
 *    This program is distributed in the hope that it will be useful,
 *    but WITHOUT ANY WARRANTY; without even the implied warranty of
 *    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *    GNU General Public License for more details.
 */

/**
 * @file camera_dev.c
 *
 * @NO{S10E02C08}
 * @ASIL{B}
 */

#include "hobot_sensor_ops.h"

#include "camera_i2c.h"
#include "camera_sys_api.h"

/**
 * @var g_sen_ev_state_names
 * sensor event op state name string array
 */
static const char *g_sen_ev_state_names[] = SENSOR_EV_STATE_NAMES;

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor param init as default
 *
 * @param[in] sen: camera sensor device struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void camera_dev_param_init(struct sensor_device_s *sen)
{
	struct sensor_param_s *pa;

	if (sen == NULL)
		return;
	pa = &sen->param;

	/* param clear */
	memset(pa, 0, sizeof(struct sensor_param_s));
	/* param default not 0 */
	pa->frame_debug = SENSOR_PARAM_FRAME_DEBUG_DEFAULT;
	pa->stop_wait_ms = SENSOR_PARAM_STOP_WAIT_MS_DEFAULT;
	pa->vtime_percent = SENSOR_PARAM_VTIME_PERCENT_DEFAULT;
	pa->ctrl_mode = (uint32_t)SENSOR_PARAM_CATL_MODE_DEFAULT;
	pa->ae_event_flag = (uint32_t)SENSOR_PARAM_AE_EVENT_FLAG_DEFAULT;
	pa->ctrl_timeout_ms = SENSOR_PARAM_CTRL_TIMEOOUT_MS_DEFAULT;
	pa->ev_timeout_ms = SENSOR_PARAM_EV_TIMEOOUT_MS_DEFAULT;
	pa->ev_retry_max = SENSOR_PARAM_EV_RETRY_MAX_DEFAULT;

	return;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor param reset for bit mask
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] mask: the param bit mask to reset
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void camera_dev_param_reset(struct sensor_device_s *sen, uint32_t mask)
{
	int32_t *param;
	uint32_t i;

	if ((sen == NULL) || (mask == 0u))
		return;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	param = (int32_t *)((void *)(&sen->param));
	for (i = 0; i < (sizeof(struct sensor_param_s)/sizeof(int32_t)); i++) {
		if ((mask & ((uint32_t)0x1u << i)) == 0u)
			continue;
		param[i] = 0;
	}
	return;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor device operation: open
 *
 * @param[in] sen: camera sensor device struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t camera_dev_open(struct sensor_device_s *sen)
{
	struct sensor_user_s *p_user;
	struct os_dev *dev;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	osal_mutex_lock(&p_user->open_mutex);
	sen_debug(dev, "open as %u\n", p_user->open_cnt);
	if (p_user->open_cnt == 0U) {
		osal_mutex_init(&p_user->ops_mutex); /* PRQA S 3334 */ /* mutex_init macro */
		osal_waitqueue_init(&p_user->pre_wq);
		osal_waitqueue_init(&p_user->evu_wq);
		osal_waitqueue_init(&p_user->stop_wq);
		osal_waitqueue_init(&p_user->ctrl_wq);
		osal_waitqueue_init(&p_user->usr_info_wq);
		osal_waitqueue_init(&p_user->gev_wq);
		camera_dev_param_reset(sen, SENSOR_PARAM_OPEN_RESET_MASK);
		memset(&sen->frame, 0, sizeof(struct sensor_frame_s));
		memset(&sen->fps, 0, sizeof(struct sensor_fps_s));
		p_user->pre_state = (uint32_t)SEN_PRE_STATE_DEFAULT;
		p_user->ev_state = (uint32_t)SEN_EV_STATE_DEFAULT;
		p_user->evk_wait = 0U;
		p_user->evu_wait = 0U;
		p_user->data_init = 0U;
		p_user->init_cnt = 0U;
		p_user->start_cnt = 0U;
		p_user->stop_wait = 0U;
		p_user->ctrl_wait = 0U;
		p_user->devflag = 0U;
	}
	p_user->open_cnt++;
	osal_mutex_unlock(&p_user->open_mutex);

	return 0;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor device operation: release
 *
 * @param[in] sen: camera sensor device struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t camera_dev_release(struct sensor_device_s *sen)
{

	struct sensor_user_s *p_user;
	struct os_dev *dev;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	osal_mutex_lock(&p_user->open_mutex);
	if (p_user->open_cnt > 0U) {
		p_user->open_cnt--;
	}
	sen_debug(dev, "close as %u\n", p_user->open_cnt);
	if (p_user->open_cnt == 0U) {
		sensor_release_func(sen);
		if (sen->camera_param.bus_type == I2C_BUS)
			camera_i2c_release(sen);

		if (p_user->data_init != 0U) {
			camera_sys_lut_free(sen->port);
			common_exit((uint8_t)sen->port);
			p_user->data_init = 0U;
		}
		p_user->devflag = 0;
	}
	osal_mutex_unlock(&p_user->open_mutex);
	wake_up_release_work(sen->port);

	return 0;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief SENSOR stream on/off use reg
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] on: 0-off as stop, 1-on as start
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t sensor_stream_reg_do(struct sensor_device_s *sen, int32_t on)
{
	int32_t ret = 0;
	struct sensor_user_s *p_user;
	struct os_dev *dev;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	// reg operation of streaming.
	if (on == 0) {
		ret = camera_sys_stream_off(sen->port);
	} else {
		ret = camera_sys_stream_on(sen->port);
	}

	sen_debug(dev, "%s camera_sys_stream_%s ret %d\n", __func__,
		(on == 0) ? "off" : "on", ret);

	return ret;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief SENSOR ctrl done wait with ctrl_wq
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] wait_done_ms: wait ctrl done timeout ms
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
void sensor_ctrl_done_wait(struct sensor_device_s *sen, uint32_t wait_done_ms)
{
	struct sensor_user_s *p_user;
	struct os_dev *dev;
	uint64_t ts_in, ts_out;
	uint32_t use_ms;
	int32_t ret;

	if ((sen == NULL) || (wait_done_ms == 0u))
		return;
	p_user = &sen->muser;
	dev = &sen->osdev;

	ts_in = osal_time_get_ns();
	p_user->ctrl_wait = 1U;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ret = osal_wait_event_interruptible_timeout(p_user->ctrl_wq,
			(p_user->ctrl_wait == 0U), wait_done_ms);
	ts_out = osal_time_get_ns();
	use_ms = (uint32_t)((ts_out - ts_in) / 1000000U);
	if (ret > 0) {
		/* wait ctrl done */
		sen_info(dev, "%s %dms done\n", __func__, use_ms);
	} else if (ret == 0) {
		/* wait timeout */
		sen_warn(dev, "%s %dms timeout\n", __func__, use_ms);
	} else {
		/* wait failed */
		sen_err(dev, "%s %dms failed\n", __func__, use_ms);
	}
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief SENSOR ctrl done to wake up the ctrl_wq
 *
 * @param[in] sen: camera sensor device struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void sensor_ctrl_done_wake_up(struct sensor_device_s *sen)
{
	struct sensor_user_s *p_user;
	struct os_dev *dev;

	if (sen == NULL)
		return;
	p_user = &sen->muser;
	dev = &sen->osdev;

	if (p_user->ctrl_wait != 0U) {
		sen_debug(dev, "%s done wake\n", __func__);
		p_user->ctrl_wait = 0U;
		osal_wake_up(&p_user->ctrl_wq);
	}
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief SENSOR frame end to wait with delay
 *
 * @param[in] sen: camera sensor device struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void sensor_frame_end_stop_wait_delay(struct sensor_device_s *sen)
{
	struct sensor_user_s *p_user;
	struct sensor_frame_s *frame;
	struct sensor_param_s *pa;
	struct os_dev *dev;
	int32_t use_ms = 0;

	if ((sen == NULL) || (sen->param.stop_wait_ms == 0))
		return;
	p_user = &sen->muser;
	frame = &sen->frame;
	pa = &sen->param;
	dev = &sen->osdev;

	while ((frame->event != (uint32_t)SENSOR_FRAME_END) && (use_ms < pa->stop_wait_ms)) {
		osal_mdelay(1u);
		use_ms++;
	}

	if (use_ms < pa->stop_wait_ms) {
		/* wait fe done */
		sen_info(dev, "%s %d fe %dms\n", __func__, frame->fs.count, use_ms);
	} else {
		/* wait timeout */
		sen_warn(dev, "%s %d fe %dms timeout\n", __func__, frame->fs.count, use_ms);
	}
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief SENSOR frame end to wait with stop_wq
 *
 * @param[in] sen: camera sensor device struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
void sensor_frame_end_stop_wait(struct sensor_device_s *sen)
{
	struct sensor_user_s *p_user;
	struct sensor_frame_s *frame;
	struct sensor_param_s *pa;
	struct os_dev *dev;
	uint64_t ts_in, ts_out;
	uint32_t use_ms;
	int32_t ret;

	if ((sen == NULL) || (sen->param.stop_wait_ms == 0))
		return;
	p_user = &sen->muser;
	frame = &sen->frame;
	pa = &sen->param;
	dev = &sen->osdev;

	ts_in = osal_time_get_ns();
	p_user->stop_wait = 1U;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ret = osal_wait_event_interruptible_timeout(p_user->stop_wq,
			(frame->event == (uint32_t)SENSOR_FRAME_END), pa->stop_wait_ms);
	p_user->stop_wait = 0U;
	ts_out = osal_time_get_ns();
	use_ms = (uint32_t)((ts_out - ts_in) / 1000000U);
	if (ret > 0) {
		/* wait fe done */
		sen_info(dev, "%s %d fe %dms\n", __func__, frame->fs.count, use_ms);
	} else if (ret == 0) {
		/* wait timeout */
		sen_warn(dev, "%s %d fe %dms timeout\n", __func__, frame->fs.count, use_ms);
	} else {
		/* wait failed */
		sen_debug(dev, "%s %d fe %dms signal %d\n", __func__, frame->fs.count, use_ms, ret);
		sensor_frame_end_stop_wait_delay(sen);
	}
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief SENSOR frame end to wake up the stop_wq
 *
 * @param[in] sen: camera sensor device struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void sensor_frame_end_wake_up(struct sensor_device_s *sen)
{
	struct sensor_user_s *p_user;
	struct sensor_frame_s *frame;
	struct os_dev *dev;

	if (sen == NULL)
		return;
	p_user = &sen->muser;
	frame = &sen->frame;
	dev = &sen->osdev;

	if (p_user->stop_wait != 0U) {
		sen_debug(dev, "%s %d fe wake\n", __func__, frame->fs.count);
		osal_wake_up(&p_user->stop_wq);
	}
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief SENSOR frame event record for debug
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] type: the count to get of frame type
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t sensor_frame_count_get(struct sensor_device_s *sen, sensor_frame_type_t type)
{
	struct sensor_frame_s *frame;
	struct sensor_frame_record_s *r = NULL;

	if (sen == NULL)
		return 0U;
	frame = &sen->frame;

	switch (type) {
	case SENSOR_FTYPE_FS:
		r = &frame->fs;
		break;
	case SENSOR_FTYPE_FE:
		r = &frame->fe;
		break;
	case SENSOR_FTYPE_FDONE:
		r = &frame->fs_fe;
		break;
	case SENSOR_FTYPE_2A_UPD:
		r = &frame->update_2a;
		break;
	case SENSOR_FTYPE_2A_START:
		r = &frame->start_2a;
		break;
	case SENSOR_FTYPE_2A_DONE:
		r = &frame->done_2a;
		break;
	case SENSOR_FTYPE_2A_TRIG:
		r = &frame->trig_2a;
		break;
	default:
		r = NULL;
		break;
	}

	return (r != NULL) ? (r->count) : 0U;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief SENSOR frame event record for debug
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] count: the frame count to record
 * @param[in] ts_ns: the record time with ns count
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void sensor_fps_record(struct sensor_device_s *sen, uint32_t count, uint64_t ts_ns)
{
	struct os_dev *dev = &sen->osdev;
	struct sensor_fps_s *fps = &sen->fps;
	struct sensor_fps_record_s *r = &fps->record[fps->rec_index];
	struct sensor_fps_record_s *rn, *rb;
	struct sensor_param_s *pa = &sen->param;
	uint64_t ts_s = ts_ns / 1000000000UL;

	/* last ts record */
	fps->ts_ns_last = ts_ns;
	/* record in this second */
	if (r->ts_s == ts_s) {
		r->count++;
		return;
	}
	/* first ts record */
	if (fps->ts_ns_first == 0UL)
		fps->ts_ns_first = ts_ns;

	/* to next second */
	fps->rec_index = (fps->rec_index + 1U) % SENSOR_FPS_RECORD_MAX;
	rn = &fps->record[fps->rec_index];
	rn->count = 1U;
	rn->start = count;
	rn->ts_s = ts_s;

	/* target fps record */
	if (fps->fps_target == 0U) {
		if (fps->rec_index != 0U)
			fps->fps_target = r->count;
		return;
	}
	/* need check mismatch? */
	if ((pa->frame_debug & SENSOR_FRAME_DEBUG_FPS_RECMIS) == 0U)
		return;
	/* record if fps mismatch */
	if (r->count != fps->fps_target)  {
		rb = &fps->recmis[fps->mis_index];
		memcpy(rb, r, sizeof(struct sensor_fps_record_s));
		fps->mis_index = (fps->mis_index + 1U) % SENSOR_FPS_RECMIS_MAX;
		fps->mis_count++;
		sen_debug(dev, "%s %d: %d-%d fps %d != %d mismatch\n", __func__,
			fps->mis_count, r->start, count, r->count, fps->fps_target);
	}
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief SENSOR frame event record for debug
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] event: the event to record
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
void sensor_frame_event_record(struct sensor_device_s *sen, enum _sensor_frame_event_e event)
{
	struct sensor_frame_s *frame;
	struct sensor_frame_record_s *r, *f;
	struct sensor_param_s *pa;
	struct os_dev *dev;
	uint64_t now = 0UL, ts_ns;
	uint32_t diff_ns;
	int32_t frame_good = 0;

	if (sen == NULL)
		return;
	frame = &sen->frame;
	pa = &sen->param;
	dev = &sen->osdev;

	if ((pa->frame_debug & SENSOR_FRAME_DEBUG_ALL_RECORD) != 0U)
		now = osal_time_get_ns();

	switch (event) {
	case SENSOR_FRAME_START:
		if ((frame->fs.count == 0U) || (frame->event == (uint32_t)SENSOR_FRAME_END))
			frame_good = 1;
		frame->event = (uint32_t)event;
		/* fs record */
		r = &frame->fs;
		r->count++;
		/* fps record */
		if ((pa->frame_debug & (uint32_t)SENSOR_FRAME_DEBUG_FPS_RECORD) != 0U)
			sensor_fps_record(sen,  r->count, now);
		if ((pa->frame_debug & (uint32_t)SENSOR_FRAME_DEBUG_TIME_EVENT) == 0u)  {
			if (frame_good == 0) {
				r->warn++;
				sen_warn(dev, "%s %d fs duplicate\n", __func__, r->count);
			} else {
				sen_debug(dev, "%s %d fs\n", __func__, r->count);
			}
			break;
		}
		ts_ns = r->ts_ns_last;
		r->ts_ns_last = now;
		if (ts_ns == 0UL) {
			/* 1st fs */
			if (frame_good == 0) {
				r->warn++;
				sen_warn(dev, "%s %d --------- fs duplicate\n", __func__, r->count);
			} else {
				sen_info(dev, "%s %d --------- fs\n", __func__, r->count);
			}
			break;
		}
		diff_ns = (uint32_t)(r->ts_ns_last - ts_ns);
		r->diff_ns_all += diff_ns;
		if ((r->diff_ns_min == 0U) || (r->diff_ns_min > diff_ns)) {
			r->diff_ns_min = diff_ns;
			r->count_min = r->count;
		}
		if (r->diff_ns_max < diff_ns) {
			r->diff_ns_max = diff_ns;
			r->count_max = r->count;
		}
		if (frame_good == 0) {
			r->warn++;
			sen_warn(dev, "%s %d +%d.%03dms fs duplicate\n", __func__, r->count,
				diff_ns / 1000000U, (diff_ns % 1000000U) / 1000U);
		} else {
			sen_debug(dev, "%s %d +%d.%03dms fs\n", __func__, r->count,
				diff_ns / 1000000U, (diff_ns % 1000000U) / 1000U);
		}
		break;
	case SENSOR_FRAME_END:
		if (frame->event == (uint32_t)SENSOR_FRAME_START)
			frame_good = 1;
		frame->event = (uint32_t)event;
		/* wake up stop wait if need */
		sensor_frame_end_wake_up(sen);
		/* fe record */
		r = &frame->fe;
		r->count++;
		if ((pa->frame_debug & (uint32_t)SENSOR_FRAME_DEBUG_TIME_EVENT) == 0u) {
			if (frame_good == 0) {
				r->warn++;
				sen_warn(dev, "%s %d fe duplicate\n", __func__, r->count);
			} else {
				frame->fs_fe.count++;
				sen_debug(dev, "%s %d fe\n", __func__, r->count);
			}
			break;
		}
		ts_ns = r->ts_ns_last;
		r->ts_ns_last = now;
		if (ts_ns == 0UL) {
			/* 1st fe */
			diff_ns = (uint32_t)(r->ts_ns_last - frame->fs.ts_ns_last);
			if (frame_good == 0) {
				r->warn++;
				sen_warn(dev, "%s %d -%d.%03dms fe duplicate\n", __func__, r->count,
					diff_ns / 1000000U, (diff_ns % 1000000U) / 1000U);
			} else {
				frame->fs_fe.count++;
				sen_info(dev, "%s %d -%d.%03dms fe\n", __func__, r->count,
					diff_ns / 1000000U, (diff_ns % 1000000U) / 1000U);
			}
			break;
		}
		diff_ns = (uint32_t)(r->ts_ns_last - ts_ns);
		r->diff_ns_all += diff_ns;
		if ((r->diff_ns_min == 0U) || (r->diff_ns_min > diff_ns)) {
			r->diff_ns_min = diff_ns;
			r->count_min = r->count;
		}
		if (r->diff_ns_max < diff_ns) {
			r->diff_ns_max = diff_ns;
			r->count_max = r->count;
		}
		/* fs&fe record */
		if (frame_good == 0) {
			r->warn++;
			sen_warn(dev, "%s %d +%d.%03dms fe duplicate\n", __func__, r->count,
				diff_ns / 1000000U, (diff_ns % 1000000U) / 1000U);
			break;
		}
		r = &frame->fs_fe;
		r->count++;
		r->ts_ns_last = frame->fs.ts_ns_last;
		diff_ns = (uint32_t)(frame->fe.ts_ns_last - frame->fs.ts_ns_last);
		r->diff_ns_all += diff_ns;
		if ((r->diff_ns_min == 0U) || (r->diff_ns_min > diff_ns)) {
			r->diff_ns_min = diff_ns;
			r->count_min = r->count;
		}
		if (r->diff_ns_max < diff_ns) {
			r->diff_ns_max = diff_ns;
			r->count_max = r->count;
		}
		f = &frame->fs;
		if ((pa->vtime_percent > 0) && (f->count > 1U) &&
			((f->diff_ns_all * (uint64_t)pa->vtime_percent) < (((uint64_t)f->count - 1U) * (uint64_t)diff_ns * 100ULL))) {
			/* if vtime overlimit: show warning only once and count */
			if (frame->vtime_warn == 0U)
				sen_warn(dev, "%s %d -%d.%03dms fe vtime over %d%%\n", __func__, (r->count - 1U),
					diff_ns / 1000000U, (diff_ns % 1000000U) / 1000U, pa->vtime_percent);
			else
				sen_debug(dev, "%s %d -%d.%03dms fe vtime over %d%% %d\n", __func__, (r->count - 1U),
					diff_ns / 1000000U, (diff_ns % 1000000U) / 1000U, pa->vtime_percent, frame->vtime_warn);
			frame->vtime_warn++;
		} else {
			sen_debug(dev, "%s %d -%d.%03dms fe\n", __func__, (r->count - 1U),
				diff_ns / 1000000U, (diff_ns % 1000000U) / 1000U);
		}
		break;
	case SENSOR_FRAME_EVENT_MAX:
	default:
		sen_debug(dev, "%s event %d not support\n", __func__, event);
		break;
	}

	return;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief SENSOR frame 2a record for debug
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] step: 0-updata, 1-start, 2-done, see sensor_frame_2a_step_e
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
void sensor_frame_2a_record(struct sensor_device_s *sen, uint32_t step)
{
	struct sensor_frame_s *frame;
	struct sensor_frame_record_s *r = NULL, *f;
	struct sensor_param_s *pa;
	struct os_dev *dev;
	uint64_t now = 0UL, ts_ns;
	uint32_t diff_ns;
	const char *step_desp;

	if (sen == NULL)
		return;
	frame = &sen->frame;
	pa = &sen->param;
	dev = &sen->osdev;

	if ((pa->frame_debug & (uint32_t)SENSOR_FRAME_DEBUG_TIME_2A) != 0U)
		now = osal_time_get_ns();

	switch (step) {
	case (uint32_t)SENSOR_F2AS_UPDATE:
		step_desp = "update";
		/* 2a update record */
		r = &frame->update_2a;
		r->count++;
		if ((pa->frame_debug & (uint32_t)SENSOR_FRAME_DEBUG_TIME_2A) == 0u)
			break;
		ts_ns = r->ts_ns_last;
		r->ts_ns_last = now;
		if (ts_ns == 0UL)
			break;
		diff_ns = (uint32_t)(r->ts_ns_last - ts_ns);
		r->diff_ns_all += diff_ns;
		if ((r->diff_ns_min == 0U) || (r->diff_ns_min > diff_ns)) {
			r->diff_ns_min = diff_ns;
			r->count_min = r->count;
		}
		if (r->diff_ns_max < diff_ns) {
			r->diff_ns_max = diff_ns;
			r->count_max = r->count;
		}
		break;
	case (uint32_t)SENSOR_F2AS_TRIGGER:
		step_desp = "trigger";
		/* 2a start record */
		r = &frame->start_2a;
		r->count++;
		if ((pa->frame_debug & (uint32_t)SENSOR_FRAME_DEBUG_TIME_2A) == 0u)
			break;
		ts_ns = r->ts_ns_last;
		r->ts_ns_last = now;
		if (ts_ns == 0UL)
			break;
		diff_ns = (uint32_t)(r->ts_ns_last - ts_ns);
		r->diff_ns_all += diff_ns;
		if ((r->diff_ns_min == 0U) || (r->diff_ns_min > diff_ns)) {
			r->diff_ns_min = diff_ns;
			r->count_min = r->count;
		}
		if (r->diff_ns_max < diff_ns) {
			r->diff_ns_max = diff_ns;
			r->count_max = r->count;
		}
		/* fs/fe & start_2a record */
		r = &frame->trig_2a;
		r->count++;
		if (pa->ae_event_flag == (uint32_t)SENSOR_FRAME_START)
			f = &frame->fs;
		else if (pa->ae_event_flag == (uint32_t)SENSOR_FRAME_END)
			f = &frame->fe;
		else
			break;
		r->ts_ns_last = frame->start_2a.ts_ns_last;
		diff_ns = (uint32_t)(r->ts_ns_last - f->ts_ns_last);
		r->diff_ns_all += diff_ns;
		if ((r->diff_ns_min == 0U) || (r->diff_ns_min > diff_ns)) {
			r->diff_ns_min = diff_ns;
			r->count_min = r->count;
		}
		if (r->diff_ns_max < diff_ns) {
			r->diff_ns_max = diff_ns;
			r->count_max = r->count;
		}
		break;
	case (uint32_t)SENSOR_F2AS_DONE:
		step_desp = "done";
		/* 2a done record */
		r = &frame->done_2a;
		r->count++;
		sensor_ctrl_done_wake_up(sen);
		if ((pa->frame_debug & (uint32_t)SENSOR_FRAME_DEBUG_TIME_2A) == 0u)
			break;
		ts_ns = r->ts_ns_last;
		r->ts_ns_last = now;
		if (ts_ns == 0UL)
			break;
		diff_ns = (uint32_t)(r->ts_ns_last - frame->start_2a.ts_ns_last);
		r->diff_ns_all += diff_ns;
		if ((r->diff_ns_min == 0U) || (r->diff_ns_min > diff_ns)) {
			r->diff_ns_min = diff_ns;
			r->count_min = r->count;
		}
		if (r->diff_ns_max < diff_ns) {
			r->diff_ns_max = diff_ns;
			r->count_max = r->count;
		}
		break;
	case (uint32_t)SENSOR_F2AS_UPDATE_WARN:
		step_desp = "updata_warn";
		r = &frame->update_2a;
		r->warn++;
		break;
	case (uint32_t)SENSOR_F2AS_TRIGGER_WARN:
		step_desp = "trigger_warn";
		r = &frame->trig_2a;
		r->warn++;
		break;
	case (uint32_t)SENSOR_F2AS_DONE_WARN:
		step_desp = "done_warn";
		r = &frame->done_2a;
		r->warn++;
		break;
	case (uint32_t)SENSOR_F2AS_INVALID:
	default:
		step_desp = "invalid";
		break;
	}

	sen_debug(dev, "%s %d %s\n", __func__,
		(r != NULL) ? r->count : 0U, step_desp);
	return;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief SENSOR frame 2a id check
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] id: the 2a id(fs count) to check
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t sensor_frame_2a_check(struct sensor_device_s *sen, uint32_t id)
{
	uint32_t id_cur, id_exp;
	struct sensor_param_s *pa;

	if (sen == NULL)
		return -ENODEV;
	if (id == 0U)
		return 0;
	pa = &sen->param;

	id_cur = sensor_frame_count_get(sen, SENSOR_FTYPE_FS);
	id_exp = (pa->ae_event_flag == (uint32_t)SENSOR_FRAME_START) ? (id + 1U) : id;

	return (id_cur > id_exp) ? (-1) : 0;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief SENSOR ctrl mode set (only support AUTO/other exchange)
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] ctrl_mode: the ctrl_mode to set, see sensor_ctrl_mode_e
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t sensor_ctrl_mode_set(struct sensor_device_s *sen, uint32_t ctrl_mode)
{
	struct sensor_param_s *pa;
	struct os_dev *dev;
	int32_t ret = 0;
	const char *ctrlm_names[] = SENSOR_CTRLM_NAMES;
	uint32_t mode = (ctrl_mode >= (uint32_t)SENSOR_CTRLM_INVALID) ? (uint32_t)SENSOR_CTRLM_AUTO : ctrl_mode;

	if (sen == NULL)
		return -ENODEV;
	pa = &sen->param;
	dev = &sen->osdev;

	if (pa->ctrl_mode != mode) {
		/* only support AUTO->x or x->AUTO */
		if ((mode == (uint32_t)SENSOR_CTRLM_AUTO) || (pa->ctrl_mode == (uint32_t)SENSOR_CTRLM_AUTO)) {
			pa->ctrl_mode = mode;
			sen_info(dev, "ctrl_mode set to %s\n", ctrlm_names[mode]);
		}  else {
			sen_debug(dev, "ctrl_mode %s to %s ignore\n",
				ctrlm_names[pa->ctrl_mode], ctrlm_names[mode]);
			ret = -EINVAL;
		}
	}

	return ret;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief SENSOR ctrl mode get
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] ctrl_mode: the ctrl_mode to set,
 *
 * @return >=0:Success(see sensor_ctrl_mode_e), <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t sensor_ctrl_mode_get(struct sensor_device_s *sen)
{
	uint32_t mode = (uint32_t)SENSOR_CTRLM_INVALID;
	struct sensor_param_s *pa;

	if (sen != NULL) {
		pa = &sen->param;
		mode = pa->ctrl_mode;
	}

	return mode;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor updata tuning params when init
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] arg: struct sensor_turning_data
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t camera_tuning_update_param(struct sensor_device_s *sen, unsigned long arg)
{
	int32_t  ret = 0;
	struct sensor_user_s *p_user;
	sensor_tuning_data_t tuning_data;
	struct os_dev *dev;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	if (arg == 0UL) {
		sen_err(dev, "%s arg NULL error\n", __func__);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (osal_copy_from_app((void *)&tuning_data, (void __user *)arg,
		sizeof(sensor_tuning_data_t))) {
		sen_err(dev, "%s arg copy error\n", __func__);
		return -ENOMEM;
	}

	osal_mutex_lock(&p_user->ops_mutex);
	if (tuning_data.bus_type == I2C_BUS) {// i2c
		//coverity[cert_str32_c_violation:SUPPRESS]
		ret = camera_i2c_open(sen, tuning_data.bus_num,
				tuning_data.sensor_name, tuning_data.sensor_addr);
		if (ret < 0) {
			sen_err(dev, "%s i2c open error %d\n", __func__, ret);
			osal_mutex_unlock(&p_user->ops_mutex);
			return ret;
		}
	}
	if (p_user->data_init != 0U) {
		camera_sys_lut_free(sen->port);
		common_exit((uint8_t)sen->port);
		p_user->data_init = 0U;
	}
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	ret = camera_sys_tuning_set(sen->port, &tuning_data);
	if (ret < 0) {
		sen_err(dev, "%s set error %d\n", __func__, ret);
		osal_mutex_unlock(&p_user->ops_mutex);
		return ret;
	}
	common_init((uint8_t)sen->port, (uint8_t)tuning_data.mode);
	p_user->data_init = 1U;
	sen_info(dev, "%s done\n", __func__);
	osal_mutex_unlock(&p_user->ops_mutex);
	return ret;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor set ae share flag
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] arg: ae share flag
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t camera_set_ae_share(struct sensor_device_s *sen, unsigned long arg)
{
	struct sensor_user_s *p_user;
	struct os_dev *dev;
	uint32_t ae_share_flag = 0U;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	if (arg == 0UL) {
		sen_err(dev, "%s arg NULL error\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (osal_copy_from_app(&ae_share_flag, (uint32_t *)arg, sizeof(uint32_t)) != 0u) {
		sen_err(dev, "%s get data from user failed", __func__);
		return -ENOMEM;
	}
	osal_mutex_lock(&p_user->ops_mutex);
	sen->param.ae_share_flag = ae_share_flag;

	sen_info(dev, "%s 0x%x done\n", __func__, ae_share_flag);
	osal_mutex_unlock(&p_user->ops_mutex);

	return 0;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor set input param
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] arg: input param struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t camera_set_input_param(struct sensor_device_s *sen, unsigned long arg)
{
	struct sensor_user_s *p_user;
	struct os_dev *dev;
	sensor_input_param_t input_param;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	if (arg == 0UL) {
		sen_err(dev, "%s arg NULL error\n", __func__);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (osal_copy_from_app((void *)&input_param, (void __user *)arg,
		sizeof(sensor_input_param_t))) {
		sen_err(dev, "%s arg copy error\n", __func__);
		return -ENOMEM;
	}
	osal_mutex_lock(&p_user->ops_mutex);
	sen->param.ts_compensate = input_param.ts_compensate;

	sen_info(dev, "%s ts_compensate %d done\n", __func__, sen->param.ts_compensate);
	osal_mutex_unlock(&p_user->ops_mutex);

	return 0;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief sensor init operation real done
 *
 * @param[in] des: sensor device struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void sensor_init_done(struct sensor_device_s *des)
{
	struct sensor_user_s *p_user = &des->muser;

	if (p_user->ev_state == (uint32_t)SEN_EV_STATE_CANCEL)
		p_user->ev_state = (uint32_t)SEN_EV_STATE_DEFAULT;


	return;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief sensor deinit operation real done
 *
 * @param[in] des: sensor device struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void sensor_deinit_done(struct sensor_device_s *des)
{

	return;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief sensor event operation cancel (in mutex lock)
 *
 * @param[in] sen: sensor device struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgrape
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void sensor_ev_cancel(struct sensor_device_s *sen)
{
	struct sensor_user_s *p_user = &sen->muser;
	struct os_dev * dev = &sen->osdev;
	uint32_t i;

	if (p_user->ev_state != (uint32_t)SEN_EV_STATE_DEFAULT) {
		sen_debug(dev, "cancel wake evu %d evk %d\n", p_user->evu_wait, p_user->evk_wait);
		p_user->ev_state = (uint32_t)SEN_EV_STATE_CANCEL;
		for (i = 0U; i < p_user->evu_wait; i++)
			osal_wake_up(&p_user->evu_wq);
		for (i = 0U; i < p_user->evk_wait; i++)
			osal_wake_up(&p_user->evk_wq);
	}

	return;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief sensor event operation nop wakeup(in mutex lock)
 *
 * @param[in] sen: sensor device struct
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void sensor_ev_nop_wake(struct sensor_device_s *sen)
{
	struct sensor_user_s *p_user = &sen->muser;
	struct os_dev * dev = &sen->osdev;
	uint32_t i;

	if (p_user->ev_state != (uint32_t)SEN_EV_STATE_DEFAULT) {
		sen_info(dev, "nop wake %s evu %d\n", g_sen_ev_state_names[p_user->ev_state], p_user->evu_wait);
		p_user->ev_state = (uint32_t)SEN_EV_STATE_NOP_WAKE;
		for (i = 0U; i < p_user->evu_wait; i++)
			osal_wake_up(&p_user->evu_wq);
	}

	return;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief sensor operation user wait (in nutex lock)
 *
 * @param[in] sen: sensor device struct
 * @param[out] ev_info: the opreation info to get
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t sensor_evu_do(struct sensor_device_s *sen, sensor_event_info_t *ev_info)
{
	struct sensor_user_s *p_user = &sen->muser;
	struct os_dev * dev = &sen->osdev;
	int32_t ret;

	p_user->evu_wait++;
	if ((p_user->ev_state == (uint32_t)SEN_EV_STATE_DEFAULT) ||
		(p_user->ev_state == (uint32_t)SEN_EV_STATE_NOP_WAKE) ||
		(p_user->ev_state == (uint32_t)SEN_EV_STATE_CANCEL) ||
		(p_user->ev_state == (uint32_t)SEN_EV_STATE_FINISH)) {
		sen_info(dev, "%s: %s to %s %d", __func__,
			g_sen_ev_state_names[p_user->ev_state],
			g_sen_ev_state_names[SEN_EV_STATE_WAIT],
			p_user->evu_wait);
		p_user->ev_state = (uint32_t)SEN_EV_STATE_WAIT;
	} else {
		sen_info(dev, "%s: %s as wait %d", __func__,
			g_sen_ev_state_names[p_user->ev_state],
			p_user->evu_wait);
	}
	osal_wake_up(&p_user->gev_wq);
	osal_mutex_unlock(&p_user->ops_mutex);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	ret = osal_wait_event_interruptible(p_user->evu_wq,
			((p_user->ev_state == (uint32_t)SEN_EV_STATE_CANCEL) ||
			 (p_user->ev_state == (uint32_t)SEN_EV_STATE_NOP_WAKE) ||
			 (((p_user->ev_state == (uint32_t)SEN_EV_STATE_DOING) ||
			   (p_user->ev_state == (uint32_t)SEN_EV_STATE_DOING_NOWAIT)) &&
			  (p_user->ev_info != NULL))));
	sen_debug(dev, "%s: ev %s wait %d ret %d", __func__,
			g_sen_ev_state_names[p_user->ev_state], p_user->evu_wait, ret);
	osal_mutex_lock(&p_user->ops_mutex);
	p_user->evu_wait--;
	if (ret < 0) {
		/* as cancel break by signal if last */
		//coverity[DEADCODE:SUPPRESS], ## violation reason
		if (p_user->evu_wait == 0U)
			p_user->ev_state = (uint32_t)SEN_EV_STATE_CANCEL;
		return ret;
	}
	if (p_user->ev_state == (uint32_t)SEN_EV_STATE_CANCEL)
		return -ESRCH;
	if (p_user->ev_state == (uint32_t)SEN_EV_STATE_NOP_WAKE)
		return -EAGAIN;
	if (p_user->ev_info == NULL)
		return -EFAULT;

	memcpy(ev_info, &p_user->ev_store, sizeof(sensor_event_info_t));

	return 0;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief sensor operation user done (in nutex lock)
 *
 * @param[in] sen: sensor device struct
 * @param[in] result: operation result: 0-done, others-error
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t sensor_evu_done(struct sensor_device_s *sen, int32_t result)
{
	int32_t ret = 0;
	uint32_t ev_state;
	struct sensor_user_s *p_user = &sen->muser;
	struct os_dev *dev = &sen->osdev;

	ev_state = p_user->ev_state;
	p_user->ev_state = (result == 0) ? (uint32_t)SEN_EV_STATE_DONE : (uint32_t)SEN_EV_STATE_ERROR;

	if (p_user->evk_wait == 0U) {
		sen_info(dev, "%s: %s to %s to %s\n", __func__,
			g_sen_ev_state_names[ev_state],
			g_sen_ev_state_names[p_user->ev_state],
			g_sen_ev_state_names[SEN_EV_STATE_FINISH]);
		p_user->ev_state = (uint32_t)SEN_EV_STATE_FINISH;
		if (ev_state != (uint32_t)SEN_EV_STATE_DOING_NOWAIT)
			ret = -EFAULT;
	} else {
		osal_wake_up(&p_user->evk_wq);
	}

	return ret;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor init operation request
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] arg: operation arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
int32_t camera_init_req(struct sensor_device_s *sen, unsigned long arg)
{
	int32_t ret = 0;
	struct sensor_user_s *p_user;
	struct os_dev *dev;
	uint32_t timeout_ms = 0U, wait = 0U;

	/**
	 * @var g_sen_pre_state_names
	 * sensor pre state name string array
	 */
	static const char *g_sen_pre_state_names[] = SENSOR_PRE_STATE_NAMES;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	if (arg != 0UL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if (osal_copy_from_app(&timeout_ms, (uint32_t *)arg, sizeof(uint32_t)) != 0u) {
			sen_err(dev, "%s get data from user failed", __func__);
			return -ENOMEM;
		}
	}
	osal_mutex_lock(&p_user->ops_mutex);
	if (p_user->init_cnt == 0U) {
		if (p_user->pre_state == (uint32_t)SEN_PRE_STATE_DEFAULT) {
			p_user->pre_state = (uint32_t)SEN_PRE_STATE_INITING;
			sen_info(dev, "%s cmd: %s", __func__,
				g_sen_pre_state_names[p_user->pre_state]);
		} else if (p_user->pre_state == (uint32_t)SEN_PRE_STATE_INITING) {
			wait = 1;
		} else {
			sen_info(dev, "%s cmd: %s ignore", __func__,
				g_sen_pre_state_names[p_user->pre_state]);
			ret = -EACCES;
		}
	} else {
		sen_info(dev, "%s cmd: %s ignore", __func__,
			g_sen_pre_state_names[p_user->pre_state]);
			ret = -EACCES;
	}
	/* init count here if nowait ignore */
	if ((wait == 0U) && (ret < 0))
		p_user->init_cnt++;
	osal_mutex_unlock(&p_user->ops_mutex);
	if (wait != 0U) {
		p_user->pre_done = (bool)false;
		if (timeout_ms != 0U) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			osal_wait_event_interruptible_timeout(p_user->pre_wq,
				p_user->pre_done, timeout_ms);
		} else {
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			osal_wait_event_interruptible(p_user->pre_wq, p_user->pre_done);
		}
		osal_mutex_lock(&p_user->ops_mutex);
		if ((p_user->init_cnt == 0U) &&
			(p_user->pre_state == (uint32_t)SEN_PRE_STATE_DEFAULT)) {
			p_user->pre_state = (uint32_t)SEN_PRE_STATE_INITING;
			sen_info(dev, "%s cmd: wait & %s", __func__,
			       g_sen_pre_state_names[p_user->pre_state]);
		} else {
			sen_info(dev, "%s cmd: wait & ignore", __func__);
			/* wake up nex wait if need when ignore */
			osal_wake_up(&p_user->pre_wq);
			ret = -EACCES;
		}
		/* init count here if wait&ignore */
		if (ret < 0)
			p_user->init_cnt++;
		osal_mutex_unlock(&p_user->ops_mutex);
	}

	return ret;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor init operation result
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] arg: operation arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t camera_init_result(struct sensor_device_s *sen, unsigned long arg)
{
	int32_t ret = 0;
	struct sensor_user_s *p_user;
	struct os_dev *dev;
	uint32_t result = 0U, wake = 0U;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	if (arg == 0UL) {
		sen_err(dev, "%s arg NULL error\n", __func__);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (osal_copy_from_app(&result, (uint32_t *)arg, sizeof(uint32_t)) != 0U) {
		sen_err(dev, "%s get data from user failed", __func__);
		return -EFAULT;
	}
	osal_mutex_lock(&p_user->ops_mutex);
	if ((p_user->init_cnt == 0U) &&
		(p_user->pre_state == (uint32_t)SEN_PRE_STATE_INITING)) {
		if (result != 0U) {
			p_user->pre_state = (uint32_t)SEN_PRE_STATE_DEFAULT;
		} else {
			sensor_init_done(sen);
			p_user->pre_state = (uint32_t)SEN_PRE_STATE_INITED;
		}
		wake = 1U;
	}
	/* init count here if real and result done */
	if (result == 0U) {
		p_user->init_cnt ++;
	}
	osal_mutex_unlock(&p_user->ops_mutex);
	if (wake != 0U) {
		sen_info(dev, "%s cmd: %s wake", __func__,
				(result != 0U) ? "invalid" : "done");
		p_user->pre_done = (bool)true;
		osal_wake_up(&p_user->pre_wq);
	} else {
		sen_info(dev, "%s cmd: %s ignore", __func__,
				(result != 0U) ? "invalid" : "done");
	}

	return ret;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor deinit operation request and done
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] arg: operation arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t camera_deinit_req(struct sensor_device_s *sen, unsigned long arg)
{
	int32_t ret = 0;
	struct sensor_user_s *p_user;
	struct os_dev *dev;
	int32_t through = 0;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	if (arg != 0U) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if (osal_copy_from_app(&through, (uint32_t *)arg, sizeof(uint32_t)) != 0u) {
			sen_err(dev, "%s get data from user failed", __func__);
			return -EFAULT;
		}
	}
	osal_mutex_lock(&p_user->ops_mutex);
	if (through != 0) {
		p_user->init_cnt = 0U;
	} else if (p_user->init_cnt > 0U) {
		p_user->init_cnt--;
	} else {
		ret = 0;
	}
	sen_info(dev, "%s cmd: %u %s", __func__, p_user->init_cnt,
		(p_user->init_cnt != 0U) ? "ignore" : "real");
	if (p_user->init_cnt == 0U) {
		if (p_user->start_cnt > 0U) {
			sensor_streaming_do(sen, 0);
			p_user->start_cnt = 0U;
		}
		sensor_ev_cancel(sen);
		p_user->pre_state = (uint32_t)SEN_PRE_STATE_DEFAULT;
		if (p_user->data_init != 0U) {
			camera_sys_lut_free(sen->port);
			common_exit((uint8_t)sen->port);
			p_user->data_init = 0U;
		}
		sensor_deinit_done(sen);
	} else {
		sensor_ev_nop_wake(sen);
		ret = -EACCES;
	}
	osal_mutex_unlock(&p_user->ops_mutex);

	return ret;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor start as stream on
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] arg: operation arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t camera_start(struct sensor_device_s *sen, unsigned long arg)
{
	int32_t ret = 0;
	struct sensor_user_s *p_user;
	struct os_dev *dev;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	osal_mutex_lock(&p_user->ops_mutex);

	if (p_user->start_cnt == 0u)
		ret = sensor_stream_reg_do(sen, 1);

	if (ret < 0) {
		sen_err(dev, "%s error %d\n", __func__, ret);
	} else {
		if (p_user->start_cnt == 0u)
			sen_info(dev, "%s real done\n", __func__);
		else
			sen_debug(dev, "%s %d done\n", __func__, p_user->start_cnt);
		p_user->start_cnt++;
	}

	osal_mutex_unlock(&p_user->ops_mutex);

	return ret;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor stop as stream off
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] arg: operation arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t camera_stop(struct sensor_device_s *sen, unsigned long arg)
{
	int32_t ret = 0;
	struct sensor_user_s *p_user;
	struct os_dev *dev;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	osal_mutex_lock(&p_user->ops_mutex);

	if (p_user->start_cnt == 1u) {
		/* wait fe & real stop */
		sensor_frame_end_stop_wait(sen);
		ret = sensor_stream_reg_do(sen, 0);
	}

	if (ret < 0) {
		sen_err(dev, "%s error %d\n", __func__, ret);
	} else {
		if (p_user->start_cnt == 1u)
			sen_info(dev, "%s real done\n", __func__);
		else
			sen_debug(dev, "%s %d done\n", __func__, p_user->start_cnt - 1u);
		p_user->start_cnt--;
	}

	osal_mutex_unlock(&p_user->ops_mutex);

	return ret;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor event call wait
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] arg: operation arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t camera_event_get(struct sensor_device_s *sen, unsigned long arg)
{
	int32_t ret = 0;
	struct sensor_user_s *p_user;
	struct os_dev *dev;
	sensor_event_info_t ev_info;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;


	if (arg == 0UL) {
		sen_err(dev, "%s arg NULL error\n", __func__);
		return -EINVAL;

	}
	osal_mutex_lock(&p_user->ops_mutex);


	ret = sensor_evu_do(sen, &ev_info);
	if (ret == 0) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		if (osal_copy_to_app((void __user *)arg, (void *)&ev_info, sizeof(sensor_event_info_t)) != 0U) {
			sen_err(dev, "%s ev_info to user %pK error", __func__, (void __user *)arg);
			ret = -EFAULT;
		}
		sen_debug(dev, "%s ev %d:%d\n", __func__, ev_info.type, ev_info.data);
	} else {
		sen_debug(dev, "%s ev get %d\n", __func__, ret);
	}

	osal_mutex_unlock(&p_user->ops_mutex);

	return ret;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor event operation done and put status
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] arg: operation arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t camera_event_put(struct sensor_device_s *sen, unsigned long arg)
{
	int32_t ret = 0, result = 0;
	struct sensor_user_s *p_user;
	struct os_dev *dev;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	if (arg == 0UL) {
		sen_err(dev, "%s arg NULL error\n", __func__);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if (osal_copy_from_app(&result, (uint32_t *)arg, sizeof(uint32_t)) != 0U) {
		sen_err(dev, "%s get data from user failed", __func__);
		return -EFAULT;
	}
	osal_mutex_lock(&p_user->ops_mutex);

	ret = sensor_evu_done(sen, result);

	sen_debug(dev, "%s ev %d:%d %s%s\n", __func__,
		(p_user->ev_info != NULL) ? (p_user->ev_store.type) : -1,
		(p_user->ev_info != NULL) ? (p_user->ev_store.data) : -1,
		(result == 0) ? "done" : "error",
		(ret == 0) ? "" : " failed");

	osal_mutex_unlock(&p_user->ops_mutex);

	return ret;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera sensor update ae info
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] arg: operation arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t camera_update_ae_info(struct sensor_device_s *sen, unsigned long arg)
{
	struct sensor_user_s *p_user;
	struct os_dev *dev;
	uint32_t timeout = 0U;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	if (arg == 0UL) {
		sen_err(dev, "%s arg NULL error\n", __func__);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (osal_copy_from_app((void *)&timeout, (void __user *)arg, sizeof(uint32_t))) {
		sen_err(dev, "%s arg copy error\n", __func__);
		return -ENOMEM;
	}
	osal_mutex_lock(&p_user->ops_mutex);

	sen_info(dev, "%s done\n", __func__);
	osal_mutex_unlock(&p_user->ops_mutex);

	return 0;
}

/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera set intrinsic param
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] arg: operation arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t camera_set_intrinsic_param(struct sensor_device_s *sen,
		unsigned long arg)
{
	int32_t ret = 0;
	struct sensor_user_s *p_user;
	struct os_dev *dev;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (osal_copy_from_app((void *)&sen->user_info,
		(void __user *)arg, sizeof(struct cam_usr_info_s))) {
		sen_err(dev, "%s port %d error\n", __func__, sen->port);
		ret = -EINVAL;
	}

	p_user->devflag = 1;
	osal_wake_up(&(p_user->usr_info_wq));
	sen_info(dev, "%s port %d done\n", __func__, sen->port);

	return ret;
}


/**
 * @NO{S10E02C08}
 * @ASIL{B}
 * @brief camera get intrinsic param
 *
 * @param[in] sen: camera sensor device struct
 * @param[in] arg: operation arg
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t camera_get_intrinsic_param(struct sensor_device_s *sen,
		unsigned long arg)
{
	int32_t ret = 0;
	struct sensor_user_s *p_user;
	struct os_dev *dev;
	struct sensor_param_s *pa;
	int32_t iparam_timeout_ms;

	if (sen == NULL)
		return -ENODEV;
	p_user = &sen->muser;
	dev = &sen->osdev;
	pa = &sen->param;

	if (p_user->devflag == 0u) {
		iparam_timeout_ms = pa->iparam_timeout_ms;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		ret = osal_wait_event_interruptible_timeout(p_user->usr_info_wq,
			p_user->devflag, iparam_timeout_ms);
		if (p_user->devflag == 0u) {
			sen_warn(dev, "%s wait %dms for ready ret %d\n",
						__func__, iparam_timeout_ms, ret);
			return -EAGAIN;
		}
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (copy_to_user((void __user *)arg,
		(void *)&sen->user_info, sizeof(struct cam_usr_info_s))) {
		sen_err(dev, "%s port %d error\n", __func__, sen->port);
		return -EINVAL;
	}

	sen_info(dev, "%s port %d done\n", __func__, sen->port);
	return 0;
}
