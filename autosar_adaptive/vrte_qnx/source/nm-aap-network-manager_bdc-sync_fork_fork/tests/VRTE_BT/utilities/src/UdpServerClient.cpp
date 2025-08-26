#include "UdpServerClient.h"

#include "UdpClient.h"

#include <string>
#include <thread>

extern int g_rx_killswitch;

namespace nm
{
UdpServerClient::UdpServerClient(const NmChannelConfig& config, eForward forward)
    : UdpServer(config, forward), UdpClient()
{
}

UdpServerClient::UdpServerClient(const NmChannelConfig& config, const char* serverAddress, eForward forward)
    : UdpServer(config, forward), UdpClient(serverAddress)
{
}

UdpServerClient::UdpServerClient(const NmChannelConfig& config,
                                 const char* serverAddress,
                                 uint16_t port,
                                 eForward forward)
    : UdpServer(config, forward), UdpClient(serverAddress, port)
{
}

UdpServerClient::~UdpServerClient()
{
}

void UdpServerClient::ReceivingThread(UdpServerClient* pMe)
{
    if (!pMe)
    {
        std::cout << "UdpServerClient " << pMe->nmConfig.nmChannelInstanceID << ": Error. pMe is NULL." << std::endl;
        return;
    }
    pMe->m_mutex.lock();
    std::fill(pMe->buffer.begin(), pMe->buffer.end(), 0x00);
    pMe->m_mutex.unlock();
    pMe->bContinue  = true;
    g_rx_killswitch = 0;

    time_t passedTime  = 0;
    auto messageLength = pMe->nmConfig.nmMessageLength;
    struct sockaddr_in clientIpAddress;
    socklen_t len = sizeof(clientIpAddress);
    uint8_t mesg[messageLength];
    std::cout << "UdpServerClient " << pMe->nmConfig.nmChannelInstanceID
              << ": this is in the IT server, Start Listening..." << std::endl;
    while ((pMe->bContinue) && (g_rx_killswitch == 0))
    {
        auto n = recvfrom(pMe->socketId, mesg, messageLength, 0, (struct sockaddr*)&clientIpAddress, &len);
        if (n > 0)
        {
            pMe->m_mutex.lock();
            pMe->bRecv = true;
            memcpy((void*)&pMe->buffer[0], mesg, messageLength);
            pMe->m_mutex.unlock();
            std::cout << "UdpServerClient " << pMe->nmConfig.nmChannelInstanceID << ": message received " << n;
            if ((pMe->nmConfig.nmNetworkAddress.empty() == false)
                && (clientIpAddress.sin_addr.s_addr == inet_addr(pMe->nmConfig.nmNetworkAddress.c_str())))
            {
                // Discard data sent by self.
            }
            else
            {
                if (pMe->eforward == eForwardAll)
                {
                    if  (clientIpAddress.sin_addr.s_addr == pMe->remoteServAddr.sin_addr.s_addr)
                    {
                        if ((pMe->isEnable()) && (pMe->sendUdpMessage(&mesg[0], n)))
                        {
                            std::cout << " & forward " << n;
                        }
                        else
                        {
                            std::cout << " & forward error";
                        }
                    }
                }
                else if (pMe->eforward == eForwardSelective)
                {
                    if (mesg[0] == 0x01)
                    {
                        if ((pMe->isEnable()) && (n - 1 > 0) && (pMe->sendUdpMessage(&mesg[1], n - 1)))
                        {
                            std::cout << " & forward " << n - 1;
                        }
                        else
                        {
                            std::cout << " & forward error";
                        }
                    }
                    else if (mesg[0] == 0xFF)
                    {
                        std::cout << " & stop receive.";
                        pMe->stopReceivingThread();
                    }
                    else
                    {
                        // nothing
                    }
                }
            }
            std::cout << std::endl;
            passedTime = 0;
        }
        else
        {
            if ((errno == EWOULDBLOCK) || (errno == EAGAIN))
            {
                // std::cout << "UdpServerClient " << pMe->nmConfig.nmChannelInstanceID << ": timed out without
                // receiving NM message, retrying ..." << std::endl;
            }
            else
            {
                std::cout << "UdpServerClient " << pMe->nmConfig.nmChannelInstanceID
                          << ": could not receive NM message { errno:" << strerror(errno) << "}" << std::endl;
            }
            passedTime += (pMe->nmConfig.nmServerTimeout * 1000);
            if (passedTime > 5 * 60 * 1000)
            {
                std::cout << "UdpServerClient " << pMe->nmConfig.nmChannelInstanceID
                          << ": message NOT received for 5 min. " << n << std::endl;
                pMe->stopReceivingThread();
            }
        }
    }
    std::cout << "UdpServerClient " << pMe->nmConfig.nmChannelInstanceID << ": Exit ReceivingThread." << std::endl;
}
} // namespace nm
