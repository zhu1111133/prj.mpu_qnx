#include "sys/socket.h"
#include <arpa/inet.h>
#include <string.h>
#include <iostream>

///////////////////
// Stub for inet
///////////////////
in_addr_t inet_addr(const char* cp)
{
    if (*cp == 0)
    {
        return (in_addr_t)(-1);
    }
    else
    {
        return (in_addr_t)(*cp);
    }
}
