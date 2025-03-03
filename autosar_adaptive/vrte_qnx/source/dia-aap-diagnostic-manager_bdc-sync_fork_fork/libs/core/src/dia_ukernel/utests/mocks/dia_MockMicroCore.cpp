/*!
 * \file
 *
 * \brief      Mock for MicroCore
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "dia_MockMicroCore.h"

namespace dia {

namespace ukernel {

// definition of static variables
bool MockMicroCore::preventSingletonCreation = false; //!< true: UTgetInstanceOfMicroCore will return always nullptr / false: UTgetInstanceOfMicroCore will call MockMicroCore::getInstance()
bool MockMicroCore::useMockSingleton         = false; //!< true: UTcreateInstanceOfMicroCore will generate the mock object instead of original object / false: UTcreateInstanceOfMicroCore will generate origina object

MicroCore* UTcreateInstanceOfMicroCore( Factory& f_Factory )
{
   DIA_TR_SCOPE();

   if( nullptr == MicroCore::mpInstance )
   {
      if( MockMicroCore::useMockSingleton )
      {
         DIA_TR_INF( "generating new MockMicroCore" );
         MicroCore::mpInstance = new MockMicroCore( f_Factory );
      }
      else
      {
         DIA_TR_INF( "generating new MicroCore" );
         MicroCore::mpInstance = new MicroCore( f_Factory );
      }
   }

   return MicroCore::mpInstance;
}

MicroCore* UTgetInstanceOfMicroCore()
{
   if( MockMicroCore::preventSingletonCreation )
   {
      return nullptr;
   }

   return MockMicroCore::getInstance();
}

MicroCore* UTgetInstanceOfMicroCoreNullptr()
{
   DIA_TR_SCOPE();

   return nullptr;
}

void UTreleaseInstanceOfMicroCore()
{
   DIA_TR_SCOPE();

   if( MockMicroCore::useMockSingleton )
   {
      MockMicroCore::deleteInstance();
   }
   MicroCore::deleteInstance();
}

} // namespace ukernel

} // namespace dia
