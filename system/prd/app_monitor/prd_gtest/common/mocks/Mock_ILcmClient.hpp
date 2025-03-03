#ifndef _IMOCKILCMCLIENT_HPP_INCLUDED
#define _IMOCKILCMCLIENT_HPP_INCLUDED

#include "gmock/gmock.h"
#include "ILcmStateReceiver.hpp"

namespace prd
{
namespace testing
{
class Mock_ILcmClient : public lcm::ILcmStateReceiver{
public:
    MOCK_METHOD0(shutdown_prepare,void());
    MOCK_METHOD0(shutdown,void());
    MOCK_METHOD0(suspending,void());
    MOCK_METHOD0(resuming,void());
};
}
}

#endif