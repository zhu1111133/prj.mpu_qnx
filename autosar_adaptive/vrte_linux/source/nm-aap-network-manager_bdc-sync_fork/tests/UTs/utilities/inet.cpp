#include <arpa/inet.h>
#include <string.h>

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
