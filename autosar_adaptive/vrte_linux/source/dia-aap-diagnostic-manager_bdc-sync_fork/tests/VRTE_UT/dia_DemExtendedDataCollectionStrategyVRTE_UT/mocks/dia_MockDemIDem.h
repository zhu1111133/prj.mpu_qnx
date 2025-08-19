/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_DEM_IDEM_H_
#define TESTS_VRTE_UT_MOCKS_DEM_IDEM_H_

#include "gmock/gmock.h"
#include <dia_IDem.h>

using namespace dia;

class MockIDem
   : public IDem
{
public:
   //mock methods
   MOCK_METHOD0( finalize, tDiaResult() );
   MOCK_METHOD1( reportTestResult, tDiaResult( std::shared_ptr<dem::TestReport> ) );
   MOCK_METHOD2( clearDTC, tDiaResult( std::vector<uint16_t> const&, uint32_t const ) );
   MOCK_METHOD2( getStatusByDTC, tDiaResult( uint16_t const, uint32_t const ) );
   MOCK_METHOD2( getStatusByITC, tDiaResult( uint16_t const, uint32_t const ) );
   MOCK_METHOD2( getDTCbyStatusMask, tDiaResult( uint16_t const, uint8_t const ) );
   MOCK_METHOD2( getNumberOfDTCByStatusMask, tDiaResult( uint16_t const, uint8_t const ) );
   MOCK_METHOD1( getSupportedDTC, tDiaResult( uint16_t const ) );
   MOCK_METHOD2( controlDTCSetting, tDiaResult( uint8_t, std::vector<uint32_t> ) );
   MOCK_METHOD1( getFDCByDTC, tDiaResult( uint32_t ) );
   MOCK_METHOD1( getFDCByITC, tDiaResult( uint32_t ) );
   MOCK_METHOD3( getSnapShotDataByDTCNumber, tDiaResult( uint16_t const, uint32_t const, uint8_t const ) );
   MOCK_METHOD1( getSnapShotIdentification, tDiaResult( uint16_t const ) );
   MOCK_METHOD3( getExtendedDataByDTCNumber, tDiaResult( uint16_t const, uint32_t const, uint8_t const ) );
   MOCK_METHOD1( postMessage, tDiaResult( std::shared_ptr<ukernel::Event> ) );
};


#endif // TESTS_VRTE_UT_MOCKS_DEM_IDEM_H_
