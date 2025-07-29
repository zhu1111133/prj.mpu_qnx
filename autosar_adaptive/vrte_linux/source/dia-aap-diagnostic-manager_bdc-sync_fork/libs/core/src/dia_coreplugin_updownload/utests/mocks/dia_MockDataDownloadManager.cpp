/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload_UT
 *
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <limits.h>

#include "dia_MockDataDownloadManager.h"
#include <dia_DataDownloadManagerPlugin.h>
//#include <dia_DataDownloadManager.h>

namespace dia {

namespace updownload {

#if 0
bool
dia_MockDataDownloadManager::preventSingletonCreation = false;

bool
dia_MockDataDownloadManager::useMockSingleton = true;


DIA_IMPL_SINGLETON( dia_MockDataDownloadManager )

dia_DataDownloadManager*
getInstanceOfDataDownloadManager( void )
{
   if( dia_MockDataDownloadManager::useMockSingleton )
   {
      return (dia_MockDataDownloadManager::preventSingletonCreation) ? 0 : dia_MockDataDownloadManager::getInstance();
   }

   return dia_DataDownloadManager::getInstance();
}

void releaseInstanceOfDataDownloadManager( void )
{
   if( dia_MockDataDownloadManager::useMockSingleton )
   {
      dia_MockDataDownloadManager::deleteInstance();
   }
   else
   {
      dia_DataDownloadManager::deleteInstance();
   }
}
#endif

} // namespace updownload

} // namespace dia
