#include <UdpServer.h>
#include <string>
#include <thread>

extern int g_rx_killswitch;

namespace nm
{
UdpServer::UdpServer(const NmChannelConfig& config, eForward forward /* = eNoForward*/)
    : UdpInterface(config), bRecv(false), bContinue(false), eforward(forward), nmConfig(config), m_SendNmMsgCount(0), m_PeriodMSec(0.0), m_StartTime(0.0)
{
    init();
}

UdpServer::~UdpServer()
{
    if (socketId > 0)
    {
        shutdown(socketId, SHUT_RDWR);
        close(socketId);
    }
}

void UdpServer::init()
{
    buffer.resize(nmConfig.nmMessageLength);
    std::fill(buffer.begin(), buffer.end(), 0x00);

    memset(&localIpAddress, 0, sizeof(localIpAddress));
    localIpAddress.sin_family = AF_INET;
    if (nmConfig.nmRemoteAddress.empty())
    {
        localIpAddress.sin_addr.s_addr = INADDR_ANY;
    }
    else
    {
        localIpAddress.sin_addr.s_addr = inet_addr(nmConfig.nmRemoteAddress.c_str());
    }
    localIpAddress.sin_port = htons(nmConfig.nmRemotePort);

    int32_t socketStatus = bind(socketId, (struct sockaddr*)&localIpAddress, sizeof(localIpAddress));

    if (socketStatus < 0)
    {
        std::cout << "UdpServer" << nmConfig.nmChannelInstanceID << ": Could not bind socket. errno: " << errno
                  << std::endl;
    }

    uint32_t enable = 1;
    socketStatus    = setsockopt(socketId, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(uint32_t));
    if (socketStatus < 0)
    {
        std::cout << "UdpServer" << nmConfig.nmChannelInstanceID
                  << ": error happend during setsocketopt with SO_REUSEADDR option" << std::endl;
    }
    if (!nmConfig.nmNetworkAddress.empty())
    {
        std::cout << "UdpServer" << nmConfig.nmChannelInstanceID
                  << ":this is the IT, the nmRemoteAddress is: " << nmConfig.nmRemoteAddress.c_str()
                  << " the NetWorkAddress is " << nmConfig.nmNetworkAddress.c_str() << " receive Port is "
                  << nmConfig.nmRemotePort << std::endl;

        uint32_t loop = 0;
        socketStatus  = setsockopt(socketId, IPPROTO_IP, IP_MULTICAST_LOOP, &loop, sizeof(loop));
        if (socketStatus < 0)
        {
            std::cout << "UdpServer" << nmConfig.nmChannelInstanceID
                      << ": error happend during setsocketopt with IP_MULTICAST_LOOP option" << std::endl;
        }

        struct ip_mreq mreq;
        mreq.imr_multiaddr.s_addr = inet_addr(nmConfig.nmRemoteAddress.c_str());
        mreq.imr_interface.s_addr = inet_addr(nmConfig.nmNetworkAddress.c_str());
        socketStatus              = setsockopt(socketId, IPPROTO_IP, IP_ADD_MEMBERSHIP, &mreq, sizeof(mreq));
        if (socketStatus < 0)
        {
            std::cout << "UdpServer" << nmConfig.nmChannelInstanceID
                      << ": error happend during setsocketopt with IP_ADD_MEMBERSHIP option" << std::endl;
        }
    }
    else
    {
        std::cout << "UdpServer" << nmConfig.nmChannelInstanceID
                  << ":this is the IT, receive Port is: " << nmConfig.nmRemotePort << std::endl;
    }

    if (nmConfig.nmServerTimeout <= 0)
    {
        nmConfig.nmServerTimeout = 1;
    }
    struct timeval timeout;
    timeout.tv_sec  = nmConfig.nmServerTimeout;
    timeout.tv_usec = 0;
    socketStatus    = setsockopt(socketId, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    if (socketStatus < 0)
    {
        std::cout << "UdpServer" << nmConfig.nmChannelInstanceID
                  << ": error happend during setsocketopt with SO_RCVTIMEO option" << std::endl;
    }
    else
    {
        std::cout << "UdpServer" << nmConfig.nmChannelInstanceID << ": set recv TimeOut:" << nmConfig.nmServerTimeout
                  << std::endl;
    }
}
void UdpServer::stopReceivingThread()
{
    bContinue       = false;
    g_rx_killswitch = 1;
}

bool UdpServer::getBuffer(uint8_t* Buffer, size_t size)
{
    m_mutex.lock();
    if (bRecv)
    {
        if (size >= buffer.size())
        {
            for (const auto& buf : buffer)
            {
                *(Buffer++) = buf;
            }
        }
        else
        {
            std::cout << "Error. requested size is bigger than buffer.size(): " << size << ", " << buffer.size()
                      << std::endl;
        }
        bRecv = false;
        std::fill(buffer.begin(), buffer.end(), 0x00);
        m_mutex.unlock();
        return true;
    }
    m_mutex.unlock();
    return false;
}

void UdpServer::clearBuffer()
{
    m_mutex.lock();
    bRecv = false;
    std::fill(buffer.begin(), buffer.end(), 0x00);
    m_mutex.unlock();
}

void UdpServer::ReceivingThread(UdpServer* pMe)
{
    if (!pMe)
    {
        std::cout << "Error. pMe is NULL." << std::endl;
        return;
    }
    pMe->m_mutex.lock();
    std::fill(pMe->buffer.begin(), pMe->buffer.end(), 0x00);
    pMe->m_mutex.unlock();
    pMe->bContinue = true;

    auto messageLength = pMe->nmConfig.nmMessageLength;
    struct sockaddr_in clientIpAddress;
    socklen_t len = sizeof(clientIpAddress);
    uint8_t mesg[messageLength];
    std::cout << "UdpServer" << pMe->nmConfig.nmChannelInstanceID << ": this is in the IT server, Start Listening..."
              << std::endl;
    while (pMe->bContinue)
    {
        auto n = recvfrom(pMe->socketId, mesg, messageLength, 0, (struct sockaddr*)&clientIpAddress, &len);
        if (n > 0)
        {
            if(pMe->m_PeriodMSec > 0){
                if((pMe->m_StartTime + pMe->m_PeriodMSec) >
                static_cast<double>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count()))
                {
                    ++(pMe->m_SendNmMsgCount);
                    pMe->m_SendNmMsgBuffer.insert(pMe->m_SendNmMsgBuffer.begin(), &mesg[0], &mesg[messageLength]);
                }
            }
            pMe->m_mutex.lock();
            pMe->bRecv = true;
            memcpy((void*)&pMe->buffer[0], mesg, messageLength);
            pMe->m_mutex.unlock();
            std::cout << "UdpServer" << pMe->nmConfig.nmChannelInstanceID << ": message received " << n << std::endl;
        }
        else
        {
            if ((errno == EWOULDBLOCK) || (errno == EAGAIN))
            {
                // std::cout << "UdpServer " << pMe->nmConfig.nmChannelInstanceID << ": timed out without receiving NM
                // message, retrying ..." << std::endl;
            }
            else
            {
                std::cout << "UdpServer " << pMe->nmConfig.nmChannelInstanceID
                          << ": could not receive NM message { errno:" << strerror(errno) << "}" << std::endl;
            }
        }
        if (pMe->m_config.nmServerTimeout <= 0)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    }
}
void UdpServer::startCheckSendNmMsgCount(const double& period_msec)
{
    m_SendNmMsgCount = 0;
    m_StartTime = static_cast<double>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count());
    m_PeriodMSec = period_msec;
}

uint32_t UdpServer::stopCheckSendNmMsgCount(void)
{
    m_PeriodMSec = 0;
    m_StartTime = 0;
    return m_SendNmMsgCount;
}

} // namespace nm
