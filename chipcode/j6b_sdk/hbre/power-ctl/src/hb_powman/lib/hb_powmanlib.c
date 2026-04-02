#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>
#include <sys/epoll.h>

#include "hb_powman.h"

#include "message.h"
#include "log.h"

#ifdef __QNX__
#define EPOLLRDHUP EPOLLHUP
#endif

#define RECONNECT_INTERVAL   2
#define EPOLL_TIMEOUT_MS     100


static int32_t msg_send(hb_powman *ctx, PowmanMsg *msg)
{
	int32_t err;
	ssize_t ret;

	if (NULL == ctx) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: msg_send failed - ctx is NULL\n");
		return -1;
	}
	if (ctx->sock_fd < 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: msg_send failed - invalid sock_fd=%d\n", ctx->sock_fd);
		return -1;
	}
	if (NULL == msg) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: msg_send failed - msg is NULL\n");
		return -1;
	}

	ret = send(ctx->sock_fd, msg, sizeof(PowmanMsg), 0);
	if (ret != (ssize_t)sizeof(PowmanMsg)) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: send failed - %d %s (ctx=[%s:%d])\n",
			   err, strerror(err), ctx->client_id.name, ctx->client_id.pid);
		return -1;
	}
	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
static int32_t msg_recv(hb_powman *ctx, PowmanMsg *msg)
{
	int32_t err;
	ssize_t ret;

	if (NULL == ctx) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: msg_recv failed - ctx is NULL\n");
		return -1;
	}
	if (ctx->sock_fd < 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: msg_recv failed - invalid sock_fd=%d\n", ctx->sock_fd);
		return -1;
	}
	if (NULL == msg) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: msg_recv failed - msg is NULL\n");
		return -1;
	}

	memset(msg, 0, sizeof(PowmanMsg));
	ret = recv(ctx->sock_fd, msg, sizeof(PowmanMsg), 0);
	if (ret < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: recv failed - %d %s (ctx=[%s:%d])\n",
			   err, strerror(err), ctx->client_id.name, ctx->client_id.pid);
		return -1;
	} else if (ret == 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: recv returned 0 - connection closed (ctx=[%s:%d])\n",
			   ctx->client_id.name, ctx->client_id.pid);
		return -1;
	} else {
		/** do nothing */
	}

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t socket_init(hb_powman *ctx)
{
	int32_t err;
	struct epoll_event ev = {0};

	if (NULL == ctx) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: socket_init failed - ctx is NULL\n");
		return -1;
	}

	if (ctx->sock_fd > 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: socket_init warning - sock_fd already valid=%d, closing it\n",
			   ctx->sock_fd);
		close(ctx->sock_fd);
		ctx->sock_fd = -4;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ctx->sock_fd = client_socket_init();
	if (ctx->sock_fd < 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: socket create failed - %d, (ctx=[%s:%d])\n", ctx->sock_fd,
			ctx->client_id.name, ctx->client_id.pid);
		return -1;
	}

	if (ctx->epoll_fd < 0) {
		ctx->epoll_fd = epoll_create1(0);
		if (ctx->epoll_fd < 0) {
			err = errno;
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
			pwr_log(LOG_ERR, "libpowman: epoll_create failed - %d %s\n", err, strerror(err));
			close(ctx->sock_fd);
			ctx->sock_fd = -1;
			return -1;
		}
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ev.events = EPOLLIN | EPOLLHUP | EPOLLERR | EPOLLRDHUP;
	ev.data.fd = ctx->sock_fd;
	if (epoll_ctl(ctx->epoll_fd, EPOLL_CTL_ADD, ctx->sock_fd, &ev) < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: epoll_ctl add sock_fd failed - %d %s\n", err, strerror(err));
		close(ctx->sock_fd);
		ctx->sock_fd = -1;
		return -1;
	}

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t client_register(hb_powman *ctx)
{
	PowmanMsg ack_msg;
	PowmanMsg reg_msg;
	int32_t ret;

	if (NULL == ctx) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: client_register failed - ctx is NULL\n");
		return -1;
	}

	reg_msg.msg_type = POWMAN_MSG_REGISTER;
	reg_msg.data.reg_req.client_id = ctx->client_id;
	reg_msg.data.reg_req.priority = ctx->priority;

	ret = msg_send(ctx, &reg_msg);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: client_register failed - msg_send reg_msg failed (ctx=[%s:%d])\n",
			   ctx->client_id.name, ctx->client_id.pid);
		return ret;
	}
	ret = msg_recv(ctx, &ack_msg);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: client_register failed - msg_recv reg_ack failed (ctx=[%s:%d])\n",
			   ctx->client_id.name, ctx->client_id.pid);
		return ret;
	}
	if (ack_msg.msg_type != POWMAN_MSG_REG_ACK) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: client_register failed - invalid ack msg type=%d (ctx=[%s:%d])\n",
			   ack_msg.msg_type, ctx->client_id.name, ctx->client_id.pid);
		return -1;
	}
	if (ack_msg.data.ret_code != 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: hb_powman_register failed - reg_ack ret_code=%d (ctx=[%s:%d])\n",
			   ack_msg.data.ret_code, ctx->client_id.name, ctx->client_id.pid);
		return -1;
	}

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
static void *recv_thread_func(void *arg)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	hb_powman *ctx = (hb_powman *)arg;
	PowmanMsg msg;
	PowmanMsg ack_msg;
	int32_t ret, i;
	int32_t nfds;
	struct epoll_event events[1];

