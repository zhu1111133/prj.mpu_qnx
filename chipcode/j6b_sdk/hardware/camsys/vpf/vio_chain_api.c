/**
 * @file: vio_chain_api.c
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */

/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "vio_config.h"
#include "vio_chain_api.h"
#include "vio_node_api.h"
#include "hobot_vpf_manager.h"

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Initilize metadata manager;
 * @param[in] meta_mgr: point to struct vio_metadata_mgr instance;
 * @param[in] id: pipe id;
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
static s32 vio_meta_mgr_init(struct vio_metadata_mgr *meta_mgr)
{
	osal_spin_init(&meta_mgr->slock);
	meta_mgr->max_frameid = 0;
	(void)memset(meta_mgr->frameid, 0, sizeof(meta_mgr->frameid));
	if (meta_mgr->metadata == NULL) {
		meta_mgr->metadata_size = METADATA_SIZE;
		meta_mgr->metadata = osal_kzalloc(METADATA_SIZE * CMN_META_NUM, OSAL_KMALLOC_ATOMIC);
		if (meta_mgr->metadata == NULL) {
			vio_err("%s: metadata alloc failed\n", __func__);
			return -ENOMEM;
		}
	} else {
		(void)memset(meta_mgr->metadata, 0, METADATA_SIZE * CMN_META_NUM);
	}

	return 0;
}
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Initilize chain instance;
 * @param[in] vchain: point to struct vio_chain instance;
 * @param[in] id: pipe id;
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
s32 vio_chain_init(struct vio_chain *vchain, u32 id)
{
	u32 i;
	s32 ret = 0;
	struct vio_node_mgr *vnode_mgr;
	struct vio_drop_mgr *drop_mgr;
	struct vio_recovery_mgr *rec_mgr;

	vchain->id = id;
	ret = vio_meta_mgr_init(&vchain->meta_mgr);
	if (ret < 0)
		return ret;

	drop_mgr = &vchain->drop_mgr;
	(void)memset(drop_mgr, 0, sizeof(struct vio_drop_mgr));
	osal_raw_spin_init(&drop_mgr->raw_slock);

	for (i = 0u; i < MODULE_NUM; i++) {
		vnode_mgr = &vchain->vnode_mgr[i];
		(void)memset(vnode_mgr, 0, sizeof(struct vio_node_mgr));
		vnode_mgr->id = id;
		osal_spin_init(&vnode_mgr->slock);
	}

	rec_mgr = &vchain->rec_mgr;
	(void)memset(rec_mgr, 0, sizeof(struct vio_recovery_mgr));
	osal_spin_init(&rec_mgr->slock);

	(void)memset(vchain->mstat, 0, sizeof(vchain->mstat));
	(void)memset(vchain->info_idx, 0, sizeof(vchain->info_idx));
	vchain->path_info_size = 0;
	(void)memset(vchain->vpath, 0, sizeof(vchain->vpath));
	if (vchain->debug_buf == NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],	## violation reason SYSSW_V_10.5_01
		vchain->debug_buf = osal_kzalloc(DEBUG_SIZE, OSAL_KMALLOC_ATOMIC);
		if (vchain->debug_buf == NULL) {
			vio_err("%s: debug_buf alloc failed\n", __func__);
			return -ENOMEM;
		}
	}

	return 0;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Deinitilize chain instance;
 * @param[in] vchain: point to struct vio_chain instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void vio_chain_deinit(struct vio_chain *vchain)
{
	struct vio_metadata_mgr *meta_mgr;

	meta_mgr = &vchain->meta_mgr;
	if (meta_mgr->metadata != NULL)
		osal_kfree(meta_mgr->metadata);

	if (vchain->debug_buf != NULL)
		osal_kfree(vchain->debug_buf);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get chain instance by flow id;
 * @param[in] flow_id: flow id;
 * @retval NULL or chain pointer;
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
struct vio_chain *vio_get_chain(u32 flow_id)
{
	struct vio_chain *vchain = NULL;
	struct hobot_vpf_dev *vpf_dev;

	if (flow_id == INVALID_FLOW_ID)
		return vchain;

	if (flow_id >= VIO_MAX_STREAM) {
		vio_err("%s: wrong flow_id %d\n", __func__, flow_id);
		return vchain;
	}

	vpf_dev = vpf_get_drvdata();
	vchain = &vpf_dev->vcore.vchain[flow_id];
	if (!osal_test_bit((u32)VIO_CHAIN_OPEN, &vchain->state)) {
		vio_dbg("[S%d] %s: current flow not work, vchain state 0x%llx\n",
			flow_id, __func__, vchain->state);
		return NULL;
	}

	return vchain;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Add vnode instance into vnode manager;
 * @param[in] *vnode_mgr: point to struct vio_node_mgr instance;
 * @param[in] *vnode: point to struct vio_node instance;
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
s32 vnode_mgr_add_member(struct vio_node_mgr *vnode_mgr, struct vio_node *vnode)
{
	s32 ret = 0;
	u32 i;
	u64 flags;

	vio_e_barrier_irqs(vnode_mgr, flags);
	for (i = 0; i < MAX_VNODE_NUM; i++) {
		if (vnode_mgr->vnode[i] == NULL) {
			vnode_mgr->vnode[i] = vnode;
			break;
		}
	}
	vio_x_barrier_irqr(vnode_mgr, flags);

	if (i == MAX_VNODE_NUM) {
		vio_err("[%s][S%d] %s: vnode_mgr is full\n", vnode->name, vnode_mgr->id, __func__);
		ret = -EFAULT;
	}

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Delete vnode instance from vnode manager;
 * @param[in] *vnode_mgr: point to struct vio_node_mgr instance;
 * @param[in] *vnode: point to struct vio_node instance;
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
s32 vnode_mgr_del_member(struct vio_node_mgr *vnode_mgr, struct vio_node *vnode)
{
	s32 ret = 0;
	u32 i;
	u64 flags;

	vio_e_barrier_irqs(vnode_mgr, flags);
	for (i = 0; i < MAX_VNODE_NUM; i++) {
		if (vnode_mgr->vnode[i] == vnode) {
			vnode_mgr->vnode[i] = NULL;
			break;
		}
	}
	vio_x_barrier_irqr(vnode_mgr, flags);

	if (i == MAX_VNODE_NUM) {
		vio_err("[%s][S%d] %s: vnode_mgr has no member\n", vnode->name, vnode_mgr->id, __func__);
		ret = -EFAULT;
	}

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Find vnode instance from vnode manager by hardware id and context id;
 * @param[in] *vnode_mgr: point to struct vio_node_mgr instance;
 * @param[in] hw_id: hardware id;
 * @param[in] ctx_id: context id;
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
struct vio_node *vnode_mgr_find_member(struct vio_node_mgr *vnode_mgr, u32 hw_id, u32 ctx_id)
{
	u32 i;
	u64 flags;
	struct vio_node *vnode = NULL, *tmp;

	vio_e_barrier_irqs(vnode_mgr, flags);
	for (i = 0; i < MAX_VNODE_NUM; i++) {
		tmp = vnode_mgr->vnode[i];
		if (tmp != NULL && tmp->hw_id == hw_id && tmp->ctx_id == ctx_id) {
			vnode = tmp;
			break;
		}
	}
	vio_x_barrier_irqr(vnode_mgr, flags);

	return vnode;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Print vnode path infomation into string buffer;
 * @param[in] *buf: char string buffer;
 * @param[in] offset: point to struct vio_node instance;
 * @retval char string length
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS] # sys debug interface
static s32 vnode_path_show(char *buf, size_t offset, struct vio_node *vnode)
{
    s32 len;

	if (osal_test_bit((u32)VIO_NODE_DMA_INPUT, &vnode->state)) {
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PATH_SIZE - offset, "(dma)");
		offset += (size_t)len;
	}

	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&buf[offset], PATH_SIZE - offset, "%s_C%d", vnode->name, vnode->ctx_id);
	offset += (size_t)len;

	if (vnode->leader == 1u) {
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PATH_SIZE - offset, "*");
		offset += (size_t)len;
	}

	if (osal_test_bit((u32)VIO_NODE_DMA_OUTPUT, &vnode->state)) {
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PATH_SIZE - offset, "(dma)");
		offset += (size_t)len;
	}

	if (osal_test_bit((u32)VIO_NODE_M2M_OUTPUT, &vnode->state)) {
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PATH_SIZE - offset, "-m2m-");
		offset += (size_t)len;
	}

	if (osal_test_bit((u32)VIO_NODE_OTF_OUTPUT, &vnode->state)) {
		//coverity[cert_err33_c_violation:SUPPRESS]
		len = snprintf(&buf[offset], PATH_SIZE - offset, "-otf-");
		offset += (size_t)len;
	}

    return (s32)offset;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Search vnode information of chain;
 * @param[in] *buf: char string buffer;
 * @param[in] *vnode: point to struct vio_node instance;
 * @retval string length
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS] ## debug used
//coverity[misra_c_2012_rule_17_2_violation:SUPPRESS],  ## violation reason SYSSW_V_17.2_01
static s32 vio_search_vnode_path(char *buf, struct vio_node *vnode)
{
	u32 i;
	s32 len;
	s32 offset = 0;
	struct vio_node *tmp_vnode;
	struct vio_subdev *vdev;

	len = vnode_path_show(buf, (size_t)offset, vnode);
	offset += len;
	if (osal_test_bit((u32)VIO_NODE_OTF_OUTPUT, &vnode->state)) {
		tmp_vnode = vnode->next;
		len = vio_search_vnode_path(&buf[offset], tmp_vnode);
		offset += len;
	}

	if (osal_test_bit((u32)VIO_NODE_M2M_OUTPUT, &vnode->state)) {
		for (i = 0; i < MAXIMUM_CHN; i++) {
			if ((vnode->active_och & (u32)1u << i) == 0u)
				continue;
			vdev = vnode->och_subdev[i];
			if (vdev->next != NULL) {
				tmp_vnode = vdev->next->vnode;
				len = vio_search_vnode_path(&buf[offset], tmp_vnode);
				offset += len;
			}
		}
	}

	return offset;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Show chain information;
 * @param[in] *vchain: piont to struct vio_chain instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void vio_chain_path_show(struct vio_chain *vchain)
{
	u32 i, j;
	size_t offset = 0;
	s32 len;
	struct vio_node_mgr *vnode_mgr;
	struct vio_node *vnode;

	if (vchain == NULL) {
		vio_info("%s: feedback independent mode", __func__);
		return;
	}

	if (vchain->path_info_size != 0u)
		return;

	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&vchain->vpath[offset], PATH_SIZE - offset, "[S%d] ", vchain->id);
	offset += (size_t)len;

	for (i = 0; i < MODULE_NUM; i++) {
		vnode_mgr = &vchain->vnode_mgr[i];
		for (j = 0; j < MAX_VNODE_NUM; j++) {
			vnode = vnode_mgr->vnode[j];
			if (vnode == NULL)
				continue;

			if (osal_test_bit((u32)VIO_NODE_OTF_INPUT, &vnode->state) ||
					osal_test_bit((u32)VIO_NODE_M2M_INPUT, &vnode->state))
				continue;

			len = vio_search_vnode_path(&vchain->vpath[offset], vnode);
			offset += (size_t)len;
		}
	}
	//coverity[cert_err33_c_violation:SUPPRESS]
	len = snprintf(&vchain->vpath[offset], PATH_SIZE - offset, "\n");
	offset += (size_t)len;
	vchain->path_info_size = offset;
	vio_info("%s: %s", __func__, vchain->vpath);
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get vnode instance by flow id and module id;
 * @param[in] flow_id: pipe id;
 * @param[in] module_id: frame id;
 * @retval "= NULL": failure
 * @retval "!= NULL": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//Must check return value. On qnx, the flow device node will close before the module device node
struct vio_node *vio_get_vnode(u32 flow_id, u32 module_id)
{
	u32 i;
	struct vio_chain *vchain;
	struct vio_node_mgr *vnode_mgr;
	struct vio_node *vnode = NULL;

	if (module_id >= MODULE_NUM) {
		vio_err("[S%d] %s: wrong vnode_id %d\n", flow_id, __func__, module_id);
		return NULL;
	}

	vchain = vio_get_chain(flow_id);
	if (vchain == NULL) {
		vio_info("[S%d][M%d] %s: chain is not work", flow_id, module_id, __func__);
		return NULL;
	}

	vnode_mgr = &vchain->vnode_mgr[module_id];
	for (i = 0; i < MAX_VNODE_NUM; i++) {
		vnode = vnode_mgr->vnode[i];
		if (vnode != NULL)
			break;
	}

	return vnode;
}
EXPORT_SYMBOL(vio_get_vnode);

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Check the frame whether should drop or not;
 * @param[in] flow_id: pipe id;
 * @param[in] frame_id: frame id;
 * @retval "= 0": not drop
 * @retval "= 1": drop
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
u32 vio_check_drop_info(u32 flow_id, u32 frame_id)
{
	u32 i, index;
	u32 drop_flag = 0;
	u64 flags = 0;
	struct vio_chain *vchain;
	struct vio_drop_mgr *drop_mgr;

	if (flow_id == INVALID_FLOW_ID || frame_id == 0u)
		return drop_flag;

	if (frame_id == INVALID_FRAME_ID)
		return 1u;

	vchain = vio_get_chain(flow_id);
	if (vchain == NULL) {
		vio_warn("S%d %s: chain not work\n", flow_id, __func__);
		return drop_flag;
	}

	drop_mgr = &vchain->drop_mgr;
	osal_raw_spin_lock_irqsave(&drop_mgr->raw_slock, &flags);
	index = drop_mgr->head_index;
	for (i = 0; i < DROP_INFO_NUM; i++) {
		if (frame_id > drop_mgr->drop_frameid[index])
			break;

		if (frame_id == drop_mgr->drop_frameid[index]) {
			drop_flag = 1u;
			drop_mgr->last_drop_frameid = frame_id;
#ifdef __linux__
			vio_warn("[S%d] %s: frame id %d, drop_flag %d\n", flow_id, __func__, frame_id, drop_flag);
#endif
			break;
		}
		index = (index + DROP_INFO_NUM - 1u) % DROP_INFO_NUM;
	}
	osal_raw_spin_unlock_irqrestore(&drop_mgr->raw_slock, &flags);

	if (i == DROP_INFO_NUM)
		vio_warn("[S%d] %s: frame id %d < all drop info, please check\n", flow_id, __func__, frame_id);

	return drop_flag;
}
EXPORT_SYMBOL(vio_check_drop_info);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Store frame id of drop frame which should drop;
 * @param[in] flow_id: pipe id;
 * @param[in] frame_id: frame id;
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
void vio_set_drop_info(u32 flow_id, u32 frame_id)
{
	u32 next_index, cur_index, prev_index;
	u64 flags = 0;
	struct vio_drop_mgr *drop_mgr;
	struct vio_chain *vchain;
	struct frame_id_desc frameid;

	if (flow_id == INVALID_FLOW_ID)
		return;

	vchain = vio_get_chain(flow_id);
	if (vchain == NULL) {
		vio_warn("S%d %s: chain not work\n", flow_id, __func__);
		return;
	}

	if (frame_id == INVALID_FRAME_ID) {
		vio_get_frame_id_by_flowid(flow_id, &frameid);
		if (frameid.frame_id == INVALID_FRAME_ID)
			return;
		frame_id = frameid.frame_id;
	}

	drop_mgr = &vchain->drop_mgr;
	osal_raw_spin_lock_irqsave(&drop_mgr->raw_slock, &flags);
	cur_index = drop_mgr->head_index;
	next_index = (cur_index + 1u) % DROP_INFO_NUM;
	prev_index = (cur_index - 1u) % DROP_INFO_NUM;
	if(drop_mgr->drop_frameid[cur_index] == frame_id ||
		drop_mgr->drop_frameid[prev_index] == frame_id) {
		osal_raw_spin_unlock_irqrestore(&drop_mgr->raw_slock, &flags);
		vio_dbg("%s: drop frame %d already exists\n", __func__, frame_id);
		return;
	}
#ifdef __linux__
	if (drop_mgr->last_drop_frameid < drop_mgr->drop_frameid[next_index])
		vio_dbg("%s: drop pool is overflow, drop frame id %d\n", __func__,
            drop_mgr->drop_frameid[next_index]);
#endif

	if (drop_mgr->drop_frameid[cur_index] < frame_id) {
		drop_mgr->drop_frameid[next_index] = frame_id;
	} else {
		drop_mgr->drop_frameid[next_index] = drop_mgr->drop_frameid[cur_index];
		drop_mgr->drop_frameid[cur_index] = frame_id;
	}
	drop_mgr->head_index = next_index;

	osal_raw_spin_unlock_irqrestore(&drop_mgr->raw_slock, &flags);

	vio_warn("[S%d] %s: frame id %d\n", flow_id, __func__, frame_id);
}
EXPORT_SYMBOL(vio_set_drop_info);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get frame metadate by frame id;
 * @param[in] flow_id: pipe id;
 * @param[in] frame_id: frame id;
 * @retval "== NULL": failure
 * @retval "!= NULL": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void *vio_get_metadata(u32 flow_id, u32 frame_id)
{
	u32 cur_index;
	u64 flags = 0;
	void *metadata = NULL;
	struct vio_metadata_mgr *meta_mgr;
	struct vio_chain *vchain;

	if (flow_id == INVALID_FLOW_ID || frame_id == INVALID_FRAME_ID)
		return NULL;

	vchain = vio_get_chain(flow_id);
	if (vchain == NULL) {
		vio_info("S%d %s: chain not work\n", flow_id, __func__);
		return NULL;
	}

	meta_mgr = &vchain->meta_mgr;
	vio_e_barrier_irqs(meta_mgr, flags);
	if (meta_mgr->max_frameid <= frame_id) {
		meta_mgr->max_frameid = frame_id;
	} else {
		if ((meta_mgr->max_frameid - frame_id) >= META_OVERFLOW_EWARN)
			vio_dbg("%s: overflow early warning, max frameid %d, frame id %d, please check\n",
				__func__, meta_mgr->max_frameid, frame_id);
	}

	cur_index = frame_id % CMN_META_NUM;
	if (meta_mgr->frameid[cur_index] < frame_id) {
		meta_mgr->frameid[cur_index] = frame_id;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		metadata = meta_mgr->metadata + cur_index * METADATA_SIZE;
		vio_init_metadata(flow_id, metadata, frame_id);
	} else if (meta_mgr->frameid[cur_index] == frame_id) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],  ## violation reason SYSSW_V_18.4_01
		metadata = meta_mgr->metadata + cur_index * METADATA_SIZE;
	} else {
		vio_dbg("%s: frame id %d not match\n", __func__, frame_id);
	}
	vio_x_barrier_irqr(meta_mgr, flags);

	return metadata;
}
EXPORT_SYMBOL(vio_get_metadata);/*PRQA S 0605,0307*/
