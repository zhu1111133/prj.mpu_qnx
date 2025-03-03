//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2021-2023, Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef ARA_CORE_INITIALIZATION__INCLUDED_H
#define ARA_CORE_INITIALIZATION__INCLUDED_H

#include <ara/core/result.h>

// Mock for ara/core/initialization.h
#include <gmock/gmock.h>

#include <memory>
// We need a mock class so that gmock can add state
class AraCoreInitializationMock
{
public:
    MOCK_METHOD0(Initialize, ara::core::Result<void>());
    MOCK_METHOD0(Deinitialize, ara::core::Result<void>());
};

extern std::weak_ptr<AraCoreInitializationMock> araCoreInitializationMock_ptr;

namespace ara
{
namespace core
{

/// @uptrace{SWS_CORE_10001}
inline Result<void> Initialize()
{
    return araCoreInitializationMock_ptr.lock()->Initialize();
}

/// @uptrace{SWS_CORE_10002}
inline Result<void> Deinitialize()
{
    return araCoreInitializationMock_ptr.lock()->Deinitialize();
}

}  // namespace core

namespace log
{

inline void Sync()
{
}

}  // namespace log

}  // namespace ara

#endif  // ARA_CORE_INITIALIZATION__INCLUDED_H
