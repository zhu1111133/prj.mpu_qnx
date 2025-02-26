#ifndef UDPCLIENT_H
#define UDPCLIENT_H

#include "NmMessage.h"

#include <arpa/inet.h>
#include <errno.h>
#include <iostream>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

namespace nm
{

constexpr uint32_t MULTICAST_PORT = 7700U;

class UdpClient
{
public:
    // client doesnot works.
    UdpClient();
    // client works as multicast.
    UdpClient(const char* serverAddress);
    // client doesnot work as multicast.
    UdpClient(const char* serverAddress, uint16_t port);
    virtual ~UdpClient();

    bool sendUdpMessage(nm::NmMessage& msg);
    bool sendUdpMessage(uint8_t* msg, size_t size);
    bool isEnable()
    {
        return bEnable;
    }

protected:
    sockaddr_in remoteServAddr;

private:
    int client_socketId;
    bool bEnable = false;
};

} // namespace nm
#endif // UDPCLIENT_H