#include <arpa/inet.h>
#include <cstring>
#include <netdb.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/types.h>

extern bool set_linkup;

__BEGIN_DECLS
extern int ioctl __P((int, unsigned long, struct ifreq *));
__END_DECLS

int ioctl(int fd, unsigned long request, struct ifreq* arg)
{
    if (fd == 99)
    {
        return -1;
    }
    else
    {
        if (set_linkup)
        {
            arg->ifr_flags = IFF_UP | IFF_RUNNING;
        }
        else
        {
            arg->ifr_flags = IFF_UP;
        }

        return 1;
    }
}