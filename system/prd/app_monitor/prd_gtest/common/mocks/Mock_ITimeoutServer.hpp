#ifndef _MOCK_ITIMEOUTSERVER_HPP_INCLUDED
#define _MOCK_ITIMEOUTSERVER_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/ITimeoutServer.hpp"

namespace prd
{
namespace testing
{
class Mock_ITimeoutServer : public utils::ITimeoutServer
{
public:
    MOCK_METHOD(bool, get_new, (utils::ITimeout **timeOut), (override));
    MOCK_METHOD(bool, start, (), (override));    
    MOCK_METHOD(bool, join, (), (override));    
    MOCK_METHOD(bool, cancel, (), (override));    
};

}
}

#endif
