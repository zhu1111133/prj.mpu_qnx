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

#include "hb_powman.h"
#include "message.h"
#include "log.h"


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
	return "/var/lib/hb_powman.socket";
}

int32_t server_socket_init(void)
{
	struct sockaddr_un server_addr;
	int32_t listen_fd;
	int32_t err;

	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_02
	unlink(HB_POWMAN_SOCKET_PATH());

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	listen_fd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (listen_fd < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "server: socket create failed - %d %s\n", err, strerror(err));
		return -1;
	}

	memset(&server_addr, 0, sizeof(server_addr));

	server_addr.sun_family = AF_UNIX;
	strncpy(server_addr.sun_path, HB_POWMAN_SOCKET_PATH(), sizeof(server_addr.sun_path) - 1U);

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
	struct sockaddr_un server_addr;
	int32_t sock_fd;
	int32_t err;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (sock_fd < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: socket create failed - %d %s\n", err, strerror(err));
		return -1;
	}

	server_addr.sun_family = AF_UNIX;
	strncpy(server_addr.sun_path, HB_POWMAN_SOCKET_PATH(), sizeof(server_addr.sun_path) - 1U);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "libpowman: connect to server failed - %d %s (path:%s)\n",
			   err, strerror(err), HB_POWMAN_SOCKET_PATH());
		close(sock_fd);
		return -1;
	}

	return sock_fd;
}

int32_t bridge_socket_init(void)
{
	struct sockaddr_un server_addr;
	int32_t sock_fd;
	int32_t err;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
	if (sock_fd < 0) {
		err = errno;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
		pwr_log(LOG_ERR, "bridge: socket create failed - %d %s\n", err, strerror(err));
		return -1;
	}

	server_addr.sun_family = AF_UNIX;
	strncpy(server_addr.sun_path, HB_POWMAN_SOCKET_PATH(), sizeof(server_addr.sun_path) - 1U);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
	if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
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
