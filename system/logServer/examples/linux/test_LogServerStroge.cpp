/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_LogServerStroge.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       xqu7sgh
/// @version
/// @remarks
#include <iostream>
#include <fstream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <file_path>" << std::endl;
        return 1;
    }

    std::cout << "UDP Client Start" << std::endl;

    // 创建套接字
    int clientSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (clientSocket < 0) {
        std::cerr << "Failed to create socket." << std::endl;
        return 1;
    }

    struct sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);  // 不指定服务器 IP 地址，由系统选择
    serverAddress.sin_port = htons(51004);  // 指定服务器端口号

    // 读取文件内容
    std::ifstream file(argv[1], std::ios::binary);
    if (!file) {
        std::cerr << "Failed to open file." << std::endl;
        close(clientSocket);
        return 1;
    }

    // 发送文件内容
    char buffer[1024];
    while (!file.eof()) {
        file.read(buffer, sizeof(buffer));
        ssize_t bytesSent = sendto(clientSocket, buffer, file.gcount(), 0, (struct sockaddr*)&serverAddress, sizeof(serverAddress));
        if (bytesSent < 0) {
            std::cerr << "Error sending data." << std::endl;
            file.close();
            close(clientSocket);
            return 1;
        }
    }

    // 关闭套接字和文件
    file.close();
    close(clientSocket);

    std::cout << "File sent successfully." << std::endl;

    return 0;
}
