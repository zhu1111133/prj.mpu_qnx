/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ROUTINES_DIA_SRVHANDLER_GENERIC_ROUTINE_CONTROL_H_INCLUDED
#define DIA_COREPLUGIN_ROUTINES_DIA_SRVHANDLER_GENERIC_ROUTINE_CONTROL_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_routines.h>
#include "dia_IRoutineControlListener.h"
#include <vector>

namespace dia {

namespace routines {

class Routine;


class ServiceHandlerGenericRoutineCtrl
   : public engine::ServiceHandlerUDSWithSPR,
     public routines::IRoutineControlListener
{
   DECL_DEFAULT_CONSTRUCTOR_AND_DESTRUCTOR( ServiceHandlerGenericRoutineCtrl );
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericRoutineCtrl );

public:
   //! Receives incoming messages and forward them
   void vProcessRequest( const std::vector<tArgsType>& vecArgs ) override;

   //! called when the component response was not delivered in time
   void vOnTimeout() override;

   //! \brief Cancel the request
   //!
   //! \details called when cancelling the request
   void vOnCancel() override;

   //! called to request the lookup keys for this service
   tDiaResult makeLookupKeys( std::vector<engine::LookupKey*>& keys ) override;

   //! retrieve the value of the processing timeout
   uint32_t getProcessingTimeoutValue() const override;

   void vOnRoutineUpdate( routines::Routine& routine ) override;

   //! \brief Cancellation confirmed notification
   //!
   //! \param[in] routine - Routine
   //!
   //! \details there was an service processing cancellation confirmed of the given routine
   virtual void vOnRoutineCanceled( routines::Routine& routine ) override;

protected:
   //! start the given routine
   tDiaResult startRoutine( routines::Routine& f_routine );

   //! stop the given routine
   tDiaResult stopRoutine( routines::Routine& f_routine );

   //! get result for the given routine
   tDiaResult getRoutineResult( routines::Routine& f_routine );

   //! send positive response depending on the control byte 1
   void vSendRoutineCtrlPositiveResponse( UID uID, std::vector<uint8_t>& data ) const;

   //! convert subID into signal type
   UID getRoutineID( uint16_t subID ) const;

   //! convert subID into signal type
   uint16_t getRoutineUdsID( UID uID ) const;

   //!
   virtual routines::RoutineOption extractRoutineOption();

   //! convert subID into signal type
   virtual uint16_t extractRoutineID() const;

   //! returns the start position of the payload
   virtual uint32_t getPayloadIndex();

   //! inititialize members if a new request is processed
   void vReset();

protected:
   //! pointer to the remote control object
   routines::IRoutineControl* mpRtCtrlInterface;
   //! routine identifier
   UID mUID;
   //! entry option
   routines::RoutineOption mRoutineOption;
   //! routine results vector
   std::vector<uint8_t> mResults;
   //! start position of input message payload / index for data segment
   uint16_t mPayloadIndex;
};

} // namespace routines

} // namespace dia

#endif // DIA_COREPLUGIN_ROUTINES_DIA_SRVHANDLER_GENERIC_ROUTINE_CONTROL_H_INCLUDED
