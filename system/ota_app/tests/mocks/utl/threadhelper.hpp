#pragma once
#include <string>
namespace bosch { namespace bsw { namespace swupdate { namespace utl {

struct ThreadHelper {
    static void setThreadName(const char*) {}
    static void setThreadName(const std::string&) {} // ~~ std::string
};
}}}}