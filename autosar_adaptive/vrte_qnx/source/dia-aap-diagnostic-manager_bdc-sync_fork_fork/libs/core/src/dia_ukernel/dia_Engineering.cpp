/*!
 * \file
 *
 * \brief      Engineering extensions
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_Engineering.h"
#include "dia_Event.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

bool isEngineeringEvent( std::shared_ptr<Event> f_event_sp )
{
   return ( f_event_sp->getName() == "EV_GET_ACTIVE_SESSION_01" ) ||
          ( f_event_sp->getName() == "EV_GET_ACTIVE_SESSION_02" ) ||
          ( f_event_sp->getName() == "EV_SET_DEFAULT_SESSION" ) ||
          ( f_event_sp->getName() == "EV_SET_PROGRAMMING_SESSION" ) ||
          ( f_event_sp->getName() == "EV_SET_EXTENDED_SESSION" ) ||
          ( f_event_sp->getName() == "EV_READ_SERIAL_NUMBER" ) ||
          ( f_event_sp->getName() == "EV_WRITE_SERIAL_NUMBER" ) ||
          ( f_event_sp->getName() == "EV_CLEAR_DTC" ) ||
          ( f_event_sp->getName() == "EV_READ_DTC" ) ||
          ( f_event_sp->getName() == "EV_REPORT_TEST_RESULT" ) ||
          ( f_event_sp->getName() == "EV_SECURITY_ACCESS_SEED" ) ||
          ( f_event_sp->getName() == "EV_SECURITY_ACCESS_KEY" ) ||
          ( f_event_sp->getName() == "EV_ON_SEED_GENERATED" ) ||
          ( f_event_sp->getName() == "EV_ON_KEY_VALIDATED" ) ||
          ( f_event_sp->getName() == "EV_TP_SPR" ) ||
          ( f_event_sp->getName() == "EV_TP" ) ||
          ( f_event_sp->getName() == "EV_VRTE_TEST_RDBID" ) ||
          ( f_event_sp->getName() == "EV_ECU_RESET_HARD" );
}

} // namespace ukernel

} // namespace dia
