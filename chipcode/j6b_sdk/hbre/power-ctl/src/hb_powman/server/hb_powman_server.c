#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <sys/time.h>
#include <errno.h>

#include "hb_powman.h"
#include "list.h"
#include "message.h"
#include "log.h"

#ifdef __QNX__
#define EPOLLRDHUP (EPOLLHUP | EPOLLNVAL)
#endif

#define MAX_EVENTS 100
#define NOTIFY_TIMEOUT_MS   3000


typedef struct {
	struct list_head node;
	PowmanClientID client_id;
	int32_t priority;
	int32_t sock_fd;
	struct sockaddr_un addr;
	int32_t is_connected;
	int32_t is_suspend_success;
} AppRegistryItem;

typedef struct {
	int32_t listen_fd;
	int32_t epoll_fd;
	pthread_mutex_t reg_mutex;
	struct list_head head;
} PowmanServerCtx;

static PowmanServerCtx g_server_ctx = {0};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t socket_listen_init(void)
{
	int32_t err;
	int32_t opt;

	g_server_ctx.listen_fd = server_socket_init();
	if (g_server_ctx.listen_fd < 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: socket create failed - %d\n", g_server_ctx.listen_fd);
		return -1;
	}

	opt = 1;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	if (setsockopt(g_server_ctx.listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: setsockopt SO_REUSEADDR failed - %d %s\n", err, strerror(err));
		close(g_server_ctx.listen_fd);
		return -1;
	}

	if (listen(g_server_ctx.listen_fd, MAX_EVENTS) < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
		pwr_log(LOG_ERR, "server: listen path:%s failed - %d %s\n", HB_POWMAN_SOCKET_PATH(), err, strerror(err));
		close(g_server_ctx.listen_fd);
		return -1;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
	pwr_log(LOG_INFO, "server: start listening on path:%s\n", HB_POWMAN_SOCKET_PATH());

	return 0;
}

static int32_t epoll_init(void)
{
	int32_t err;
	struct epoll_event ev;

	g_server_ctx.epoll_fd = epoll_create1(0);
	if (g_server_ctx.epoll_fd < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: epoll_create failed - %d %s\n", err, strerror(err));
		return -1;
	}

	memset(&ev, 0, sizeof(ev));
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ev.events = EPOLLIN | EPOLLHUP | EPOLLERR | EPOLLRDHUP;
	ev.data.fd = g_server_ctx.listen_fd;
	if (epoll_ctl(g_server_ctx.epoll_fd, EPOLL_CTL_ADD, g_server_ctx.listen_fd, &ev) < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: epoll_ctl add listen_fd=%d failed - %d %s\n",
			   g_server_ctx.listen_fd, err, strerror(err));
		close(g_server_ctx.epoll_fd);

		return -1;
	}

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t registry_add(AppRegistryItem *item)
{
	int32_t ret = -1;
	AppRegistryItem *c_ctx;

	if (NULL == item) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: registry_add failed - item is NULL\n");
		return -1;
	}

	pthread_mutex_lock(&g_server_ctx.reg_mutex);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	list_for_each_entry(c_ctx, &g_server_ctx.head, node) {
		if (strcmp(c_ctx->client_id.name, item->client_id.name) != 0 ||
			c_ctx->client_id.pid != item->client_id.pid) {
			continue;
		}

		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_INFO, "server: client re-register [name=%s, pid=%d], update socket_fd from %d to %d\n",
				   item->client_id.name, item->client_id.pid,
				   c_ctx->sock_fd, item->sock_fd);

		if (c_ctx->sock_fd >= 0 && c_ctx->sock_fd != item->sock_fd) {
			close(c_ctx->sock_fd);
			c_ctx->sock_fd = item->sock_fd;
		}

		c_ctx->is_connected = 1;
		c_ctx->is_suspend_success = 0;
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out_unlock;
	}

	item->is_suspend_success = 0;
	item->is_connected = 1;

	list_add_tail(&item->node, &g_server_ctx.head);

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	pwr_log(LOG_INFO, "server: add client to registry [name=%s, fd=%d, pid=%d, priority=%d]\n",
		   item->client_id.name, item->sock_fd, item->client_id.pid, item->priority);

	ret = 0;

out_unlock:
	pthread_mutex_unlock(&g_server_ctx.reg_mutex);
	return ret;
}

