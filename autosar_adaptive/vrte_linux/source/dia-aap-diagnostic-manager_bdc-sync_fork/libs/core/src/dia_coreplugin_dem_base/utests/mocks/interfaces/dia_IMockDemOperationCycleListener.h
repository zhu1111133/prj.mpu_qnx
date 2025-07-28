/*!
 * \file
 *
 * \brief      Mock Class for IDemOperationCycleListener
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_IMOCK_DEM_OPERATION_CYCLE_LISTENER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_IMOCK_DEM_OPERATION_CYCLE_LISTENER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_IDemOperationCycleListener.h>

namespace dia {

namespace dem {

/*!
 *
 * \brief   mock of IDemOperationCycleListener
 *
 */
class IMockDemOperationCycleListener
   : public IDemOperationCycleListener
{
public:
   //! c'tor
   IMockDemOperationCycleListener()
   {
   }

   //! d'tor
   ~IMockDemOperationCycleListener() override
   {
   }

   MOCK_METHOD2( onOperationStateChange, void ( UID const, uint8_t const ) );
   MOCK_METHOD1( onOperationCycleStart, void ( UID const ) );
   MOCK_METHOD1( onOperationCycleEnd, void ( UID const ) );
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_IMOCK_DEM_OPERATION_CYCLE_LISTENER_H_INCLUDED
