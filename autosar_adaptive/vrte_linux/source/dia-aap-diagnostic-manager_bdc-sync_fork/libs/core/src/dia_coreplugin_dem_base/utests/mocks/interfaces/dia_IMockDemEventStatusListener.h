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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_IMOCK_DEM_EVENT_STATUS_LISTENER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_IMOCK_DEM_EVENT_STATUS_LISTENER_H_INCLUDED

#include "gmock/gmock.h"   // Brings in Google Mock.
#include <dia_IDemEventStatusListener.h>

namespace dia {

namespace dem {

/*!
 * \class   dia::IMockDemEventStatusListener
 *
 * \brief   mock of IDemEventStatusListener
 *
 * \see     IDemEventStatusListener
 *
 * \ingroup dia_coreplugin_dem_base
 *
 */
class IMockDemEventStatusListener
   : public IDemEventStatusListener
{
public:
   //! c'tor
   IMockDemEventStatusListener()
   {
   }

   //! d'tor
   ~IMockDemEventStatusListener() override
   {
   }

   //TODO: EventStatusChanged is obsolete since there needs to be a single notification with vector of changed records
   //! method is called when the DTC status is changed, single record with status info is sent
   MOCK_METHOD3( onEventStatusChanged, void (  EventRecord const&, uint8_t const, uint8_t const) );
   //! method is called when the DTC status is changed and returns a vector of changed EventRecords
   MOCK_METHOD2( onSendChangedEventRecords, void (  uint16_t const, std::vector<std::shared_ptr<EventRecord>> const&) );
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_IMOCK_DEM_EVENT_STATUS_LISTENER_H_INCLUDED
