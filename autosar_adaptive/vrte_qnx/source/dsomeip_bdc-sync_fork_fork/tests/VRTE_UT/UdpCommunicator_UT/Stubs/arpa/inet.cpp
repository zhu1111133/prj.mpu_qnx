#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

char g_addr[] = "192.168.1.1";

char *inet_ntoa(struct in_addr in)
{
    return g_addr;
}