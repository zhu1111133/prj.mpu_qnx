#include <sys/types.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <arpa/inet.h>
//==#include <sys/neutrino.h>
//==#include <sys/iofunc.h>
//==#include <sys/dispatch.h>
#include <ifaddrs.h>
#include <iostream>
#include <netinet/ip_icmp.h>
#include "ioctl.h"
//==#include <net/if.h>
//==#include <net/if_dl.h>
//==#include <net/bpf.h>
#include "CNetif.h"
#include "slog2.h"
//---
#include <linux/sockios.h>
#define ESM_RSP_HEADER_LEN 10


using localEsm::tBPFHdr;

int slog2_register(const slog2_buffer_set_config_t *config, slog2_buffer_t *handles, uint32_t flags)
{
    static int count = 0;
    int ret = ((count == 0) ? 0 : 1);
    count += 1;
    return ret;
}

ssize_t read(int fd, void* buf, size_t n)
{
	
    if (n == 10)
    {
        //tBPFHdr *input = (tBPFHdr *)buf;
        //input->bh_caplen = 10;
        static int count = 0;
        int ret = ((count == 0) ? 1 : 0);
        count += 1;
        return ret;
    }

    if (n == 8)
    {
        static int count = 0;
        int ret = ((count == 0) ? 1 : 0);
        count += 1;
        return ret;
    }

    static int count = 0;
    int ret = (((count == 0) || (count >= 12)) ? 0 : n);
    count += 1;

    return ret;
}

int SchedGet(pid_t pid, int tid, struct sched_param *param )
{
    static int count = 0;
    int ret = ((count == 0) ? -1 : 0);
    count += 1;
    return ret;
}

int mkdir(const char *pathname, mode_t mode)
{
    static int count = 0;
    int ret = ((count == 0) ? -1 : 0);
    count += 1;
    return ret;
}

int putenv(char *string)
{
    if (memcmp(string, "SOCK=/sock4", 11) == 0)
    {
        static int count = 0;
        int ret = ((count % 2 == 0) ? 1 : 0);
        count += 1;
        return ret;
    }
    else if (memcmp(string, "SOCK=/", 6) == 0)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}

ssize_t send(int sockfd, const void *buf, size_t len, int flags)
{
    static int count = 0;
    int ret = ((count == 0) ? -1 : 0);
    count += 1;
    return ret;
}

int name_close(int coid)
{
    return 0;
}

/*
name_attach_t * name_attach(dispatch_t * dpp, const char * path, unsigned flags )
{
    static int count = 0;
    name_attach_t test = {0};
    name_attach_t *ret = ((count == 0) ? &test : nullptr);
    count += 1;
    return ret;
}
*/

typedef struct
{
   uint16_t client_req; // explains about the request to be made towards ESM for certain operation.
   uint16_t rsvd;       // read/write operation to be performed with the switch
   uint16_t hdr_len;    // Length of the header
} EsmMsgHdr_mock;

typedef struct
{
   EsmMsgHdr_mock hdr;
   uint16_t len;
   uint8_t payload[256]; //array to hold size of each payload in order
} EsmMsg_mock;

int MsgReceive(int chid, void * msg, size_t bytes, struct _msg_info * info )
{
    uint16_t req[7] = { 0, 0x0001, 0x0002, 0x1000, 0x1010, 0x1020, 0x1022 };
    if (chid == 0)
    {
        static int time = 0;
        if (time < 7)
        {
            EsmMsg_mock *input = (EsmMsg_mock *)msg;
            input->hdr.client_req = req[time];
            time += 1;
            return (time - 1);
        }
        else
        {
            return -1;
        }
    }
    else
    {
		/*
        static int time = 1;
        _pulse *input = (_pulse*)msg;
        time += 1;
        input->code = ((time % 4 == 0) ? _PULSE_CODE_MINAVAIL : _PULSE_CODE_MINAVAIL - 1);
        return (time % 2);
		*/
    }
}

int MsgReply(int rcvid, long status, const void* msg, size_t bytes )
{
    return 1;
}

int select(int nfds, fd_set * readfds, fd_set * writefds, fd_set * errorfds, struct timeval * timeout)
{
    int ret = ((nfds > 1) ? 1 : -1);
    return ret;
}

in_addr_t inet_addr(const char *cp)
{
    unsigned int a[4]; in_addr_t ret;
    int i, j;
    for (i=0, j=0; i<4; i++) {
        a[i] = 0;
        while (cp[j] != '.' && cp[j] != '\0') {
            a[i] *= 10;
            a[i] += cp[j] - '0';
            j++;
        }
    }
    ret = ((a[3]<<24) + (a[2]<<16) + (a[1]<<8) + a[0]) ;
    return(ret) ;
}

