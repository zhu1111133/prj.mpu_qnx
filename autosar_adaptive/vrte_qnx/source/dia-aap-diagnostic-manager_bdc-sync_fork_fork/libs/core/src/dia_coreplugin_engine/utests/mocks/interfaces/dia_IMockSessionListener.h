/*!
 * \file
 *
 * \brief   mock listener of dia_IMockSessionListener
 *
 * \details The interface-class covers methods for sending requests and data to SAFeature.
 *          The reception and processing is replied with a tDiaResult value.
 *          For details about the available methods see the list below.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_MOCK_INTERFACE_SESSION_LISTENER__
#define __INCLUDED_DIA_MOCK_INTERFACE_SESSION_LISTENER__

#include "gmock/gmock.h"   // Brings in Google Mock.
#include <dia_ISessionListener.h>

namespace dia {

namespace engine {

class dia_IMockSessionListener
   : public ISessionListener
{
public:
   dia_IMockSessionListener( void )
   {
   }

   virtual ~dia_IMockSessionListener()
   {
   }

   //! method called when the session is changed
   MOCK_METHOD2( vOnSessionChanged, void ( const uint8_t, const uint8_t) );
   //! method called when a session's internal state has changed
   //MOCK_METHOD2(vOnSessionEvent, void ( uint8_t, OSAL_tEventMask));
};

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_MOCK_INTERFACE_SESSION_LISTENER__ */
