/*!
 * \file
 *
 * \brief      Security Timer Client
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2012 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_SECURITY_TIMER_CLIENT__
#define __INCLUDED_DIA_SECURITY_TIMER_CLIENT__

#include <dia_core.h>

namespace dia {

namespace security {

class SecurityTimerClient
{
public:
   //! method called by the timer after a timer tick (resolution 1s)
   virtual bool onSecurityTimerTick( void ) = 0;

//protected:
   //! class destructor
   virtual ~SecurityTimerClient()
   {
   }
};

} // namespace security

} // namespace dia

#endif /* __INCLUDED_DIA_SECURITY_TIMER_CLIENT__ */
