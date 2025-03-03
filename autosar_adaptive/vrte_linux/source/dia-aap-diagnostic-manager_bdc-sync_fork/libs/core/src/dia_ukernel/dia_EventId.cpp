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
 */
// C++ standard library headers

// 3rd library headers

// project headers
#include <dia_EventId.h>


namespace dia {

namespace ukernel {

namespace event {

const char* eventNames[enNumberOfEvents]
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
   "enEvIdCancellationConfirmed"
};

const char* getEventName( tenEventId f_event )
{
   return eventNames[f_event];
}

} // namespace event

} // namespace ukernel

} // namespace dia
