/*!
 * \file
 *
 * \brief      EventIds of DiagSession
 *
 * \details    Deprecated stuff which is used in DiagSession of dia_coreplugin_engine .
 *             Recommendation: use strings as identifier like in event base class 'Event'.
 *             Currently the enums are needed because of special mapping between
 *             tenEventId and enum FsmEvent of dia_EngineUDSFSM. The mapping is realized
 *             in the method DiagSessionBodyUds::vAcceptEvent(). So take care if you
 *             change something in the enums, to edit both sides. Otherwise you will get
 *             in trouble with the state machine.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_EVENT_ID_H_INCLUDED
#define DIA_UCORE_EVENT_ID_H_INCLUDED
// project headers

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace ukernel {

namespace event {

/// events //////////////////////////////////////////////////////////
// unique event identifiers
enum tenEventId
{
   enEvIdUnknown = 0,
   enEvIdTimeout, // retained for backward compatibility
   enEvIdReqRx,
   enEvIdResReady,
   enEvIdResReadyAndQuit,
   enEvIdConfTxOk,
   enEvIdConfTxNotOk,
   enEvIdIdle,
   enEvIdIntMsgRx,
   enEvIdCancel,
   enEvIdCancellationConfirmed,
   enEvIdTimeoutValidation,
   enEvIdTimeoutProcessing,
   enEvIdTimeoutConfirmation,
   enEvIdTimeoutPostProcessing,
   enEvIdRespTx,
   enNumberOfEvents
};
// TODO: events related to service processing should not be part of the uCore

extern const char* getEventName( tenEventId f_event );

} // namespace event

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_EVENT_ID_H_INCLUDED
