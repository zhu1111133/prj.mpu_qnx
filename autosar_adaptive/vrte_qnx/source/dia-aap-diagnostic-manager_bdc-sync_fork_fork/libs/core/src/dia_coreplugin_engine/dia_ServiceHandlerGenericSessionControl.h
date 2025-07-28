/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ENGINE_DIA_SERVICE_HANDLER_GENERIC_SESSIONCONTROL_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_SERVICE_HANDLER_GENERIC_SESSIONCONTROL_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_ISessionListener.h>

namespace dia {

namespace engine {

class ServiceHandlerGenericSessionControl
   : public engine::ServiceHandlerUDSWithSPR,
     public engine::ISessionListenerImpl
{
   DECL_DEFAULT_CONSTRUCTOR_AND_DESTRUCTOR( ServiceHandlerGenericSessionControl );
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericSessionControl );

public:
   //! class constructor that provides initial session
   explicit ServiceHandlerGenericSessionControl( uint8_t f_InitialSession );

   ServiceHandlerGenericSessionControl( std::vector<uint8_t> f_SupportedSessions );

   //! process the received request
   void vProcessRequest( const std::vector<tArgsType>& f_VecArgs ) override;

   //! post process the received request
   void postProcessRequest() override;

   //! lookup keys for this service handler
   //!
   //! \param[out] f_Keys -- lookup keys
   tDiaResult makeLookupKeys( std::vector<engine::LookupKey*>& f_Keys ) override;

   //! notification about session change
   void vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t f_oldSessionId ) override;

   //! implementation for timeout notifications (initiates negative response 0x22)
   void vOnTimeout() override;

   //! This function calls vResReadyAndQuit() if this was not done before.
   //! The member variable m_resReadyAndQuitSent observes if a call happened before.
   void sentResReadAndQuitIfNotAlreadyDone();

protected:
   //! requested session
   uint8_t mSessionID;
   //! flag which ensures that we do not send two resReadyAndQuit messages
   bool m_resReadyAndQuitSent { false };
};

} // namespace engine

} // namespace dia

#endif // DIA_COREPLUGIN_ENGINE_DIA_SERVICE_HANDLER_GENERIC_SESSIONCONTROL_H_INCLUDED
