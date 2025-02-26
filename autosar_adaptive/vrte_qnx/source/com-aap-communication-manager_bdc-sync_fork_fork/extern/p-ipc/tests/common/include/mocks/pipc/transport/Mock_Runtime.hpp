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

#ifndef PIPC_TRANSPORT_TESTING_MOCK_RUNTIME_HPP
#define PIPC_TRANSPORT_TESTING_MOCK_RUNTIME_HPP

#include "Mock_MsgDispatcher.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace transport
{
namespace mock
{
class Mock_Runtime
{
public:
    static Mock_MsgDispatcher& GetDispatcher()
    {
        static Mock_MsgDispatcher instance;
        return instance;
    }
};

} // namespace mock
} // namespace transport
} // namespace pipc

#endif // PIPC_TRANSPORT_TESTING_MOCK_RUNTIME_HPP
