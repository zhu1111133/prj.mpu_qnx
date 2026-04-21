#include <string.h>
#include <errno.h>
#include <stdio.h>
#include <signal.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <pthread.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <fcntl.h>

#include "socket/socket.h"
#include "sys/system_mutex.h"
#include "common/log_list.h"
#include "common/server_cmd.h"
#include "socket/socket_manager.h"
#include <event2/thread.h>

static void info_init(socket_param_t *socket)
{
	uint32_t tmp = 0;

    if (socket == NULL) {
        return;
    }

	for(tmp = 0; tmp < MAX_FD_NUM; tmp++) {
		socket->bev[tmp] = NULL;
	}
	socket->socket_num = 0;
}

static void conn_readcb(struct bufferevent *bev, void *user_data)
{
    tool_base_t * t_base = (tool_base_t *)user_data;

    t_base->socket.cb_flag++;
    read_data_from_pc(bev, t_base);
    t_base->socket.cb_flag--;
}

static void conn_writecb(struct bufferevent *bev, void *user_data)
{
    tool_base_t * t_base = (tool_base_t *)user_data;

    t_base->socket.cb_flag++;
    write_data_to_pc(bev, t_base);
    t_base->socket.cb_flag--;
}

static void clear_bufferevent(struct bufferevent *bev, void *user_data)
{
    tool_base_t * t_base = (tool_base_t *)user_data;

    uint32_t count = 0;
    bufferevent_disable(bev, EV_READ | EV_WRITE | EV_SIGNAL);
    while(t_base->socket.cb_flag) {
        usleep(10*1000);
        count++;
        if (count >= 10) {
            printf("%s--%d, waited cb func timeout!\n", __func__, __LINE__);
            break;
        }
    }
}

// event callback
static void conn_eventcb(struct bufferevent *bev, short events, void *user_data)
{
    tool_base_t * t_base = (tool_base_t *)user_data;

    if (events & BEV_EVENT_EOF) {
        // Client端关闭连接
        printf("%s:Connection closed.\n", __func__);
        goto close_socket;
    } else if (events & BEV_EVENT_ERROR) {
        // 连接出错
        printf("%s:Got an error on the connection: %s\n", __func__,
            strerror(errno));
        goto close_socket;
    } else if (events & BEV_EVENT_TIMEOUT) {
        printf("%s:Got an timeout on the connection: %s\n", __func__,
            strerror(errno));
        goto close_socket;
    } else {
        printf("%s:other socket err: %s\n", __func__,
            strerror(errno));
        goto close_socket;
    }
    return;

close_socket:
    clear_bufferevent(bev, user_data);
    bufferevent_free(bev);
    acquire_mutex(t_base->socket.send_mutex);
    t_base->socket.bev[0] = NULL;
    t_base->socket.socket_num--;
    release_mutex(t_base->socket.send_mutex);
}

// ctrl-c
static void signal_cb(evutil_socket_t sig, short events, void * user_data)
{
    tool_base_t * t_base = (tool_base_t *)user_data;

    struct event_base * base = t_base->socket.base;
    struct timeval delay = {0, 1000};

    printf("Caught an interrupt signal; exiting cleanly in 1ms.\n");
    event_base_loopexit(base, &delay);
    t_base->socket.base = NULL;
    signal(sig, SIG_DFL);
    raise(sig);
}

void listener_cb(struct evconnlistener *listener, evutil_socket_t fd,
    struct sockaddr *sa, int socklen, void *user_data)
{
    tool_base_t * t_base = (tool_base_t *)user_data;
    struct event_base *base = t_base->socket.base;
    struct bufferevent *bev = NULL;
	int32_t ret = 0;

    bev = bufferevent_socket_new(base, fd, BEV_OPT_CLOSE_ON_FREE | BEV_OPT_THREADSAFE);
    if (!bev)
    {
        printf("Could not create a bufferevent\n");
        event_base_loopbreak(base);
        return;
    }

    printf("create a new socket success.\n");

    acquire_mutex(t_base->socket.send_mutex);
	if ((t_base->socket.socket_num) && (t_base->socket.bev[0])) {
		bufferevent_free(t_base->socket.bev[0]);
		t_base->socket.bev[0] = NULL;
		t_base->socket.socket_num--;
	}
    t_base->socket.bev[0] = bev;
    t_base->socket.socket_num++;
    release_mutex(t_base->socket.send_mutex);
    t_base->socket.cb_flag = 0;