static void registry_remove(int32_t sock_fd)
{
	AppRegistryItem *c_ctx, *n;

	pthread_mutex_lock(&g_server_ctx.reg_mutex);

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	list_for_each_entry_safe(c_ctx, n, &g_server_ctx.head, node) {
		if (c_ctx->sock_fd != sock_fd) {
			continue;
		}

		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_INFO, "server: remove client from registry [name=%s, pid=%d]\n",
			   c_ctx->client_id.name, c_ctx->client_id.pid);
		list_del(&c_ctx->node);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(c_ctx);
		break;
	}

	pthread_mutex_unlock(&g_server_ctx.reg_mutex);
}

static int32_t compare_prio_desc(const void *a, const void *b)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	AppRegistryItem *app_a = *(AppRegistryItem **)a;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	AppRegistryItem *app_b = *(AppRegistryItem **)b;

	if (app_a->priority > app_b->priority) {
		return -1;
	} else if (app_a->priority < app_b->priority) {
		return 1;
	} else {
		return 0;
	}
}

static int32_t compare_prio_asc(const void *a, const void *b)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	AppRegistryItem *app_a = *(AppRegistryItem **)a;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	AppRegistryItem *app_b = *(AppRegistryItem **)b;

	if (app_a->priority < app_b->priority) {
		return -1;
	} else if (app_a->priority > app_b->priority) {
		return 1;
	} else {
		return 0;
	}
}

static int32_t hb_powman_count(struct list_head *head)
{
	int32_t count = 0;
	AppRegistryItem *c_ctx;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	list_for_each_entry(c_ctx, head, node) {
		count++;
	}

	return count;
}

