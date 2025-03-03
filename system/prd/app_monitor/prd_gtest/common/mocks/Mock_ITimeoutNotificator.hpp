#ifndef MOCK_ITIMEOUTNOTIFICATOR_HPP_INCLUDED
#define MOCK_ITIMEOUTNOTIFICATOR_HPP_INCLUDED

#include "gmock/gmock.h"
#include <stdint.h>
#include "utils/ITimeoutNotificator.hpp"

namespace prd
{
namespace testing
{

/*! \brief
 */
class Mock_ITimeoutNotificator : public utils::ITimeoutNotificator
{
public:
    MOCK_METHOD1(timeout_notification, void(void* user_data));
};
}
}

#endif
