/**
 * @file: vio_debug_api.c
 * @
 * @NO{S09E05C03}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "vio_node_api.h"
#include "vio_chain_api.h"
#include "hobot_vpf_ops.h"
#include "hobot_vpf_manager.h"
#include "vio_debug_api.h"
#ifdef  __QNX__
#include <sys/neutrino.h>
#include <sys/trace.h>
#endif

#ifdef ENABLE_VIOTRACE
#define CREATE_TRACE_POINTS
#include "vio_trace.h"
#endif

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Calculate frame delay
 * @param[in] *fdelay: point to struct frame_delay instance;
 * @param[in] *frameid: point to struct frame_id_desc instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void frame_delay_calcalate(struct frame_delay *fdelay, struct frame_id_desc *frameid)
{
	u64 timestamps;

	timestamps = osal_time_get_ns();
	fdelay->cur_delay_ns = (u32)(timestamps - frameid->timestamps);
	if (fdelay->min_delay_ns == 0u || fdelay->min_delay_ns > fdelay->cur_delay_ns)
		fdelay->min_delay_ns = fdelay->cur_delay_ns;

	if (fdelay->max_delay_ns == 0u || fdelay->max_delay_ns < fdelay->cur_delay_ns)
		fdelay->max_delay_ns = fdelay->cur_delay_ns;

	if (fdelay->avg_delay_ns == 0U)
		fdelay->avg_delay_ns = fdelay->cur_delay_ns;
	else
		fdelay->avg_delay_ns = (fdelay->avg_delay_ns * fdelay->fcount + fdelay->cur_delay_ns) /
			(fdelay->fcount + 1u);

	fdelay->fcount++;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Calculate IP loading
 * @param[in] *loading: point to struct vio_hw_loading instance;
 * @param[in] *frameid: point to struct frame_id_desc instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void vio_loading_calculate(struct vio_hw_loading *loading, enum vio_stat_type stype)
{
	u64 fe_timestamp = 0;
	u64 stop_timestamp = 0;

	if (vpf_get_debug_en() == 0)
		return;

	if (loading == NULL) {
		vio_err("%s: loading is null\n", __func__);
		return;
	}
	switch (stype) {
	case STAT_FS:
		loading->pre_fs_timestamp = osal_time_get_ns();
		break;
	case STAT_FE:
		if (osal_atomic_read(&loading->enable_loading) == 1) {
			fe_timestamp = osal_time_get_ns();
			if (loading->start_timestamp < loading->pre_fs_timestamp)
				loading->loading_time += fe_timestamp - loading->pre_fs_timestamp;
			else
				loading->loading_time += fe_timestamp - loading->start_timestamp;
		}
		loading->pre_fs_timestamp = 0;
		break;
	case STAT_QB:
		loading->loading_time = 0;
		loading->start_timestamp = osal_time_get_ns();
		osal_atomic_set(&loading->enable_loading, 1);
		break;
	case STAT_DQ:
		osal_atomic_set(&loading->enable_loading, 0);
		stop_timestamp = osal_time_get_ns();
		if (loading->pre_fs_timestamp != 0u) {
			if (loading->start_timestamp < loading->pre_fs_timestamp)
				loading->loading_time += stop_timestamp - loading->pre_fs_timestamp;
			else
				loading->loading_time += stop_timestamp - loading->start_timestamp;
		}
		loading->loading_value = (u32)(loading->loading_time *
			10000u / (stop_timestamp - loading->start_timestamp));
		break;
	default:
		vio_err("%s: wrong stype %d\n", __func__, stype);
		break;
	}
}
EXPORT_SYMBOL(vio_loading_calculate);

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Calculate fps in 1s
 * @param[in] *vdev: point to struct vio_subdev instance;
 * @param[in] *frameid: point to struct frame_id_desc instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS] # sys debug interface
void vio_fps_calculate(struct frame_debug *fdebug, struct frame_id_desc *frameid)
{
	u8 type;
	osal_time_t ts;
	struct id_set *idset;

	if (vpf_get_debug_en() == 0)
		return;

	if (fdebug == NULL || frameid == NULL) {
		vio_err("%s: fdebug is 0x%pK and frameid is 0x%pK\n", __func__, fdebug, frameid);
		return;
	}

	if (frameid->timestamps == 0u) {
		osal_time_get(&ts);
		frameid->tv_sec = (u64)ts.tv_sec;
	}

	fdebug->fps.cur_frame_count++;
	if (frameid->tv_sec < fdebug->fps.last_time) {
		vio_warn("[S%d][N%d][ch%d] %s: cur sec < last sec, timestamps abnormal\n",
			fdebug->idset.flow_id, fdebug->idset.module_id, fdebug->idset.chn_id, __func__);
		fdebug->fps.last_time = frameid->tv_sec;
	}

	if (frameid->tv_sec > fdebug->fps.last_time) {
		fdebug->fps.last_frame_count = fdebug->fps.cur_frame_count;
		fdebug->fps.last_time = frameid->tv_sec;
		fdebug->fps.cur_frame_count = 0;
		fdebug->fps.last_update = 1;
	}
	fdebug->fcount++;
	fdebug->frame_id = frameid->frame_id;

	if (fdebug->init_timestamps == 0u)
		fdebug->init_timestamps = osal_time_get_ns();

	frame_delay_calcalate(&fdebug->fdelay, frameid);

	idset = &fdebug->idset;
	if (idset->chn_id < VNODE_ID_CAP)
		type = FS_EVENT;
	else
		type = FE_EVENT;

#ifdef __QNX__
	if (vpf_get_debug_en() == 2) {
		(void)trace_logf((int32_t)_NTO_TRACE_USERFIRST , "[vps frmae info] flow_id: %d, module_id: %d, chnid: %d, type: %d, frame_id: %d, timestamps: %lld, ts: %lld",
		(u8)idset->flow_id, (u8)(idset->module_id << 4 | idset->hw_id), (u8)idset->chn_id, type,
							fdebug->frame_id, frameid->timestamps, osal_time_get_ns());
	}
#endif
#ifdef ENABLE_VIOTRACE
	trace_vio_frame_info((u8)(idset->module_id << 4 | idset->hw_id), type,
						(u8)idset->flow_id, (u8)idset->chn_id,
						fdebug->frame_id, frameid->timestamps);
#endif
}
EXPORT_SYMBOL(vio_fps_calculate);

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Calculate frame drop fps
 * @param[in] *fdebug: point to struct frame_debug instance;
 * @param[in] drop_type: drop type;
 * @param[in] *frameid: point to struct frame_id_desc instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void vio_drop_calculate(struct frame_debug *fdebug, enum vio_drop_type drop_type,
	struct frame_id_desc *frameid)
{
	struct frame_drop_stats *drop_stats;
	struct id_set *idset;

	if (vpf_get_debug_en() == 0)
		return;

	if (fdebug == NULL || frameid == NULL) {
		vio_err("%s: fdebug or frameid is null\n", __func__);
		return;
	}

	if (drop_type >= DROP_TYPE_NUM) {
		vio_err("%s: wrong input parameters drop_type(%d)", __func__, drop_type);
		return;
	}

	drop_stats = &fdebug->drop_stats[drop_type];
	drop_stats->drop_count++;
	drop_stats->last_drop_id = frameid->frame_id;
	drop_stats->last_timestamps = drop_stats->cur_timestamps;
	drop_stats->cur_timestamps = osal_time_get_ns();

	idset = &fdebug->idset;
#ifdef __QNX__
	if (vpf_get_debug_en() == 2) {
		(void)trace_logf((int32_t)_NTO_TRACE_USERFIRST , "[vps frmae info] flow_id: %d, module_id: %d, chnid: %d, type: %d, frame_id: %d, timestamps: %lld, ts: %lld",
		(u8)idset->flow_id, (u8)(idset->module_id << 4 | idset->hw_id), (u8)idset->chn_id, DROP_EVENT,
							fdebug->frame_id, frameid->timestamps, osal_time_get_ns());
	}
#endif
#ifdef ENABLE_VIOTRACE
	trace_vio_frame_info((u8)(idset->module_id << 4 | idset->hw_id), DROP_EVENT,
						(u8)idset->flow_id, (u8)idset->chn_id,
						fdebug->frame_id, frameid->timestamps);
#endif

}
EXPORT_SYMBOL(vio_drop_calculate);

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief IP driver call this function to store frame id and current timestamps
 * @param[in] flow_id: pipeline id;
 * @param[in] stat_type: statistics type;
 * @param[in] frameid: frame id;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void vio_set_stat_info(u32 flow_id, u32 module_id, enum vio_stat_type stype, u32 frameid)
{
	u32 index;
	struct vio_chain *chain;
	struct module_stat *mstat;
	osal_time_t ts;

	if (vpf_get_debug_en() == 0)
		return;

	chain = vio_get_chain(flow_id);
	if (chain == NULL)
		return;

	if (module_id >= MODULE_NUM || stype >= STAT_NUM) {
		vio_err("%s: wrong input parameters module_id(%d) and stype(%d)", __func__, module_id, stype);
		return;
	}

	if (frameid == 0u) {
		chain->info_idx[module_id][stype]++;
		index = chain->info_idx[module_id][stype] % MAX_DELAY_FRAMES;
		mstat = &chain->mstat[module_id][index];
		mstat->sinfo[stype].frameid = index;
	} else {
		index = frameid % MAX_DELAY_FRAMES;
		mstat = &chain->mstat[module_id][index];
		mstat->sinfo[stype].frameid = frameid;
		chain->info_idx[module_id][stype] = frameid;
	}

	osal_time_get(&ts);
	mstat->sinfo[stype].tv_sec = (u64)ts.tv_sec;
	mstat->sinfo[stype].tv_usec = ts.tv_nsec / 1000u;
}
EXPORT_SYMBOL(vio_set_stat_info);

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Record 1S fps information
 * @param[in] *buf: store statistic string;
 * @param[in] size: buffer length;
 * @param[in] flowid_mask: flow id mask;
 * @retval string length
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS] # sys debug interface
s32 vio_fps_snapshot(char* buf, size_t size, u64 flowid_mask)
{
	u32 i, j, k;
	u32 flow_id;
	s32 len;
	size_t offset = 0;
	struct vio_node *vnode;
	struct vio_node_mgr *vnode_mgr;
	struct vio_chain *vchain;
	struct frame_debug *fdebug;

	for (flow_id = 0; flow_id < VIO_MAX_STREAM; flow_id++) {
		if ((((u64)1u << flow_id) & flowid_mask) == 0u)
			continue;
		vchain = vio_get_chain(flow_id);
		if (vchain == NULL)
			continue;

		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], size - offset,
					"-------------------------------------------------------------------\n");
		offset += (size_t)len;
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], size - offset,
					"                              Flow%d FPS                            \n", flow_id);
		offset += (size_t)len;
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], size - offset,
					"-------------------------------------------------------------------\n");
		offset += (size_t)len;

		for (i = 0; i < MODULE_NUM; i++) {
			vnode_mgr = &vchain->vnode_mgr[i];
			for (j = 0; j < MAX_VNODE_NUM; j++) {
				vnode = vnode_mgr->vnode[j];
				if (vnode == NULL || !osal_test_bit((u32)VIO_NODE_START, &vnode->state))
					continue;

				if (size <= offset)
					break;
				//coverity[cert_err33_c_violation:SUPPRESS]
				len = snprintf(&buf[offset], size - (size_t)offset,
							"%6s ctx%2d: | ", vnode->name, vnode->ctx_id);
				offset += (size_t)len;
				for (k = 0; k < MAXIMUM_CHN; k++) {
					if ((vnode->active_ich & ((u32)1u << k)) == 0u)
						continue;
					fdebug = &vnode->ich_subdev[k]->fdebug;

					if (size <= offset)
						break;
					//coverity[cert_err33_c_violation:SUPPRESS]
					len = snprintf(&buf[offset], size - offset,
								"ich%d %3d | ", k, fdebug->fps.last_frame_count);
					offset += (size_t)len;
				}
				for (k = 0; k < MAXIMUM_CHN; k++) {
					if ((vnode->active_och & ((u32)1u << k)) == 0u)
						continue;
					fdebug = &vnode->och_subdev[k]->fdebug;

					if (size <= offset)
						break;
					//coverity[cert_err33_c_violation:SUPPRESS]
					len = snprintf(&buf[offset], size - offset,
								"och%d %3d | ", k, fdebug->fps.last_frame_count);
					offset += (size_t)len;
				}

				if (size <= offset)
					break;
				//coverity[cert_err33_c_violation:SUPPRESS]
				len = snprintf(&buf[offset], size - (size_t)offset, "\n");
				offset += (size_t)len;
			}
		}
	}

	for (flow_id = 0; flow_id < VIO_MAX_STREAM; flow_id++) {
		if ((((u64)1u << flow_id) & flowid_mask) == 0u)
			continue;
		vchain = vio_get_chain(flow_id);
		if (vchain == NULL)
			continue;

		for (i = 0; i < MODULE_NUM; i++) {
			vnode_mgr = &vchain->vnode_mgr[i];
			for (j = 0; j < MAX_VNODE_NUM; j++) {
				vnode = vnode_mgr->vnode[j];
				if (vnode == NULL || !osal_test_bit((u32)VIO_NODE_START, &vnode->state))
					continue;

				for (k = 0; k < MAXIMUM_CHN; k++) {
					if ((vnode->active_ich & ((u32)1u << k)) == 0u)
						continue;
					fdebug = &vnode->ich_subdev[k]->fdebug;
					if (fdebug->fps.last_update == 0u)
						fdebug->fps.last_frame_count = 0;
					fdebug->fps.last_update = 0;
				}

				for (k = 0; k < MAXIMUM_CHN; k++) {
					if ((vnode->active_och & ((u32)1u << k)) == 0u)
						continue;
					fdebug = &vnode->och_subdev[k]->fdebug;
					if (fdebug->fps.last_update == 0u)
						fdebug->fps.last_frame_count = 0;
					fdebug->fps.last_update = 0;
				}
			}
		}
	}

	return (s32)offset;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Record fps statistic;
 * @param[in] *buf: store statistic string;
 * @param[in] size: buffer length;
 * @param[in] flowid_mask: flow id mask;
 * @retval string length
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS] # sys debug interface
s32 vio_fps_stats(char* buf, size_t size, u64 flowid_mask)
{
	u32 i, j, k;
	u32 flow_id;
	u32 avg_fps = 0, cur_fps = 0;
	u64 cur_timestamps, dura_timestamps;
	s32 len;
	size_t offset = 0;
	struct vio_node *vnode;
	struct vio_node_mgr *vnode_mgr;
	struct vio_chain *vchain;
	struct frame_debug *fdebug;

	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], size - offset,
				"-------------------------------------------------------------------\n");
	offset += (size_t)len;
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], size - offset,
				"%-10s%-10s%-10s%-5s%10s%10s%10s\n",
				"flowid", "module", "ctx_id", "chn", "fcount", "avg_fps", "cur_fps");
	offset += (size_t)len;
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], size - offset,
				"-------------------------------------------------------------------\n");
	offset += (size_t)len;

	cur_timestamps = osal_time_get_ns();
	for (flow_id = 0; flow_id < VIO_MAX_STREAM; flow_id++) {
		if ((((u64)1u << flow_id) & flowid_mask) == 0u)
			continue;
		vchain = vio_get_chain(flow_id);
		if (vchain == NULL)
			continue;

		for (i = 0; i < MODULE_NUM; i++) {
			vnode_mgr = &vchain->vnode_mgr[i];
			for (j = 0; j < MAX_VNODE_NUM; j++) {
				vnode = vnode_mgr->vnode[j];
				if (vnode == NULL || !osal_test_bit((u32)VIO_NODE_START, &vnode->state))
					continue;

				if (size <= offset)
					break;
				//coverity[cert_err33_c_violation:SUPPRESS]
				len = snprintf(&buf[offset], size - offset,
							"%-10d%-10s%-10d\n", flow_id, vnode->name, vnode->ctx_id);
				offset += (size_t)len;
				for (k = 0; k < 16u; k++) {
					if (k < MAXIMUM_CHN) {
						if ((vnode->active_ich & ((u32)1u << k)) == 0u)
							continue;
						fdebug = &vnode->ich_subdev[k]->fdebug;
					} else {
						if ((vnode->active_och & ((u32)1u << (k - MAXIMUM_CHN))) == 0u)
							continue;
						fdebug = &vnode->och_subdev[k - MAXIMUM_CHN]->fdebug;
					}

					if (size <= offset)
						break;
					//coverity[cert_err33_c_violation:SUPPRESS]
					len = snprintf(&buf[offset], size - offset,
								"%-10s%-10s%-10s", " ", " ", " ");
					offset += (size_t)len;

					dura_timestamps = cur_timestamps - fdebug->init_timestamps;
					if (dura_timestamps != 0u)
						avg_fps = (u32)((u64)fdebug->fcount * (u64)1000000000000ULL / dura_timestamps);

					dura_timestamps = fdebug->fps.cur_timestamps - fdebug->fps.last_timestamps;
					if (dura_timestamps != 0u)
						cur_fps = (u32)((u64)1000000000000ULL / dura_timestamps);

					if (size <= offset)
						break;
					//coverity[cert_err33_c_violation:SUPPRESS]
					len = snprintf(&buf[offset], size - offset,
								"%-5d%10d%6d.%03d%6d.%03d\n", k, fdebug->fcount,
								avg_fps / 1000u, avg_fps % 1000u, cur_fps / 1000u, cur_fps % 1000u);
					offset += (size_t)len;
				}

				if (size <= offset)
					break;
				//coverity[cert_err33_c_violation:SUPPRESS]
				len = snprintf(&buf[offset], size - offset, "\n");
				offset += (size_t)len;
			}
		}
	}

	return (s32)offset;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Record delay statistic;
 * @param[in] *buf: store statistic string;
 * @param[in] size: buffer length;
 * @param[in] flowid_mask: flow id mask;
 * @retval string length
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS] # sys debug interface
s32 vio_delay_stats(char* buf, size_t size, u64 flowid_mask)
{
	u32 i, j, k;
	u32 flow_id;
	s32 len;
	size_t offset = 0;
	struct vio_node *vnode;
	struct vio_node_mgr *vnode_mgr;
	struct vio_chain *vchain;
	struct frame_debug *fdebug;

	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], size - offset,
				"---------------------------------------------------------------------------------------\n");
	offset += (size_t)len;
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], size - offset,
				"%-10s%-10s%-10s%-5s%13s%13s%13s%13s\n",
				"flowid", "module", "ctx_id", "chn", "cur_delay_ms", "min_delay_ms", "avg_delay_ms", "max_delay_ms");
	offset += (size_t)len;
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], size - offset,
				"---------------------------------------------------------------------------------------\n");
	offset += (size_t)len;

	for (flow_id = 0; flow_id < VIO_MAX_STREAM; flow_id++) {
		if ((((u64)1u << flow_id) & flowid_mask) == 0u)
			continue;
		vchain = vio_get_chain(flow_id);
		if (vchain == NULL)
			continue;

		for (i = 0; i < MODULE_NUM; i++) {
			vnode_mgr = &vchain->vnode_mgr[i];
			for (j = 0; j < MAX_VNODE_NUM; j++) {
				vnode = vnode_mgr->vnode[j];
				if (vnode == NULL || !osal_test_bit((u32)VIO_NODE_START, &vnode->state))
					continue;

				if (size <= offset)
					break;
				//coverity[cert_err33_c_violation:SUPPRESS]
				len = snprintf(&buf[offset], size - offset,
							"%-10d%-10s%-10d\n", flow_id, vnode->name, vnode->ctx_id);
				offset += (size_t)len;
				for (k = 0; k < 16u; k++) {
					if (k < MAXIMUM_CHN) {
						if ((vnode->active_ich & ((u32)1u << k)) == 0u)
							continue;
						fdebug = &vnode->ich_subdev[k]->fdebug;
					} else {
						if ((vnode->active_och & ((u32)1u << (k - MAXIMUM_CHN))) == 0u)
							continue;
						fdebug = &vnode->och_subdev[k - MAXIMUM_CHN]->fdebug;
					}

					if (size <= offset)
						break;
					//coverity[cert_err33_c_violation:SUPPRESS]
					len = snprintf(&buf[offset], size - offset,
								"%-10s%-10s%-10s", " ", " ", " ");
					offset += (size_t)len;

					if (size <= offset)
						break;
					//coverity[cert_err33_c_violation:SUPPRESS]
					len = snprintf(&buf[offset], size - offset,
								"%-5d%13d%13d%13lld%13d\n", k, fdebug->fdelay.cur_delay_ns / 1000000u,
								fdebug->fdelay.min_delay_ns / 1000000u, fdebug->fdelay.avg_delay_ns / 1000000u,
								fdebug->fdelay.max_delay_ns / 1000000u);
					offset += (size_t)len;
				}

				if (size <= offset)
					break;
				//coverity[cert_err33_c_violation:SUPPRESS]
				len = snprintf(&buf[offset], size - offset, "\n");
				offset += (size_t)len;
			}
		}
	}

	return (s32)offset;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Record frame drop statistic;
 * @param[in] *buf: store statistic string;
 * @param[in] size: buffer length;
 * @param[in] flowid_mask: flow id mask;
 * @retval string length
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS] # sys debug interface
s32 vio_drop_stats(char* buf, size_t size, u64 flowid_mask)
{
	u32 i, j, k, m;
	u32 flow_id;
	u32 avg_fps = 0, cur_fps = 0;
	u64 cur_timestamps, dura_timestamps;
	char *drop_name[DROP_TYPE_NUM] = {"hw drop", "sw drop", "user drop"};
	s32 len;
	size_t offset = 0;
	struct vio_node *vnode;
	struct vio_node_mgr *vnode_mgr;
	struct vio_chain *vchain;
	struct frame_debug *fdebug;

	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], size - offset,
				"------------------------------------------------------------------------------\n");
	offset += (size_t)len;
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], size - offset,
				"%-10s%-10s%-10s%-5s%-10s%10s%10s%10s\n",
				"flowid", "module", "ctx_id", "chn", "drop_type", "drop_cnt", "avg_fps", "cur_fps");
	offset += (size_t)len;
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], size - offset,
				"------------------------------------------------------------------------------\n");
	offset += (size_t)len;
	cur_timestamps = osal_time_get_ns();
	for (flow_id = 0; flow_id < VIO_MAX_STREAM; flow_id++) {
		if ((((u64)1u << flow_id) & flowid_mask) == 0u)
			continue;
		vchain = vio_get_chain(flow_id);
		if (vchain == NULL)
			continue;

		for (i = 0; i < MODULE_NUM; i++) {
			vnode_mgr = &vchain->vnode_mgr[i];
			for (j = 0; j < MAX_VNODE_NUM; j++) {
				vnode = vnode_mgr->vnode[j];
				if (vnode == NULL || !osal_test_bit((u32)VIO_NODE_START, &vnode->state))
					continue;

				if (size <= offset)
					break;
				//coverity[cert_err33_c_violation:SUPPRESS]
				len = snprintf(&buf[offset], size - offset,
							"%-10d%-10s%-10d\n", flow_id, vnode->name, vnode->ctx_id);
				offset += (size_t)len;
				for (k = 0; k < MAXIMUM_CHN; k++) {
					if ((vnode->active_och & ((u32)1u << k)) == 0u)
						continue;
					fdebug = &vnode->och_subdev[k]->fdebug;

					for (m = 0; m < (u32)DROP_TYPE_NUM; m++) {
						if (size <= offset)
							break;
						//coverity[cert_err33_c_violation:SUPPRESS]
						len = snprintf(&buf[offset], size - offset,
									"%-10s%-10s%-10s", " ", " ", " ");
						offset += (size_t)len;

						dura_timestamps = cur_timestamps - fdebug->init_timestamps;
						if (dura_timestamps != 0u)
							avg_fps = (u32)((u64)fdebug->drop_stats[m].drop_count *
											(u64)1000000000000ULL / dura_timestamps);

						dura_timestamps = fdebug->drop_stats[m].cur_timestamps - fdebug->drop_stats[m].last_timestamps;
						if (dura_timestamps != 0u)
							cur_fps = (u32)((u64)1000000000000ULL / dura_timestamps);

						if (size <= offset)
							break;
						//coverity[cert_err33_c_violation:SUPPRESS]
						len = snprintf(&buf[offset], size - offset,
									"%-5d%-10s%10d%6d.%03d%6d.%03d\n", k, drop_name[m],
									fdebug->drop_stats[m].drop_count, avg_fps / 1000u, avg_fps % 1000u,
									cur_fps / 1000u, cur_fps % 1000u);
						offset += (size_t)len;
						cur_fps = 0;
					}
				}

				if (size <= offset)
					break;
				//coverity[cert_err33_c_violation:SUPPRESS]
				len = snprintf(&buf[offset], size - offset, "\n");
				offset += (size_t)len;
			}
		}
	}

	return (s32)offset;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Record frame manager statistic;
 * @param[in] *buf: store statistic string;
 * @param[in] head_index: head index;
 * @param[in] size: buffer length;
 * @param[in] flowid_mask: flow id mask;
 * @retval string length
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS] # sys debug interface
s32 vio_fmgr_stats(char* buf, size_t size, u32 head_index, u64 flowid_mask)
{
	u32 i, j, k;
	u32 flow_id;
	s32 len;
	size_t offset = 0;
	struct vio_node *vnode;
	struct vio_node_mgr *vnode_mgr;
	struct vio_chain *vchain;
	struct vio_framemgr *framemgr;

	if (head_index == 0u) {
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], size - offset,
					"----------------------------------------------------------\n");
		offset += (size_t)len;
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], size - offset,
					"%-10s%-10s%-4s%-4s%6s%6s%6s%6s%6s\n",
					"flowid", "module", "cid", "chn", "FREE", "REQ", "PRO", "COM", "USED");
		offset += (size_t)len;
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], size - offset,
					"----------------------------------------------------------\n");
		offset += (size_t)len;
	}

	for (flow_id = 0; flow_id < VIO_MAX_STREAM; flow_id++) {
		if ((((u64)1u << flow_id) & flowid_mask) == 0u)
			continue;
		vchain = vio_get_chain(flow_id);
		if (vchain == NULL)
			continue;

		for (i = 0; i < MODULE_NUM; i++) {
			vnode_mgr = &vchain->vnode_mgr[i];
			for (j = 0; j < MAX_VNODE_NUM; j++) {
				vnode = vnode_mgr->vnode[j];
				if (vnode == NULL || !osal_test_bit((u32)VIO_NODE_START, &vnode->state))
					continue;

				for (k = 0; k < 16u; k++) {
					if (k < MAXIMUM_CHN) {
						if ((vnode->active_ich & ((u32)1u << k)) == 0u)
							continue;
						framemgr = &vnode->ich_subdev[k]->framemgr;
					} else {
						if ((vnode->active_och & ((u32)1u << (k - MAXIMUM_CHN))) == 0u)
							continue;
						framemgr = &vnode->och_subdev[k - MAXIMUM_CHN]->framemgr;
					}

					if (framemgr->num_frames == 0u)
						continue;

					if (size <= offset)
						break;
					//coverity[cert_err33_c_violation:SUPPRESS]
					len = snprintf(&buf[offset], size - offset,
								"%-10d%-10s%-4d", flow_id, vnode->name, vnode->ctx_id);
					offset += (size_t)len;

					if (size <= offset)
						break;
					//coverity[cert_err33_c_violation:SUPPRESS]
					len = snprintf(&buf[offset], size - offset,
								"%-4d%6d%6d%6d%6d%6d\n", k, framemgr->queued_count[FS_FREE],
								framemgr->queued_count[FS_REQUEST], framemgr->queued_count[FS_PROCESS],
								framemgr->queued_count[FS_COMPLETE], framemgr->queued_count[FS_USED]);
					offset += (size_t)len;
				}

				if (size <= offset)
					break;
				//coverity[cert_err33_c_violation:SUPPRESS]
				len = snprintf(&buf[offset], size - offset, "\n");
				offset += (size_t)len;
			}
		}
	}

	return (s32)offset;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Query active context id;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_dbg_query_active_ctx(struct vio_video_ctx *vctx, unsigned long arg)
{
	u32 i, dump_bitmap = 0;
	size_t copy_ret = 0;
	struct vpf_device *vdevice;
	struct vio_node *vnode;

	vdevice = vctx->vdevice;
	for (i = 0; i < vdevice->max_ctx; i++) {
		vnode = &vdevice->vnode[i];
		if (osal_test_bit((u32)VIO_NODE_START, &vnode->state))
			dump_bitmap |= ((u32)1u << i);
	}

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *)arg, (void *)&dump_bitmap, sizeof(u32));
	if (copy_ret != 0u) {
		vio_err("%s: failed to copy to user, ret = %ld\n", __func__, copy_ret);
		return -EFAULT;
	}

	return 0;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Bind vctx to given vnode;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_dbg_vctx_bind_vdev(struct vio_video_ctx *vctx, unsigned long arg)
{
	u32 i = 0;
	s32 ret = 0;
	u32 ctx_id;
	size_t copy_ret;
	u64 flags;
	struct vio_subdev *vdev;
	struct vpf_device *vdevice;
	struct vio_node *vnode;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_from_app(&ctx_id, (void __user *) arg, sizeof(u32));
	if (copy_ret != 0u) {
		vio_err("%s: failed to copy from user, ret = %ld\n", __func__, copy_ret);
		return -EFAULT;
	}

	vdevice = vctx->vdevice;
	if (ctx_id >= vdevice->max_ctx) {
		vio_err("%s: wrong ctx_id = %d\n", __func__, ctx_id);
		return -EFAULT;
	}

	vnode = &vdevice->vnode[ctx_id];
	if (vctx->id < VNODE_ID_CAP)
		vdev = vnode->ich_subdev[vctx->id];
	else
		vdev = vnode->och_subdev[vctx->id - VNODE_ID_CAP];

	vio_e_barrier_irqs(vdev, flags);
	for (i = 0; i < VIO_MAX_SUB_PROCESS; i++) {
		if (vctx_bind_vdev_check(vctx, vdev, i) != 0)
			break;
	}
	vio_x_barrier_irqr(vdev, flags);

	if (i == VIO_MAX_SUB_PROCESS) {
		vio_err("[%s][V%d] %s: failed\n", vctx->name, vctx->id, __func__);
		return -EFAULT;
	}
	vctx->state = BIT((s32)VIO_VIDEO_REBUFS) | BIT((s32)VIO_VIDEO_START);

	return ret;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Get debug information of gtask;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] buf: string buffer;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_gtask_dbg_info(struct vio_chain *vchain, s8 *buf)
{
	u32 i, j;
	s32 offset = 0;
	s32 len;
	struct vio_node_mgr *vnode_mgr;
	struct vio_node *vnode, *tmp_vnode;
	struct vio_group_task *gtask;

	for (i = 0; i < MODULE_NUM; i++) {
		vnode_mgr = &vchain->vnode_mgr[i];
		for (j = 0; j < MAX_VNODE_NUM; j++) {/*PRQA S 2810,0497*/
			vnode = vnode_mgr->vnode[j];
			if (vnode == NULL)
				continue;

			if (vnode->leader == 1u) {
				gtask = vnode->gtask;
				//coverity[cert_err33_c_violation:SUPPRESS]
				len = snprintf(&buf[offset], DEBUG_SIZE, "gtask-%s: res %d rcnt %d ",
					gtask->name, gtask->hw_resource_en, gtask->rcount);
				offset += len;
				tmp_vnode = vnode;
				do {
					//coverity[cert_err33_c_violation:SUPPRESS]
					len = snprintf(&buf[offset], DEBUG_SIZE, "[%s:%d]",
						tmp_vnode->name, tmp_vnode->frame_done_flag);
					offset += len;
					tmp_vnode = tmp_vnode->next;
				} while (tmp_vnode != NULL && tmp_vnode->leader == 0u);
			}
			//coverity[cert_err33_c_violation:SUPPRESS]
			len = snprintf(&buf[offset], DEBUG_SIZE, "\n");
			offset += len;
		}
	}

	return offset;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Get path information;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_dbg_get_path_info(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	s32 len = 0;
	size_t offset = 0;
	size_t copy_ret = 0;
	char *buf;
	struct vio_chain *vchain;

	vchain = vio_get_chain(vctx->flow_id);
	if (vchain == NULL)
		return ret;

	buf = vchain->debug_buf;
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], DEBUG_SIZE, "%s", vchain->vpath);
	offset += (size_t)len;

	len = vpf_gtask_dbg_info(vchain, &buf[offset]);
	offset += (size_t)len;
	if (offset > DEBUG_SIZE)
		offset = DEBUG_SIZE;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *)arg, (void *)buf, offset);
	if (copy_ret != 0u) {
		vio_err("%s: failed to copy to user, ret = %ld\n", __func__, copy_ret);
		ret = -EFAULT;
	}

	return ret;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Get frame manager information;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_dbg_get_fmgr_stats(struct vio_video_ctx *vctx, unsigned long arg)
{
	s32 ret = 0;
	s32 len = 0;
	u64 flowid_mask;
	size_t offset = 0;
	size_t copy_ret = 0;
	char buf[TMP_BUF];
	struct vio_chain *vchain;

	vchain = vio_get_chain(vctx->flow_id);
	if (vchain == NULL)
		return ret;

	flowid_mask = ((u64)1u << vctx->flow_id);
	len = vio_fmgr_stats(&buf[offset], TMP_BUF - offset, 0, flowid_mask);
	offset += (size_t)len;
	if (offset > TMP_BUF)
		offset = TMP_BUF;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *)arg, (void *)buf, offset);
	if (copy_ret != 0u) {
		vio_err("%s: failed to copy to user, ret = %ld\n", __func__, copy_ret);
		ret = -EFAULT;
	}

	return ret;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief Check whether dma output enable or not;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vpf_dbg_check_dma_output(struct vio_video_ctx *vctx, unsigned long arg)
{
	u32 dma_output = 0;
	size_t copy_ret = 0;
	s32 ret = 0;
	struct vio_subdev *vdev;

	if ((vctx->state & BIT((s32)VIO_VIDEO_START)) == 0u) {
		vio_err("[%s][C%d][V%d] %s: invalid debug is requested(0x%llX)", vctx->name,
			vctx->ctx_id, vctx->id, __func__, vctx->state);
		return -EFAULT;
	}

	vdev = vctx->vdev;
	if (osal_test_bit((s32)VIO_SUBDEV_DMA_OUTPUT, &vdev->state))
		dma_output = 1u;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],	## violation reason SYSSW_V_11.6_02
	copy_ret = osal_copy_to_app((void __user *)arg, (void *)&dma_output, sizeof(u32));
	if (copy_ret != 0u) {
		vio_err("%s: failed to copy to user, ret = %ld\n", __func__, copy_ret);
		ret = -EFAULT;
	}

	return ret;
}

