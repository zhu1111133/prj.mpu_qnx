/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_EngineManager.h"
#include "dia_Lock.h"


namespace dia {

namespace engine {

DIA_IMPL_SINGLETON( EngineManager )
typedef EngineManager*(* t_EngineManagerFP)();
typedef void (* t_voidFP)();

t_EngineManagerFP g_getInstanceOfEngineManagerFP     = EngineManager::getInstance;
t_voidFP          g_releaseInstanceOfEngineManagerFP = EngineManager::deleteInstance;

void setEngineManagerFunctionPointers
(
   t_EngineManagerFP getInstanceOfEngineManager,
   t_voidFP          releaseInstanceOfEngineManager
)
{
   g_getInstanceOfEngineManagerFP     = getInstanceOfEngineManager;
   g_releaseInstanceOfEngineManagerFP = releaseInstanceOfEngineManager;
}

EngineManager* getInstanceOfEngineManager()
{
   return g_getInstanceOfEngineManagerFP();
}

void releaseInstanceOfEngineManager()
{
   g_releaseInstanceOfEngineManagerFP();
}

} // namespace engine

} // namespace dia
