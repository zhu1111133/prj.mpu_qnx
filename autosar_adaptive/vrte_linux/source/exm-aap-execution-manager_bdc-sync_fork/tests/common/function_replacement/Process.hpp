//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Process.hpp
/// @brief     Declaration/Definition of Process
/// @author    David Sperber
//=============================================================================

#ifndef PROCESS_HPP_INCLUDED
#define PROCESS_HPP_INCLUDED

namespace exm
{
namespace testing
{

void FailGetcwdIn(int callCount);
void FailPosixSpawnattrGetxflagsIn(int callCount);
void FailPosixSpawnattrSetxflagsIn(int callCount);
void FailPosixSpawnattrSetrunmaskIn(int callCount);
void FailPosixSpawnattrSetcredIn(int callCount);
void FailPosixSpawnattrSettypeidIn(int callCount);
void FailPosixSpawnattrInitIn(int callCount);
void FailPosixSpawnattrSetschedparamIn(int callCount);
void FailPosixSpawnattrSetschedpolicyIn(int callCount);
void FailPosixSpawnattrSetpgroupIn(int callCount);
void FailPosixSpawnattrGetflagsIn(int callCount);
void FailPosixSpawnattrSetflagsIn(int callCount);
void FailPosixSpawnFileActionsDestroyIn(int callCount);
void FailPosixSpawnFileActionsInitIn(int callCount);
void FailPosixSpawnFileActionsAddCloseIn(int callCount);
void FailPosixSpawnIn(int callCount);
void FailChdirIn(int callCount);

} // namespace testing
} // namespace exm



#endif // PIPE_HPP_INCLUDED
