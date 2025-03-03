#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <pthread.h>
#include <errno.h>
#include <sys/time.h>
#include <sys/epoll.h>

#include "hb_powerctl.h"
#include "log.h"
#include "message.h"
#include "list.h"

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

#define MAX_CLIENT_RESPONSE_TIME (2 * 1000 * 1000)
#define MAX_EVENTS 10

typedef enum {
    PWR_RUNNING, /* Running state */
    PWR_PRE_SUSPEND, /* Got suspend action , and notify written to all clients */
    PWR_SUSPEND, /* All client got the right state. i.e. suspened */
    PWR_RESUME,  /* Got resume action, and notify written to all clients */
    PWR_MAX_STATE,
} pwr_system_state;

struct fd_event;
struct pwr_server_ctx;

typedef int (*fd_callback_t)(struct epoll_event *event);

struct fd_event {
    int fd;
    void *priv;
    fd_callback_t fcb;
    struct epoll_event event;
};


struct pwr_client_ctx {
    struct list_head node;
    uint32_t suspend_state;
    int socket;
    struct timespec notify_time;
    struct pwr_server_ctx *s_ctx;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    struct fd_event fd_event;
};

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct pwr_server_ctx {
    pthread_mutex_t s_lock;
    pthread_cond_t s_cond;
    pthread_mutex_t s_cond_lock;
    pwr_system_state state; /* protected by s_lock */
    struct {
        struct list_head head; /* clients in this state */
        pthread_mutex_t lock;
        pthread_cond_t cond;
    } states[PWR_MAX_STATE];

    /* make sure epoll always listen to all client */
    pthread_mutex_t c_sync_lock;
    pthread_cond_t c_sync_cond;
    int client_socket; /* For client connection */
    struct sockaddr_un client_addr;
    int epoll_fd;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    struct fd_event fd_event;
};

