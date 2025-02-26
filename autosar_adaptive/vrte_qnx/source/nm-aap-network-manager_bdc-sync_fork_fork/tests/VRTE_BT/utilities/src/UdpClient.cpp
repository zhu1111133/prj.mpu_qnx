#include "UdpClient.h"

#include "NmMessage.h"

namespace nm
{
UdpClient::UdpClient() : bEnable(false)
{
}

UdpClient::UdpClient(const char* serverAddress) : bEnable(false)
{
    //    struct hostent *h = gethostbyname(serverAddress);
    //    if (h == nullptr) {
    //      std::cout << "unknown Host " << serverAddress << std::endl;
    //       exit (EXIT_FAILURE);
    //    }

    client_socketId = socket(AF_INET, SOCK_DGRAM, 0);
    if (client_socketId < 0)
    {
        std::cout << "Cannot open socket " << strerror(errno) << std::endl;
        exit(EXIT_FAILURE);
    }

    //      std::cout << "send Data to " << h->h_name << "IP :" << inet_ntoa(*(struct in_addr *) h->h_addr_list[0]);
    //      remoteServAddr.sin_family = h->h_addrtype;
    //      memcpy((char *) &remoteServAddr.sin_addr.s_addr, h->h_addr_list[0], h->h_length);
    //      remoteServAddr.sin_port = htons(MULTICAST_PORT);
    //    std::cout << "send Data to Multicast " << h->h_name << "IP :" << inet_ntoa(*(struct in_addr *)
    //    h->h_addr_list[0])
    //    << std::endl; remoteServAddr.sin_family = h->h_addrtype; memcpy((char *) &remoteServAddr.sin_addr.s_addr,
    //    h->h_addr_list[0], h->h_length); remoteServAddr.sin_port = htons(MULTICAST_PORT);
    std::cout << "send Data to IP :" << serverAddress << std::endl;
    remoteServAddr.sin_family      = AF_INET;
    remoteServAddr.sin_addr.s_addr = inet_addr(serverAddress);
    remoteServAddr.sin_port        = htons(MULTICAST_PORT);

    const uint32_t ttl = 1;
    uint32_t enable    = 1;

    if (setsockopt(client_socketId, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(uint32_t)) < 0)
    {
        std::cout << "UdpClient: error happend during setsocketopt with SO_REUSEADDR option" << std::endl;
    }
    if (setsockopt(client_socketId, IPPROTO_IP, IP_MULTICAST_TTL, (char*)&ttl, sizeof(ttl)) < 0)
    {
        std::cout << "UdpClient: error happend during setsocketopt with IP_MULTICAST_TTL option" << std::endl;
    }

    bEnable = true;
}

UdpClient::UdpClient(const char* serverAddress, uint16_t port) : bEnable(false)
{
    client_socketId = socket(AF_INET, SOCK_DGRAM, 0);
    if (client_socketId < 0)
    {
        std::cout << "Cannot open socket " << strerror(errno) << std::endl;
        exit(EXIT_FAILURE);
    }

    std::cout << "send Data to IP :" << serverAddress << std::endl;
    remoteServAddr.sin_family      = AF_INET;
    remoteServAddr.sin_addr.s_addr = inet_addr(serverAddress);
    remoteServAddr.sin_port        = htons(port);

    uint32_t enable = 1;
    if (setsockopt(client_socketId, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(uint32_t)) < 0)
    {
        std::cout << "UdpClient: error happend during setsocketopt with SO_REUSEADDR option" << std::endl;
    }

    bEnable = true;
}

bool UdpClient::sendUdpMessage(nm::NmMessage& msg)
{
    if (!bEnable)
        return false;
    // Send data
    ssize_t rc = sendto(client_socketId,
                        msg.getBuffer(),
                        msg.getLength(),
                        0,
                        (struct sockaddr*)&remoteServAddr,
                        sizeof(remoteServAddr));
    return (rc >= 0);
}

bool UdpClient::sendUdpMessage(uint8_t* msg, size_t size)
{
    if (!bEnable)
        return false;
    // Send data
    ssize_t rc = sendto(client_socketId,
                        msg,
                        (int32_t)size,
                        0,
                        (struct sockaddr*)&remoteServAddr,
                        (socklen_t)sizeof(remoteServAddr));
    return (rc >= 0);
}

UdpClient::~UdpClient()
{
    if (!bEnable)
        return;
    close(client_socketId);
}

} // namespace nm