err_reconnect:
	if (NULL == ctx) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: recv_thread_func exiting - ctx is NULL\n");
		return NULL;
	}

	if (ctx->running == 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: recv_thread_func exiting - ctx is stopping\n");
		return NULL;
	}
	ret = socket_init(ctx);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: hb_powman_register failed - socket_init failed, (ctx=[%s:%d])\n",
			ctx->client_id.name, ctx->client_id.pid);
		sleep(RECONNECT_INTERVAL);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_15_2_violation:SUPPRESS], ## violation reason SYSSW_V_15.2.01
		goto err_reconnect;
	}

	ret = client_register(ctx);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: client register failed, retry - %d\n", ret);
		sleep(RECONNECT_INTERVAL);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_15_2_violation:SUPPRESS], ## violation reason SYSSW_V_15.2.01
		goto err_reconnect;
	}

	while (ctx->running == 1) {
		nfds = epoll_wait(ctx->epoll_fd, events, 1, EPOLL_TIMEOUT_MS);
		if (nfds < 0 && errno != EINTR) {
			int32_t err = errno;
			if (err == EBADF) {
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
				pwr_log(LOG_INFO, "libpowman: epoll_wait exit (ctx=[%s:%d])\n",
					ctx->client_id.name, ctx->client_id.pid);
				return NULL;
			}
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
			pwr_log(LOG_ERR, "libpowman: epoll_wait failed - %d %s (ctx=[%s:%d])\n",
				err, strerror(err), ctx->client_id.name, ctx->client_id.pid);
			continue;
		} else if (nfds == 0) {
			continue;
		} else {
			/** do nothing */
		}
		for (i = 0; i < nfds; i++) {
			ret = msg_recv(ctx, &msg);
			if (ret != 0) {
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
				pwr_log(LOG_ERR, "libpowman: connection lost [name=%s, pid=%d], will reconnect\n",
						ctx->client_id.name, ctx->client_id.pid);
				sleep(RECONNECT_INTERVAL);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				//coverity[misra_c_2012_rule_15_2_violation:SUPPRESS], ## violation reason SYSSW_V_15.2.01
				goto err_reconnect;
			}

			switch (msg.msg_type) {
				case POWMAN_MSG_NOTIFY:
					switch (msg.data.event) {
						case POWMAN_EVENT_SUSPEND:
							//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
							//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
							pwr_log(LOG_INFO, "libpowman: [%s:%d] receive suspend event\n",
								ctx->client_id.name, ctx->client_id.pid);
							if (ctx->suspend_cb == NULL) {
								//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
								//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
								pwr_log(LOG_ERR, "libpowman: [%s:%d] no suspend callback registered\n",
									ctx->client_id.name, ctx->client_id.pid);
								ret = -1;
								break;
							}
							ret = ctx->suspend_cb(ctx->user_data);
							if (ret != 0) {
								//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
								//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
								pwr_log(LOG_ERR, "libpowman: [%s:%d] suspend callback failed - ret=%d\n",
									ctx->client_id.name, ctx->client_id.pid, ret);
							}
							break;
						case POWMAN_EVENT_RESUME:
							//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
							//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
							pwr_log(LOG_INFO, "libpowman: [%s:%d] receive resume event\n",
								ctx->client_id.name, ctx->client_id.pid);
							if (ctx->resume_cb == NULL) {
								//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
								//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
								pwr_log(LOG_ERR, "libpowman: [%s:%d] no resume callback registered\n",
									ctx->client_id.name, ctx->client_id.pid);
								ret = -1;
								break;
							}
							ret = ctx->resume_cb(ctx->user_data);
							if (ret != 0) {
								//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
								//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
								pwr_log(LOG_ERR, "libpowman: [%s:%d] resume callback failed - ret=%d\n",
									ctx->client_id.name, ctx->client_id.pid, ret);
							}
							break;
						default:
							//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
							//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
							pwr_log(LOG_ERR, "libpowman: [%s:%d] unknown event type=%d\n",
								ctx->client_id.name, ctx->client_id.pid, msg.data.event);
							ret = -1;
							break;
					}

					ack_msg.msg_type = POWMAN_MSG_EXEC_ACK;
					ack_msg.data.ret_code = ret;
					ret = msg_send(ctx, &ack_msg);
					if (ret != 0) {
						//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
						//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
						pwr_log(LOG_ERR, "libpowman: send ack failed, connection lost [name=%s, pid=%d]\n",
							ctx->client_id.name, ctx->client_id.pid);
						sleep(RECONNECT_INTERVAL);
						//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
						//coverity[misra_c_2012_rule_15_2_violation:SUPPRESS], ## violation reason SYSSW_V_15.2.01
						goto err_reconnect;
					}
					break;
				default:
					//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
					//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
					pwr_log(LOG_ERR, "libpowman: [%s:%d] unknown msg type=%d\n",
						ctx->client_id.name, ctx->client_id.pid, msg.msg_type);
					break;
			}
		}
	}

	return NULL;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