static struct pwr_client_ctx *client_create(int socket, struct pwr_server_ctx *s_ctx);
static void client_free(struct pwr_client_ctx *c_ctx);
int client_state_handle(struct epoll_event *event);

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int client_connect_handle(struct epoll_event *event)
{
    struct sockaddr_un client_addr;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    socklen_t client_addr_len = sizeof(client_addr);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct fd_event *fdevent = event->data.ptr;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct pwr_server_ctx *s_ctx = fdevent->priv;
    struct pwr_client_ctx *c_ctx;
    int client_socket;

    client_socket = accept(s_ctx->client_socket, (struct sockaddr*)&client_addr, &client_addr_len);
    if (client_socket == -1) {
        pwr_perror("Failed to accept client message");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        abort();
    }
    //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    pwr_log(LOG_INFO, "New activity in client connection\n");
    c_ctx = client_create(client_socket, s_ctx);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
#ifdef __linux__
    c_ctx->fd_event.event.events = EPOLLIN | EPOLLHUP | EPOLLERR | EPOLLRDHUP;
#else
    c_ctx->fd_event.event.events = EPOLLIN | EPOLLHUP | EPOLLERR | EPOLLHUP;
#endif
    c_ctx->fd_event.event.data.ptr = &c_ctx->fd_event;
    c_ctx->fd_event.fcb = client_state_handle;
    c_ctx->fd_event.priv = c_ctx;
    if (epoll_ctl(s_ctx->epoll_fd, EPOLL_CTL_ADD, c_ctx->socket, &c_ctx->fd_event.event))
    {
        pwr_perror("Failed to add file descriptor to epoll");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        abort();
    }
    //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    pwr_log(LOG_INFO, "Add new client %p to epoll set\n", c_ctx);

    return 0;
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int client_state_handle(struct epoll_event *event)
{
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct fd_event *fd_event = event->data.ptr;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct pwr_client_ctx *c_ctx = fd_event->priv;
    struct pwr_server_ctx *s_ctx = c_ctx->s_ctx;
    struct pwr_client_status c_status;
    struct timespec now;
    uint64_t delta_us;
    pwr_system_state desired_state = PWR_RUNNING;
    int synced = 1;
    ssize_t readed;
    int close = 0;
    int i;

    /* sync for new client state */
    pthread_mutex_lock(&s_ctx->s_cond_lock);
    pthread_mutex_lock(&s_ctx->s_lock);
    //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    pwr_log(LOG_INFO, "client %p events: 0x%x\n", c_ctx, event->events);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
#ifdef __linux__
    if (event->events & (EPOLLHUP | EPOLLERR | EPOLLRDHUP)) {
#else
    if (event->events & (EPOLLHUP | EPOLLERR | EPOLLHUP)) {
#endif
        //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        pwr_log(LOG_ERR, "Remove client %p error, events: 0x%x, destroy it\n", c_ctx, event->events);
        close = 1;
    }
     //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (!close) {
        readed = recv(c_ctx->socket, &c_status, sizeof(c_status), MSG_NOSIGNAL);
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (readed != sizeof(c_status)) {
            //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            pwr_log(LOG_ERR, "Failed to get %p response: %s", c_ctx, strerror(errno));
            close = 1;
        }
    }
    if (close) {
        if (epoll_ctl(s_ctx->epoll_fd, EPOLL_CTL_DEL, c_ctx->socket, &c_ctx->fd_event.event))
        {
            pwr_perror("Failed to add file descriptor to epoll");
            //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
            abort();
        }
        //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        pwr_log(LOG_INFO, "client %p closed, remove it\n", c_ctx);
        client_free(c_ctx);
        c_ctx = NULL;
    } else {
        clock_gettime(CLOCK_MONOTONIC, &now);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        delta_us = (now.tv_sec - c_ctx->notify_time.tv_sec) * 1000000 + (now.tv_nsec - c_ctx->notify_time.tv_nsec) / 1000;
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (delta_us > MAX_CLIENT_RESPONSE_TIME) {
            //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            pwr_log(LOG_ERR, "client response timedout, %lu\n", delta_us);
        }
    }

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (!close) {
        //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        pwr_log(LOG_INFO, "client %p got response\n", c_ctx);

        switch (s_ctx->state) {
        case PWR_PRE_SUSPEND:
            desired_state = PWR_SUSPEND;
            list_move_tail(&c_ctx->node, &s_ctx->states[PWR_SUSPEND].head);
            //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            pwr_log(LOG_INFO, "move client %p to suspended list\n", c_ctx);
            break;
        case PWR_RESUME:
            desired_state = PWR_RUNNING;
            list_move_tail(&c_ctx->node, &s_ctx->states[PWR_RUNNING].head);
            //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            pwr_log(LOG_INFO, "move client %p to running list\n", c_ctx);
            break;
        default:
            /* undesired state, iggnore it. */
            pthread_mutex_unlock(&s_ctx->s_lock);
            pthread_mutex_unlock(&s_ctx->s_cond_lock);
            return 0;
        }
    }

    /* check if there is client not responsed */
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01ss
    for (i = 0; i < ARRAY_SIZE(s_ctx->states); i++) {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01s
        if (i == desired_state) {
            continue;
        }
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        if (!list_empty(&s_ctx->states[i].head)) {
            //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            list_for_each_entry(c_ctx, &s_ctx->states[i].head, node) {
                //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
                //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
                pwr_log(LOG_INFO, "list %d clients: %p\n", i, c_ctx);
            }
            synced = 0;
            break;
        }
    }
    if (synced) {
        //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        pwr_log(LOG_INFO, "all list was synced\n");
        /* we got all needed response */
        s_ctx->state = s_ctx->state == PWR_PRE_SUSPEND ? PWR_SUSPEND : PWR_RUNNING;
    }
    pthread_mutex_unlock(&s_ctx->s_lock);
    if (synced) {
        pthread_cond_broadcast(&s_ctx->s_cond);
    }
    pthread_mutex_unlock(&s_ctx->s_cond_lock);

    return 0;
}
/*
 * This thread receive clients's response, and update it's state.
 * client set can be change when the system running, when another
 * thread want to change clients, We should first send sync message
 * to this thread, and wait for all client have correct status.
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
static void *client_state_thread(void *arg)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct pwr_server_ctx *s_ctx = arg;
    int epoll_fd;
    struct epoll_event events[MAX_EVENTS];
    int i, event_count;
    int ret;

    epoll_fd = epoll_create1(0);
    if (epoll_fd == -1) {
        pwr_perror("Epoll creation failed");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }
    s_ctx->epoll_fd = epoll_fd;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
#ifdef __linux__
    s_ctx->fd_event.event.events = EPOLLIN | EPOLLHUP | EPOLLERR | EPOLLRDHUP;
#else
    s_ctx->fd_event.event.events = EPOLLIN | EPOLLHUP | EPOLLERR | EPOLLHUP;
#endif
    s_ctx->fd_event.event.data.ptr = &s_ctx->fd_event;
    s_ctx->fd_event.fcb = client_connect_handle;
    s_ctx->fd_event.priv = s_ctx;

    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, s_ctx->client_socket, &s_ctx->fd_event.event))
    {
        //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        pwr_log(LOG_INFO, "Failed to add client connect fd %d to epoll", s_ctx->client_socket);
        close(epoll_fd);
        return NULL;
    }

    while (1) {
        event_count = epoll_wait(epoll_fd, events, MAX_EVENTS, 30000);
        for (i = 0; i < event_count; i++) {
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
            struct fd_event *event = events[i].data.ptr;
            ret = event->fcb(&events[i]);
            if (ret) {
                //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
                //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
                pwr_log(LOG_ERR, "epoll event process failed with status %d\n", ret);
            }
        }
    }
    //coverity[misra_c_2012_rule_2_1_violation:SUPPRESS] ## violation reason SYSSW_V_2.1_01
    if (close(epoll_fd)) {
        pwr_perror("Failed to close epoll file descriptor");
        return NULL;
    }

    return NULL;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
int notify_clients(struct pwr_server_ctx *s_ctx)
{
    struct pwr_client_ctx *c_ctx, *n;
    struct pwr_client_notify_msg msg = {
        .magic = PWR_CLIENT_MAGIC,
        .version = PWR_CLIENT_VERSION,
    };
    int i;
    ssize_t written;
    int need_wait = 0;

    //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    pwr_log(LOG_INFO, "%s: state: %d\n", __func__, s_ctx->state);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    for (i = 0; i < ARRAY_SIZE(s_ctx->states); i++) {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (i == s_ctx->state) {
            continue;
        }
        //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        list_for_each_entry_safe(c_ctx, n, &s_ctx->states[i].head, node) {
            //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            pwr_log(LOG_INFO, "%s: notify client: %p\n", __func__, c_ctx);
            msg.action = s_ctx->state == PWR_PRE_SUSPEND ? PWR_ACT_SUSPEND : PWR_ACT_RESUME;
            written = send(c_ctx->socket, &msg, sizeof(msg), MSG_NOSIGNAL);
            if (written <= 0) {
                if (written == -1 && errno == EPIPE) {
                    //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
                    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
                    pwr_log(LOG_ERR, "Peer process died, remove the client %p\n", c_ctx);
                }
                //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
                //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
                pwr_log(LOG_ERR, "Failed to send notify: %s, remove the client %p", strerror(errno), c_ctx);
            } else {
                clock_gettime(CLOCK_MONOTONIC, &c_ctx->notify_time);
                need_wait = 1;
            }

        }
    }

    return need_wait;
}

/*
 * Accept power event from systemd
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void *pwr_notify_cb_thread(void *arg)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct pwr_server_ctx *s_ctx = arg;
    int server_fd, new_socket;
    struct sockaddr_un address, client_addr;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    int addrlen = sizeof(address);
    struct pwr_notify_msg msg;
    struct pwr_notify_status resp = {0};
    //coverity[misra_c_2012_directive_4_14_violation:SUPPRESS],## violation reason SYSSW_V_4.14_02
    unlink(HB_PWRCTL_SOCKET_PATH());
    // Create a Unix domain socket
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd == -1) {
        //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        pwr_log(LOG_ERR, "Socket creation failed: %s", strerror(errno));
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }

    memset(&address, 0, sizeof(address));
    address.sun_family = AF_UNIX;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    strncpy(address.sun_path, HB_PWRCTL_SOCKET_PATH(), sizeof(address.sun_path) - 1);

    // Bind the socket to the specified file path
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    if (bind(server_fd, (struct sockaddr*)&address, addrlen) == -1) {
        //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        pwr_log(LOG_ERR, "Bind failed: %s", strerror(errno));
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) == -1) {
        //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        pwr_log(LOG_ERR, "Listen failed: %s", strerror(errno));
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }
    //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    pwr_log(LOG_INFO, "System notify listening on Unix domain socket: %s\n", HB_PWRCTL_SOCKET_PATH());

    while (1) {
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
        socklen_t clen = sizeof(client_addr);
        ssize_t written;
        int ret;
        ssize_t valread;

        // Accept a new connection
        new_socket = accept(server_fd, (struct sockaddr*)&client_addr, &clen);
        if ((new_socket) == -1) {
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_22.10_01
            pwr_log(LOG_ERR, "Accept failed: %s", strerror(errno));
            //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
            exit(EXIT_FAILURE);
        }
        //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        pwr_log(LOG_INFO, "New system notify client connected.\n");

        // Receive a message from the client
        valread = recv(new_socket, &msg, sizeof(msg), MSG_NOSIGNAL);
        if (valread <= 0) {
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_22.10_01
            pwr_log(LOG_ERR, "Client disconnected: %s", strerror(errno));
            close(new_socket);
            break;
        }
        //coverity[misra_c_2012_directive_4_14_violation:SUPPRESS] ## violation reason SYSSW_V_4.14_01
        for (uint32_t i = 0; i < msg.num_args; i++) {
            printf("Received from client: arg[%u]: %s\n", i, msg.arg[i]);
        }

        pthread_mutex_lock(&s_ctx->s_cond_lock);
        pthread_mutex_lock(&s_ctx->s_lock);
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
        if (!strcmp(msg.arg[0], "pre")) {
            s_ctx->state = PWR_PRE_SUSPEND;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        } else if (!strcmp(msg.arg[0], "post")) {
            s_ctx->state = PWR_RESUME;
        }

        ret = notify_clients(s_ctx);
        pthread_mutex_unlock(&s_ctx->s_lock);
        //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        pwr_log(LOG_INFO, "All client notified\n");
        /* wait for all client response returned */
        if (ret) {
            //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            pwr_log(LOG_INFO, "Wait for client's response\n");
            pthread_cond_wait(&s_ctx->s_cond, &s_ctx->s_cond_lock);
        }
        pthread_mutex_unlock(&s_ctx->s_cond_lock);

        written = send(new_socket, &resp, sizeof(resp), MSG_NOSIGNAL);
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (written != sizeof(resp)) {
            //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            pwr_log(LOG_ERR, "Failed to send response: %s", strerror(errno));
        }
        // Close the socket for the client
        close(new_socket);
    }
    //coverity[misra_c_2012_directive_4_14_violation:SUPPRESS],## violation reason SYSSW_V_4.14_01
    unlink(HB_PWRCTL_SOCKET_PATH());

    return NULL;
}



