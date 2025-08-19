/*!
 * \file
 *
 * \brief      Mock for IDem
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_MOCK_IDEM_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_MOCK_IDEM_H_INCLUDED

// C++ standard library headers
#include <memory>
#include <vector>

// 3rd library headers
#include "gmock/gmock.h" // Brings in Google Mock.

// project headers
#include "dia_IDem.h"
#include <dia_Event.h>


namespace dia {

namespace ukernel {

class MockIDem
   : public IDem
{
public:
   MOCK_METHOD0( finalize, tDiaResult() );
   MOCK_METHOD1( reportTestResult, tDiaResult( std::shared_ptr<dem::TestReport> report ) );
   MOCK_METHOD2( clearDTC, tDiaResult( std::vector<uint16_t> const& memIDs, uint32_t groupOfDTC ) );
   MOCK_METHOD2( getStatusByDTC, tDiaResult( uint16_t const f_MemID, uint32_t const f_DTC ) );
   MOCK_METHOD2( getStatusByITC, tDiaResult( uint16_t const f_MemID, uint32_t const f_ITC ) );
   MOCK_METHOD2( getDTCbyStatusMask, tDiaResult( uint16_t memID, uint8_t statusMask ) );
   MOCK_METHOD2( getNumberOfDTCByStatusMask, tDiaResult( uint16_t const f_MemID, uint8_t const f_StatusMask ) );
   MOCK_METHOD1( getSupportedDTC, tDiaResult( uint16_t f_memId ) );
   MOCK_METHOD1( getFDCByDTC, tDiaResult( uint32_t f_DTC ) );
   MOCK_METHOD1( getFDCByITC, tDiaResult( uint32_t f_ITC ) );
   MOCK_METHOD3( getSnapShotDataByDTCNumber, tDiaResult( uint16_t const f_MemID, uint32_t const f_DTCMaskRecord, uint8_t const f_DTCSnapshotRecordNumber ) );
   MOCK_METHOD1( getSnapShotIdentification, tDiaResult( uint16_t const f_MemID ) );
   MOCK_METHOD3( getExtendedDataByDTCNumber, tDiaResult( uint16_t const f_MemID, uint32_t const f_DTCMaskRecord, uint8_t const f_DTCExtDataRecordNumber ) );
   MOCK_METHOD2( controlDTCSetting, tDiaResult( uint8_t, std::vector<uint32_t> ) );
   MOCK_METHOD1( postMessage, tDiaResult( std::shared_ptr<ukernel::Event> ) );
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_MOCK_IDEM_H_INCLUDED
