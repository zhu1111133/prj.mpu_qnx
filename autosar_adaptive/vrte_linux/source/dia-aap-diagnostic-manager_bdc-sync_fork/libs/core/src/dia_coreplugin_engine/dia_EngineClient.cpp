/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_EngineClient.h"
#include "dia_EngineBody.h"
#include "dia_EngineClientConfiguration.h"

namespace dia {

namespace engine {

EngineClient::EngineClient( const std::string& name, EngineClientConfiguration& config )
   : Engine( name, config ),
     mAutomaticStartMode( true )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

EngineClient::EngineClient( const char* name, EngineClientConfiguration& config )
   : Engine( name, config ),
     mAutomaticStartMode( true )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

EngineClient::~EngineClient()
{
}

//-----------------------------------------------------------------------------

tDiaResult EngineClient::setup()
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   // we setup the engine object only once
   if( mIsSetupDone )
   {
      retCode = DIA_SUCCESS;
      DIA_TR_INF( "### ENGINE WAS ALREADY SET UP. RETURNING DIA_SUCCESS ###" );
   }
   else if( nullptr == mpBody )
   {
      DIA_DBG_TR_INF( "### ENGINE HAS NO BODY (ADDR=0x%08p). RETURNING DIA_FAILED ###", this );
   }
   else
   {
      // configure the engine's body (the state machine)
      retCode = mpBody->setup();

      if( retCode != DIA_SUCCESS )
      {
         DIA_DBG_TR_INF( "### SETTING UP THE BODY FOR ENGINE (ADDR=0x%08p) HAS FAILED. RETURNING %d ###", this, retCode );
      }
      else
      {
         mIsSetupDone = true;
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

const EngineClientConfiguration& EngineClient::getClientConfiguration() const
{
   return static_cast<const EngineClientConfiguration&>( mConfig );
}

//-----------------------------------------------------------------------------

tDiaResult EngineClient::startControl( std::vector<tArgsType>& /*args*/ )
{
   return DIA_E_NOT_IMPLEMENTED;
}

tDiaResult EngineClient::startControl( std::vector<tArgsType>& /*args*/, bool /*automaticStartMode*/ )
{
   return DIA_E_NOT_IMPLEMENTED;
}

//-----------------------------------------------------------------------------

tDiaResult EngineClient::stopControl()
{
   return DIA_E_NOT_IMPLEMENTED;
}

//-----------------------------------------------------------------------------

tDiaResult EngineClient::execute()
{
   return DIA_E_NOT_IMPLEMENTED;
}

} // namespace engine

} // namespace dia
