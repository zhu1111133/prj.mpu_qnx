/*!
 * \file
 *
 * \brief      mock for DoIP_Event
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef MOCK_DOIP_EVENT_H
#define MOCK_DOIP_EVENT_H

#include "gmock/gmock.h"
#include "DoIP_Lock.h"


namespace dia {

namespace doip {

class MockEventThread
   : public DoIP_EventThread
{
public:
   MockEventThread( DoIP_Lock& lock, char const* name, uint32_t stackSize )
      : DoIP_EventThread( lock, name, stackSize )
   {
   }

   MOCK_METHOD0( start, bool() );
   MOCK_METHOD0( stop, void() );
   MOCK_METHOD1( post, void (DoIP_EventBase &) );
};

} // namespace doip

} // namespace dia

#endif //MOCK_DOIP_EVENT_H
