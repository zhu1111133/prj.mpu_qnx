#ifndef SOMEIP_PROTOCOL_HANDLER_H
#define SOMEIP_PROTOCOL_HANDLER_H

#include "defines.h"
#include "log_manager.h"

#include <ara/core/string.h>
#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/types.h>

namespace ara
{
namespace com
{
namespace someip
{
class protocol_handler
{
public:
    protocol_handler() {}
    virtual ~protocol_handler() {}
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