    bufferevent_setcb(bev, conn_readcb, conn_writecb, conn_eventcb, user_data);
    bufferevent_enable(bev, EV_TIMEOUT | EV_READ | EV_WRITE | EV_SIGNAL);

    // bufferevent_setwatermark(bev, EV_READ, 0, 0);
    // bufferevent_setwatermark(bev, EV_WRITE, 0, 0);

    struct timeval t1_write = {5000, 0};
    ret = bufferevent_set_timeouts(bev, NULL, &t1_write);
    printf("create a new socket success, ret %d.\n", ret);
}

static struct evconnlistener * create_socket_listen(tool_base_t *t_base)
{
    struct evconnlistener *listener = NULL;
    struct sockaddr_in sin = {0};
    uint32_t port = t_base->ip_port;
    uint32_t count = 20;
    sin.sin_family = AF_INET;

    while (count) {
        sin.sin_port = htons(port);
        listener = evconnlistener_new_bind(t_base->socket.base, listener_cb, (void *)t_base,
        LEV_OPT_REUSEABLE|LEV_OPT_CLOSE_ON_FREE, -1,
        (struct sockaddr*)&sin, sizeof(sin));
        if (listener) {
            t_base->ip_flag = 1;
            t_base->ip_port = port;
            break;
        }
        printf("%s---%d, create failed listern %p\n", __func__, __LINE__, listener);
        port++;
    }

    printf("%s---%d, listern %p\n", __func__, __LINE__, listener);

    return listener;
}

static int32_t create_socket_event(tool_base_t *t_base)
{
	evthread_use_pthreads();

    t_base->socket.base = event_base_new();
    if (!t_base->socket.base) {
        fprintf(stderr, "Could not initialize libevent!\n");
        return -1;
    }

    t_base->socket.listener = create_socket_listen(t_base);
    if (!t_base->socket.listener)
    {
        printf("Could not create a listener, user port %d\n", t_base->ip_port);
        // destory
        return -1;
    }

    printf("create a listener, port is %d\n", t_base->ip_port);

    printf("%s---%d, t_base %p event base is %p, listener %p\n", __func__, __LINE__,
        t_base, t_base->socket.base, t_base->socket.listener);

    // signal event
    t_base->socket.signal_event = evsignal_new(t_base->socket.base, SIGINT, signal_cb, (void *)t_base);
    if (!t_base->socket.signal_event || event_add(t_base->socket.signal_event, NULL) < 0) {
        fprintf(stderr, "Could not create/add a signal event!\n");
        // destory
        t_base->ip_flag = 0;
        return -1;
    }

    return 0;
}

static void destory_socket_event(tool_base_t *t_base)
{
    struct timeval delay = {0, 100};
    printf("exiting cleanly!\n");

    if ((t_base) && (t_base->socket.base)) {
        event_base_loopexit(t_base->socket.base, &delay);
        t_base->socket.base = NULL;
    }
}

static void *start_tcp_thread(void *para)
{
    int ret = 0;
    tool_base_t *t_base = (tool_base_t *)para;
    pthread_detach(pthread_self());
	ret = create_socket_event(t_base);
    if (ret) {
        goto free_malloc;
    }

    event_base_dispatch(t_base->socket.base);

// 各种清理free
free_malloc:
    if (t_base->socket.signal_event) {
        event_free(t_base->socket.signal_event);
    }
    if (t_base->socket.listener) {
        evconnlistener_free(t_base->socket.listener);
    }
    if (t_base->socket.base) {
        event_base_free(t_base->socket.base);
    }

	printf("%s--%d thread is out.\n", __func__, __LINE__);

	pthread_exit(NULL);
}

int32_t start_socket_service(tool_base_t *t_base)
{
    if (t_base == NULL) {
        return -1;
    }

    info_init(&t_base->socket);
    mutex_init(&t_base->socket.send_mutex);
    read_data_reset(&t_base->rece_info);

	if (pthread_create(&(t_base->socket.socket_pid), NULL, start_tcp_thread, t_base) != 0) {
		printf("start_hbplayer_thread start failed. \n");
		return -1;
	} else {
#ifdef __linux__
		printf("start_hbplayer_thread start success. pid %ld\n", t_base->socket.socket_pid);
#elif defined(__QNX__)
		printf("start_hbplayer_thread start success. pid %d\n", t_base->socket.socket_pid);
#endif
	}

	return 0;
}

void stop_socket_service(tool_base_t *t_base)
{
	destory_socket_event(t_base);
    mutex_deinit(t_base->socket.send_mutex);
    read_data_reset(&t_base->rece_info);
}