/*
int getifaddrs(struct ifaddrs **ifap)
{
    static int count = 0;
    struct ifaddrs* ifapTest = (struct ifaddrs *)malloc(sizeof(struct ifaddrs));

    if (count == 0){
        struct ifaddrs* ifap2nd = (struct ifaddrs *)malloc(sizeof(struct ifaddrs));
        struct ifaddrs* ifap3rd = (struct ifaddrs *)malloc(sizeof(struct ifaddrs));
        struct sockaddr* headAddr = (struct sockaddr *)malloc(sizeof(struct sockaddr));
        struct sockaddr* Addr2nd = (struct sockaddr *)malloc(sizeof(struct sockaddr));
        struct sockaddr* Addr3rd = (struct sockaddr *)malloc(sizeof(struct sockaddr));
        ifapTest->ifa_addr = headAddr;
        ifapTest->ifa_addr->sa_family = 0;
        ifapTest->ifa_name = "eqos0";

        ifap2nd->ifa_addr = Addr2nd;
        ifap2nd->ifa_addr->sa_family = AF_LINK;
        ifap2nd->ifa_name = "eqos0";

        ifap3rd->ifa_addr = Addr3rd;
        ifap3rd->ifa_addr->sa_family = AF_LINK;
        ifap3rd->ifa_name = "mgbe2_0";

        ifap2nd->ifa_next = ifap3rd;
        ifapTest->ifa_next = ifap2nd;
    } else {
        struct sockaddr* testAddr = (struct sockaddr *)malloc(sizeof(struct sockaddr));
        ifapTest->ifa_addr = testAddr;
        ifapTest->ifa_addr->sa_family = 0;
        ifapTest->ifa_name = "eqos0";
        ifapTest->ifa_next = nullptr;
    }

    *ifap = ifapTest;
    int ret = ((count % 2 == 0) ? 0 : 1);
    count += 1;
    return ret;
}
*/
void freeifaddrs(struct ifaddrs *ifa)
{
    return;
}

int bind(int fd, const struct sockaddr * addr, socklen_t len)
{
    return 1;
}
int connect(int fd, const struct sockaddr * addr, socklen_t len)
{
    static int count = 0;
    int ret = ((count == 0) ? -1 : 0);
    count += 1;
    return ret;
}

ssize_t recvfrom(int fd , void * buffer, size_t bufferLength, int flags,
            struct sockaddr * addr, socklen_t * addrLength)
{
    int ret = -1;
    if (fd == 1)
    {
        ret = 1;
    }
    else if (fd == 2)
    {
        ret = ESM_RSP_HEADER_LEN;
    }
    else if (fd == 0)
    {
        static int count = 1;
        uint8_t data[256];
        memset(data, ICMP_ECHOREPLY, sizeof(uint8_t)*256);
        buffer = (void *) (&data);
        ret = ((count % 2 == 0) ? (2 * count) : -1);
        errno = ((count % 3 == 0) ? 0 : 4);
        count += 1;
    }
    else
    {
        static int cnt = 0;
        ret = ((cnt > 100) ? -1 : 1);
        cnt += 1;
    }
    return ret;
}

ssize_t sendto(int fd, const void * buffer,
            size_t bufferLength, int flags, const struct sockaddr * addr, socklen_t addrLength)
{
    return 1;
}

int setsockopt(int fd, int level, int type, const void * buf, socklen_t size)
{
    int ret = 0;
    switch(type)
    {
        case SO_RCVBUF:
            static int rcvbuf_count = 0;
            ret = ((rcvbuf_count == 0) ? -1 : 0);
            rcvbuf_count += 1;
            break;
        case SO_RCVTIMEO:
            static int rcvtimeo_count = 0;
            ret = ((rcvtimeo_count == 0) ? -1 : 0);
            rcvtimeo_count += 1;
            break;
        case SO_SNDTIMEO:
            static int sndtimeo_count = 0;
            ret = ((sndtimeo_count == 0) ? -1 : 0);
            sndtimeo_count += 1;
            break;
        default:
            break;
    }
    return ret;
}

int socket(int domain, int type, int protocol)
{
    int ret = 0;
    if (protocol == 1)
    {
        static int icmp_count = 0;
        int ret = ((icmp_count == 0) ? -1 : 0);
        icmp_count += 1;
        return ret;
    } else if (protocol == 17)
    {
        static int udp_count = 0;
        int ret = ((udp_count % 4 == 0) ? -1 : 0);
        udp_count += 1;
        return ret;
    }
    static int count = 0;
    ret = ((count % 2 == 0) ? 0 : -1);
    count += 1;
    return ret;
}

int ioctl(int fd, int request, void* arg)
{
    int ret = 0;
    switch (request) {
		/*
        case BIOCSETIF:
        {
            static int count1 = 0;
            ret = ((count1 % 2 == 0) ? 0 : 1);
            count1 += 1;
            return ret;
        }
        case BIOCIMMEDIATE:
        case BIOCSHDRCMPLT:
        case BIOCVERSION:
        case BIOCGBLEN:
        case BIOCSETF:
        {
            static int count2 = 0;
            ret = ((count2 % 2 == 0) ? 0 : -1);
            count2 += 1;
            return ret;
        }
	*/	
        case SIOCGIFFLAGS:
        {
            struct ifreq ifr = {0};
            static int count3 = 0;
            ret = ((count3 % 2 == 0) ? 0 : 1);
            if (count3 > 50)
            {
                ifr.ifr_flags = IFF_UP;
            }
            *((struct ifreq *)arg) = ifr;
            count3 += 1;
            return ret;
        }
        default:
            return 0;
    }
    return 0;
}

int ChannelCreate( unsigned flags )
{
    return 1;
}
