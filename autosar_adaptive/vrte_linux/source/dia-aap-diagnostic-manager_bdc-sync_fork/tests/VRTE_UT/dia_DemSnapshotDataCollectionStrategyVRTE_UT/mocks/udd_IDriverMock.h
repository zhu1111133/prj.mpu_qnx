/**
 * \file
 *
 * \brief      Mock for CommChannel
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd_UT
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_IDRIVE_MOCK_H_INCLUDED
#define DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_IDRIVE_MOCK_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <udd_CommChannel.h>

#include <dia_Lock.h>

namespace dia {

namespace udd {

class udd_IDriverMock
   : public udd_IDriverImpl
{
public:
   udd_IDriverMock()
   {
   }

   ~udd_IDriverMock()
   {
   }
};


} // namespace udd

} // namespace dia

#endif // DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_IDRIVE_MOCK_H_INCLUDED
