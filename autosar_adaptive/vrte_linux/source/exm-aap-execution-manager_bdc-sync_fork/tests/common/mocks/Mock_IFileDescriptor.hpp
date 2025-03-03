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
/// @file   IFileDescriptor.hpp
/// @brief  Definition of class IFileDescriptor
//=============================================================================

#ifndef _MOCK_IFILEDESCRIPTOR_HPP_
#define _MOCK_IFILEDESCRIPTOR_HPP_

#include "gmock/gmock.h"

#include "fds/IFileDescriptor.hpp"

namespace exm {
namespace testing {

/// @brief class definition Mock_IFileDescriptor
///
/// Mocking class IFileDescriptor

class Mock_IFileDescriptor : public fds::IFileDescriptor {
public:
    MOCK_METHOD4(GetNewPipe, StdReturnType(utils::Pipe& pipe, AppInstId appIndex, PipeInheritance inheritance, const char* envVarName));
    MOCK_METHOD1(GetNewPipe, StdReturnType(utils::Pipe& pipe));
};


}} // namespaces

#endif
