//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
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