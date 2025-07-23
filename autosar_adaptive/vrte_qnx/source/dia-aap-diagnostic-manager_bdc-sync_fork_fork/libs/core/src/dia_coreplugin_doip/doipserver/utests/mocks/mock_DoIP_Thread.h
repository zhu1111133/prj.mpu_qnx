/*!
 * \file
 *
 * \brief      mock for DoIP_Thread
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef MOCK_DOIP_THREAD_H
#define MOCK_DOIP_THREAD_H

#include "gmock/gmock.h"

#include "DoIP_IThread.h"

namespace dia {

namespace doip {

/**
 * @brief Mock class for DoIP_Thread.
 *
 * This class is a mock implementation of the DoIP_Thread class.
 * It provides methods for mocking the behavior of the DoIP_Thread class.
 */
class Mock_DoIP_Thread
   : public DoIP_IThread
{
public:
   Mock_DoIP_Thread()
      : DoIP_IThread()
   {
   }

   MOCK_METHOD( bool, start, ( void* (threadFn) ( void* ), void* param ) );
   MOCK_METHOD( void, join, ( ) );
   MOCK_METHOD( void, setPriority, ( int priority ) );
   MOCK_METHOD( void, setStackSize, ( size_t stackSize ) );
   MOCK_METHOD( void, setScheduler, ( int scheduler ) );
   MOCK_METHOD( void, setName, ( std::string const& f_name ) );
   MOCK_METHOD( void, setDetached, ( ) );
   MOCK_METHOD( int64_t, getThreadID, ( ), ( const ) );
   MOCK_METHOD( std::string const&, getName, ( ), ( const ) );
};

} // namespace doip

} // namespace dia

#endif
