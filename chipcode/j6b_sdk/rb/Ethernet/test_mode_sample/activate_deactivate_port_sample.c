#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <net/if.h>



#define DWCEQOS_CMD_TESTMODE1    1000
#define DWCEQOS_CMD_TESTMODE2    1001
#define DWCEQOS_CMD_TESTMODE3    1002
#define DWCEQOS_CMD_TESTMODE4    1003
#define DWCEQOS_CMD_TESTMODE5    1004
#define DWCEQOS_CMD_EXITTESTMODE    1005
#define DWCEQOS_CMD_LINKSTATUS    1006
#define DWCEQOS_CMD_SQI    1007
#define DWCEQOS_CMD_MASTER_SLAVE    1008
#define DWCEQOS_CMD_ACTIVATE_DEACTIVATE_PHY    1009
#define DWCEQOS_CMD_RESET    1010
#define DWCEQOS_CMD_CABLE_TEST    1011
#define DWCEQOS_CMD_CRC_ERROR_COUNT    1012
#define DWCEQOS_CMD_ACTIVATE_DEACTIVATE_PORT    1013

int main(int argc, char *argv[]) {
    if ((argc < 2) || (atoi(argv[1]) > 1))
    {
        printf("usage: %s 1(activate) or 0(deactivate)\n", argv[0]);
        return -1;
    }
    char* activate_deactivate = argv[1];

    int fd;
    struct ifdrv ifd;

    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("socket");
        return 1;
    }
	
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ); 
    ifd.ifd_cmd = DWCEQOS_CMD_ACTIVATE_DEACTIVATE_PORT;          
    ifd.ifd_len = sizeof(char);                             // for DWCEQOS_CMD_LINKSTATUS and DWCEQOS_CMD_SQI must add ifd_len and ifd_data!!!!!!! for testmode, ifd_len is 0 and ifd_data is null
    ifd.ifd_data = activate_deactivate;

    if (ioctl(fd, SIOCSDRVSPEC, &ifd) < 0) {
        perror("ioctl SIOCSDRVSPEC");
        return 1;
    }

    printf("activate deactivate port ioctl sent successfully!\n");
	close(fd);
    return 0;
}
