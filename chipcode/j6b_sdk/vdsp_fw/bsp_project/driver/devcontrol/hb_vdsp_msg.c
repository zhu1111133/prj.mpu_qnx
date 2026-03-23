/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025-2025, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
#include <hb_msg_interface.h>
#include <hb_vdsp_log.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos.h>
#include "hb_vdsp_msg.h"

static struct hb_vdsp_msg_context g_vdsp_msg_cxt = {
	.enable_flag = MSG_MODE_OFF,
	.msg_callback = NULL,
	.msg_callback_userdata = NULL,
	.event_callback = NULL,
	.event_callback_userdata = NULL,
};

static inline uint64_t set_checksum(uint64_t vch_id)
{
	uint64_t result = vch_id & CHECK_SUM_MASK;
	uint8_t *data = (uint8_t *)&result;
	uint16_t checksum = 0;

	for (uint32_t i = 0; i < sizeof(uint64_t) - sizeof(uint16_t); ++i) {
		checksum += (uint16_t)data[i];
	}

	return result | ((uint64_t)checksum << CHECK_SUM_SHIFT );
}

static inline bool check_vch_id(uint64_t vch_id)
{
	return set_checksum(vch_id) == vch_id ? true : false;
}

static inline uint64_t to_vch_id(int32_t instance, int32_t chan_id, uint32_t cid)
{
	uint64_t vch_id;

	vch_id = ((cid & CONNECTION_ID_MASK) << CONNECTION_ID_SHIFT)
		| (((uint32_t)chan_id & CHANNEL_ID_MASK)<< CHANNEL_ID_SHIFT)
		| (((uint32_t)instance & INSTANCE_ID_MASK) << INSTANCE_ID_SHIFT);
	return set_checksum(vch_id);
}

static inline uint32_t get_cid_by_vch_id(uint64_t vch_id)
{
	return (uint32_t)((vch_id >> CONNECTION_ID_SHIFT) & CONNECTION_ID_MASK);
}

static inline uint32_t get_chid_by_vch_id(uint64_t vch_id)
{
	return (uint32_t)((vch_id >> CHANNEL_ID_SHIFT) & CHANNEL_ID_MASK);
}

static inline uint32_t get_insid_by_vch_id(uint64_t vch_id)
{
	return (uint32_t)((vch_id >> INSTANCE_ID_SHIFT) & INSTANCE_ID_MASK);
}

static ipcfhal_chan_t* get_ipcfhal_chan_t_by_vch_id(uint64_t vch_id)
{
	uint32_t instance = get_insid_by_vch_id(vch_id);
	uint32_t chan_id = get_chid_by_vch_id(vch_id);

	if (instance >= (uint32_t)VDSP_MSG_IPCFHAL_INS_MAX || chan_id >= (uint32_t)VDSP_MSG_CH_PER_INS_MAX) {
		DSP_ERR("s[%d] failed, ins[%u] or ch[%u] is invalid\n",
			__func__, __LINE__, instance, chan_id);
		return NULL;
	}

	return &g_vdsp_msg_cxt.ipcfhal_ch[instance][chan_id];
}

static void vdsp_msg_lock_creat()
{
	int32_t ins_id_max = VDSP_MSG_IPCFHAL_INS_MAX;
	int32_t ins_id = 0;
	XosMutex *msg_cb_lock, *evt_cb_lock;

	for (ins_id = 0; ins_id < ins_id_max; ++ins_id) {
		msg_cb_lock = &g_vdsp_msg_cxt.msg_callback_lock[ins_id];
		evt_cb_lock = &g_vdsp_msg_cxt.event_callback_lock[ins_id];
		(void)xos_mutex_create(msg_cb_lock, 0, 0);
		(void)xos_mutex_create(evt_cb_lock, 0, 0);
	}
}

