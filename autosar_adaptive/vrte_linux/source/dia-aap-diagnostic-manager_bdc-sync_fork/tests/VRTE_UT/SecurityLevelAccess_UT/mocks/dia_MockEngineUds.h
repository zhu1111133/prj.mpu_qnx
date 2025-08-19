/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup tests/VRTE_UT
 *
 * \copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_MOCKENGINEUDS_H_
#define DIA_MOCKENGINEUDS_H_

#include "dia_EngineUds.h"
#include "gmock/gmock.h"  // Brings in Google Mock.

namespace dia {

namespace engine {

class dia_MockEngineUds
   : public EngineUds
{
public:
   MOCK_METHOD1( vOnTimerElapsed, void (ukernel::TimerID f_Id) );
   MOCK_CONST_METHOD0( vLookupSrvcHandler, void (void) );
   MOCK_METHOD2( vNullResponse, void (const uint8_t*, uint16_t) );

   MOCK_CONST_METHOD1( vEmit, void (ukernel::Event * pEvent) );

   static bool useMockSingleton;
};

} // namespace engine

} // namespace dia
#endif /* DIA_MOCKENGINEUDS_H_ */
