/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_RECORD_CONFIGURATION_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_RECORD_CONFIGURATION_H_INCLUDED

#include <dia_DemEventRecordConfiguration.h>

namespace dia {

namespace dem {

class MockDemEventRecordConfiguration
   : public EventRecordConfiguration
{
public:
   MockDemEventRecordConfiguration( const EventRecordData& cfgData )
      : EventRecordConfiguration( cfgData )
   {
   }

   ~MockDemEventRecordConfiguration() override
   {
   }
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_RECORD_CONFIGURATION_H_INCLUDED
