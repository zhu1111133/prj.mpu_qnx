/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_TIMER_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_TIMER_H_INCLUDED

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_Timer.h>
#include <dia_ITimerListener.h>

using namespace testing;

namespace dia {

namespace ukernel {

class MockTimer
   : public ukernel::Timer
{
public:
   //! class constructor
   MockTimer() = default;

   //! class destructor
   ~MockTimer() override = default;

   MOCK_METHOD( tDiaResult, createTimer, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, deleteTimer, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, setTime, ( uint32_t f_Msec, uint32_t f_MsecInterval ), ( override ) );
   MOCK_METHOD( tDiaResult, addTimerListener, ( ITimerListener * f_pListener ), ( override ) );
   MOCK_METHOD( tDiaResult, removeTimerListener, ( ITimerListener const* f_pListener ), ( override ) );
   MOCK_METHOD( uint32_t, getID, ( ), ( const, override ) );
   MOCK_METHOD( bool, isArmed, ( ), ( const, override ) );
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_DIA_MOCK_TIMER_H_INCLUDED
