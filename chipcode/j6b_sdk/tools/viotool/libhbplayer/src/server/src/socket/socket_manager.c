#include <string.h>
#include <errno.h>
#include <stdio.h>
#include <signal.h>
#include <pthread.h>

// libevent
#include <event2/bufferevent.h>
#include <event2/buffer.h>
#include <event2/listener.h>
#include <event2/util.h>
#include <event2/event.h>

#include "common/server_cmd.h"
#include "socket/socket_manager.h"
#include "manager/receive_buf.h"
#include "common/log_list.h"

static char data[MAX_RESERVED_DATA];

void read_data_reset(socket_rec_t *rece_info)
{
	rece_info->read_flag = READ_CMD_NEW_HEADER;
}

void read_reserved_data(struct bufferevent *bev, tool_base_t * t_base, uint32_t len)
{
	uint32_t size = len;
	uint32_t temp = 0;
	while (size > 0) {
		temp = size < MAX_RESERVED_DATA ?  size : MAX_RESERVED_DATA;
		temp = bufferevent_read(bev, data, temp);
		size -= temp;
	}
}

static void read_ctrl_buf(struct bufferevent *bev, tool_base_t * t_base, cmd_header_new_t *cmd_header)
{
	int32_t ret = 0;
	size_t size = 0;
	data_info_t *list = NULL;

	ret = get_free_receive_buf(&t_base->receive_buf, &list);
	if (ret) {
		// read data by reserved data
		read_reserved_data(bev, t_base, cmd_header->len);
		return;
	}

	memcpy(&list->message, cmd_header, sizeof(cmd_header_new_t));
	// check buf is ok
	check_receive_buf_size(list, list->message.len);
	if (list->message.len) {
		size = bufferevent_read(bev, list->ptr, list->message.len);
	} else {
		size = 0;
	}
	// check read data is ok, TODO
	if (list->message.len != size) {
		list->use_size = 0;
		backfill_free_receive_buf(&t_base->receive_buf, list);
	} else {
		list->use_size = size;
		set_free_receive_buf(&t_base->receive_buf, list);
	}
}

static uint32_t read_buf_data(struct bufferevent *bev, tool_base_t * t_base)
{
	struct evbuffer *input = bufferevent_get_input(bev);
    size_t size = evbuffer_get_length(input);
	cmd_header_new_t *cmd_header = &t_base->rece_info.cmd_header;
	tranfer_info_t *tranfer_ctrl = &t_base->rece_info.tranfer_ctrl;

	if (size < cmd_header->len) {
		return cmd_header->len;
	}

	switch (cmd_header->type) {
		case NET_SEND_CFG:
			if (cmd_header->len != sizeof(tranfer_info_t)) {
				read_reserved_data(bev, t_base, cmd_header->len);
			} else {
				size = bufferevent_read(bev, tranfer_ctrl, cmd_header->len);
				vmon_info("%s--%d, cmd[%ld] data raw_enable %d, yuv_enable %d, open %d\n", __func__, __LINE__,
						size, tranfer_ctrl->raw_enable, tranfer_ctrl->yuv_enable, tranfer_ctrl->tcp_open);
			}
			break;
		case ACT_CTL_DATA:
		case MESSAGE_CTL_DEFINE_BY_USE:
			read_ctrl_buf(bev, t_base, cmd_header);
			break;
		default:
			read_reserved_data(bev, t_base, cmd_header->len);
			break;
	}

	t_base->rece_info.read_flag = READ_CMD_NEW_HEADER;
	size = sizeof(cmd_header_new_t);

	return size;
}