/**
 * @NO{S09E05C03}
 * @ASIL{B}
 * @brief vpf dbg ioctl function;
 * @param[in] *vctx: point to struct vio_video_ctx instance;
 * @param[in] cmd: ioctl command;
 * @param[in] arg: variable argument arg depends on cmd to specify the length and type;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
s32 vio_debug_ctrl(struct vio_video_ctx *vctx, u32 cmd, unsigned long arg)
{
	s32 ret = 0;

	switch (cmd) {
		case VIO_DBG_GET_FMGR_STATS:
			ret = vpf_dbg_get_fmgr_stats(vctx, arg);
			break;
		case VIO_DBG_GET_ACTIVE_CTX:
			ret = vpf_dbg_query_active_ctx(vctx, arg);
			break;
		case VIO_DBG_SET_CTX_ID:
			ret = vpf_dbg_vctx_bind_vdev(vctx, arg);
			break;
		case VIO_DBG_CHK_DMA_OUT:
			ret = vpf_dbg_check_dma_output(vctx, arg);
			break;
		case VIO_DBG_GET_PATH_INFO:
			ret = vpf_dbg_get_path_info(vctx, arg);
			break;
		default:
			vio_err("%s: wrong cmd(0x%x)\n", __func__, cmd);
			ret = -EFAULT;
			break;
	}

	return ret;
}
