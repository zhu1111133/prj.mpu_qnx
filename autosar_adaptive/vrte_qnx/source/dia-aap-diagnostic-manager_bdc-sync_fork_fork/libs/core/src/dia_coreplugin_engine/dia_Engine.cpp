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
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "dia_Engine.h"
#include <dia_EngineBody.h>
#include <dia_EngineConfiguration.h>
#include <dia_HashCalculator.h>

namespace dia {

namespace engine {

Engine::Engine( const char* name, EngineBody& body, EngineConfiguration& config )
   : mName( name ),
     mConfig( config ),
     mpBody( &body ),
     mIsSetupDone( false )
{
   DIA_TR_SCOPE();

   mUID = ukernel::getHashCodeFromString( mName );
   body.setEngine( this );
   config.setEngine( this );

   DIA_TR_INF( "mName=%s mUID=0x%08X", mName, mUID );
}

//-----------------------------------------------------------------------------

Engine::Engine( const std::string& name, EngineBody& body, EngineConfiguration& config )
   : mName( name.c_str() ),
     mConfig( config ),
     mpBody( &body ),
     mIsSetupDone( false )
{
   DIA_TR_SCOPE();

   mUID = ukernel::getHashCodeFromString( mName );
   body.setEngine( this );
   config.setEngine( this );

   DIA_TR_INF( "mName=%s mUID=0x%08X", mName, mUID );
}

//-----------------------------------------------------------------------------

Engine::Engine( const char* name, EngineConfiguration& config )
   : mName( name ),
     mConfig( config ),
     mpBody( nullptr ),
     mIsSetupDone( false )
{
   DIA_TR_SCOPE();

   mUID = ukernel::getHashCodeFromString( mName );
   config.setEngine( this );

   DIA_TR_INF( "mName=%s mUID=0x%08X", mName, mUID );
}

//-----------------------------------------------------------------------------

Engine::Engine( const std::string& name, EngineConfiguration& config )
   : mName( name.c_str() ),
     mConfig( config ),
     mpBody( nullptr ),
     mIsSetupDone( false )
{
   DIA_TR_SCOPE();

   mUID = ukernel::getHashCodeFromString( mName );
   config.setEngine( this );

   DIA_TR_INF( "mName=%s mUID=0x%08X", mName, mUID );
}

//-----------------------------------------------------------------------------

Engine::~Engine()
{
//   _BP_TRY_BEGIN
//   {
   mName  = nullptr;
   mpBody = nullptr;
//   }
//   _BP_CATCH_ALL
//   {
//      DIA_TR_ERR("EXCEPTION CAUGHT: Engine::~Engine !");
//      DIA_ASSERT_ALWAYS();
//   }
//   _BP_CATCH_END
}

//-----------------------------------------------------------------------------

tDiaResult Engine::setup()
{
   DIA_TR_SCOPE();

   // we setup the engine object only once
   if( mIsSetupDone )
   {
      DIA_TR_INF( "### ENGINE WAS ALREADY SET UP (ENGINE ADDR=0x%08X). RETURN DIA_SUCCESS ###", this );

      return DIA_SUCCESS;
   }

   // configure the engine's body (the state machine)
   if( ( nullptr == mpBody ) || ( mpBody->setup() != DIA_SUCCESS ) )
   {
      DIA_TR_ERR( "### ENGINE HAS NO BODY (ADDR=0x%08X) OR SETTING UP THE BODY HAS FAILED. RETURNING DIA_FAILED ###", this );

      return DIA_FAILED;
   }

   DIA_TR_INF( "### READING ENGINE CONFIGURATION (ENGINE ADDR=0x%08X)... ###", this );

   // body was properly set up so we set up the session management now

   // setup is complete. protect the engine from setting it up again
   mIsSetupDone = true;

   DIA_TR_INF( "returned DIA_SUCCESS (ADDR=0x%08X) ###", this );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult Engine::shutdown() const
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

const EngineConfiguration& Engine::getConfiguration() const
{
   return mConfig;
}

} // namespace engine

} // namespace dia
