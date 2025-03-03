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
#include <dia_DemTypes.h>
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

   virtual tDiaResult reportTestResult( std::shared_ptr<dem::TestReport> report )        = 0;
   virtual tDiaResult postGetStatusByItc( uint16_t const f_MemID, uint32_t const f_ITC ) = 0;

   //virtual tDiaResult postGetStatusByDtc ( uint8_t const f_MemID, uint32_t const f_DTC  ) = 0;
   virtual tDiaResult postEvent( std::shared_ptr<ukernel::Event> f_msg_sp )                 = 0;
   virtual tDiaResult postEvent( std::vector<std::shared_ptr<ukernel::Event>> f_eventRepo ) = 0;

   MOCK_METHOD2( postGetStatusByDtc, tDiaResult( uint16_t const f_MemID, uint32_t const f_DTC ) );
   MOCK_METHOD( tDiaResult, clearDTC, ( std::vector<uint16_t> const& f_MemID, uint32_t const f_GroupOfDTC ) );
};

}

#endif /* TESTS_VRTE_UT_MOCKS_IDEM_H_ */