static void hb_powman_collect(struct list_head *head, AppRegistryItem **array, int32_t max)
{
	AppRegistryItem *c_ctx;
	int32_t	i = 0;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	list_for_each_entry(c_ctx, head, node) {
		array[i++] = c_ctx;
	}
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
static int32_t send_event_with_timeout(AppRegistryItem *app, PowmanEventType event)
{
	int32_t err;
	int32_t ret = -1;
	ssize_t send_len, recv_len;
	struct timeval timeout;
	PowmanMsg notify_msg;
	PowmanMsg ack_msg;

	if (NULL == app) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: send_event_with_timeout failed - app is NULL\n");
		return -1;
	}

	if (0 == app->is_connected) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: send_event_with_timeout failed - client offline [name=%s, pid=%d]\n",
			   app->client_id.name, app->client_id.pid);
		return -1;
	}

	memset(&timeout, 0, sizeof(timeout));
	timeout.tv_sec = NOTIFY_TIMEOUT_MS / 1000;
	timeout.tv_usec = (NOTIFY_TIMEOUT_MS % 1000) * 1000;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	if (setsockopt(app->sock_fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: setsockopt SO_RCVTIMEO failed - %d %s (client=[%s:%d])\n",
			   err, strerror(err), app->client_id.name, app->client_id.pid);
		return -1;
	}

	memset(&notify_msg, 0, sizeof(notify_msg));
	notify_msg.msg_type = POWMAN_MSG_NOTIFY;
	notify_msg.data.event = event;

	send_len = send(app->sock_fd, &notify_msg, sizeof(PowmanMsg), MSG_NOSIGNAL);
	if (send_len != (ssize_t)sizeof(PowmanMsg)) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: send event=%d failed - %d %s (client=[%s:%d])\n",
			   event, err, strerror(err), app->client_id.name, app->client_id.pid);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out_reset_timeout;
	}

	memset(&ack_msg, 0, sizeof(ack_msg));
	recv_len = recv(app->sock_fd, &ack_msg, sizeof(PowmanMsg), 0);
	if (recv_len < 0) {
		err = errno;
		const char *err_str = (errno == EAGAIN || errno == EWOULDBLOCK) ? "timeout" : "recv failed";
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: recv ack failed - %s (%d %s) (client=[%s:%d], event=%d)\n",
			   err_str, err, strerror(err), app->client_id.name, app->client_id.pid, event);
		ret = (errno == EAGAIN || errno == EWOULDBLOCK) ? -2 : -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out_reset_timeout;
	} else if (recv_len == 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: recv ack returned 0 - connection closed (client=[%s:%d], event=%d)\n",
			   app->client_id.name, app->client_id.pid, event);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out_reset_timeout;
	} else {
		/** do nothing */
	}

	if (ack_msg.msg_type != POWMAN_MSG_EXEC_ACK) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: invalid ack msg type - type=%d (client=[%s:%d], event=%d)\n",
			   ack_msg.msg_type, app->client_id.name, app->client_id.pid, event);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out_reset_timeout;
	}
	if (ack_msg.data.ret_code != 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: client exec event failed - ret_code=%d (client=[%s:%d], event=%d)\n",
			   ack_msg.data.ret_code, app->client_id.name, app->client_id.pid, event);
		ret = ack_msg.data.ret_code;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto out_reset_timeout;
	}

	if (event == POWMAN_EVENT_SUSPEND) {
		app->is_suspend_success = 1;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	pwr_log(LOG_INFO, "server: client event exec success [name=%s, pid=%d, event=%d]\n",
		   app->client_id.name, app->client_id.pid, event);
	ret = 0;

out_reset_timeout:
	memset(&timeout, 0, sizeof(timeout));

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	if (setsockopt(app->sock_fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout))) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: setsockopt SO_RCVTIMEO failed - %d %s (client=[%s:%d])\n",
			   err, strerror(err), app->client_id.name, app->client_id.pid);
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
static int32_t handle_suspend_event(void)
{
	int32_t i, fail_idx, handle_ret;
	int32_t count;
	int32_t ret;
	AppRegistryItem **list;

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	pwr_log(LOG_INFO, "===== server: handle suspend event (priority high→low) =====\n");

	pthread_mutex_lock(&g_server_ctx.reg_mutex);
	count = hb_powman_count(&g_server_ctx.head);
	if (count == 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_INFO, "server: no client registered, skip suspend event\n");
		pthread_mutex_unlock(&g_server_ctx.reg_mutex);
		return 0;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS] ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	list = malloc(count * sizeof(*list));
	if (list == NULL) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: malloc failed in handle_suspend_event\n");
		pthread_mutex_unlock(&g_server_ctx.reg_mutex);
		return -1;
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	memset(list, 0, count * sizeof(*list));
	hb_powman_collect(&g_server_ctx.head, list, count);

	pthread_mutex_unlock(&g_server_ctx.reg_mutex);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_21_9_violation:SUPPRESS], ## violation reason SYSSW_V_21.9_03
	qsort(list, count, sizeof(*list), compare_prio_desc);

	fail_idx = -1;
	for (i = 0; i < count; i++) {
		ret = send_event_with_timeout(list[i], POWMAN_EVENT_SUSPEND);
		if (ret != 0) {
			fail_idx = i;
			if (ret == -2) {
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
				pwr_log(LOG_ERR, "server: suspend event failed, client [name=%s, pid=%d] timeout (>=%dms)\n",
						 list[i]->client_id.name, list[i]->client_id.pid, NOTIFY_TIMEOUT_MS);
			} else {
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
				pwr_log(LOG_ERR, "server: suspend event failed, client [name=%s, pid=%d] exec failed (ret=%d)\n",
						 list[i]->client_id.name, list[i]->client_id.pid, ret);
			}
#ifdef SUSPEND_FAILURE_ROLLBACK_ENABLE
			break;
#endif
		}
	}

	handle_ret = 0;
	if (fail_idx != -1) {
		handle_ret = -1;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#ifdef SUSPEND_FAILURE_ROLLBACK_ENABLE
		pwr_log(LOG_ERR, "===== server: suspend event failed, trigger rollback =====\n");
		for (i = fail_idx - 1; i >= 0; i--) {
			if (list[i]->is_suspend_success) {
				send_event_with_timeout(list[i], POWMAN_EVENT_RESUME);
				list[i]->is_suspend_success = 0;
			}
		}
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_INFO, "server: rollback completed for %d clients\n", fail_idx);
#else
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "===== server: suspend event failed =====\n");
#endif
	} else {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_INFO, "===== server: all clients suspend success (total=%d) =====\n", count);
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(list);

	return handle_ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
