/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_MockInitialize_engine.h"
#include <dia_EngineManager.h>
#include <dia_EngineUds.h>
#include <dia_MockEngineManager.h>
#include <dia_MockEngineUds.h>
#include <dia_NRCGenerator.h>
#include <dia_MockNRCGenerator.h>


namespace dia {

namespace engine {

/*
 * Initialize all function pointers for mocked classes of engine here
 */
void initializeMocks_engine()
{
   // initialize mock of EngineManager
   setEngineManagerFunctionPointers
   (
      MockEngineManager::getInstanceGeneric,
      MockEngineManager::releaseInstanceGeneric
   );
   MockEngineManager::s_settings.m_useMockSingleton = true;

   // initialize mocks of EngineUds
   setEngineUdsFunctionPointers
   (
      UTgetInstanceOfEngineUDS,
      UTreleaseInstanceOfEngineUDS
   );

   // initialize mocks of NRCGenerator
   setNRCGeneratorFunctionPointers
   (
      UTgetInstanceOfNRCGenerator,
      UTreleaseInstanceOfNRCGenerator
   );
}

} // namespace engine

} // namespace dia
