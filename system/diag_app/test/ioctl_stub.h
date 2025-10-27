#ifndef IOCTL_STUB_H
#define IOCTL_STUB_H

// Define the missing constant
#ifndef SIOCGDRVSPEC
#define SIOCGDRVSPEC 0x89F0
#endif

// Define the ifdrv structure if needed
struct ifdrv {
    char ifd_name[16];
    unsigned long ifd_cmd;
    size_t ifd_len;
    void* ifd_data;
};

#endif // IOCTL_STUB_H