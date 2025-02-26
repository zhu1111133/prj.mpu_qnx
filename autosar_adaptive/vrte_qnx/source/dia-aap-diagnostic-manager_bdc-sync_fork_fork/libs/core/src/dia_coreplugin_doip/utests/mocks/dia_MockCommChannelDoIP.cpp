/**
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MockCommChannelDoIP.h"

namespace dia {

namespace doip {

DIA_IMPL_SINGLETON( MockCommChannelDoIP )

bool MockCommChannelDoIP::m_preventSingletonCreation = false;
bool MockCommChannelDoIP::m_useMockSingleton                  = true;
bool MockCommChannelDoIP::m_setCommChannelDoIPInstanceNullptr = false;

//-----------------------------------------------------------------------------

CommChannelDoIP* UTgetInstanceOfCommChannelDoIP()
{
   if( MockCommChannelDoIP::m_useMockSingleton )
   {
      if( MockCommChannelDoIP::m_setCommChannelDoIPInstanceNullptr )
      {
         return nullptr;
      }

      return ( MockCommChannelDoIP::m_preventSingletonCreation ) ? nullptr : MockCommChannelDoIP::getInstance();
   }

   return CommChannelDoIP::getInstance();
}

void UTreleaseInstanceOfCommChannelDoIP()
{
   if( MockCommChannelDoIP::m_useMockSingleton )
   {
      if( MockCommChannelDoIP::m_setCommChannelDoIPInstanceNullptr == false )
      {
         MockCommChannelDoIP::deleteInstance();
      }
   }
   else
   {
      CommChannelDoIP::deleteInstance();
   }
}

} // namespace doip

} // namespace dia
