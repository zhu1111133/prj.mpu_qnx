/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include <dcmd_ptpd.h>
#include <devctl.h>
#include <io-sock/ptp.h>
#include <fcntl.h>
#include <net/if.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/sockio.h>
#include <string.h>
#include "global_time.h"
#undef HZ
#include "osal.h"

int32_t hobot_eth_get_phc_time(osal_time_t *ts)
{
    uint32_t id;
    static int ptp_socket = -1;
    char iface_name[IF_NAMESIZE];

    hobot_get_phc_index(&id);
    snprintf(iface_name, sizeof(iface_name), "%s%d", "dwceqos", id);

    if (ptp_socket == -1) {
        ptp_socket = socket(AF_INET, SOCK_DGRAM, 0);
    }

    if (ptp_socket != -1){
        struct ifdrv if_data;
        struct ptp_time t;

        if_data.ifd_data = (void *)(&t);
        if_data.ifd_len = sizeof(t);
        if_data.ifd_cmd = PTP_GET_TIME;
        memcpy(if_data.ifd_name, iface_name, IF_NAMESIZE);

        if(ioctl(ptp_socket, SIOCGDRVSPEC, &if_data) == -1)
        {
            printf("Failed to get ptp clock current time.\n");
            return -1;
        } else {
            ts->tv_sec = t.sec;
            ts->tv_nsec = t.nsec;
        }
    } else {
        printf("Failed to create a socket\n");
        return -1;
    }

    return 0;
}

