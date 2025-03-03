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
/// @file      Process.hpp
/// @brief     Declaration/Definition of Process
/// @author    David Sperber
//====================================================================================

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
