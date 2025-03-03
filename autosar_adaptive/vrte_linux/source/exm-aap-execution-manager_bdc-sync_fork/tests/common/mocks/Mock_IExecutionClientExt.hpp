//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Avnish kasbi
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */
#ifndef MOCK_IEXECUTIONCLIENT_EXT_HPP_INCLUDED
#define MOCK_IEXECUTIONCLIENT_EXT_HPP_INCLUDED

#include "bosch/vrte/exm/IExecutionClientExt.hpp"

#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace exm
{
class Mock_IExecutionClientExt : public bosch::vrte::exm::IExecutionClientExt
{

public:

    MOCK_CONST_METHOD0(GetExecutableVersion, const char*(void));
    MOCK_CONST_METHOD0(GetlogTraceDefaultLogLevel, const char*(void));
    MOCK_CONST_METHOD0(GetLogTraceFilePath, const char*(void));
    MOCK_CONST_METHOD0(GetLogTraceFileSize, const char*(void));
    MOCK_CONST_METHOD0(GetLogTraceLogMode, const char*(void));
    MOCK_CONST_METHOD0(GetLogTraceProcessDesc, const char*(void));
    MOCK_CONST_METHOD0(GetlogTraceProcessId, const char*(void));
    MOCK_CONST_METHOD0(GetProcessIdentifier, const char*(void));
};

}// namespace exm
}// namespace vrte
}// namespace bosch
#endif