static struct pwr_client_ctx *client_create(int socket, struct pwr_server_ctx *s_ctx)
{
    struct pwr_client_ctx *c_ctx;
    ssize_t written;
    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS] ## violation reason SYSSW_V_4.12_02
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    c_ctx = malloc(sizeof(*c_ctx));
    memset(c_ctx, 0, sizeof(*c_ctx));
    c_ctx->socket = socket;
    c_ctx->s_ctx = s_ctx;

    pthread_mutex_lock(&s_ctx->s_lock);
    switch (s_ctx->state) {
        case PWR_PRE_SUSPEND:
        /* fallthrough */
        case PWR_SUSPEND: {
            struct pwr_client_notify_msg msg = {
                .magic = PWR_CLIENT_MAGIC,
                .version = PWR_CLIENT_VERSION,
                .action = PWR_ACT_SUSPEND,
            };
            written = send(c_ctx->socket, &msg, sizeof(msg), MSG_NOSIGNAL);
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            if (written != sizeof(msg)) {
                pwr_perror("Failed to send notify to client");
                //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
                //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
                pwr_log(LOG_ERR, "remove died client %p\n", c_ctx);
                //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
                goto free;
            }
            list_add_tail(&c_ctx->node, &s_ctx->states[PWR_PRE_SUSPEND].head);
        }
        break;
        default:
            list_add_tail(&c_ctx->node, &s_ctx->states[PWR_RUNNING].head);
        break;
    }
    pthread_mutex_unlock(&s_ctx->s_lock);

    return c_ctx;

