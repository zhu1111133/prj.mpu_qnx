#include "sec_log.h"

#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 51111
#define BUFFER_SIZE 1024
#define SERVER_IP "10.43.0.28"

#define LOG_TAG "[SecService]"

int main() {
    uint8_t buffer[BUFFER_SIZE];
    uint8_t send_buffer[2];
    int client_socket;
    int bytes_received = -1;
    sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        LOG_ERROR("Failed to create socket");
        return 1;
    }

    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0) {
        LOG_ERROR("Binding failed");
        close(server_socket);
        return 1;
    }

    if (listen(server_socket, 5) < 0) {
        LOG_ERROR("Listening failed");
        close(server_socket);
        return 1;
    }

    LOG_INFO("Server listening on %s:%d", SERVER_IP, PORT);

    while (true) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr,
                               &client_len);
        if (client_socket < 0) {
            LOG_ERROR("Failed to accept client connection");
            continue;
        }
        LOG_INFO("Client connected");
        while (true) {
            memset(buffer, 0, BUFFER_SIZE);
            bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
            if (bytes_received == 0) {
                LOG_INFO("Client disconnected");
                break;
            } else if (bytes_received < 0) {
                LOG_ERROR("Receive Error");
                break;
            }

            send_buffer[0] = 17;
            send_buffer[1] = 1;
            if (buffer[0] == 16) {
                if (buffer[1] == 0) {
                    LOG_INFO("Close Firewall");
                    system("/sbin/pfctl -d");
                    send_buffer[1] = 0;
                } else if (buffer[1] == 1) {
                    LOG_INFO("Enable Firewall");
                    system("/sbin/pfctl -ef /etc/pf_bosch.conf");
                    send_buffer[1] = 0;
                }
            }
            send(client_socket, send_buffer, sizeof(send_buffer), 0);
            LOG_INFO("Send Resoponse Data to MCU");
        }
        close(client_socket);
        LOG_INFO("Client connection closed");
    }

    close(server_socket);
    return 0;
}
