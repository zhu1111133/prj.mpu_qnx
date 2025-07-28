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
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_MEMORY_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_MEMORY_MANAGER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#define protected   public
#include <dia_DemEventMemoryManager.h>
#undef protected

namespace dia {

namespace dem {

class MockDemEventMemoryManager
   : public EventMemoryManager
{
public:
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockDemEventMemoryManager );

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;

   // mock methods
   MOCK_METHOD1( processTestReport, tDiaResult( std::shared_ptr<TestReport const> const& ) );
   MOCK_CONST_METHOD2( processGetFDCByDTC, tDiaResult( uint32_t const, int8_t& ) );
   MOCK_CONST_METHOD2( processGetFDCByITC, tDiaResult( uint32_t const, int8_t& ) );
   MOCK_METHOD0( readClearDTCLimitation, tDiaResult() );
   MOCK_CONST_METHOD3( processGetStatusByDTC, tDiaResult( uint16_t const, uint32_t const, uint8_t& ) );
   MOCK_CONST_METHOD3( processGetStatusByITC, tDiaResult( uint16_t const, uint32_t const, uint8_t& ) );
   MOCK_CONST_METHOD3( processGetNumberOfDTCByStatusMask, tDiaResult( uint16_t const, uint8_t const, uint32_t& ) );
   MOCK_CONST_METHOD4( processGetSnapShotDataByDTCNumber, tDiaResult( uint16_t const, uint32_t const, uint8_t const, std::vector<std::shared_ptr<SnapshotDataRecord>>& ) );
   MOCK_CONST_METHOD4( processGetExtDataByDTCNumber, tDiaResult( uint16_t const, uint32_t const, uint8_t const, std::vector<std::shared_ptr<ExtendedDataRecord>>& ) );
   MOCK_METHOD( tDiaResult, queryPluginByKey, ( UID, std::shared_ptr<EventMemory>& ), ( const ) );

protected:
   MockDemEventMemoryManager()
   {
   }

   ~MockDemEventMemoryManager() override
   {
   }
};

extern EventMemoryManager* UTgetInstanceOfEventMemoryManagerNullptr();
extern EventMemoryManager* UTgetInstanceOfEventMemoryManager();
extern void UTreleaseInstanceOfEventMemoryManager();

class UTDemEventMemoryManager_ukernelManager
   : public EventMemoryManager
{
public:
   // mock methods
   MOCK_CONST_METHOD2( queryPluginByKey, tDiaResult( UID, std::shared_ptr<EventMemory>& ) );

public:
   UTDemEventMemoryManager_ukernelManager()
   {
   }

   ~UTDemEventMemoryManager_ukernelManager() override
   {
   }
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_MEMORY_MANAGER_H_INCLUDED
