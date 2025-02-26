/*!
 * \file
 *
 * \brief      mock interface of dia_IMockSecurityListener
 *
 * \details    The interface-class covers methods for sending requests and data to SAFeature.
 *             The reception and processing is replied with a tDiaResult value.
 *             For details about the available methods see the list below.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_MOCK_INTERFACE_SECURITY_LISTENER__
#define __INCLUDED_DIA_MOCK_INTERFACE_SECURITY_LISTENER__

#include "gmock/gmock.h"   // Brings in Google Mock.
#include <dia_ISecurityLevelListener.h>

namespace dia {

namespace security {

class IMockSecurityListener
   : public ISecurityLevelListener
{
public:
   IMockSecurityListener( void )
   {
   }

   virtual ~IMockSecurityListener()
   {
   }

   //! overloaded method from dia_IServiceListener
   MOCK_METHOD3( vOnSecurityLevelChange, void ( const SecurityLevel&, SecurityLevelStatus, SecurityLevelStatus) );
};

} // namespace security

} // namespace dia

#endif /* __INCLUDED_DIA_MOCK_INTERFACE_SECURITY_LISTENER__ */