static int32_t handle_resume_event(void)
{
	int32_t i, has_fail;
	int32_t count;
	int32_t ret;
	AppRegistryItem **list;

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	pwr_log(LOG_INFO, "===== server: handle resume event (priority low→high) =====\n");

	pthread_mutex_lock(&g_server_ctx.reg_mutex);
	count = hb_powman_count(&g_server_ctx.head);
	if (count == 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_INFO, "server: no client registered, skip suspend event\n");
		pthread_mutex_unlock(&g_server_ctx.reg_mutex);
		return 0;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS] ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	list = malloc(count * sizeof(*list));
	if (list == NULL) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: malloc failed in handle_suspend_event\n");
		pthread_mutex_unlock(&g_server_ctx.reg_mutex);
		return -1;
	}
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	memset(list, 0, count * sizeof(*list));
	hb_powman_collect(&g_server_ctx.head, list, count);

	pthread_mutex_unlock(&g_server_ctx.reg_mutex);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_21_9_violation:SUPPRESS], ## violation reason SYSSW_V_21.9_03
	qsort(list, count, sizeof(*list), compare_prio_asc);

	has_fail = 0;
	for (i = 0; i < count; i++) {
		ret = send_event_with_timeout(list[i], POWMAN_EVENT_RESUME);
		if (ret != 0) {
			has_fail = 1;
			if (ret == -2) {
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
				pwr_log(LOG_ERR, "===== server: resume event completed with failures, client [name=%s, pid=%d] timeout (>=%dms)\n",
							list[i]->client_id.name, list[i]->client_id.pid, NOTIFY_TIMEOUT_MS);
			} else {
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
				pwr_log(LOG_ERR, "===== server: resume event completed with failures, client [name=%s, pid=%d] exec failed (ret=%d)\n",
							list[i]->client_id.name, list[i]->client_id.pid, ret);
			}
		}
		list[i]->is_suspend_success = 0;
	}

	if (0 == has_fail) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_INFO, "===== server: all clients resume success (total=%d) =====\n", count);
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(list);

	return (has_fail != 0) ? -1 : 0;
}

static int32_t handle_bridge_event(PowmanEventType event)
{
	int32_t ret;

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	pwr_log(LOG_INFO, "===== server: receive bridge event %d =====\n", event);

	if (event == POWMAN_EVENT_SUSPEND) {
		ret = handle_suspend_event();
		if (ret == -1) {
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
			pwr_log(LOG_ERR, "suspend event failed (some clients timeout/exec failed)\n");
		}
	} else if (event == POWMAN_EVENT_RESUME) {
		ret = handle_resume_event();
		if (ret == -1) {
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
			pwr_log(LOG_ERR, "resume event failed (some clients timeout/exec failed)\n");
		}
	} else {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "unknown event type %d\n", event);
		ret = -2;
	}

	return ret;
}

