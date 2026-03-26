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

#include "hb_powman.h"
#include "message.h"
#include "log.h"

#define RECONNECT_INTERVAL   2

#define HB_POWMAN_SERVER_IP   ("127.0.0.1")
#define HB_POWMAN_SERVER_PORT (50000)
#define HB_POWMAN_SERVER_PATH ("127.0.0.1:50000")

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static pthread_mutex_t fd_mutex = PTHREAD_MUTEX_INITIALIZER;

char *HB_POWMAN_SOCKET_PATH(void)
{
	return HB_POWMAN_SERVER_PATH;
}

static int32_t check_network_interface(const char *ifname)
{
	struct ifaddrs *ifap, *ifa;
	int32_t ret = 0;

	if (getifaddrs(&ifap) == -1) {
		return 0;
	}

	for (ifa = ifap; ifa != NULL; ifa = ifa->ifa_next) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_02
 	if (ifa->ifa_name && strcmp(ifa->ifa_name, ifname) == 0) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_02
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_02
		//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_02
		if (ifa->ifa_addr && ifa->ifa_addr->sa_family == AF_INET) {
			ret = 1;
			break;
		}
		}
	}

	freeifaddrs(ifap);

	return ret;
}

int32_t server_socket_init(void)
{
	struct sockaddr_in server_addr;
	uint32_t net_ready_timeout_ms = 10U * 1000U;
	int32_t listen_fd;
	int32_t err;
	int32_t opt;

	while (check_network_interface("lo0") == 0 && net_ready_timeout_ms > 0U) {
		net_ready_timeout_ms--;
		usleep(1000);
	};
	if (net_ready_timeout_ms == 0U) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: network interface lo0 not ready\n");
		return -1;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	listen_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (listen_fd < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: socket create failed - %d %s\n", err, strerror(err));
		return -1;
	}

	opt = 1;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: setsockopt SO_REUSEADDR failed - %d %s\n", err, strerror(err));
		close(listen_fd);
		return -1;
	}

	memset(&server_addr, 0, sizeof(server_addr));

	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = inet_addr(HB_POWMAN_SERVER_IP);
	server_addr.sin_port = htons(HB_POWMAN_SERVER_PORT);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	server_addr.sin_len = sizeof(server_addr);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: bind path:%s failed - %d %s\n", HB_POWMAN_SOCKET_PATH(), err, strerror(err));
		close(listen_fd);
		return -1;
	}

	return listen_fd;

}

int32_t client_socket_init(void)
{
	struct sockaddr_in server_addr;
	int32_t sock_fd;
	int32_t err, ret;
	int32_t sock_type;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	socklen_t len = sizeof(sock_type);
	static int32_t first_connect = 1;
	uint32_t net_ready_timeout_ms = 10U * 1000U;

	while (check_network_interface("lo0") == 0 && net_ready_timeout_ms > 0U) {
		net_ready_timeout_ms--;
		usleep(1000);
	};
	if (net_ready_timeout_ms == 0U) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: network interface lo0 not ready\n");
		return -1;
	}

	if (first_connect) {
		usleep(20 * 1000);
	}
	pthread_mutex_lock(&fd_mutex);
sock_retry:
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	sock_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (sock_fd < 0) {
		pthread_mutex_unlock(&fd_mutex);
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: socket create failed - %d %s\n", err, strerror(err));
		return -1;
	}

	if (getsockopt(sock_fd, SOL_SOCKET, SO_TYPE, &sock_type, &len) < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_INFO, "libpowman: sock_fd=%d invalid - %d %s", sock_fd, err, strerror(err));
		close(sock_fd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_15_2_violation:SUPPRESS], ## violation reason SYSSW_V_15.2.01
		goto sock_retry;
	}
	if (sock_type != SOCK_STREAM) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_INFO, "libpowman: sock_fd=%d not SOCK_STREAM", sock_fd);
		close(sock_fd);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_15_2_violation:SUPPRESS], ## violation reason SYSSW_V_15.2.01
		goto sock_retry;
	}

	memset(&server_addr, 0, sizeof(server_addr));

	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = inet_addr(HB_POWMAN_SERVER_IP);
	server_addr.sin_port = htons(HB_POWMAN_SERVER_PORT);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	server_addr.sin_len = sizeof(server_addr);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
	if (ret < 0) {
		pthread_mutex_unlock(&fd_mutex);
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: connect to server failed - %d %s (path:%s)\n",
			err, strerror(err), HB_POWMAN_SOCKET_PATH());
		close(sock_fd);
		return -1;
	}
	first_connect = 0;
	pthread_mutex_unlock(&fd_mutex);

	return sock_fd;
}

int32_t bridge_socket_init(void)
{
	struct sockaddr_in server_addr;
	int32_t sock_fd;
	int32_t err, ret;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	sock_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (sock_fd < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "bridge: socket create failed - %d %s\n", err, strerror(err));
		return -1;
	}

	memset(&server_addr, 0, sizeof(server_addr));

	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = inet_addr(HB_POWMAN_SERVER_IP);
	server_addr.sin_port = htons(HB_POWMAN_SERVER_PORT);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	server_addr.sin_len = sizeof(server_addr);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	ret = connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
	if (ret < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "bridge: connect to server failed - %d %s (path:%s)\n",
			err, strerror(err), HB_POWMAN_SOCKET_PATH());
		close(sock_fd);
		return -1;
	}

	return sock_fd;
}