static uint32_t read_header_info(struct bufferevent *bev, tool_base_t * t_base)
{
	struct evbuffer *input = bufferevent_get_input(bev);
    size_t size = evbuffer_get_length(input);
	cmd_header_new_t *cmd_header = &t_base->rece_info.cmd_header;

    if (size >= sizeof(cmd_header_new_t))
    {
		size = bufferevent_read(bev, cmd_header, sizeof(cmd_header_new_t));
		t_base->rece_info.read_flag = READ_BUF_DATA_NEW_HEADER;
		size = cmd_header->len;
		// printf("%s--%d, cmd len is %d!\n", __func__, __LINE__, cmd_header->len);
		// printf("%s--%d, cmd type is %d!\n", __func__, __LINE__, cmd_header->type);
		// printf("%s--%d, cmd format is %d!\n", __func__, __LINE__, cmd_header->format);
		// printf("%s--%d, cmd header start is %0x!\n", __func__, __LINE__, cmd_header->header_start);
		// printf("%s--%d, cmd header idx is %0x!\n", __func__, __LINE__, cmd_header->header_check2);
		// printf("%s--%d, cmd header end is %0x!\n", __func__, __LINE__, cmd_header->header_end);
		if ((cmd_header->header_start != TOOL_HEADER_START_N) ||
				(cmd_header->header_check1 != TOOL_HEADER_CHECK1_N) ||
				(cmd_header->header_end != TOOL_HEADER_END_N)) {
			vmon_err("%s--%d, cmd header is err, please check code, start 0x%x, check1 0x%x, end 0x%x.\n",
					__func__, __LINE__, cmd_header->header_start, cmd_header->header_check1, cmd_header->header_end);
		}
	} else {
		size = sizeof(cmd_header_new_t);
	}

	return size;
}

int32_t read_data_from_pc(struct bufferevent *bev, tool_base_t * t_base)
{
	struct evbuffer *input = bufferevent_get_input(bev);
    size_t size = evbuffer_get_length(input);
	uint32_t len = 0;

	while (size >= len) {
		switch (t_base->rece_info.read_flag) {
			case READ_CMD_NEW_HEADER:
				len = read_header_info(bev, t_base);
			break;
			case READ_BUF_DATA_NEW_HEADER:
				len = read_buf_data(bev, t_base);
			break;
			default:
				printf("%s---------------------------%d, len %d, size %ld, status %d\n", __func__, __LINE__, len, size, t_base->rece_info.read_flag);
			break;
		}
		size = evbuffer_get_length(input);
	}

	return 0;
}

int32_t write_data_to_pc(struct bufferevent *bev, tool_base_t * t_base)
{
	struct evbuffer *output = bufferevent_get_output(bev);
	size_t size = evbuffer_get_length(output);

	return (int32_t)size;
}

int32_t socket_data_write_bd(tool_base_t * t_base, void *p1, uint32_t size1, void *p2,
    uint32_t size2, void *p3, uint32_t size3, void *p4, uint32_t size4, void *p5, uint32_t size5)
{
    int32_t ret = 0;
	acquire_mutex(t_base->socket.send_mutex);
	struct bufferevent *bev = t_base->socket.bev[0];
    if (bev) {
		struct evbuffer *buf = evbuffer_new();
		if (buf == NULL) {
			vmon_err("%s----%d, new evbuf is null.\n", __func__, __LINE__);
			release_mutex(t_base->socket.send_mutex);
			return -1;
		}
		ret = evbuffer_expand(buf, size1 + size2 + size3 + size4 + size5);
		if (size1 && p1) {
			ret |= evbuffer_add(buf, p1, size1);
		}
		if (size2 && p2) {
			ret |= evbuffer_add(buf, p2, size2);
		}
		if (size3 && p3) {
			ret |= evbuffer_add(buf, p3, size3);
		}
		if (size4 && p4) {
			ret |= evbuffer_add(buf, p4, size4);
		}
		if (size5 && p5) {
			ret |= evbuffer_add(buf, p5, size5);
		}
		ret |= bufferevent_write_buffer(bev, buf);
		evbuffer_free(buf);
		if (ret) {
			vmon_err("%s----%d, evbuf write is failed.\n", __func__, __LINE__);
		}
    }
    release_mutex(t_base->socket.send_mutex);

    return ret;
}

static param_balance_t *get_balance_param(void)
{
	static param_balance_t balance[MAX_BALANCE_PARAM_NUM] = {0};

	return &balance[0];
}

static uint32_t check_socket_buf_is_full(tool_base_t * t_base)
{
	uint32_t full_flag = 2u;
	uint32_t full_buf_num = 0u;
	char *full_buf_num_flag = NULL;

	full_buf_num_flag = getenv("FULL_BUF_NUM_FLAG");

	if (full_buf_num_flag) {
		full_buf_num = atoi(full_buf_num_flag);
	}

	struct bufferevent *bev = t_base->socket.bev[0u];
    if (bev) {
		struct evbuffer *output = bufferevent_get_output(bev);
		size_t size = evbuffer_get_length(output);

		if (size <= (full_buf_num * 3840u * 2160u * 2u)) {
			full_flag = 0u;
		} else if (size <= (10u * 3840u * 2160u * 2u)) {
			full_flag = 1u;
		} else {
			full_flag = 2u;
		}
	}

	return full_flag;
}

