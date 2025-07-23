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
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_ENGINE_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_ENGINE_H_INCLUDED

#include <gmock/gmock.h> // Brings in Google Mock.
#include "dia_DemEngine.h"
#include "dia_MockDemEngineManager.h"

namespace dia {

namespace dem {

class MockDemEngine
   : public DemEngine
{
public:
   //! class constructor
   MockDemEngine( const std::string f_name, DemEngineManager* f_mgr_p );

   //! class destructor
   ~MockDemEngine() override
   {
   }

   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD0( tearDown, tDiaResult() );
   MOCK_METHOD0( stopControl, tDiaResult() );
   MOCK_METHOD2( clearDTC, tDiaResult( std::vector<uint8_t> const&, uint32_t ) );
   MOCK_METHOD2( clearDTC, tDiaResult( std::vector<uint16_t> const&, uint32_t ) );
   MOCK_METHOD0( close, tDiaResult() );


   // ---------------------------------------------------------------------------------------------

   void mock_callhandlerDTC( std::vector<uint16_t> const f_memIDs, uint32_t f_groupOfDTC )
   {
      DemEngine::handleClearDTC( f_memIDs, f_groupOfDTC );
   }

   // ---------------------------------------------------------------------------------------------

   tDiaResult mock_postEvent( std::shared_ptr<ukernel::Event> f_msg_sp )
   {
      return DemEngine::postEvent( f_msg_sp );
   }

   // ---------------------------------------------------------------------------------------------

   void call_handleGetNumberOfDTCByStatusMask( uint16_t const f_memID, uint8_t const f_statusMask );
   void mock_handleGetNumberOfDTCByStatusMask( uint16_t const f_memID, uint8_t const f_statusMask );
   void mock_handleGetSnapShotDataByDTCNumber( uint16_t const f_memID, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcSnapshotRecordNumber );
   void mock_handleGetExtendedDataByDTCNumber( uint16_t const f_memID, uint32_t const f_dtcMaskRecord, uint8_t const f_extDataRecordNumber );

   void mock_handleGetStatusByDTC( uint16_t f_memID, uint32_t dtc );
   void mock_handleGetStatusByITC( uint16_t f_memID, uint32_t itc );

   // ---------------------------------------------------------------------------------------------

   void mock_handleGetFDCByDTC( uint32_t f_dtc );

   // ---------------------------------------------------------------------------------------------

   void mock_handleGetFDCByITC( uint32_t f_itc );

   // ---------------------------------------------------------------------------------------------

   void mock_callprocessPersistEventMemory( std::vector<uint16_t> const f_memIds )
   {
      DemEngine::processPersistEventMemory( f_memIds );
   }

   // ---------------------------------------------------------------------------------------------

protected:
   MockDemEngine();
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_ENGINE_H_INCLUDED
