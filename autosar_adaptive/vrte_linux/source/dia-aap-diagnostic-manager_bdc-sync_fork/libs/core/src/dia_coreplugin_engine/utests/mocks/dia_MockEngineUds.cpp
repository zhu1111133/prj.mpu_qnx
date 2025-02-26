/*!
 * \file
 *
 * \brief      Mock for the EngineUds class
 *
 * \details    Mock for the EngineUds class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>
#include "dia_EngineManager.h"
#include "dia_MockEngineUds.h"
#include <dia_EngineUds.h>
#include <dia_MockEngineServerConfiguration.h>

namespace dia {

namespace engine {

// default: true = use mock object
bool                                  dia_MockEngineUds::useMockSingleton                = true;
bool                                  dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
static dia_MockEngineUds*             s_engineUDS_p                                      = nullptr;
static MockEngineServerConfiguration* s_mockEngineServerConfiguration_p                  = nullptr;

EngineUds* UTgetInstanceOfEngineUDS()
{
   DIA_TR_SCOPE();

   // check if mock object shall be used
   if( dia_MockEngineUds::useMockSingleton )
   {
      if( dia_MockEngineUds::setMockEngineUdsInstanceNullptr )
      {
         return nullptr;
      }

      if( nullptr == s_engineUDS_p )
      {
         // first call => generate mock object
         s_mockEngineServerConfiguration_p = new MockEngineServerConfiguration();
         s_engineUDS_p                     = new dia_MockEngineUds( "MyMockEngineUds", *s_mockEngineServerConfiguration_p );
      }

      return s_engineUDS_p;
   }

   // return original object

   EngineUds* engineUds_p { nullptr };
   auto       engineMgr_p = engine::getInstanceOfEngineManager();

   if( nullptr != engineMgr_p )
   {
      engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p );
   }

   return engineUds_p;
}

void UTreleaseInstanceOfEngineUDS()
{
   DIA_TR_SCOPE();

   if( dia_MockEngineUds::useMockSingleton )
   {
      if( nullptr != s_engineUDS_p )
      {
         delete s_engineUDS_p;
         s_engineUDS_p = nullptr;
         delete s_mockEngineServerConfiguration_p;
         s_mockEngineServerConfiguration_p = nullptr;
      }
   }
}

dia_MockEngineUds::dia_MockEngineUds( const char* f_name, EngineServerConfiguration& f_config )
   : EngineUds( f_name, f_config )
{
}

} // namespace engine

} // namespace dia
