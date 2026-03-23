/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2025, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos.h>
#include <hb_vdsp_log.h>
#include <hb_msg_interface.h>
#include "hb_auto_test.h"

enum {
	TC_TASK_LOOPBACK = 1,
	TC_TASK_TEST_WORKER = 2,
	TC_MSG_LOOPBACK_CRC = 3,
	TC_MSG_LOOPBACK_CRC_CTL = 4,
};

typedef struct QueueNode {
	struct QueueNode *next;
	uint8_t *data;
} QueueNode;

typedef struct {
	XosMutex lock;
	XosSem sem;
	QueueNode *front;
	QueueNode *rear;
} Queue;

struct task_access_thread_ctx {
	struct thread_cxt_s base;
	void *addr;
	ssize_t size;
};

struct task_worker_thread_ctx_s {
	struct thread_cxt_s base;
	Queue q;
	XosSem invalidDoneSem;
};

struct TestTaskMsgRequest {
	uint32_t iova;
	uint32_t size;
};

struct TestTaskMsgResponse {
	struct hb_vdsp_user_msg user_msg_hdr;
	uint32_t result;
};

struct TestTaskMsgRequestWorker {
	unit64_t vch_id;
	enum {
		E_REQTYPE_NORMAL = 0,
		E_REQTYPE_INVALID_TASK = 1,
	}reqType;
	uint32_t valid;
	uint32_t msg_size;
	uint8_t msg_data[0];
};

static struct task_worker_thread_ctx_s *g_task_worker_thread_ctx;
static bool g_worker_thread_init_flag = false;
static bool g_event_cb_flag = true;

static uint16_t const crc16_table[256] = {
	0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241, /* PRQA S 2850 */
	0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440, /* PRQA S 2850 */
	0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40, /* PRQA S 2850 */
	0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841, /* PRQA S 2850 */
	0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40, /* PRQA S 2850 */
	0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41, /* PRQA S 2850 */
	0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641, /* PRQA S 2850 */
	0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040, /* PRQA S 2850 */
	0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240, /* PRQA S 2850 */
	0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441, /* PRQA S 2850 */
	0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41, /* PRQA S 2850 */
	0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840, /* PRQA S 2850 */
	0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41, /* PRQA S 2850 */
	0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40, /* PRQA S 2850 */
	0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640, /* PRQA S 2850 */
	0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041, /* PRQA S 2850 */
	0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240, /* PRQA S 2850 */
	0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441, /* PRQA S 2850 */
	0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41, /* PRQA S 2850 */
	0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840, /* PRQA S 2850 */
	0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41, /* PRQA S 2850 */
	0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40, /* PRQA S 2850 */
	0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640, /* PRQA S 2850 */
	0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041, /* PRQA S 2850 */
	0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241, /* PRQA S 2850 */
	0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440, /* PRQA S 2850 */
	0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40, /* PRQA S 2850 */
	0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841, /* PRQA S 2850 */
	0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40, /* PRQA S 2850 */
	0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41, /* PRQA S 2850 */
	0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641, /* PRQA S 2850 */
	0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040  /* PRQA S 2850 */
};

static uint16_t crc16(const uint8_t *data, int32_t length)
{
	uint16_t result = 0;
	uint16_t tableno = 0;
	int32_t i = 0;

	for (i = 0; i < length; i++) {
		tableno = ((result & 0xff) ^ (data[i] & 0xff)); /* PRQA S 1861, 4542, 4434, 4543, 4532, 1851 */
		result = ((result >> 8) & 0xff) ^ (uint16_t)crc16_table[tableno]; /* PRQA S 1861, 4542, 4434 */
	}

	return result;
}

static uint32_t get_cid_by_vch_id(uint64_t vch_id)
{
	return vch_id >> 32;
}

static void QueueInit(Queue *q) {
	q->front = q->rear = NULL;
	xos_mutex_create(&q->lock, 0, 0);
	xos_sem_create(&q->sem, 0, 0);
}

static bool QueueEmpty(Queue *q) {
	bool ret;

	ret = (q->front == NULL);

	return ret;
}

static int32_t QueueLen(Queue *q) {
	int32_t cnt = 0;

	xos_mutex_lock(&q->lock);
	for (QueueNode *tmp = q->front; tmp; tmp = tmp->next, cnt++) {}
	xos_mutex_unlock(&q->lock);

	return cnt;
}

