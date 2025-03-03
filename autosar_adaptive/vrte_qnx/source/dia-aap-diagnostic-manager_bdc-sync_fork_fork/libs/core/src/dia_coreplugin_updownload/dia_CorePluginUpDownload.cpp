/*!
 * \file
 *
 * \brief      UpDownload Base Class
 *
 * \details    UpDownload Base Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload
 *
 * \copyright  (c) 2018-2020 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_UpDownloadManager.h>
#include "dia_CorePluginUpDownload.h"
#include <dia_ContextManager.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace updownload {

CorePluginUpDownload::CorePluginUpDownload( std::string const f_name )
   : Plugin( f_name )
{
}

CorePluginUpDownload::~CorePluginUpDownload()
{
}

tDiaResult CorePluginUpDownload::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CorePluginUpDownload::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CorePluginUpDownload::factoryMethodInstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with ctxtId 0x%08X", getName(), f_ctxtId );

   DIA_TR_INF( "Creating and Installing UpDownloadManager !!" );

   mpUpDownloadMgr = getInstanceOfUpDownloadManager();

   if( nullptr == mpUpDownloadMgr )
   {
      DIA_TR_ERR( "UpDownloadManager Creation Failed !!" );

      return DIA_FAILED;
   }

   //   mpPropMgr->loadProperties(aCommonPropData, (uint16_t)dia::getCommonPropDataSize());
   //
   //   DIA_TR_INF("CorePluginProperties: Creating and Installing PropertyBagRAM !!");
   //
   //   mpPropMgr->addPropertyBag(new PropertyBagRAM);

   return DIA_SUCCESS;
}

} // namespace updownload

} // namespace dia
