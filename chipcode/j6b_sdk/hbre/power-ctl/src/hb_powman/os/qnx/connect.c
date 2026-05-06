#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <sys/time.h>
#include <net/if.h>
#include <ifaddrs.h>
#include <errno.h>
#include <pthread.h>
#include <sys/stat.h>
#include <libgen.h>

#include "hb_powman.h"
#include "message.h"
#include "log.h"

#define CLIENT_MAX_RETRY_TIME (100U)
#define CLIENT_RETRY_INTERVAL_US (10000U)

char *HB_POWMAN_SOCKET_PATH(void)
{
	char *path;

	//coverity[misra_c_2012_rule_21_19_violation:SUPPRESS], ## violation reason SYSSW_V_21.19_01
	path = getenv("HB_POWMAN_SOCKET");
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	//coverity[misra_c_2012_rule_21_19_violation:SUPPRESS], ## violation reason SYSSW_V_21.19_01
	if (path) {
		return path;
	}
	return "/var/log/hb_powman.socket";
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static pthread_mutex_t fd_mutex = PTHREAD_MUTEX_INITIALIZER;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static int32_t check_socket_dir_accessible(const char *socket_path)
{
	char *path_copy;
	char *dir_path;
	int32_t ret = 0;

	path_copy = strdup(socket_path);
	if (path_copy == NULL) {
		return 0;
	}

	dir_path = dirname(path_copy);
	if (dir_path == NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(path_copy);
		return 0;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	if (access(dir_path, F_OK | W_OK) == 0) {
		ret = 1;
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(path_copy);
	return ret;
}

int32_t server_socket_init(void)
{
	struct sockaddr_un server_addr;
	uint32_t init_timeout_ms = 10U * 1000U;
	int32_t listen_fd = -1;
	int32_t err;
	int32_t opt;

	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_02
	while (init_timeout_ms > 0U) {
		if (check_socket_dir_accessible(HB_POWMAN_SOCKET_PATH()) == 0) {
			init_timeout_ms--;
			usleep(1000);
			continue;
		}

		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_02
		unlink(HB_POWMAN_SOCKET_PATH());

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		listen_fd = socket(AF_UNIX, SOCK_STREAM, 0);
		if (listen_fd < 0) {
			init_timeout_ms--;
			usleep(1000);
			continue;
		}

		opt = 1;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
			err = errno;
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
			pwr_log(LOG_INFO, "server: setsockopt retrying - %d\n", err);
			close(listen_fd);
			listen_fd = -1;
			init_timeout_ms--;
			usleep(1000);
			continue;
		}

		memset(&server_addr, 0, sizeof(server_addr));

		server_addr.sun_family = AF_UNIX;
		strncpy(server_addr.sun_path, HB_POWMAN_SOCKET_PATH(), sizeof(server_addr.sun_path) - 1U);

		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
		if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
			err = errno;
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
			pwr_log(LOG_INFO, "server: bind retrying - %d\n", err);
			close(listen_fd);
			listen_fd = -1;
			init_timeout_ms--;
			usleep(1000);
			continue;
		}

		// All operations succeeded
		break;
	}

	if (listen_fd < 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: socket init failed after timeout\n");
		return -1;
	}

	return listen_fd;

}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t client_socket_init(void)
{
	struct sockaddr_un server_addr;
	int32_t sock_fd;
	int32_t err, ret;
	int32_t sock_type;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	socklen_t len = sizeof(sock_type);
	uint32_t ready_timeout_ms = 10U * 1000U;
	uint32_t retrytime = CLIENT_MAX_RETRY_TIME;

	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_02
	while (access(HB_POWMAN_SOCKET_PATH(), F_OK) != 0 && ready_timeout_ms > 0U) {
		ready_timeout_ms--;
		usleep(1000);
	};
	if (ready_timeout_ms == 0U) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "client: socket not ready\n");
		return -1;
	}
	pthread_mutex_lock(&fd_mutex);
sock_retry:
	if (retrytime-- == 0U) {
		pthread_mutex_unlock(&fd_mutex);
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "client: socket retry failed\n");
		return -1;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (sock_fd < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_INFO, "libpowman: socket create retry - %d %s\n", err, strerror(err));
		usleep(CLIENT_RETRY_INTERVAL_US);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_15_2_violation:SUPPRESS], ## violation reason SYSSW_V_15.2.01
		goto sock_retry;
	}

	if (getsockopt(sock_fd, SOL_SOCKET, SO_TYPE, &sock_type, &len) < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_INFO, "libpowman: sock_fd=%d invalid - %d %s", sock_fd, err, strerror(err));
		close(sock_fd);
		usleep(CLIENT_RETRY_INTERVAL_US);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_15_2_violation:SUPPRESS], ## violation reason SYSSW_V_15.2.01
		goto sock_retry;
	}
	if (sock_type != SOCK_STREAM) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_INFO, "libpowman: sock_fd=%d not SOCK_STREAM", sock_fd);
		close(sock_fd);
		usleep(CLIENT_RETRY_INTERVAL_US);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_15_2_violation:SUPPRESS], ## violation reason SYSSW_V_15.2.01
		goto sock_retry;
	}

	memset(&server_addr, 0, sizeof(server_addr));

	server_addr.sun_family = AF_UNIX;
	strncpy(server_addr.sun_path, HB_POWMAN_SOCKET_PATH(), sizeof(server_addr.sun_path) - 1U);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
		pwr_log(LOG_INFO, "libpowman: connect retrying (path:%s)\n",HB_POWMAN_SOCKET_PATH());
		close(sock_fd);
		usleep(CLIENT_RETRY_INTERVAL_US);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_15_2_violation:SUPPRESS], ## violation reason SYSSW_V_15.2.01
		goto sock_retry;
	}
	pthread_mutex_unlock(&fd_mutex);

	return sock_fd;
}

int32_t bridge_socket_init(void)
{
	struct sockaddr_un server_addr;
	int32_t sock_fd;
	int32_t err, ret;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (sock_fd < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "bridge: socket create failed - %d %s\n", err, strerror(err));
		return -1;
	}

	memset(&server_addr, 0, sizeof(server_addr));

	server_addr.sun_family = AF_UNIX;
	strncpy(server_addr.sun_path, HB_POWMAN_SOCKET_PATH(), sizeof(server_addr.sun_path) - 1U);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
	if (ret < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_01
		pwr_log(LOG_ERR, "bridge: connect to server failed - %d %s (path:%s)\n",
			err, strerror(err), HB_POWMAN_SOCKET_PATH());
		close(sock_fd);
		return -1;
	}

	return sock_fd;
}
