/*!
 * \file
 *
 * \brief      Thread Info Class to track information like name and id of a thread.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_ThreadInfo.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

int ThreadInfo::s_serial { 0 };

// ------------------------------------------------------------------------------------------------

ThreadInfo::ThreadInfo( std::string const f_threadName )
   : Object(),
     ObjectWithUID( std::move( f_threadName ) ),
     m_systemThreadId( pthread_self() ),
     m_threadId( ++s_serial )
{
}

// ------------------------------------------------------------------------------------------------

ThreadInfo::ThreadInfo( std::string const f_threadName, std::string const f_threadShortName )
   : Object(),
     ObjectWithUID( std::move( f_threadName ) ),
     m_shortName( std::move( f_threadShortName ) ),
     m_systemThreadId( pthread_self() ),
     m_threadId( ++s_serial )
{
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
