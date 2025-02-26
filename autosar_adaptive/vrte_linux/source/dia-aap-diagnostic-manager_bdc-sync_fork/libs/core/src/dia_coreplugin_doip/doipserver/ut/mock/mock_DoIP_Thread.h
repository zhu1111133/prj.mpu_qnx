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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef MOCK_DOIP_THREAD_H
#define MOCK_DOIP_THREAD_H

#include "gmock/gmock.h"
#include "mock_types.h"


#include "DoIP_IThread.h"

namespace dia {

namespace doip {

class Mock_DoIP_Thread
   : public DoIP_IThread
{
public:
   Mock_DoIP_Thread()
      : DoIP_IThread()
   {
   }

   ~Mock_DoIP_Thread() override
   {
   }

   MOCK_METHOD2( start, bool (void* (threadFn) ( void* ), void* param) );
   MOCK_METHOD0( join, void() );
   MOCK_METHOD1( setPriority, void (int priority) );
   MOCK_METHOD1( setStackSize, void (size_t stackSize) );
   MOCK_METHOD1( setScheduler, void (int scheduler) );
   MOCK_METHOD1( setName, void (std::string const& f_name ) );
   MOCK_METHOD0( setDetached, void() );

   MOCK_CONST_METHOD0( getThreadID, int64_t() );
   MOCK_CONST_METHOD0( getName, std::string const& ( ) );
};

} // namespace doip

} // namespace dia

#endif
