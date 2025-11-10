#ifndef __SOCKET_H__
#define __SOCKET_H__

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// 引入libevent 2.x相关的头文件 
#include <event2/bufferevent.h>
#include <event2/buffer.h>
#include <event2/listener.h>
#include <event2/util.h>
#include <event2/event.h>
#include "common/server_cmd.h"

int32_t start_socket_service(tool_base_t *base);
void stop_socket_service(tool_base_t *base);

#endif // __HTTP_SERVER_H__
