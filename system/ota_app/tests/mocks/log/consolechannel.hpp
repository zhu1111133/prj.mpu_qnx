#pragma once
namespace bosch { namespace bsw { namespace swupdate { namespace log {
class ConsoleChannel {
public:
    using Ptr = ConsoleChannel*;
    ConsoleChannel() {}
    void write(int, const char*) {}
};
}}}}