static void QueuePush(Queue *q, unit64_t vch_id, const void *data, size_t size, int32_t reqType) {
	QueueNode *newNode = (QueueNode *)malloc(sizeof(QueueNode));
	if (!newNode) {
		DSP_INFO("alloc QueueNode failed\n");
		return;
	}

	struct TestTaskMsgRequestWorker *req = malloc(sizeof(struct TestTaskMsgRequestWorker) + size);
	if (!req) {
		DSP_INFO("alloc data with size:%d failed\n", size);
		free(newNode);
		return;
	}

	req->vch_id = vch_id;
	req->valid = 1;
	req->msg_size = size;
	req->reqType = reqType;
	if (data != NULL) {
		memcpy(req->msg_data, data, size);
	}

	newNode->next = NULL;
	newNode->data = (uint8_t *)req;

	xos_mutex_lock(&q->lock);
	if (QueueEmpty(q)) {
		q->front = q->rear = newNode;
	} else {
		q->rear->next = newNode;
		q->rear = newNode;
	}
	xos_sem_put(&q->sem);
	xos_mutex_unlock(&q->lock);
}

static bool QueuePop(Queue *q, struct QueueNode **node) {
	xos_sem_get(&q->sem);
	if (QueueEmpty(q)) {
		return false;
	}

	xos_mutex_lock(&q->lock);
	QueueNode *temp = q->front;
	*node = temp;
	q->front = q->front->next;
	if (q->front == NULL) {
		q->rear = NULL;
	}
	xos_mutex_unlock(&q->lock);

	return true;
}

static void QueueInvalidByPid(Queue *q, uint32_t pid) {
	xos_mutex_lock(&q->lock);
	for (QueueNode *node = q->front; node; node = node->next) {
		struct TestTaskMsgRequestWorker *req = (struct TestTaskMsgRequestWorker*)node->data;
		const struct hb_vdsp_user_msg *user_msg = (const struct hb_vdsp_user_msg*)req->msg_data;
		if (user_msg->pid == pid) {
			req->valid = 0;
			DSP_INFO("pid:%d mark invalid\n", pid);
		}
	}
	xos_mutex_unlock(&q->lock);
}

static void QueueFree(Queue *q) {
	xos_mutex_lock(&q->lock);
	while (!QueueEmpty(q)) {
		QueueNode *temp = q->front;
		q->front = q->front->next;
		free(temp->data);
		free(temp);
	}
	q->rear = NULL;
	xos_mutex_unlock(&q->lock);
}

static void hb_vdsp_msg_callback_loopback_test(
	unit64_t vch_id, const uint8_t *msg_data, uint32_t msg_size, void *userdata)
{
	hb_vdsp_msg_reply(vch_id, msg_data, msg_size);
}

static void vdsp_print_buf(uint8_t *buf, int32_t buf_size)
{
	int32_t i = 0, remain_size, printed_size;

	remain_size = buf_size;
	printed_size = 0;
	while (remain_size > 0) {
		for (i = 0; ((i < 10) && (i < remain_size)); i++) {
			printf("0x%x ", buf[i + printed_size]);
		}
		printf("\n");
		if (remain_size >= 10) {
			remain_size -= 10;
			printed_size += 10;
		} else {
			remain_size = 0;
		}
	}
}

static void hb_vdsp_msg_callback_loopback_crc_ctl_test(
	unit64_t vch_id, const uint8_t *msg_data, uint32_t msg_size, void *userdata)
{
	uint16_t recv_crc_in, send_crc, recv_crc;
	char fail_str[] = "failed";
	uint8_t *msg_ret_data = NULL;
	struct hb_vdsp_user_msg * usr_msg_data = NULL;
	int32_t i = 0;

	usr_msg_data = (struct hb_vdsp_user_msg *)malloc(msg_size);
	msg_ret_data = (uint8_t *)usr_msg_data;
	memcpy(msg_ret_data, msg_data, msg_size);

	// vdsp_print_buf(msg_ret_data, msg_size);

	// crc data check
	recv_crc = crc16(msg_ret_data, msg_size - 2U);
	recv_crc_in = ((uint16_t)msg_ret_data[msg_size - 2U] << 0x8U) | msg_ret_data[msg_size - 1U];
	// printf("recv_crc: 0x%x, recv_crc_in: 0x%x\n", recv_crc, recv_crc_in);
	// printf(" msg_size:%d\n", msg_size);
	if (recv_crc_in != recv_crc) {
		memset(usr_msg_data->msg_data, 0x0, msg_size - sizeof(struct hb_vdsp_user_msg));
		memcpy(usr_msg_data->msg_data, fail_str, sizeof(fail_str) - 1);
	} else {
		for (i = 0; i < msg_size - sizeof(struct hb_vdsp_user_msg) - 2; i++) {
			usr_msg_data->msg_data[i] = (msg_size - sizeof(struct hb_vdsp_user_msg) - 2 - i) & 0xFFU;
		}
	}
	send_crc = crc16(msg_ret_data, msg_size - 2U);
	msg_ret_data[msg_size - 2U] = (send_crc & 0xFF00U) >> 8U;
	msg_ret_data[msg_size - 1U] = send_crc & 0xFFU;
	if (g_event_cb_flag) {
		printf("ready to return msg\n");
		hb_vdsp_msg_reply(vch_id, msg_ret_data, msg_size);
	}
	free(msg_ret_data);
}