static void clear_idle_buf(tranfer_info_t *tranfer_ctrl)
{
	uint32_t i = 0u;
	param_balance_t * p_balance = get_balance_param();

	for (i = 0u; i < MAX_BALANCE_PARAM_NUM; i++) {
		if ((p_balance[i].flag != 0u) &&
			(tranfer_ctrl->tcp_open == 0u)) {
			memset(&p_balance[i], 0, sizeof(param_balance_t));
		}

		if ((p_balance[i].flag != 0u) &&
			(p_balance[i].type == RAW_DATA) &&
			(tranfer_ctrl->raw_enable == 0u)) {
			memset(&p_balance[i], 0, sizeof(param_balance_t));
		}
	}
}

static void send_data_load_balance(cmd_header_new_t *header, uint32_t send_flag)
{
	uint32_t i = 0u;
	uint32_t index_i = MAX_BALANCE_PARAM_NUM;
	uint32_t empty_i = MAX_BALANCE_PARAM_NUM;
	param_balance_t *p_balance = get_balance_param();

	for (i = 0u; i < MAX_BALANCE_PARAM_NUM; i++) {
		if ((p_balance[i].flag != 0u) &&
			(p_balance[i].type == header->type) &&
			(p_balance[i].pipe == header->packinfo.r_i.pipe_id) &&
			(p_balance[i].chn == header->packinfo.r_i.chn_id)) {
			index_i = i;
			break;
		}
		if ((empty_i == MAX_BALANCE_PARAM_NUM) &&
			(p_balance[i].flag == 0u)) {
			empty_i = i;
		}
	}

	if ((index_i == MAX_BALANCE_PARAM_NUM) &&
			(empty_i != MAX_BALANCE_PARAM_NUM)) {
		p_balance[empty_i].type = header->type;
		p_balance[empty_i].pipe = header->packinfo.r_i.pipe_id;
		p_balance[empty_i].chn = header->packinfo.r_i.chn_id;
		p_balance[empty_i].flag = 1u;
		index_i = empty_i;
	}

	if (send_flag != 0u) {
		// change priority;
		for (i = 0u; i < MAX_BALANCE_PARAM_NUM; i++) {
			if (p_balance[i].flag != 0u) {
				p_balance[i].priority += 1u;
			}
		}
		if (index_i != MAX_BALANCE_PARAM_NUM) {
			p_balance[index_i].priority = 0u;
			p_balance[index_i].out_count = 0u;
		}
	} else {
		if (index_i != MAX_BALANCE_PARAM_NUM) {
			p_balance[index_i].out_count += 1u;
		}
	}
}

static uint32_t check_send_enable(tool_base_t *t_base, cmd_header_new_t *header) {
	uint32_t send_enable = 0u;
	uint32_t i = 0u;
	uint32_t max_priority = 0u;
	uint32_t max_out_count = 0u;
	uint32_t p_count = 0u;
	uint32_t buf_full_flag = 2u;
	uint32_t index_i = MAX_BALANCE_PARAM_NUM;
	param_balance_t *p_balance = get_balance_param();

	for (i = 0u; i < MAX_BALANCE_PARAM_NUM; i++) {
		if ((p_balance[i].flag != 0u) &&
			(p_balance[i].type == header->type) &&
			(p_balance[i].pipe == header->packinfo.r_i.pipe_id) &&
			(p_balance[i].chn == header->packinfo.r_i.chn_id)) {
			index_i = i;
		}
		if (p_balance[i].flag != 0u) {
			p_count++;
		}

		if (p_balance[i].priority > max_priority) {
			max_priority = p_balance[i].priority;
		}

		if (p_balance[i].out_count > max_out_count) {
			max_out_count = p_balance[i].out_count;
		}
	}

	if (index_i == MAX_BALANCE_PARAM_NUM) {
		send_enable = 1u;
		goto err_get_index;
	}

	buf_full_flag = check_socket_buf_is_full(t_base);
	if (buf_full_flag == 0u) {
		if (p_count <= 1u) {
			send_enable = 1u;
		} else {
			if ((p_balance[index_i].priority >= (p_count / 2u)) &&
					((p_balance[index_i].priority == max_priority) ||
					 (p_balance[index_i].out_count == max_out_count))) {
				send_enable = 1u;
			}
			if (p_balance[index_i].out_count > 15u) {
				send_enable = 1u;
			}
		}
	} else if (buf_full_flag == 1u ) {
		if (p_balance[index_i].out_count > 100u) {
			send_enable = 1u;
		}
	}

	vmon_dbg("%s-- %d, type %d, pipe %d, chn %d, id %d \n", __func__, __LINE__, header->type,
			header->packinfo.r_i.pipe_id, header->packinfo.r_i.chn_id, index_i);
	vmon_dbg("%s--%d, full_flag %d, p_count %d, priority %d, out_count %d, max_priority %d, enabel %d \n",
			__func__, __LINE__, buf_full_flag, p_count, p_balance[index_i].priority,
			p_balance[index_i].out_count, max_priority, send_enable);
err_get_index:
	send_data_load_balance(header, send_enable);

	return send_enable;
}

