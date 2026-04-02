#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/time.h>
#include <sys/socket.h>

#include "hb_powman.h"
#include "message.h"
#include "log.h"

#define BRIDGE_COMM_TIMEOUT_MS 5000

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
static int32_t bridge_send_event_to_server(PowmanEventType event)
{
	int32_t sock_fd;
	int32_t err;
	struct timeval timeout;
	PowmanMsg notify_msg, ack_msg;
	ssize_t send_len, recv_len;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	sock_fd = bridge_socket_init();
	if (sock_fd < 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "bridge: create socket failed - %d\n", sock_fd);
		return -1;
	}

	memset(&timeout, 0, sizeof(timeout));
	timeout.tv_sec = BRIDGE_COMM_TIMEOUT_MS / 1000;
	timeout.tv_usec = (BRIDGE_COMM_TIMEOUT_MS % 1000) * 1000;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	if (setsockopt(sock_fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout)) < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "bridge: setsockopt SO_SNDTIMEO failed - %d %s\n", err, strerror(err));
		close(sock_fd);
		return -1;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	if (setsockopt(sock_fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "bridge: setsockopt SO_RCVTIMEO failed - %d %s\n", err, strerror(err));
		close(sock_fd);
		return -1;
	}

	memset(&notify_msg, 0, sizeof(notify_msg));
	notify_msg.msg_type = POWMAN_MSG_NOTIFY;
	notify_msg.data.event = event;

	send_len = send(sock_fd, &notify_msg, sizeof(PowmanMsg), 0);
	if (send_len != (ssize_t)sizeof(PowmanMsg)) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "bridge: send event=%d failed - %d %s\n", event, err, strerror(err));
		close(sock_fd);
		return -2;
	}

	memset(&ack_msg, 0, sizeof(ack_msg));
	recv_len = recv(sock_fd, &ack_msg, sizeof(PowmanMsg), 0);
	if (recv_len <= 0) {
		err = errno;
		const char *err_str = (errno == EAGAIN || errno == EWOULDBLOCK) ? "timeout" : "recv failed";
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "bridge: recv server ack failed - %s (%d %s) (event=%d)\n",
			   err_str, err, strerror(err), event);
		close(sock_fd);
		return -3;
	}

	if (ack_msg.msg_type != POWMAN_MSG_EXEC_ACK) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "bridge: invalid ack msg type - type=%d (event=%d)\n",
			   ack_msg.msg_type, event);
		close(sock_fd);
		return -4;
	}
	if (ack_msg.data.ret_code != 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "bridge: server handle event failed - ret_code=%d (event=%d)\n",
			   ack_msg.data.ret_code, event);
		close(sock_fd);
		return -4;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	pwr_log(LOG_INFO, "bridge: server handle event %d success\n", event);
	close(sock_fd);
	return 0;
}
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CYCLE_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t main(int32_t argc, char *argv[])
{
	int32_t ret;
	const char *action, *mode;
	PowmanEventType event;
	const char *event_str;
	char error_detail[512];

	if (argc != 3) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
		pwr_log(LOG_ERR, "bridge: invalid args - expected 2 args, got %d (usage: %s <pre/post> suspend)\n",
			   argc-1, argv[0]);
		return EXIT_FAILURE;
	}

	action = argv[1];
	mode = argv[2];

	if (strcmp(mode, "suspend") != 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
		pwr_log(LOG_ERR, "bridge: ignore mode - %s\n", mode);
		return EXIT_SUCCESS;
	}

	event = POWMAN_EVENT_NONE;
	event_str = "";
	if (strcmp(action, "pre") == 0) {
		event = POWMAN_EVENT_SUSPEND;
		event_str = "pre-suspend (suspend)";
	} else if (strcmp(action, "post") == 0) {
		event = POWMAN_EVENT_RESUME;
		event_str = "post-suspend (resume)";
	} else {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
		pwr_log(LOG_ERR, "bridge: invalid action - %s\n", action);
		return EXIT_FAILURE;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	pwr_log(LOG_INFO, "bridge: receive systemd %s event\n", event_str);

	ret = bridge_send_event_to_server(event);
	if (ret != 0) {
		memset(error_detail, 0, sizeof(error_detail));

		switch (ret) {
			case -1:
				/* coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01 */
				snprintf(error_detail, sizeof(error_detail),
						 "connect to powman_server failed (is server running? path=%s)",
						 HB_POWMAN_SOCKET_PATH());
				break;
			case -2:
				/* coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01 */
				snprintf(error_detail, sizeof(error_detail), "send event to server failed");
				break;
			case -3:
				/* coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01 */
				snprintf(error_detail, sizeof(error_detail),
						 "recv server ack timeout (>=%dms)", BRIDGE_COMM_TIMEOUT_MS);
				break;
			case -4:
				/* coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01 */
				snprintf(error_detail, sizeof(error_detail),
						 "server handle event failed");
				break;
			default:
				/* coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01 */
				snprintf(error_detail, sizeof(error_detail), "unknown error (ret=%d)", ret);
				break;
		}

		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "bridge: handle systemd %s event failed - %s\n", event_str, error_detail);
		return EXIT_FAILURE;
	}

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	pwr_log(LOG_INFO, "bridge: handle systemd %s event success\n", event_str);

	return EXIT_SUCCESS;
}
