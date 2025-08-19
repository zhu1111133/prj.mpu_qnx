#include "CommonMacros.h"
#include "UdpServerClient.h"

#include <chrono>
#include <cstring>
#include <iostream>
#include <signal.h>
#include <thread>

int g_rx_killswitch = 0;

void sigHandler(int Sig)
{
    if ((Sig == SIGINT) || (Sig == SIGTERM))
    {
        g_rx_killswitch = 1;
        std::exit(EXIT_SUCCESS);
    }
    else
    {
        { /* code */
        }
    }
}

void sigInit()
{
    struct sigaction act;
    sigemptyset(&act.sa_mask);
    act.sa_handler = sigHandler;
    act.sa_flags   = 0;

    if (-1 == sigaction(SIGINT, &act, NULL))
    {
        std::cout << "Cannot register SIGINT" << std::endl;
    }
    if (-1 == sigaction(SIGTERM, &act, NULL))
    {
        std::cout << "Cannot register SIGTERM" << std::endl;
    }
}

void endlessRcv()
{
    struct sockaddr_in ipAddress;
    memset(&ipAddress, 0, sizeof(struct sockaddr_in));
    ipAddress.sin_family      = AF_INET;
    ipAddress.sin_addr.s_addr = inet_addr("192.168.111.11");
    ipAddress.sin_port        = htons(7700);

    auto socketId = socket(AF_INET, SOCK_DGRAM, 0);

    auto socketStatus = bind(socketId, (struct sockaddr*)&ipAddress, sizeof(ipAddress));
    if (socketStatus < 0)
    {
        std::cout << "Rcv : could not bind socket for Network management instance { socket:" << socketId
                  << ", errno:" << strerror(errno) << "}, using ephemeral port" << std::endl;
    }

    // 受信
    char buf[1024] = {0};
    socklen_t len     = sizeof(ipAddress);
    while (g_rx_killswitch == 0)
    {
        auto rsize = recvfrom(socketId, buf, sizeof(buf), 0, (struct sockaddr*)&ipAddress, &len);
        if (rsize == 0)
        {
            break;
        }
        else if (rsize == -1)
        {
            std::cout << "recv error." << std::endl;
        }
        else
        {
            std::cout << "recv " << rsize << std::endl;
        }
        // std::this_thread::sleep_for(std::chrono::milliseconds(10u));
    }
#if 0
    auto socketId = socket(AF_INET, SOCK_STREAM, 0);

    auto socketStatus = bind(socketId, (struct sockaddr*)&ipAddress, sizeof(ipAddress));
    if (socketStatus < 0)
    {
        std::cout << "Rcv : could not bind socket for Network management instance { socket:" << socketId
                  << ", errno:" << strerror(errno) << "}, using ephemeral port" << std::endl;
    }

    // 受信待ち
    if( listen( socketId, SOMAXCONN ) < 0 ) {
        std::cout << "listen" << std::endl;
    }
 
    // クライアントからのコネクト要求待ち
    struct sockaddr_in from_addr;
    socklen_t len = sizeof( struct sockaddr_in );
    auto client_sockfd = accept( socketId, (struct sockaddr *)&from_addr, &len );
    if(client_sockfd  < 0) {
        std::cout << "accept" << std::endl;
    }
 
    // 受信
    int rsize = 0;
    char buf[1024000] = {0};
    while(g_rx_killswitch == 0) {
        rsize = recv( client_sockfd, buf, sizeof( buf ), 0 );
 
        if ( rsize == 0 ) {
            break;
        } else if ( rsize == -1 ) {
            std::cout << "recv error." << std::endl;
        } else {
            std::cout << "recv " << rsize << std::endl;
        }
        //std::this_thread::sleep_for(std::chrono::milliseconds(10u));
    }
#endif
    close(socketId);
}

/*
requestState to make the state machine of rb-nm into normal operating state, then trigger the UdpClient to send
nmMessage.
*/
int main() // int argc, char* argv[])
{
    sigInit();

    std::thread endless_rcv(endlessRcv);

    // Enable when forwarding from NM to DummySM NMMsg
    // receive NMMsg from NM(224.244.224.245:7700) and forward to SM(192.168.111.10:1234)
    nm::NmChannelConfig fromNmToSmCfg{"192.168.111.11", "224.244.224.245", 7700, "NMMsg", 8, 5};
    nm::UdpServerClient fromNmToSm(fromNmToSmCfg, "192.168.111.10", 1234, nm::eForwardAll);

    // Enable when sending NMMsg with an instruction from SM
    // receive NMMsg or order from SM(192.168.111.10:4321) and send NMMsg to NM(224.244.224.245)
    nm::NmChannelConfig fromSmToNmCfg{"", "", 4321, "Ctrl ", 101, 1};
    nm::UdpServerClient fromSmToNm(fromSmToNmCfg, "224.244.224.245", nm::eForwardSelective);

    // Enable when not sending NMMsg with an instruction from SM
    // receive order from SM(192.168.111.10:4321)
    //    nm::NmChannelConfig fromSmToNmCfg{"", "", 4321, "Ctrl ", 9, 1};
    //    nm::UdpServerClient fromSmToNm(fromSmToNmCfg, nm::eForwardSelective);

    std::thread rxNmToSm(fromNmToSm.ReceivingThread, &fromNmToSm);
    std::thread rxSmToNm(fromSmToNm.ReceivingThread, &fromSmToNm);

    while (g_rx_killswitch == 0)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
    }

    rxNmToSm.join();
    rxSmToNm.join();
    endless_rcv.join();

    KILL_TCPDUMP();
    std::exit(EXIT_SUCCESS);
}
