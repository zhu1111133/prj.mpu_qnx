/**
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_COMM_DATA_H_INCLUDED
#define DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_COMM_DATA_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include "udd_CommData.h"


namespace dia {

namespace udd {

class MockCommData
   : public udd_CommData
{
public:
   MockCommData( uint8_t f_RawData[], uint16_t f_Len )
      : udd_CommData( f_RawData, f_Len )
   {
   }
};

} // namespace udd

} // namespace dia

#endif // DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_COMM_DATA_H_INCLUDED