free:
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    free(c_ctx);
    pthread_mutex_unlock(&s_ctx->s_lock);

    return NULL;
}

//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
static void client_free(struct pwr_client_ctx *c_ctx)
{
    list_del(&c_ctx->node);
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    free(c_ctx);
}

/*
 * Handle process connection.
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void pwr_clients_socket(void *arg)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    struct pwr_server_ctx *s_ctx = arg;
    int server_fd;
    struct sockaddr_un address;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    int addrlen = sizeof(address);
    //coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_02
    unlink(HB_PWRCTL_CLIENT_SOCKET_PATH());
    // Create a Unix domain socket
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Socket creation failed");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }

    memset(&address, 0, sizeof(address));
    address.sun_family = AF_UNIX;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    strncpy(address.sun_path, HB_PWRCTL_CLIENT_SOCKET_PATH(), sizeof(address.sun_path) - 1);

    // Bind the socket to the specified file path
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    if (bind(server_fd, (struct sockaddr*)&address, addrlen) == -1) {
        perror("Clients Server Bind failed");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) == -1) {
        perror("Clients Server Listen failed");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_22.10_01
    pwr_log(LOG_INFO, "Clients listening on Unix domain socket: %s\n", HB_PWRCTL_CLIENT_SOCKET_PATH());

    s_ctx->client_socket = server_fd;
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int main() {
    pthread_t pwr_cb_thread;
    int i, ret;
    static struct pwr_server_ctx server_ctx;
    struct pwr_server_ctx *s_ctx = &server_ctx;
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
    pwr_log(LOG_INFO, "hobot pms service started\n");

    memset(s_ctx, 0, sizeof(*s_ctx));

    s_ctx->state = PWR_RUNNING;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    for (i = 0; i < ARRAY_SIZE(s_ctx->states); i++) {
        INIT_LIST_HEAD(&s_ctx->states[i].head);
        pthread_mutex_init(&s_ctx->states[i].lock, NULL);
        pthread_cond_init(&s_ctx->states[i].cond, NULL);
    }
    pthread_mutex_init(&s_ctx->s_lock, NULL);
    pthread_cond_init(&s_ctx->s_cond, NULL);
    pthread_mutex_init(&s_ctx->s_cond_lock, NULL);
    pthread_mutex_init(&s_ctx->c_sync_lock, NULL);
    pthread_cond_init(&s_ctx->c_sync_cond, NULL);

    ret = pthread_create(&pwr_cb_thread, NULL, pwr_notify_cb_thread, s_ctx);
    if (ret) {
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
        pwr_log(LOG_ERR, "Failed to create thread to recevice power event notify with status %d\n", ret);
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit (1);
    }

    pwr_clients_socket(s_ctx);
    client_state_thread(s_ctx);

    pthread_join(pwr_cb_thread, NULL);
    //coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
    pwr_log(LOG_INFO, "pms service exited\n");

    return 0;
}
