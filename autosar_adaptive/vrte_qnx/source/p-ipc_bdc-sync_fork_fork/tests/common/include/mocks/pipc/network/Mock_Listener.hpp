//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_NETWORK_MOCK_LISTENER_HPP
#define PIPC_NETWORK_MOCK_LISTENER_HPP

#include "pipc/ReturnCode.hpp"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Placeholder.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace network
{
namespace mock
{
template<typename, typename>
class Mock_Listener
{
public:
    using Command = utils::Command<void(utils::Placeholder&)>;

    template<typename... Args>
    Mock_Listener(Args&&...)
    {
    }

    template<typename... TArgs>
    bool scheduleCommand(TArgs&&...)
    {
        return scheduleCommand_();
    }

    MOCK_METHOD0_T(scheduleCommand_, bool());

    MOCK_METHOD0_T(poll, ReturnCode());

    MOCK_METHOD0_T(start, void());

    MOCK_METHOD0_T(stop, void());
};

} // namespace mock
} // namespace network
} // namespace pipc

#endif // PIPC_NETWORK_MOCK_LISTENER_HPP
