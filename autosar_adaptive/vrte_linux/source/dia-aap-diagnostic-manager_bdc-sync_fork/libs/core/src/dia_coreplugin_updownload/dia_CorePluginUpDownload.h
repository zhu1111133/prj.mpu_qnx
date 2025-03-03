/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGINUPDOWNLOAD_H_
#define DIA_COREPLUGINUPDOWNLOAD_H_

#include <dia_core.h>
#include <dia_Plugin.h>

namespace dia {

namespace updownload {

class UpDownloadManager;

class CorePluginUpDownload
   : public ukernel::Plugin
{
public:
   CorePluginUpDownload( void );

   ~CorePluginUpDownload( void ) override;

   tDiaResult setup( void ) override;
   tDiaResult shutdown( void ) override;

protected:
   tDiaResult factoryMethodInstall( UID f_uid ) override;

   UpDownloadManager* mpUpDownloadMgr = nullptr;
};

} // namespace updownload

} // namespace dia
#endif /* DIA_COREPLUGINUPDOWNLOAD_H_ */
