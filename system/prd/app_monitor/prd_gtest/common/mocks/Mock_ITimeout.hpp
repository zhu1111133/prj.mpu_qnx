#ifndef _MOCK_ITIMEOUT_HPP_INCLUDED
#define _MOCK_ITIMEOUT_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/ITimeout.hpp"

namespace prd
{
namespace testing
{

class Mock_ITimeout : public utils::ITimeout
{
    public:
        MOCK_METHOD3(start, bool(uint64_t timeoutMs, utils::ITimeoutNotificator &notificator, void* user_data));
        MOCK_METHOD0(cancel, bool());
};

}
}

#endif
