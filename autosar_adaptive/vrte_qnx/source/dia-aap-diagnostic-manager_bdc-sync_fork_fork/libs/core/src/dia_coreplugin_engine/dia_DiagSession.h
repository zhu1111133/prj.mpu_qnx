/*!
 * \file
 *
 * \brief      Virtual base class for the diagnostic session
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2004-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_DIAG_SESSION_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIAG_SESSION_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Lock.h>
#include <dia_EngineDefs.h>
#include <dia_ITimerListener.h>
#include <dia_Functor.h>
#include <dia_Event.h>
#include <dia_EventReqRx.h>
#include <dia_EventId.h>

// 3rd library headers

// C++ standard library headers
#include <functional>


namespace dia {

namespace engine {

class MessageBuffer;

class DiagSession
   : public ukernel::ITimerListener
{
public:
   DiagSession();

   DiagSession( UID const f_instanceId );

   ~DiagSession() override;

   // query service handler
   virtual bool bIsServiceActive() const;

   // send an event to the own state machine
   virtual void vEmit( ukernel::Event* f_event_p ) const = 0;

   // fill the internal diag message buffer with the diag request message
   // received by the EventReqRx event.

   tDiaResult setDiagnosisMessageBuffer( /*const*/ EventReqRx& );

   MessageBuffer* getDiagnosisMessageBuffer()
   {
      return m_diagMsgBuffer_p;
   }

   // free the internal diag message buffer.  Used if the service processing
   // finished

   void deleteDiagnosisMessageBuffer();

   /* ********** class attributes *********** */

   //! overloaded method from class ITimerListener
   void vOnTimerElapsed( ukernel::TimerID f_id ) override;

   //! get method for m_engineId
   UID getEngineID() const
   {
      return m_engineId;
   }

   bool isDiagMsgBufferValid() const
   {
      return( nullptr != m_diagMsgBuffer_p );
   }

   void setInstanceId( UID const f_value )
   {
      m_instanceId = f_value;
   }

   UID getInstanceId() const
   {
      return m_instanceId;
   }

   tDiaResult stopTimer()
   {
      return m_timer.setTime( 0U, 0U );
   }

   tDiaResult restartTimer( uint32_t const f_value );

private:
   void setupTimer();

protected:

   // one timer per session, used in the processing and post processing stage
   ukernel::Timer m_timer;

   //! lock object used to synchronize multiple session objects, because only one session should be active
//    static dia_Lock mSessionMutex;
//    //! the following flag indicates if the given session object has locked the session mutex
//    bool bIsSessionLocked;

   // pointer to the diagnostic message buffer or NULL
   MessageBuffer* m_diagMsgBuffer_p;

   UID m_engineId;

   // \todo has to be determined from DEXT file
   UID m_instanceId { 0U };
};

} // namespace engine

} // namespace dia
#endif // DIA_PLUGIN_ENGINE_DIAG_SESSION_H_INCLUDED
