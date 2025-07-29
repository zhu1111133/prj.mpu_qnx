//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SD_MOCK_PROCCONNECTIONLISTENER_HPP
#define PIPC_SD_MOCK_PROCCONNECTIONLISTENER_HPP

#include "pipc/ReturnCode.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace sd
{
namespace mock
{
template<typename, typename>
class Mock_ProcConnectionListener
{
public:
    template<typename... Args>
    Mock_ProcConnectionListener(Args&&...)
    {
    }

    template<typename... TArgs>
    bool scheduleCommand(TArgs&&...)
    {
        return scheduleCommand_();
    }

    MOCK_METHOD0_T(scheduleCommand_, bool());

    MOCK_METHOD0_T(init, void());

    MOCK_METHOD0_T(stop, void());

    static void Listen(Mock_ProcConnectionListener& obj)
    {
        obj.listen_();
    }

    MOCK_METHOD0_T(listen_, void());
};

} // namespace mock
} // namespace sd
} // namespace pipc

#endif // PIPC_SD_MOCK_PROCCONNECTIONLISTENER_HPP