static void hb_vdsp_msg_callback_loopback_crc_test(
	unit64_t vch_id, const uint8_t *msg_data, uint32_t msg_size, void *userdata)
{
	uint16_t recv_crc_in, send_crc, recv_crc;
	char fail_str[] = "failed";
	uint8_t *msg_ret_data = NULL;
	struct hb_vdsp_user_msg * usr_msg_data = NULL;
	int32_t i = 0;

	usr_msg_data = (struct hb_vdsp_user_msg *)malloc(msg_size);
	msg_ret_data = (uint8_t *)usr_msg_data;
	memcpy(msg_ret_data, msg_data, msg_size);

	// vdsp_print_buf(msg_ret_data, msg_size);

	// crc data check
	recv_crc = crc16(msg_ret_data, msg_size - 2U);
	recv_crc_in = ((uint16_t)msg_ret_data[msg_size - 2U] << 0x8U) | msg_ret_data[msg_size - 1U];
	// printf("recv_crc: 0x%x, recv_crc_in: 0x%x\n", recv_crc, recv_crc_in);
	// printf(" msg_size:%d\n", msg_size);
	if (recv_crc_in != recv_crc) {
		memset(usr_msg_data->msg_data, 0x0, msg_size - sizeof(struct hb_vdsp_user_msg));
		memcpy(usr_msg_data->msg_data, fail_str, sizeof(fail_str) - 1);
	} else {
		for (i = 0; i < msg_size - sizeof(struct hb_vdsp_user_msg) - 2; i++) {
			usr_msg_data->msg_data[i] = (msg_size - sizeof(struct hb_vdsp_user_msg) - 2 - i) & 0xFFU;
		}
	}
	send_crc = crc16(msg_ret_data, msg_size - 2U);
	msg_ret_data[msg_size - 2U] = (send_crc & 0xFF00U) >> 8U;
	msg_ret_data[msg_size - 1U] = send_crc & 0xFFU;
	hb_vdsp_msg_reply(vch_id, msg_ret_data, msg_size);
	free(msg_ret_data);
}

static void hb_vdsp_event_callback_test(
	unit64_t vch_id, const struct hb_vdsp_event *event, void *userdata)
{
	struct task_worker_thread_ctx_s *ctx = userdata;
	Queue *q = &ctx->q;
	uint32_t cid = get_cid_by_vch_id(vch_id);

	DSP_INFO("cid:%d pid:%d event type:%d begin\n", cid, event->pid, event->type);

	xos_mutex_lock(&q->lock);
	QueueNode *current = q->front;
	while (current != NULL) {
		struct TestTaskMsgRequestWorker *request = (struct TestTaskMsgRequestWorker*)current->data;
		DSP_INFO("cid:%d \n", cid);
		current = current->next;
	}
	xos_mutex_unlock(&q->lock);

	struct hb_vdsp_user_msg user_msg = {
		.pid = event->pid,
	};
	QueuePush(&ctx->q, vch_id, &user_msg, sizeof(user_msg), E_REQTYPE_INVALID_TASK);
	xos_sem_get(&ctx->invalidDoneSem);

	DSP_INFO("cid:%d pid:%d event type:%d end\n", cid, event->pid, event->type);
}

static void access_range(void *addr, ssize_t size)
{
	uint8_t chksum = 0;
	int8_t *p = (int8_t*)addr;
	for (ssize_t idx = 0; idx < size; idx++) {
		chksum += p[idx];
	}
}

