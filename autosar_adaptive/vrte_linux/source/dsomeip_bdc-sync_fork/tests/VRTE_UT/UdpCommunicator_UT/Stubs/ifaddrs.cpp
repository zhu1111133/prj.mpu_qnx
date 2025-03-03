#include <sys/types.h>
#include <ifaddrs.h>
#include <netinet/in.h>
#include <iostream>
#include <sys/socket.h>

extern bool get_ifaddr;
extern bool null_linkedlist;

int getifaddrs(struct ifaddrs **ifap)
{
    if (get_ifaddr)
    {
        if(!null_linkedlist)
        {
            auto ifap_first = (ifaddrs*)malloc(sizeof(ifaddrs));

            ifap_first->ifa_next = nullptr;
            ifap_first->ifa_addr = (sockaddr*)malloc(sizeof(sockaddr));
            ifap_first->ifa_addr->sa_family = AF_INET;
            ifap_first->ifa_name = (char*)"test_interface";
            ((struct sockaddr_in*)ifap_first->ifa_addr)->sin_addr.s_addr = 100;
            *ifap = ifap_first;
        }
        return 0;
    }
    else 
    {
        return 1;
    }
}

void freeifaddrs(struct ifaddrs *ifa)
{
}