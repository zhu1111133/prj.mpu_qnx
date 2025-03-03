/*!
 * \file
 *
 * \brief      Session Interface to Get Default Session
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2024 Robert Bosch GmbH. All rights reserved.
 */

// project headers
#include <dia_GetterDefaultSession.h>
#include "dia_defsUds.h"
#include <dia_PropertyManager.h>


namespace dia {

namespace engine {

uint8_t GetterDefaultSession::getDefaultSessionId()
{
   uint8_t          defaultSession { 0U };
   tDiaResult const retCode { props::getProperty( props::DIA_PROP_DEFAULT_SESSION, defaultSession ) };

   if( DIA_SUCCESS != retCode )
   {
      DIA_TR_INF( "FAILED TO RETRIEVE DEFAULT SESSION VALUE (errCode = 0x%08X", retCode );
      defaultSession = defsUds::DIA_C_U8_UDS_SESSION_DEFAULT;
   }

   return defaultSession;
}

} // namespace engine

} // namespace dia