static int32_t task_worker_thread_func(void *arg, int32_t data)
{
	struct task_worker_thread_ctx_s *ctx = (struct task_worker_thread_ctx_s *)arg;
	Queue *q = &ctx->q;

	for (;;) {
		QueueNode *node;
		QueuePop(q, &node);
		struct TestTaskMsgRequestWorker *req = (struct TestTaskMsgRequestWorker*)node->data;
		const struct hb_vdsp_user_msg *user_msg = (const struct hb_vdsp_user_msg*)req->msg_data;
		uint32_t cid = get_cid_by_vch_id(req->vch_id);
		uint32_t pid = user_msg->pid;
		if (req->reqType == E_REQTYPE_INVALID_TASK) {
			QueueInvalidByPid(q, pid);
			DSP_INFO("cid:%d pid:%d queue task invalid done\n", cid, pid);
			xos_sem_put(&ctx->invalidDoneSem);
			g_event_cb_flag = false;
		} else {
			const struct TestTaskMsgRequest* test_req = (const struct TestTaskMsgRequest*)user_msg->msg_data;
			DSP_INFO("cid:%d iova:0x%x size:0x%x access begin\n", cid, test_req->iova, test_req->size);
			if (1 == req->valid) {
				access_range((void *)test_req->iova, test_req->size);
			} else {
				DSP_INFO("cid:%d iova:0x%x size:0x%x access is invalid\n", cid, test_req->iova, test_req->size);
			}
			DSP_INFO("cid:%d iova:0x%x size:0x%x access end\n", cid, test_req->iova, test_req->size);
			hb_vdsp_msg_reply(req->vch_id, (uint8_t *)req->msg_data, req->msg_size);
		}
		free(node->data);
		free(node);
	}

	return 0;
}

static void hb_vdsp_msg_work_thread_start()
{
	static bool start_flag = 0;
	if (start_flag) {
		return;
	}
	start_flag = 1;

	int32_t ret = 0;

	struct task_worker_thread_ctx_s *ctx = malloc(sizeof(*ctx));
	struct thread_cxt_s *base = &ctx->base;
	base->th_name = "task_worker";
	base->th_func = task_worker_thread_func;
	base->prio = 6;

	xos_sem_create(&ctx->invalidDoneSem, 0, 0);

	QueueInit(&ctx->q);

	ret = xos_thread_create(&base->th, 0, base->th_func, ctx, base->th_name,
		base->stack, sizeof(base->stack), base->prio, 0, 0);

	g_task_worker_thread_ctx = ctx;
}

static void hb_vdsp_msg_callback_test_worker(
	unit64_t vch_id, const uint8_t *msg_data, uint32_t msg_size, void *userdata)
{
	QueuePush(&g_task_worker_thread_ctx->q, vch_id, msg_data, msg_size, E_REQTYPE_NORMAL);
}

int32_t hb_vdsp_msg_test(rpmsg_handle *handle_test, int32_t *param)
{
	switch(param[0]) {
	case TC_TASK_LOOPBACK:
		hb_vdsp_msg_callback_register(hb_vdsp_msg_callback_loopback_test, NULL);
		break;
	case TC_TASK_TEST_WORKER:
		hb_vdsp_msg_work_thread_start();
		hb_vdsp_msg_callback_register(hb_vdsp_msg_callback_test_worker, g_task_worker_thread_ctx);
		hb_vdsp_event_callback_register(hb_vdsp_event_callback_test, g_task_worker_thread_ctx);
		break;
	case TC_MSG_LOOPBACK_CRC:
		hb_vdsp_msg_callback_register(hb_vdsp_msg_callback_loopback_crc_test, NULL);
		break;
	case TC_MSG_LOOPBACK_CRC_CTL:
		if (!g_worker_thread_init_flag) {
			DSP_INFO("hb_vdsp_msg_work_thread_start\n");
			hb_vdsp_msg_work_thread_start();
			g_worker_thread_init_flag = true;
		}
		DSP_INFO("change event cb flag to true\n");
		g_event_cb_flag = true;
		hb_vdsp_msg_callback_register(hb_vdsp_msg_callback_loopback_crc_ctl_test, NULL);
		hb_vdsp_event_callback_register(hb_vdsp_event_callback_test, g_task_worker_thread_ctx);
		break;
	default:
		DSP_WARN("unknown param[0]:%d\n", param[0]);
		break;
	}

	return 0;
}
