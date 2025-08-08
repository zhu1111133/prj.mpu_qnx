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
#include <pthread.h>
#include <sys/epoll.h>

#include "log.h"
#include "hb_powerctl.h"
#include "message.h"

#define THREAD_CTRL_EXIT 1

struct hb_power_cb_handle {
    pthread_t thread;
    struct sockaddr_un server_address;
    int server_socket;
    struct epoll_event socket_event;
    hb_pwr_callback_t cb;
    void *arg;
    struct epoll_event cevent;
    int cpipe[2];
    int exit;
};

#define MAX_EVENTS 10

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void *pwr_client_thread(void *arg)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct hb_power_cb_handle *chandle = arg;
    struct pwr_client_notify_msg msg;
    struct pwr_client_status resp;
    struct epoll_event events[MAX_EVENTS];
    int event_count, i;
    int epoll_fd;
    ssize_t ret;

    epoll_fd = epoll_create1(0);
    if (epoll_fd == -1) {
        pwr_perror("Epoll creation failed");
        return NULL;
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    chandle->server_socket = socket(AF_UNIX, SOCK_STREAM, 0);
    if (chandle->server_socket == -1) {
        pwr_perror("Socket creation failed");
        return NULL;
    }

    chandle->server_address.sun_family = AF_UNIX;
    strncpy(chandle->server_address.sun_path, HB_PWRCTL_CLIENT_SOCKET_PATH(),
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            sizeof(chandle->server_address.sun_path) - 1);

err_reconnect:
    if (chandle->exit) {
        return NULL;
    }
    // Connect to the server
    if (connect(chandle->server_socket,
                    (struct sockaddr*)&chandle->server_address,
                    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
                    sizeof(chandle->server_address)) == -1) {
        pwr_perror("Connection failed, retrying");
        sleep(1);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
        //coverity[misra_c_2012_rule_15_2_violation:SUPPRESS], ## violation reason SYSSW_V_15.2.01
        goto err_reconnect;
    }

#ifdef __linux__
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    chandle->socket_event.events = EPOLLIN | EPOLLHUP | EPOLLERR | EPOLLRDHUP;
#else
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    chandle->socket_event.events = EPOLLIN | EPOLLHUP | EPOLLERR | EPOLLHUP;
#endif
    chandle->socket_event.data.ptr = chandle;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, chandle->server_socket,
                    &chandle->socket_event))
    {
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        pwr_log(LOG_INFO, "Failed to add client connect fd %d to epoll",
                chandle->server_socket);
        close(epoll_fd);
        return NULL;
    }
#ifdef __linux
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    chandle->cevent.events = EPOLLIN | EPOLLHUP | EPOLLERR | EPOLLRDHUP;
#else
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	chandle->cevent.events = EPOLLIN | EPOLLHUP | EPOLLERR | EPOLLHUP;
#endif
    chandle->cevent.data.fd = chandle->cpipe[0];
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, chandle->cpipe[0], &chandle->cevent))
    {
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        pwr_log(LOG_INFO, "Failed to add client connect fd %d to epoll",
                chandle->server_socket);
        close(epoll_fd);
        return NULL;
    }

    while (1) {
        event_count = epoll_wait(epoll_fd, events, MAX_EVENTS, 30000);
        for (i = 0; i < event_count; i++) {
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            pwr_log(LOG_INFO, "events[%d].events: 0x%x\n", i, events[i].events);
#ifdef __linux__
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            if (events[i].events & (EPOLLHUP | EPOLLERR | EPOLLRDHUP)) {
#else
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            if (events[i].events & (EPOLLHUP | EPOLLERR | EPOLLHUP)) {
#endif
                close(epoll_fd);
                return NULL;
            }

            if (events[i].data.fd == chandle->cpipe[0]) {
                int cmd;
                ssize_t readed;

                readed = read(chandle->cpipe[0], &cmd, sizeof(cmd));
                 //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
                if (readed != sizeof(cmd)) {
                    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
                    pwr_log(LOG_ERR, "Failed to get control command\n");
                    close(epoll_fd);
                    return NULL;
                }

                if (cmd == THREAD_CTRL_EXIT) {
                    close(epoll_fd);
                    return NULL;
                }
            }
            ret = recv(chandle->server_socket, &msg, sizeof(msg), MSG_NOSIGNAL);
            if (ret <= 0) {
                pwr_perror("Read from socket failed");
                //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
                //coverity[misra_c_2012_rule_15_2_violation:SUPPRESS], ## violation reason SYSSW_V_15.2.01
                goto err_reconnect;
            }
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            pwr_log(LOG_INFO, "Get notify from pms\n");

            ret = chandle->cb(msg.action, chandle->arg);
            if (ret < 0) {
                pwr_perror("Client callback return failed");
            }
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            pwr_log(LOG_INFO, "Application callback return with statsu %ld\n",
                    ret);

            resp.status = (int32_t) ret;
            ret = write(chandle->server_socket, &resp, sizeof(resp));
            if (ret <= 0) {
                pwr_perror("Client write response failed");
                //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
                //coverity[misra_c_2012_rule_15_2_violation:SUPPRESS], ## violation reason SYSSW_V_15.2.01
                goto err_reconnect;
            }
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            pwr_log(LOG_INFO, "Send response to pms\n");
        }
    }
    //coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
    return NULL;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01

//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct hb_power_cb_handle *hb_powerctl_register_notify(hb_pwr_callback_t cb, void *arg)
{
    struct hb_power_cb_handle *chandle;
    int ret;
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    pwr_log(LOG_INFO, "%s: cb: %p\n", __func__, cb);
    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS] ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    chandle = malloc(sizeof(*chandle));
    memset(chandle, 0, sizeof(*chandle));
    // Create a Unix domain socket
    chandle->cb = cb;
    chandle->arg = arg;
    chandle->exit = 0;
    if (pipe(chandle->cpipe) == -1) {
        pwr_perror("pipe create failed");
        //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
        free(chandle);
        return NULL;
    }

    ret = pthread_create(&chandle->thread, NULL, pwr_client_thread, chandle);
    if (ret) {
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        pwr_log(LOG_ERR, "Failed to create thread to recevice power event notify with status %d\n", ret);
        //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
        free(chandle);
        return NULL;
    }
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    pwr_log(LOG_INFO, "%s return %p\n", __func__, chandle);
    return chandle;
}

//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void hb_powerctl_unregister_notify(struct hb_power_cb_handle *handle)
{
    struct hb_power_cb_handle *chandle = handle;
    int cmd = THREAD_CTRL_EXIT;
    ssize_t written;
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    pwr_log(LOG_INFO, "%s: handle %p\n", __func__, handle);
    chandle->exit = 1;
    written = write(chandle->cpipe[1], &cmd, sizeof(cmd));
    if (written == -1)
        pwr_perror("write to pipe failed");
    pthread_join(chandle->thread, NULL);
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    free(chandle);
}
