/*!
 * \file
 *
 * \brief      EventIds of DiagSession
 *
 * \details    Deprecated stuff which is used in DiagSession of dia_coreplugin_engine .
 *             Recommendation: use strings as identifier like in event base class 'Event'.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_EventId.h>
#include <dia_Logger.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

namespace event {

const char* eventNames[event::tenEventId::enNumberOfEvents]
{
   "enEvIdUnknown",
   "enEvIdTimeout",
   "enEvIdReqRx",
   "enEvIdResReady",
   "enEvIdResReadyAndQuit",
   "enEvIdConfTxOk",
   "enEvIdConfTxNotOk",
   "enEvIdIdle",
   "enEvIdIntMsgRx",
   "enEvIdCancel",
   "enEvIdCancellationConfirmed",
   "enEvIdTimeoutValidation",
   "enEvIdTimeoutProcessing",
   "enEvIdTimeoutConfirmation",
   "enEvIdTimeoutPostProcessing",
   "enEvIdRespTx"
};

const char* getEventName( tenEventId f_event )
{
   static const char errorString[] { "<unknown>" };

   if( f_event < tenEventId::enNumberOfEvents )
   {
      return eventNames[f_event];
   }

   return errorString;
}

} // namespace event

} // namespace ukernel

} // namespace dia
