#include "LogServerLCM.h"
#include <iostream>
// #include <cstring>
#include <ctime> /*PRQA S 5186 EOF*/
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <functional>
#include "FileWriter.h"
#include <cstring>
#include <unistd.h>

namespace wave3
{
namespace log
{
/*PRQA S 4050 EOF #RB_DEVIATION_PJ-W3_qacpp_4050*/
/*PRQA S 3803 EOF #RB_DEVIATION_PJ-W3_qacpp_3803*/
LogServerLCM::LogServerLCM()
    : mKeepRunning(true)
{
}

//ara::log::Logger m_logger;

LogServerLCM& LogServerLCM::getInstance()
{
    static LogServerLCM instance; /*PRQA S 2328 EOF*/
    return instance;
}

bool LogServerLCM::start()
{
    std::cout << "LogServerLCM::start" << std::endl;
    if (m_thread.joinable() == false) {
        std::cout << "LogServerLCM: new thread udpServer" << std::endl;
        m_thread = std::thread(std::bind(&LogServerLCM::udpServer, this));
        //m_thread = std::thread(std::bind(&LogServerFSI::grabLog, this));
    }
    return true;
}

bool LogServerLCM::stop()
{
    std::cout << "LogServerLCM: stop" << std::endl;
    mKeepRunning = false;
    if (m_thread.joinable()) {
        m_thread.join();
    }
    return true;
}

/*PRQA S 2427 EOF #RB_DEVIATION_PJ-W3_qacpp_2427*/
/*PRQA S 4211 EOF #RB_DEVIATION_PJ-W3_qacpp_4211*/
bool LogServerLCM::udpServer()
{
    std::cout << "udp Server Start" << std::endl;
    int32_t serverSocket = -1;
    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (serverSocket < 0) {
        std::cerr << "Failed to create socket." << std::endl;
        return 1;
    }
    std::cout << "socket is " << serverSocket << std::endl;
    struct sockaddr_in serverAddress
    {
    };
    serverAddress.sin_family = AF_INET;
    /*PRQA S 3080 EOF #RB_DEVIATION_PJ-W3_qacpp_3080*/
    serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);
    serverAddress.sin_port = htons(51004);
    /*PRQA S 3030 EOF #RB_DEVIATION_PJ-W3_qacpp_3030*/
    if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Failed to bind socket." << std::endl;
        return 1;
    }

    constexpr int BUFFERSIZE = 4096;
    /*PRQA S 2410 EOF #RB_DEVIATION_PJ-W3_qacpp_2410*/
    char buffer[BUFFERSIZE];
    struct sockaddr_in clientAddress
    {
    };
    socklen_t clientAddressLength = sizeof(clientAddress);

    timeval timeout;
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;

    FileWriter writer("/log/LCM/LCM.log", 10 * 1024 * 1024, 10, false);
    writer.init();

    int32_t selectResult = 1;
    while (mKeepRunning) {
        fd_set readSet;
        /* PRQA S 5017 EOF #RB_DEVIATION_PJ-W3_certcppcm_5017 */
        FD_ZERO(&readSet);
        /*PRQA S 3003 EOF #RB_DEVIATION_PJ-W3_qacpp_3003*/
        /*PRQA S 3115 EOF #RB_DEVIATION_PJ-W3_qacpp_3115*/
        FD_SET(serverSocket, &readSet);

        selectResult = select(serverSocket + 1, &readSet, nullptr, nullptr, &timeout);
        if (selectResult > 0) {
            std::cout << "ready to recvfrom" << std::endl;
            /*PRQA S 3840 EOF #RB_DEVIATION_PJ-W3_qacpp_3840*/
            memset(buffer, 0, BUFFERSIZE);
            /*PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126*/
            ssize_t receivedBytes = 0;
            receivedBytes = recvfrom(serverSocket, buffer, sizeof(buffer), 0, (struct sockaddr*)&clientAddress, &clientAddressLength);
            if (receivedBytes < 0) {
                std::cerr << "Failed to receive data." << std::endl;
                return 1;
            }

            // process data
            std::cout << "Received data: " << std::endl;
            /*PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000*/
            writer.writeFile(buffer, receivedBytes);
        }
        else if (selectResult == 0) {
            // std::cout << "timeout" << std::endl;
        }
        else {
            std::cout << "error: broken socket" << std::endl;
            return false;
        }
        // std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    close(serverSocket);

    return 0;
}

}  // namespace log
}  // namespace wave3
