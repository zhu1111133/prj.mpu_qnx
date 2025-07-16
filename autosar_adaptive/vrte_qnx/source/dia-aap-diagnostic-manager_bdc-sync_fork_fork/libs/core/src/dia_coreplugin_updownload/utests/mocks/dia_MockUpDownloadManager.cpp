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
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <limits.h>

#include "dia_MockUpDownloadManager.h"
#include <dia_UpDownloadManager.h>

namespace dia {

namespace updownload {

bool
MockUpDownloadManager::preventSingletonCreation = false;

bool
MockUpDownloadManager::useMockSingleton = true;

DIA_IMPL_SINGLETON( MockUpDownloadManager )

//-----------------------------------------------------------------------------

UpDownloadManager* UTgetInstanceOfUpDownloadManager()
{
   if( MockUpDownloadManager::useMockSingleton )
   {
      return (MockUpDownloadManager::preventSingletonCreation) ? 0 : MockUpDownloadManager::getInstance();
   }

   return MockUpDownloadManager::getInstance();
}

//-----------------------------------------------------------------------------

void UTreleaseInstanceOfUpDownloadManager()
{
   if( MockUpDownloadManager::useMockSingleton )
   {
      MockUpDownloadManager::deleteInstance();
   }
   else
   {
      MockUpDownloadManager::deleteInstance();
   }
}

} // namespace updownload

} // namespace dia
