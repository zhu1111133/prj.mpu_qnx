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
/// @file         Thread.cpp
/// @brief        Thread API provides a simplified interface to create threads.
/// @author       crg2fe

#include "bosch/vrte/exm/Thread.hpp"

namespace bosch
{
namespace vrte
{
namespace exm
{

extern "C"
{
    /// @brief Wrapper with correct function signature required for pthread_create
    // coverity[autosar_cpp14_a8_4_10_violation] This function is used in an OS-provided function.
    void* PThreadStartRoutine(void* dptr)
    {
        ThreadCallable* callable = static_cast<ThreadCallable*>(dptr);
        (*callable)();
        return nullptr;
    }
}

} // namespace exm
} // namespace vrte
} // namespace bosch