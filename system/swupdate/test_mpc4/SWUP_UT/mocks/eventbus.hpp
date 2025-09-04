// EventBus.h
#pragma once
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <string>
#include <thread>
#include <functional>
#include <iostream>
#include <cerrno>
#include <cstring>
#include <filesystem>  // C++17

class EventBus {
public:
    using EventHandler = std::function<void(const std::string&)>;

    EventBus(const std::string& socket_path) : socket_path_(socket_path) {}

    ~EventBus() {
        Stop();
    }

    void StartListening(EventHandler handler) {
        handler_ = std::move(handler);

        // 创建目录
        std::string dir = socket_path_.substr(0, socket_path_.find_last_of("/"));
        if (!dir.empty()) {
            std::filesystem::create_directories(dir);
        }

        server_thread_ = std::thread([this] {
            int sock = socket(AF_UNIX, SOCK_STREAM, 0);
            if (sock == -1) {
                std::cerr << "[EventBus] socket() failed: " << strerror(errno) << std::endl;
                return;
            }

            // 删除旧 socket 文件
            unlink(socket_path_.c_str());

            struct sockaddr_un addr;
            memset(&addr, 0, sizeof(addr));
            addr.sun_family = AF_UNIX;
            if (socket_path_.size() >= sizeof(addr.sun_path)) {
                std::cerr << "[EventBus] Socket path too long: " << socket_path_ << std::endl;
                close(sock);
                return;
            }
            strcpy(addr.sun_path, socket_path_.c_str());

            if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
                std::cerr << "[EventBus] bind() failed: " << strerror(errno) << std::endl;
                close(sock);
                return;
            }

            if (listen(sock, 5) == -1) {
                std::cerr << "[EventBus] listen() failed: " << strerror(errno) << std::endl;
                close(sock);
                return;
            }

            std::cout << "[EventBus] Listening on " << socket_path_ << std::endl;

            while (!stopped_) {
                fd_set readfds;
                FD_ZERO(&readfds);
                FD_SET(sock, &readfds);

                struct timeval tv;
                tv.tv_sec = 1;  // 1秒超时
                tv.tv_usec = 0;

                int activity = select(sock + 1, &readfds, nullptr, nullptr, &tv);
                if (activity < 0 && errno != EINTR) {
                    break;
                }
                if (FD_ISSET(sock, &readfds)) {
                    int client = accept(sock, nullptr, nullptr);
                    if (client < 0) continue;

                    char buffer[256];
                    int n = read(client, buffer, sizeof(buffer) - 1);
                    if (n > 0) {
                        buffer[n] = '\0';
                        std::string event(buffer);
                        handler_(event);  // 调用回调
                    }
                    close(client);
                }
            }

            close(sock);
            unlink(socket_path_.c_str());  // 清理
        });
    }

    bool SendEvent(const std::string& target_socket, const std::string& event) {
        int sock = socket(AF_UNIX, SOCK_STREAM, 0);
        if (sock == -1) return false;

        struct sockaddr_un addr;
        memset(&addr, 0, sizeof(addr));
        addr.sun_family = AF_UNIX;
        if (target_socket.size() >= sizeof(addr.sun_path)) {
            close(sock);
            return false;
        }
        strcpy(addr.sun_path, target_socket.c_str());

        if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) == 0) {
            write(sock, event.c_str(), event.size());
            close(sock);
            return true;
        } else {
            // std::cerr << "[EventBus] Failed to connect to " << target_socket << std::endl;
            close(sock);
            return false;
        }
    }

    void Stop() {
        stopped_ = true;
        if (server_thread_.joinable()) {
            server_thread_.join();
        }
    }

private:
    std::string socket_path_;
    std::thread server_thread_;
    EventHandler handler_;
    std::atomic<bool> stopped_{false};
};