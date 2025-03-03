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
/// @file   IFileDescriptor.hpp
/// @brief  Definition of class IFileDescriptor
//====================================================================================

#ifndef _MOCK_IFILEDESCRIPTOR_HPP_
#define _MOCK_IFILEDESCRIPTOR_HPP_

#include "gmock/gmock.h"

#include "fds/IFileDescriptor.hpp"

namespace exm
{
namespace testing
{

/// @brief class definition Mock_IFileDescriptor
///
/// Mocking class IFileDescriptor

class Mock_IFileDescriptor : public fds::IFileDescriptor
{
public:
    MOCK_METHOD4(GetNewPipe, StdReturnType(utils::Pipe& pipe, AppInstId appIndex, PipeInheritance inheritance, const char* envVarName));
    MOCK_METHOD1(GetNewPipe, StdReturnType(utils::Pipe& pipe));
    MOCK_METHOD2(SetProcessEnv, StdReturnType(AppInstId const appIndex, const char* const envVarName));
};

} // namespace testing
} // namespace exm

#endif
