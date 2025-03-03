/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_IDEM_H_
#define TESTS_VRTE_UT_MOCKS_IDEM_H_

#include <map>
#include <vector>
#include <dia_dem_types.h>
#include <dia_Event.h>
#include <dia_DemTestReport.h>
#include "gmock/gmock.h"

namespace dia {

constexpr IID IID_DEM_LISTENER = 0x7b9b2793U;  // {8C60FB2A-47C6-4349-8F61-2F22E2B2507F}
class IDem
{
public:
   virtual ~IDem()
   {
   }

   virtual tDiaResult reportTestResult( std::shared_ptr<dem::TestReport> report )    = 0;
   virtual tDiaResult getStatusByITC( uint16_t const f_MemID, uint32_t const f_ITC ) = 0;

   //virtual tDiaResult getStatusByDTC ( uint8_t const f_MemID, uint32_t const f_DTC  ) = 0;
   virtual tDiaResult postMessage( std::shared_ptr<ukernel::Event> f_spMsg ) = 0;

   MOCK_METHOD2( getStatusByDTC, tDiaResult( uint16_t const f_MemID, uint32_t const f_DTC ) );
   MOCK_METHOD( tDiaResult, clearDTC, ( std::vector<uint16_t> const& f_MemID, uint32_t const f_GroupOfDTC ) );
};

}

#endif /* TESTS_VRTE_UT_MOCKS_IDEM_H_ */
