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
#include <dia_UpDownloadManager.h>
#include <dia_MockUpDownloadManager.h>

namespace dia {

namespace updownload {

/*
 * Initialize all function pointers for mocked classes of updownload here
 */
void initializeMocks_updownload()
{
   setUpDownloadManagerFunctionPointers
   (
      UTgetInstanceOfUpDownloadManager,
      UTreleaseInstanceOfUpDownloadManager
   );
}

} // namespace updownload

} // namespace dia
