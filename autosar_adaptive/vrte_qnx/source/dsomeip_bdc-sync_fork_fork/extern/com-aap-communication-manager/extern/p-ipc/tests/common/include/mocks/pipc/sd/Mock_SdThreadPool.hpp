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

#ifndef PIPC_SD_MOCK_THREADPOOL_HPP
#define PIPC_SD_MOCK_THREADPOOL_HPP

#include <gmock/gmock.h>
#include "Mock_ListenerThread.hpp"

namespace pipc
{
namespace sd
{
namespace mock
{
template<size_t N>
class Mock_SdThreadPool
{
public:
    MOCK_METHOD0(startThreads, void());

    MOCK_METHOD0(stopThreads, void());

    MOCK_METHOD1(assignThreadToExecute, bool(Mock_ListenerThread::Command));

    MOCK_METHOD1(setPoolSize, void(size_t));

};
} // namespace mock
} // namespace sd
} // namespace pipc

#endif // PIPC_SD_MOCK_THREADPOOL_HPP
