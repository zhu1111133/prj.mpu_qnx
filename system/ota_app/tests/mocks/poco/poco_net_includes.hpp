#pragma once
// Minimal mock of Poco Net/Util classes used by code including original poco_net_includes.hpp.
// Only stubs needed for unit test compilation (no real networking).

#include <string>
#include <cstdint>
#include <memory>
#include <sstream>

namespace Poco {

class Timestamp {
public:
    Timestamp() = default;
};

class DateTimeFormatter {
public:
    template<typename DT>
    static std::string format(const DT&, const std::string& fmt) { return fmt; }
};

class StreamCopier {
public:
    template<typename IS, typename OS>
    static std::size_t copyStream(IS&, OS&) { return 0; }
};

namespace Net {

class SocketAddress {
public:
    SocketAddress(const std::string& = "127.0.0.1", uint16_t = 0) {}
};

class ServerSocket {
public:
    explicit ServerSocket(const SocketAddress& = SocketAddress()) {}
    int native() const { return 0; }
};

class StreamSocket {
public:
    StreamSocket() = default;
    explicit StreamSocket(const SocketAddress&) {}
    bool available() const { return true; }
};

class DatagramSocket {
public:
    DatagramSocket() = default;
    explicit DatagramSocket(const SocketAddress&) {}
    int sendTo(const void*, int, const SocketAddress&) { return 0; }
    int receiveFrom(void*, int, SocketAddress&) { return 0; }
};

class SocketStream : public std::stringstream {
public:
    explicit SocketStream(const StreamSocket&) {}
};

class MessageHeader {
public:
    void set(const std::string&, const std::string&) {}
    std::string get(const std::string&, const std::string& def = "") const { return def; }
};

class HTTPServerRequest {
public:
    std::istream& stream() { return in_; }
private:
    std::istringstream in_{""};
};

class HTTPServerResponse {
public:
    enum HTTPStatus { HTTP_OK = 200, HTTP_NOT_FOUND = 404 };
    HTTPStatus status() const { return HTTP_OK; }
};

class HTTPRequestHandler {
public:
    virtual ~HTTPRequestHandler() = default;
    virtual void handleRequest(HTTPServerRequest&, HTTPServerResponse&) {}
};

class HTTPRequestHandlerFactory {
public:
    virtual ~HTTPRequestHandlerFactory() = default;
    virtual HTTPRequestHandler* createRequestHandler(const HTTPServerRequest&) {
        return new HTTPRequestHandler();
    }
};

class PartHandler {
public:
    virtual ~PartHandler() = default;
    virtual void handlePart(const MessageHeader&, std::istream&) {}
};

class HTMLForm {
public:
    HTMLForm() = default;
    template<typename F>
    HTMLForm(F&, HTTPServerRequest&, PartHandler&) {}
    std::string get(const std::string& key, const std::string& def = "") const { return def; }
};

class HTTPServerParams {
public:
    static std::shared_ptr<HTTPServerParams> create() {
        return std::make_shared<HTTPServerParams>();
    }
    void setMaxQueued(int) {}
    void setMaxThreads(int) {}
};

class HTTPServer {
public:
    HTTPServer(HTTPRequestHandlerFactory*, ServerSocket&, std::shared_ptr<HTTPServerParams>) {}
    void start() {}
    void stop() {}
};

class HTTPClientSession {
public:
    HTTPClientSession(const std::string& host = "127.0.0.1", uint16_t port = 0)
        : host_(host), port_(port) {}
    std::ostream& sendRequest(MessageHeader&) { return req_; }
    std::istream& receiveResponse(MessageHeader&) { return resp_; }
private:
    std::string host_;
    uint16_t port_;
    std::ostringstream req_;
    std::istringstream resp_{""};
};

class HTTPResponse {
public:
    enum HTTPStatus {
        HTTP_OK = 200,
        HTTP_NOT_FOUND = 404
    };
};

} // namespace Net

namespace JSON {
class Object {
public:
    void stringify(std::ostringstream& out) const { out << "{}"; }
};
} // JSON
} // namespace Poco