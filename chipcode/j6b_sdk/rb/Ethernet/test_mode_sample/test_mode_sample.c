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
#define DWCEQOS_CMD_TESTMODE6_1120    1125
#define DWCEQOS_CMD_TESTMODE7_1120    1126

int main(int argc, char *argv[]) {
    if (argc < 2)
    {
        printf("usage: %s 1000/1001...\n", argv[0]);
        return -1;
    }
    int fd;
    struct ifdrv ifd;

    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("socket");
        return 1;
    }

    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ); 
    ifd.ifd_cmd = atoi(argv[1]);          
    ifd.ifd_len = 0;                             
    ifd.ifd_data = NULL;

    if (ioctl(fd, SIOCSDRVSPEC, &ifd) < 0) {
        perror("ioctl SIOCSDRVSPEC");
        return 1;
    }

    printf("testmode ioctl sent successfully!\n");
	
	close(fd);
	
    return 0;
}