int32_t send_data_to_pc_limit_bd(tool_base_t *t_base, cmd_header_new_t *header,
	void *ptr, uint32_t size, void *ptr1, uint32_t size1, void *ptr2, uint32_t size2,
	void *ptr3, uint32_t size3)
{
	int32_t ret = 0;
	tranfer_info_t *tranfer_ctrl = &t_base->rece_info.tranfer_ctrl;

	clear_idle_buf(tranfer_ctrl);

	if ((t_base->socket.socket_num) && (tranfer_ctrl->tcp_open) && (check_send_enable(t_base, header) != 0u)) {
		ret = socket_data_write_bd(t_base, (void *)header, sizeof(cmd_header_new_t),
			ptr, size, ptr1, size1, ptr2, size2, ptr3, size3);
	} else {
		vmon_dbg("%s--%d, not send tcp_open %d\n", __func__, __LINE__, tranfer_ctrl->tcp_open);
	}

	return ret;
}

int32_t send_data_to_pc_full_bd(tool_base_t * t_base, cmd_header_new_t *header,
	void *ptr, uint32_t size, void *ptr1, uint32_t size1, void *ptr2, uint32_t size2,
	void *ptr3, uint32_t size3)
{
	int32_t ret = 0;
	tranfer_info_t *tranfer_ctrl = &t_base->rece_info.tranfer_ctrl;

	if ((tranfer_ctrl->tcp_open) && (t_base->socket.socket_num)) {
		ret = socket_data_write_bd(t_base, (void *)header, sizeof(cmd_header_new_t),
			ptr, size, ptr1, size1, ptr2, size2, ptr3, size3);
	} else {
		vmon_dbg("%s--%d, failed %d\n", __func__, __LINE__, ret);
	}

	return ret;
}

void mutex_init(sys_mutex *send_mutex)
{
    system_mutex_init(send_mutex);
}

void mutex_deinit(sys_mutex send_mutex)
{
    system_mutex_destroy(send_mutex);
    send_mutex = NULL;
}

void acquire_mutex(sys_mutex send_mutex)
{
    system_mutex_lock(send_mutex);
}

void release_mutex(sys_mutex send_mutex)
{
    system_mutex_unlock(send_mutex);
}

