//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file   Mock_IProcessFd.hpp
/// @brief  Definition of class Mock_IProcessFd
//====================================================================================

#ifndef _MOCK_IPROCESSFD_HPP_
#define _MOCK_IPROCESSFD_HPP_

#include "gmock/gmock.h"

#include "fds/IProcessFd.hpp"

namespace exm
{
namespace testing
{

/// @brief class definition Mock_IProcessFd
///
/// Mocking class IProcessFd

class Mock_IProcessFd : public fds::IProcessFd
{
public:
    MOCK_METHOD0(LockServer, StdReturnType());
    MOCK_METHOD0(ReleaseServer, StdReturnType());
    MOCK_METHOD0(getServerGuard, utils::IMutex&());
    MOCK_METHOD4(
            GetProcessFd,
            StdReturnType(AppInstId appId, const char** const fdList, uint32_t maxFd, fds::CloseFileAction& close_file_action));
    MOCK_METHOD3(GetProcessEnv, StdReturnType(AppInstId appId, const char** const fdList, uint32_t maxFd));
    MOCK_METHOD1(SetCloseOnExec, StdReturnType(const FileDesc fd));
};

} // namespace testing
} // namespace exm

#endif
