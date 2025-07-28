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

#ifndef PIPC_SD_MOCK_RUNTIME_HPP
#define PIPC_SD_MOCK_RUNTIME_HPP

#include "mocks/pipc/rte/Mock_IRuntime.hpp"
// TODO: Can we find a way to not include this? Template?
#include "pipc/network/Socket.hpp"

namespace pipc
{
namespace sd
{
namespace mock
{
class Mock_Runtime : public rte::mock::Mock_IRuntime
{
public:
    static Mock_Runtime& GetInstance(const char* = nullptr)
    {
        static Mock_Runtime instance;
        return instance;
    }

    MOCK_METHOD0(getProcessId, const char*());

    MOCK_METHOD0(getSdSocket, network::Socket&());

    MOCK_METHOD0(threadSync, void());

    MOCK_METHOD1(sdSync, void(bool));

    MOCK_METHOD1(setConnectionThreadPoolSize, void(const uint8_t));
};
} // namespace mock
} // namespace sd
} // namespace pipc

#endif