static void handle_new_conn(void)
{
	int32_t client_fd;
	int32_t err;
	struct sockaddr_un client_addr;
	socklen_t addr_len;
	struct epoll_event ev;

	memset(&client_addr, 0, sizeof(client_addr));
	addr_len = (socklen_t)sizeof(client_addr);

	client_fd = accept(g_server_ctx.listen_fd, (struct sockaddr *)&client_addr, &addr_len);
	if (client_fd < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: accept failed - %d %s\n", err, strerror(err));
		return;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	pwr_log(LOG_INFO, "server: new client connected [fd=%d]\n",
		   client_fd);

	memset(&ev, 0, sizeof(ev));

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ev.events = EPOLLIN | EPOLLHUP | EPOLLERR | EPOLLRDHUP;
	ev.data.fd = client_fd;
	if (epoll_ctl(g_server_ctx.epoll_fd, EPOLL_CTL_ADD, client_fd, &ev) < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: epoll_ctl add client_fd=%d failed - %d %s\n",
			   client_fd, err, strerror(err));
		close(client_fd);
		return;
	}
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
static void handle_client_msg(int32_t client_fd)
{
	int32_t err, ret;
	ssize_t recv_len;
	PowmanMsg msg;
	PowmanRegisterReq reg_req;
	AppRegistryItem *item;
	PowmanMsg ack_msg;
	ssize_t send_len;

	memset(&msg, 0, sizeof(msg));
	recv_len = recv(client_fd, &msg, sizeof(PowmanMsg), 0);
	if (recv_len < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: client/bridge disconnected [fd=%d] - %d %s\n",
			   client_fd, err, strerror(err));
		registry_remove(client_fd);
		close(client_fd);
		return;
	} else if (recv_len == 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: client/bridge closed connection [fd=%d]\n",
			   client_fd);
		registry_remove(client_fd);
		close(client_fd);
		return;
	} else {
		/** do nothing */
	}

	switch (msg.msg_type) {
		case POWMAN_MSG_REGISTER:
			reg_req = msg.data.reg_req;
			//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS] ## violation reason SYSSW_V_4.12_02
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			item = malloc(sizeof(AppRegistryItem));
			if (item == NULL) {
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
				pwr_log(LOG_ERR, "server: malloc failed in handle_client_msg\n");
				close(client_fd);
				return;
			}
			memset(item, 0, sizeof(AppRegistryItem));
			item->client_id = reg_req.client_id;
			item->priority = reg_req.priority;
			item->sock_fd = client_fd;
			item->is_connected = 1;
			item->is_suspend_success = 0;

			ret = registry_add(item);
			if (ret != 0) {
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
				pwr_log(LOG_ERR, "server: client register failed [name=%s, pid=%d]\n",
					   item->client_id.name, item->client_id.pid);
			}

			memset(&ack_msg, 0, sizeof(ack_msg));
			ack_msg.msg_type = POWMAN_MSG_REG_ACK;
			ack_msg.data.ret_code = ret == 0 ? 0 : -1;
			send_len = send(client_fd, &ack_msg, sizeof(PowmanMsg), MSG_NOSIGNAL);
			if (send_len != (ssize_t)sizeof(PowmanMsg)) {
				err = errno;
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
				pwr_log(LOG_ERR, "server: send reg ack failed [name=%s, pid=%d] - %d %s\n",
					   item->client_id.name, item->client_id.pid, err, strerror(err));
			}
			break;

		case POWMAN_MSG_NOTIFY: {
			PowmanEventType event = msg.data.event;

			ret = handle_bridge_event(event);
			if (ret != 0) {
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
				pwr_log(LOG_ERR, "server: bridge event handle failed (event=%d, ret=%d)\n",
					   event, ret);
			}

			memset(&ack_msg, 0, sizeof(ack_msg));
			ack_msg.msg_type = POWMAN_MSG_EXEC_ACK;
			ack_msg.data.ret_code = ret == 0 ? 0 : -1;
			send_len = send(client_fd, &ack_msg, sizeof(PowmanMsg), MSG_NOSIGNAL);
			if (send_len != (ssize_t)sizeof(PowmanMsg)) {
				err = errno;
				//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
				//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
				pwr_log(LOG_ERR, "server: send ack to bridge failed (event=%d) - %d %s\n", event, err, strerror(err));
			}

			close(client_fd);
			break;
		}
		default:
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
			pwr_log(LOG_ERR, "server: unknown msg type=%d (client_fd=%d)\n", msg.msg_type, client_fd);
			close(client_fd);
			break;
	}
}

static void server_loop(void)
{
	int32_t nfds, i;
	struct epoll_event events[MAX_EVENTS];

	while (1) {
		nfds = epoll_wait(g_server_ctx.epoll_fd, events, MAX_EVENTS, -1);
		if (nfds < 0 && errno != EINTR) {
			int32_t err = errno;
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
			pwr_log(LOG_ERR, "server: epoll_wait failed - %d %s\n", err, strerror(err));
			continue;
		}

		for (i = 0; i < nfds; i++) {
			int fd = events[i].data.fd;
			uint32_t ev = events[i].events;

			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if ((ev & (EPOLLERR | EPOLLHUP | EPOLLRDHUP)) != 0) {
				epoll_ctl(g_server_ctx.epoll_fd, EPOLL_CTL_DEL, fd, NULL);
				registry_remove(fd);
				close(fd);
				continue;
			}

			if (fd == g_server_ctx.listen_fd) {
				handle_new_conn();
				continue;
			}

			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if ((ev & EPOLLIN) != 0) {
				handle_client_msg(fd);
			}
		}
	}
}
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t main(void)
{
	int32_t ret;

	ret = pthread_mutex_init(&g_server_ctx.reg_mutex, NULL);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: pthread_mutex_init failed - ret=%d\n", ret);
		return -1;
	}

	if (socket_listen_init() != 0) {
		pthread_mutex_destroy(&g_server_ctx.reg_mutex);
		return -1;
	}

	if (epoll_init() != 0) {
		pthread_mutex_destroy(&g_server_ctx.reg_mutex);
		close(g_server_ctx.listen_fd);
		return -1;
	}

	INIT_LIST_HEAD(&g_server_ctx.head);

	server_loop();

	pthread_mutex_destroy(&g_server_ctx.reg_mutex);
	close(g_server_ctx.epoll_fd);
	close(g_server_ctx.listen_fd);

	return 0;
}
