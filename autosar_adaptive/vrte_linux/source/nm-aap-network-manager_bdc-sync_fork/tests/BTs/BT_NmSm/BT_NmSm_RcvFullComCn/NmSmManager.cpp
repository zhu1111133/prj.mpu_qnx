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
/*
requestState to make the state machine of rb-nm into normal operating state, then trigger the UdpClient to send
nmMessage.
*/
int main() // int argc, char* argv[])
{
    sigInit();

    // Enable when forwarding from NM to DummySM NMMsg
    // receive NMMsg from NM(224.244.224.245:7700) and forward to SM(192.168.111.10:1234)
    // nm::NmChannelConfig fromNmToSmCfg{"192.168.111.11", "224.244.224.245", 7700, "NMMsg", 8, 5};
    // nm::UdpServerClient fromNmToSm(fromNmToSmCfg, "192.168.111.10", 1234, nm::eForwardAll);

    // Enable when sending NMMsg with an instruction from SM
    // receive NMMsg or order from SM(192.168.111.10:4321) and send NMMsg to NM(224.244.224.245)
    nm::NmChannelConfig fromSmToNmCfg{"", "", 4321, "Ctrl ", 9, 1};
    nm::UdpServerClient fromSmToNm(fromSmToNmCfg, "224.244.224.245", nm::eForwardSelective);

    // Enable when not sending NMMsg with an instruction from SM
    // receive order from SM(192.168.111.10:4321)
    //    nm::NmChannelConfig fromSmToNmCfg{"", "", 4321, "Ctrl ", 9, 1};
    //    nm::UdpServerClient fromSmToNm(fromSmToNmCfg, nm::eForwardSelective);

    // std::thread rxNmToSm(fromNmToSm.ReceivingThread, &fromNmToSm);
    std::thread rxSmToNm(fromSmToNm.ReceivingThread, &fromSmToNm);

    while (g_rx_killswitch == 0)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
    }

    // rxNmToSm.join();
    rxSmToNm.join();

    KILL_TCPDUMP();
    std::exit(EXIT_SUCCESS);
}
