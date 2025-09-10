#include "diag_app_read.h"
#include <iostream>
#include <cstdint>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <net/if.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <stdio.h>
#include <sys/socket.h>
namespace diagapp {

// Define the ioctl commands for dwceqos driver
constexpr int DWCEQOS_CMD_TESTMODE1 = 1000;
constexpr int DWCEQOS_CMD_TESTMODE2 = 1001;
constexpr int DWCEQOS_CMD_TESTMODE3 = 1002;
constexpr int DWCEQOS_CMD_TESTMODE4 = 1003;
constexpr int DWCEQOS_CMD_TESTMODE5 = 1004;
constexpr int DWCEQOS_CMD_EXITTESTMODE = 1005;
constexpr int DWCEQOS_CMD_LINKSTATUS = 1006;
constexpr int DWCEQOS_CMD_SQI = 1007;

// Structure for driver-specific ioctl
struct ifdrv {
    char    ifd_name[IFNAMSIZ];
    unsigned long   ifd_cmd;
    size_t  ifd_len;
    void    *ifd_data;
};

MyReadWrite::MyReadWrite(const ara::core::StringView& root_ctx) :
    DataIdentifier_MyPort(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/pMyPort"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot})
{
    std::cout << "[INFO] MyReadWrite constructor called" << std::endl;
}

ara::core::Future<DataIdentifier_MyPort::Output> MyReadWrite::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    std::cout << "[INFO] Read operation called - reading ifd_cmd from dwceqos driver" << std::endl;

    DataIdentifier_MyPort::Output output;
    
    // Create socket for ioctl operations
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        std::cerr << "[ERROR] Failed to create socket: " << strerror(errno) << std::endl;
        output.value = 0xFF; // Error value
    } else {
        struct ifdrv ifd;
        memset(&ifd, 0, sizeof(ifd));
        strncpy(ifd.ifd_name, "dwceqos1", IFNAMSIZ);
        
        //  read the current driver state
        ifd.ifd_cmd = DWCEQOS_CMD_LINKSTATUS;
        ifd.ifd_len = 0;
        ifd.ifd_data = NULL;

        if (ioctl(fd, SIOCGDRVSPEC, &ifd) < 0) 
        {
            std::cout << "[ERROR] SIOCGDRVSPEC failed: " << strerror(errno) << std::endl; 

            if(errno == EBADF)
            {
                output.value = EBADF;
            }
            else if(errno == EFAULT)
            {
                output.value = EFAULT;
            }
            else if(errno == EINVAL)
            {
                output.value = EINVAL;
            }
            // //else if(error == ENOTTY)
            // {
            //     output.value = ENOTTY;
            // }
            // else if(error == EPERM)
            // {
            //     output.value = EPERM;
            // }
            // else if(error == EINTR)
            // {
            //     output.value = EINTR;
            // }
            // else if(error == EIO)
            // {
            //     output.value = EIO;
            // }
            // else if(error == ENOLINK)
            // {
            //     output.value = ENOLINK;
            // }
            // else if(error == ENXIO)
            // {
            //     output.value = ENXIO;
            // }
            // else if(error == ENODEV)
            // {
            //     output.value = ENODEV;
            // }
            else
            {
                output.value = 0xFE;
            }
        } 
        else 
        {
            std::cout << "[INFO] Successfully read ifd_cmd: " << ifd.ifd_cmd << std::endl;
            output.value = static_cast<uint8_t>(ifd.ifd_cmd & 0xFF);
        }
        close(fd);
    }
    ara::core::Promise<DataIdentifier_MyPort::Output> promise;
    promise.set_value(output);

    std::cout << "[INFO] Returning diagnostic value: 0x" << std::hex 
              << static_cast<int>(output.value) << std::dec << std::endl;
    
    return promise.get_future();
}

} // namespace diagapp