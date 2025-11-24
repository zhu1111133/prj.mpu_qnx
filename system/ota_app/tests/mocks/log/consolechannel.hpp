#pragma once
#include "mock_core_base.hpp"
#include <memory>
namespace bosch { namespace bsw { namespace swupdate { namespace log {
class ConsoleChannel {
public:
    using Ptr = std::shared_ptr<ConsoleChannel>;
    ConsoleChannel(const String&, LogLevel) {}
};
}}}}