static void vdsp_msg_lock_destroy()
{
	int32_t ins_id_max = VDSP_MSG_IPCFHAL_INS_MAX;
	int32_t ins_id = 0;
	XosMutex *msg_cb_lock, *evt_cb_lock;

	for (ins_id = ins_id_max - 1; ins_id >= 0; --ins_id) {
		msg_cb_lock = &g_vdsp_msg_cxt.msg_callback_lock[ins_id];
		evt_cb_lock = &g_vdsp_msg_cxt.event_callback_lock[ins_id];
		(void)xos_mutex_delete(evt_cb_lock);
		(void)xos_mutex_delete(msg_cb_lock);
	}
}

static inline void vdsp_msg_callback_lock_all() {
	int32_t ins_id_max = VDSP_MSG_IPCFHAL_INS_MAX;
	int32_t ins_id = 0;
	XosMutex *cb_lock;

	for (ins_id = 0; ins_id < ins_id_max; ++ins_id) {
		cb_lock = &g_vdsp_msg_cxt.msg_callback_lock[ins_id];
		(void)xos_mutex_lock(cb_lock);
	}
}

static inline void vdsp_msg_callback_unlock_all() {
	int32_t ins_id_max = VDSP_MSG_IPCFHAL_INS_MAX;
	int32_t ins_id = 0;
	XosMutex *cb_lock;

	for (ins_id = ins_id_max - 1; ins_id >= 0; --ins_id) {
		cb_lock = &g_vdsp_msg_cxt.msg_callback_lock[ins_id];
		(void)xos_mutex_unlock(cb_lock);
	}
}

static inline void vdsp_event_callback_lock_all() {
	int32_t ins_id_max = VDSP_MSG_IPCFHAL_INS_MAX;
	int32_t ins_id = 0;
	XosMutex *cb_lock;

	for (ins_id = 0; ins_id < ins_id_max; ++ins_id) {
		cb_lock = &g_vdsp_msg_cxt.event_callback_lock[ins_id];
		(void)xos_mutex_lock(cb_lock);
	}
}

static inline void vdsp_event_callback_unlock_all() {
	int32_t ins_id_max = VDSP_MSG_IPCFHAL_INS_MAX;
	int32_t ins_id = 0;
	XosMutex *cb_lock;

	for (ins_id = ins_id_max - 1; ins_id >= 0; --ins_id) {
		cb_lock = &g_vdsp_msg_cxt.event_callback_lock[ins_id];
		(void)xos_mutex_unlock(cb_lock);
	}
}

static inline void vdsp_msg_callback_lock(uint64_t vch_id) {
	uint32_t ins_id = get_insid_by_vch_id(vch_id);
	XosMutex *cb_lock = NULL;

	if (ins_id >= (uint32_t)VDSP_MSG_IPCFHAL_INS_MAX) {
		DSP_ERR("%s[%d] failed, ins[%u] is invalid\n", __func__, __LINE__, ins_id);
		return;
	}

	cb_lock = &g_vdsp_msg_cxt.msg_callback_lock[ins_id];
	(void)xos_mutex_lock(cb_lock);
}

static inline void vdsp_msg_callback_unlock(uint64_t vch_id) {
	uint32_t ins_id = get_insid_by_vch_id(vch_id);
	XosMutex *cb_lock = NULL;

	if (ins_id >= (uint32_t)VDSP_MSG_IPCFHAL_INS_MAX) {
		DSP_ERR("%s[%d] failed, ins[%u] is invalid\n", __func__, __LINE__, ins_id);
		return;
	}

	cb_lock = &g_vdsp_msg_cxt.msg_callback_lock[ins_id];
	(void)xos_mutex_unlock(cb_lock);
}

static inline void vdsp_event_callback_lock(uint64_t vch_id) {
	uint32_t ins_id = get_insid_by_vch_id(vch_id);
	XosMutex *cb_lock = NULL;

	if (ins_id >= (uint32_t)VDSP_MSG_IPCFHAL_INS_MAX) {
		DSP_ERR("%s[%d] failed, ins[%u] is invalid\n", __func__, __LINE__, ins_id);
		return;
	}

	cb_lock = &g_vdsp_msg_cxt.event_callback_lock[ins_id];
	(void)xos_mutex_lock(cb_lock);
}

