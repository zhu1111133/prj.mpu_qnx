/*!
 * \file
 *
 * \brief      mock listener of dia::IDemEventStatusListener
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_IMOCK_DEM_EVENTMEMORY_LISTENER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_IMOCK_DEM_EVENTMEMORY_LISTENER_H_INCLUDED

#include "gmock/gmock.h"   // Brings in Google Mock.
#include <dia_IDemEventMemoryListener.h>


namespace dia {

namespace dem {

/*!
 * \class   dia::IMockDemEventMemoryListener
 *
 * \brief   mock of IDemEventMemoryListener
 *
 * \see     IDemEventMemoryListener
 *
 * \ingroup dia_coreplugin_dem_base
 *
 */
class IMockDemEventMemoryListener
   : public IDemMonitorListenerImpl
{
public:
   //! c'tor
   IMockDemEventMemoryListener()
   {
   }

   //! d'tor
   ~IMockDemEventMemoryListener() override
   {
   }

   //mock methods
   //! method is called when the DTC status is changed and returns a vector of changed EventRecords
   MOCK_METHOD( void, onSetControlDTC, ( uint16_t const, uint8_t const, uint8_t const ) );
   MOCK_METHOD( void, onGetFaultDetectionCounter, ( const dem::EventRecord*, int8_t & ) );
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_IMOCK_DEM_EVENTMEMORY_LISTENER_H_INCLUDED
