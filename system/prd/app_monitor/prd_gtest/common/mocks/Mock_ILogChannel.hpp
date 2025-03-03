#ifndef _IMOCKILOGCHANNEL_HPP_INCLUDED
#define _IMOCKILOGCHANNEL_HPP_INCLUDED

#include "gmock/gmock.h"
#include "logchannel.hpp"
using namespace generic::log;

namespace prd
{
namespace testing
{
class Mock_ILogChannel : public LogChannel
{
public:
    Mock_ILogChannel(const std::string &dir):
        LogChannel(dir){}
    MOCK_METHOD1(write, void(const std::shared_ptr<LogContext> &ctx));
};
}
}

#endif