static inline void vdsp_event_callback_unlock(uint64_t vch_id) {
	uint32_t ins_id = get_insid_by_vch_id(vch_id);
	XosMutex *cb_lock = NULL;

	if (ins_id >= (uint32_t)VDSP_MSG_IPCFHAL_INS_MAX) {
		DSP_ERR("%s[%d] failed, ins[%u] is invalid\n", __func__, __LINE__, ins_id);
		return;
	}

	cb_lock = &g_vdsp_msg_cxt.event_callback_lock[ins_id];
	(void)xos_mutex_unlock(cb_lock);
}

static int32_t vdsp_msg_reply_raw(uint64_t vch_id, struct ipcf_bufv *bufv, int32_t bufv_num)
{
	ipcfhal_chan_t *chan = get_ipcfhal_chan_t_by_vch_id(vch_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	struct vdsp_msg_hdr *msg_hdr = (struct vdsp_msg_hdr *)bufv[0].base;
	int32_t ret = HB_MSG_OK;

	if (chan == NULL) {
		DSP_ERR("%s[%d] failed, chan is NULL\n", __func__, __LINE__);
		return HB_MSG_ERR_INVALID_PARAMS;
	}
	DSP_DBG("msg_reply cid:%d seq:%d flags:%d size:%d\n",
		msg_hdr->cid, msg_hdr->seq, msg_hdr->flags, msg_hdr->payload_size);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	ret = ipcfhal_channel_sendv(bufv, bufv_num, chan);
	if (ret < 0) {
		DSP_ERR("%s[%d] failed, ipcfhal_channel_sendv ret with %d\n", __func__, __LINE__, ret);
		return HB_MSG_ERR_IPCF_SEND_FAIL;
	}

	return ret;
}

static void vdsp_msg_on_close_request(uint64_t vch_id, struct vdsp_msg_hdr *msg_hdr)
{
	uint32_t cid = msg_hdr->cid;
	struct vdsp_close_msg_req *close_req;
	struct vdsp_msg_hdr msg_reply = {};
	struct hb_vdsp_event event = {};
	struct ipcf_bufv bufv[] = {
		{&msg_reply, sizeof(msg_reply)},
	};

	close_req = (struct vdsp_close_msg_req *)msg_hdr;

	// 1. notify user msg of this connection is invalid
	vdsp_event_callback_lock(vch_id);
	if (g_vdsp_msg_cxt.event_callback != NULL) {
		event.pid = close_req->pid;
		event.type = E_EVENT_CONNECTION_INVALID;
		g_vdsp_msg_cxt.event_callback(vch_id, &event, g_vdsp_msg_cxt.event_callback_userdata);
	}
	vdsp_event_callback_unlock(vch_id);

	// 2. response driver request
	msg_reply.cid = cid;
	msg_reply.seq = msg_hdr->seq;
	msg_reply.close_request = CLOSE_REQUEST_EN;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	vdsp_msg_reply_raw(vch_id, bufv, sizeof(bufv)/sizeof(bufv[0]));
}

static void vdsp_msg_on_close_confirm(uint64_t vch_id, struct vdsp_msg_hdr *msg_hdr)
{
	uint32_t cid = msg_hdr->cid;
	struct vdsp_msg_hdr msg_reply = {};
	struct ipcf_bufv bufv[] = {
		{&msg_reply, sizeof(msg_reply)},
	};

	msg_reply.cid = cid;
	msg_reply.seq = msg_hdr->seq;
	msg_reply.close_confirm = CLOSE_CONFIRM_EN;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	vdsp_msg_reply_raw(vch_id, bufv, sizeof(bufv)/sizeof(bufv[0]));
}

static void vdsp_msg_on_flags(uint64_t vch_id, struct vdsp_msg_hdr *msg_hdr)
{
	if (msg_hdr->close_request == CLOSE_REQUEST_EN) {
		vdsp_msg_on_close_request(vch_id, msg_hdr);
	}
	if (msg_hdr->close_confirm == CLOSE_CONFIRM_EN) {
		vdsp_msg_on_close_confirm(vch_id, msg_hdr);
	}
}

static void vdsp_msg_on_data(uint64_t vch_id, struct vdsp_msg_hdr *msg_hdr)
{
	uint32_t payload_size = msg_hdr->payload_size;
	uint8_t *payload = msg_hdr->payload;

	vdsp_msg_callback_lock(vch_id);
	if (g_vdsp_msg_cxt.msg_callback != NULL) {
		g_vdsp_msg_cxt.msg_callback(
			vch_id, payload, payload_size, g_vdsp_msg_cxt.msg_callback_userdata);
	} else {
		DSP_WARN("invalid callback(NULL) when received data cid:%d seq:%d flags:%d\n",
			msg_hdr->cid, msg_hdr->seq, msg_hdr->flags);
	}
	vdsp_msg_callback_unlock(vch_id);
}

static void ipcfhal_callback_common(
	uint8_t *userdata, int32_t instance, int32_t chan_id, uint8_t *buf, uint64_t size)
{
	struct vdsp_msg_hdr *msg_hdr = (struct vdsp_msg_hdr *)buf;
	uint32_t cid = msg_hdr->cid;
	uint64_t vch_id = to_vch_id(instance, chan_id, cid);

	if (0u != msg_hdr->flags) {
		vdsp_msg_on_flags(vch_id, msg_hdr);
	} else {
		vdsp_msg_on_data(vch_id, msg_hdr);
	}
}

static void vdsp_ipcfhal_deinit()
{
	int32_t ins_id_max = VDSP_MSG_IPCFHAL_INS_MAX;
	int32_t ch_id_max = VDSP_MSG_CH_PER_INS_MAX;

	// unregister all ipcfhal channel
	for (int32_t ins_id = 0; ins_id < ins_id_max; ++ins_id) {
		for (int32_t ch_id = 0; ch_id < ch_id_max; ++ch_id) {
			ipcfhal_chan_t *ipcfhal_ch = &g_vdsp_msg_cxt.ipcfhal_ch[ins_id][ch_id];
			hb_ipcfhal_register_callback(NULL, NULL, ipcfhal_ch);
			hb_ipcfhal_deinit(ipcfhal_ch);
		}
	}
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t vdsp_ipcfhal_init()
{
	int32_t ret = 0;
	const char *ipcfhal_dummy_cfg_file = "ipcf_config.json";
	int32_t ins_id_max = VDSP_MSG_IPCFHAL_INS_MAX;
	int32_t ch_id_max = VDSP_MSG_CH_PER_INS_MAX;
	int32_t ins_id = 0;
	int32_t ch_id = 0;
	bool error_occur = false;
	char ch_name[VDSP_MSG_CH_NAME_LEN_MAX];
	ipcfhal_chan_t *ipcfhal_ch = NULL;

	// register all ipcfhal channel
	for (ins_id = 0; ins_id < ins_id_max; ++ins_id) {
		for (ch_id = 0; ch_id < ch_id_max; ++ch_id) {
			ipcfhal_ch = &g_vdsp_msg_cxt.ipcfhal_ch[ins_id][ch_id];
			(void)snprintf(ch_name, sizeof(ch_name), "cpu-vdsp-ins%dch%d", ins_id, ch_id);
			(void)hb_ipcfhal_getchan_byjson(ch_name, ipcfhal_ch, ipcfhal_dummy_cfg_file);
			ret = hb_ipcfhal_init(ipcfhal_ch);
			if (ret != 0) {
				break;
			}
			ret = hb_ipcfhal_config(ipcfhal_ch);
			if (ret != 0) {
				hb_ipcfhal_deinit(ipcfhal_ch);
				break;
			}
			ret = hb_ipcfhal_register_callback((uint8_t *)ipcfhal_ch, ipcfhal_callback_common, ipcfhal_ch);
			if (ret != 0) {
				hb_ipcfhal_deinit(ipcfhal_ch);
				break;
			}
		}
		if (ret != 0) {
			DSP_ERR("ipcfhal_init chan(%d/%d) failed with ret:%d\n", ins_id, ch_id, ret);
			error_occur = true;
			break;
		}
	}

	if (error_occur) {
		for (int32_t j = 0; j < ch_id; ++j) {
			ipcfhal_ch = &g_vdsp_msg_cxt.ipcfhal_ch[ins_id][j];
			hb_ipcfhal_register_callback(NULL, NULL, ipcfhal_ch);
			hb_ipcfhal_deinit(ipcfhal_ch);
		}

		for (int32_t i = 0; i < ins_id; ++i) {
			for (ch_id = 0; ch_id < ch_id_max; ++ch_id) {
				ipcfhal_ch = &g_vdsp_msg_cxt.ipcfhal_ch[i][ch_id];
				hb_ipcfhal_register_callback(NULL, NULL, ipcfhal_ch);
				hb_ipcfhal_deinit(ipcfhal_ch);
			}
		}
	}

	return ret;
}

int32_t hb_vdsp_msg_callback_register(hb_vdsp_msg_callback cb, void *userdata)
{
	int32_t ret = HB_MSG_OK;

	if (vdsp_get_msg_state() == MSG_MODE_OFF) {
		DSP_ERR("hb_vdsp_msg_callback_register failed, msg_mode disabled\n");
		return HB_MSG_ERR_MODE_OFF;
	}

	vdsp_msg_callback_lock_all();
	g_vdsp_msg_cxt.msg_callback_userdata = userdata;
	g_vdsp_msg_cxt.msg_callback = cb;
	vdsp_msg_callback_unlock_all();

	return ret;
}

int32_t hb_vdsp_event_callback_register(hb_vdsp_event_callback cb, void *userdata)
{
	int32_t ret = HB_MSG_OK;

	if (vdsp_get_msg_state() == MSG_MODE_OFF) {
		DSP_ERR("hb_vdsp_event_callback_register failed, msg_mode disabled\n");
		return HB_MSG_ERR_MODE_OFF;
	}

	vdsp_event_callback_lock_all();
	g_vdsp_msg_cxt.event_callback_userdata = userdata;
	g_vdsp_msg_cxt.event_callback = cb;
	vdsp_event_callback_unlock_all();

	return ret;
}

int32_t hb_vdsp_msg_reply(uint64_t vch_id, const uint8_t *msg_data, uint32_t msg_size)
{
	struct vdsp_msg_hdr msg_hdr = {};
	struct ipcf_bufv bufv[] = {
		{&msg_hdr, sizeof(msg_hdr)},
		{msg_data, msg_size},
	};

	if (vdsp_get_msg_state() == MSG_MODE_OFF) {
		DSP_ERR("%s[%d] failed, msg_mode disabled\n", __func__, __LINE__);
		return HB_MSG_ERR_MODE_OFF;
	}

	if (check_vch_id(vch_id) == false
		|| msg_data == NULL
		|| msg_size == 0u) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		DSP_ERR("%s[%d] failed, vch_id[%llu] or msg_data[%llu] or msg_size[%u] is invalid\n",
			__func__, __LINE__, vch_id, (uint64_t)msg_data, msg_size);
		return HB_MSG_ERR_INVALID_PARAMS;
	}
	msg_hdr.cid = get_cid_by_vch_id(vch_id);
	msg_hdr.payload_size = msg_size;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	return vdsp_msg_reply_raw(vch_id, bufv, sizeof(bufv)/sizeof(bufv[0]));
}

int32_t vdsp_get_msg_state()
{
	return g_vdsp_msg_cxt.enable_flag;
}

void vdsp_set_msg_state(int32_t state)
{
	if (state == 1) {
		g_vdsp_msg_cxt.enable_flag = MSG_MODE_ON;
	} else {
		g_vdsp_msg_cxt.enable_flag = MSG_MODE_OFF;
	}
}

int32_t vdsp_msg_ctx_init()
{
	int32_t ret = 0;

	ret = vdsp_ipcfhal_init();
	if (ret < 0) {
		DSP_ERR("vdsp_ipcfhal_init failed, ret:%d\n", ret);
		return ret;
	}

	vdsp_msg_lock_creat();

	return 0;
}

int32_t vdsp_msg_ctx_deinit()
{
	vdsp_msg_lock_destroy();
	vdsp_ipcfhal_deinit();

	return 0;
}