static int32_t callback_func_ctrl(tool_base_t *t_base, data_info_t *list)
{
	cmd_header_new_t *cmd_header = &list->message;
	int32_t ret = 0;
	void *arg = t_base->event.cbarg;

	if (cmd_header->type == ACT_CTL_DATA) {
		switch (cmd_header->format) {
			case ACT_HARDWARE_REG:
				// TODO
				if ((t_base->cb_param.cb_flag & EV_REG_FLAG) && (t_base->event.regcb)) {
					uint32_t pipeline = cmd_header->packinfo.s_i.pipe_id;
					uint32_t offset = cmd_header->metadata.reg_rw.offset;
					uint32_t *data = list->ptr;
					uint32_t size = cmd_header->metadata.reg_rw.size;
					uint32_t direction = cmd_header->packinfo.s_i.direction;
					uint32_t type = cmd_header->metadata.reg_rw.type;
					uint32_t plugin_id = cmd_header->plugin_id;
					ret = t_base->event.regcb(pipeline, plugin_id, offset, data, size, direction, type, arg);
				}
				// ack
				// printf("%s--%d, ctrl hardware is success!\n", __func__, __LINE__);
			break;
			case ACT_SOFTWARE_API:
				// TODO
				if ((t_base->cb_param.cb_flag & EV_API_FLAG) && (t_base->event.apicb)) {
					uint32_t pipeline = cmd_header->packinfo.s_i.pipe_id;
					uint32_t direction = cmd_header->packinfo.s_i.direction;
    				uint32_t cmd = 0;
					uint32_t id = 0;
					uint32_t *value = list->ptr;
					uint32_t plugin_id = cmd_header->plugin_id;
					ret = t_base->event.apicb(pipeline, plugin_id, direction, cmd, id, value, arg);
				}
				// ack
				// printf("%s--%d, ctrl api is success!\n", __func__, __LINE__);
			break;
			case ACT_SOFTWARE_CALIB:
				if ((t_base->cb_param.cb_flag & EV_CALIB_FLAG) && (t_base->event.calibcb)) {
					uint32_t pipeline = cmd_header->packinfo.s_i.pipe_id;
					uint32_t direction = cmd_header->packinfo.s_i.direction;
    				uint32_t type = cmd_header->metadata.calib_rw.type;
					uint32_t id = cmd_header->metadata.calib_rw.id;
					uint32_t width = cmd_header->metadata.calib_rw.width;
					uint32_t cols = cmd_header->metadata.calib_rw.cols;
					uint32_t rows = cmd_header->metadata.calib_rw.rows;
					uint32_t size = list->use_size;
					uint32_t *value = list->ptr;
					uint32_t plugin_id = cmd_header->plugin_id;
					ret = t_base->event.calibcb(pipeline, plugin_id, direction, type, id, width, rows,
							cols, value, size, arg);
				}
				// ack
				// printf("%s--%d, ctrl calib is success!\n", __func__, __LINE__);
			break;
			default:
				vmon_err("%s--%d, cmd[%d] is err!\n", __func__, __LINE__, cmd_header->format);
			break;
		}
	} else if (cmd_header->type == MESSAGE_CTL_DEFINE_BY_USE) {
		if ((t_base->cb_param.cb_flag & EV_COMMON_FLAG) && (t_base->event.commcb)) {
			void *ptr = NULL;
			uint32_t size = 0;
			ret = t_base->event.commcb(cmd_header, ptr, size, arg);
		}
		// ack
		// printf("%s--%d, cmd_type[%d] is err!\n", __func__, __LINE__, cmd_header->type);
	}
	list->use_size = 0;
	return ret;
}

static void *start_cb_thread(void *para)
{
    tool_base_t *t_base = (tool_base_t *)para;
	int32_t ret = 0;
	data_info_t *list = NULL;

	while (t_base->cb_param.cb_run) {
		usleep(50*1000);
		ret = get_busy_receive_buf(&t_base->receive_buf, &list);
		if (ret == 0) {
			callback_func_ctrl(t_base, list);
			ret = set_busy_receive_buf(&t_base->receive_buf, list);
			if (ret != 0) {
				vmon_err("%s---%d set busy list is not success, ret %d.\n", __func__, __LINE__, ret);
			}
		}
	}

	vmon_info("%s---%d thread is out.\n", __func__, __LINE__);
	pthread_exit(NULL);
}

int32_t start_callback_service(tool_base_t *t_base)
{
    if (t_base == NULL) {
        return -1;
    }

	t_base->cb_param.cb_run = 1;
	if (pthread_create(&(t_base->cb_param.cb_pid), NULL, start_cb_thread, t_base) != 0) {
		vmon_err("start_dump_server_thread start failed. \n");
		t_base->cb_param.cb_run = 0;
		return -1;
	} else {
		vmon_info("start_dump_server_thread start success. \n");
	}

	return 0;
}

void stop_callback_service(tool_base_t *t_base)
{
	if (t_base == NULL) {
        return;
    }

	t_base->cb_param.cb_run = 0;
	if (t_base->cb_param.cb_pid) {
		pthread_join(t_base->cb_param.cb_pid, NULL);
		t_base->cb_param.cb_pid = 0;
	}
}
