/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#include "log.h"
#include "message.h"
#include "utils.h"

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int main(int argc, char *argv[]) {
    int server_socket;
    struct sockaddr_un server_address;
    struct pwr_notify_msg msg = { .magic = PWR_CB_MAGIC };
    struct pwr_notify_status status = { 0 };
    int ret;
    int valread;
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    if (argc != 3) {
        pwr_log(LOG_ERR, "Only called from systemd hook, dont't call it alone.\n");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(1);
    }
    // Create a Unix domain socket
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    if ((server_socket = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
        pwr_perror("Socket creation failed");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    server_address.sun_family = AF_UNIX;
    strncpy(server_address.sun_path, HB_PWRCTL_SOCKET_PATH(), sizeof(server_address.sun_path) - 1);

    // Connect to the server
     //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    if (connect(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
        // pwr_perror("Connection failed");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_SUCCESS);
    }

    msg.num_args = 2;
    strncpy(msg.arg[0], argv[1], sizeof(msg.arg[0]));
    strncpy(msg.arg[1], argv[2], sizeof(msg.arg[1]));

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    ret = write(server_socket, &msg, sizeof(msg));
    if (ret == -1) {
        pwr_perror("Message send failed\n");
        close(server_socket);
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(2);
    }
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    pwr_log(LOG_INFO, "message send success\n");


    /* 30s timeout */
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    valread = read_with_timeout(server_socket, &status, sizeof(status), 30 * 1000);
    if (valread <= 0) {
        pwr_perror("Error receive response\n");
        close(server_socket);
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(2);
    }
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (valread != sizeof(status)) {
        fprintf(stderr, "Response size %d != %ld\n", valread, sizeof(status));
        close(server_socket);
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(3);
    }
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01ss
    if (status.status != 0) {
        fprintf(stderr, "Remote Server return failed with status %d\n", status.status);
        close(server_socket);
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(4);
    }

    close(server_socket);
    return 0;
}
