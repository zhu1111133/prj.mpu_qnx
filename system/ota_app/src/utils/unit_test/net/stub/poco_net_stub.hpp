#pragma once

#include <string>
#include <stdexcept>

namespace Poco {

class Exception : public std::runtime_error {
public:
    explicit Exception(const std::string& msg) : std::runtime_error(msg) {}
    std::string displayText() const { return what(); }
};

namespace Net {

class SocketAddress {
public:
    SocketAddress() = default;
    SocketAddress(const char*, unsigned short) {}
    SocketAddress(const std::string&, unsigned short) {}
};

class Socket {
public:
    Socket() = default;
    virtual ~Socket() = default;
};

class StreamSocket : public Socket {
public:
    StreamSocket() = default;
    explicit StreamSocket(const SocketAddress&) {}
    int sendBytes(const void*, int length) { return length; }
    int receiveBytes(void*, int length) { return length; }
    void shutdown() {}
};

class ServerSocket : public Socket {
public:
    ServerSocket() = default;
    explicit ServerSocket(unsigned short) {}
};

class DatagramSocket : public Socket {
public:
    DatagramSocket() = default;
};

class SocketStream {};
class HTTPClientSession {};
class HTMLForm {};
class PartHandler {};
class MessageHeader {};

}  // namespace Net

class Timestamp {};
class DateTimeFormatter {};

}  // namespace Poco