hb_powman* hb_powman_register(void *user_data,
		const char *client_name,
		int32_t priority,
		struct hb_powman_pm_ops *ops)
{
	hb_powman *ctx = NULL;
	int32_t err, ret;
	pid_t pid;
	pthread_attr_t pattr;

	if (NULL == client_name) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: hb_powman_register failed - client_name is NULL\n");
		return NULL;
	}
	if (strlen(client_name) >= NAME_MAX_LEN) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: hb_powman_register failed - client_name too long (max=%d)\n",
			   NAME_MAX_LEN - 1U);
		return NULL;
	}
	if (NULL == ops) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: hb_powman_register failed - ops is NULL\n");
		return NULL;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS] ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	ctx = (hb_powman *)malloc(sizeof(hb_powman));
	if (NULL == ctx) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: malloc ctx failed - %d %s\n", err, strerror(err));
		return NULL;
	}
	memset(ctx, 0, sizeof(hb_powman));

	strncpy(ctx->client_id.name, client_name, NAME_MAX_LEN - 1U);
	ctx->client_id.name[NAME_MAX_LEN - 1U] = '\0';
	pid = getpid();
	ctx->client_id.pid = pid;
	ctx->suspend_cb = ops->suspend;
	ctx->resume_cb = ops->resume;
	ctx->user_data = user_data;
	ctx->priority = priority;
	ctx->running = 1;
	ctx->epoll_fd = -1;

	ret = pthread_attr_init(&pattr);
	if (ret != 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: pthread attr init failed - %d %s (ctx=[%s:%d])\n",
			   err, strerror(err), ctx->client_id.name, ctx->client_id.pid);
		hb_powman_unregister(ctx);
		return NULL;
	}
	pthread_attr_setstacksize(&pattr, 32 * 1024);

	if (pthread_create(&ctx->recv_thread, &pattr, recv_thread_func, ctx) != 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: pthread_create failed - %d %s (ctx=[%s:%d])\n",
			   err, strerror(err), ctx->client_id.name, ctx->client_id.pid);
		hb_powman_unregister(ctx);
		return NULL;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	pwr_log(LOG_INFO, "libpowman: register success [name=%s, pid=%d, priority=%d]\n",
		   ctx->client_id.name, ctx->client_id.pid, priority);
	return ctx;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int32_t hb_powman_unregister(hb_powman *ctx)
{
	if (NULL == ctx) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: hb_powman_unregister failed - ctx is NULL\n");
		return -1;
	}
	ctx->running = 0;
	if (ctx->epoll_fd >= 0) {
		close(ctx->epoll_fd);
		ctx->epoll_fd = -1;
	}
	if (ctx->sock_fd >= 0) {
		close(ctx->sock_fd);
		ctx->sock_fd = -3;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ctx->recv_thread != 0) {
		pthread_join(ctx->recv_thread, NULL);
		ctx->recv_thread = 0;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	pwr_log(LOG_INFO, "libpowman: destroy resources [name=%s, pid=%d]\n",
		   ctx->client_id.name, ctx->client_id.pid);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(ctx);

	return 0;
}
