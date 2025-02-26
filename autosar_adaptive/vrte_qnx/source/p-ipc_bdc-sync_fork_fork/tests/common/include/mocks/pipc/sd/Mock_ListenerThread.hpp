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

#ifndef PIPC_SD_MOCK_LISTENERTHREAD_HPP
#define PIPC_SD_MOCK_LISTENERTHREAD_HPP

#include <gmock/gmock.h>
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Placeholder.hpp"

namespace pipc
{
namespace sd
{
namespace mock
{
class Mock_ListenerThread
{
public:
    using Command = utils::Command<void(utils::Placeholder&)>;

    enum class State : uint8_t
    {
        /** @brief Available. */
        kIdle = 0,
        /** @brief Running and listening */
        kBusy,
        /** @brief Pending stop to be executed. */
        kStop
    };

    MOCK_METHOD0(start, void());

    MOCK_METHOD1(start, void(bool));

    MOCK_METHOD0(stop, void());

    MOCK_METHOD1(startListening, bool(Command));

    static void* listen(void* ptr)
    {
        Mock_ListenerThread* obj = reinterpret_cast<Mock_ListenerThread*>(ptr);
        obj->listen_();
        return ptr;
    }

    MOCK_METHOD0(listen_, void());

    MOCK_METHOD0(isStarted, bool());
};
} // namespace mock
} // namespace sd
} // namespace pipc

#endif // PIPC_SD_MOCK_LISTENERTHREAD_HPP
