//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   Mock_IProcessFd.hpp
/// @brief  Definition of class Mock_IProcessFd
//=============================================================================

#ifndef _MOCK_IPROCESSFD_HPP_
#define _MOCK_IPROCESSFD_HPP_

#include "gmock/gmock.h"

#include "fds/IProcessFd.hpp"

namespace exm {
namespace testing {

/// @brief class definition Mock_IProcessFd
///
/// Mocking class IProcessFd

class Mock_IProcessFd : public fds::IProcessFd {
public:
    MOCK_METHOD0(LockServer,     StdReturnType());
    MOCK_METHOD0(ReleaseServer,  StdReturnType());
    MOCK_METHOD0(getServerGuard, utils::IMutex&());
    MOCK_METHOD4(GetProcessFd,   StdReturnType(AppInstId appId, char** const fdList, uint32_t maxFd, fds::CloseFileAction& close_file_action));
    MOCK_METHOD1(SetCloseOnExec, StdReturnType (const FileDesc fd));
};


}} // namespaces

#endif
