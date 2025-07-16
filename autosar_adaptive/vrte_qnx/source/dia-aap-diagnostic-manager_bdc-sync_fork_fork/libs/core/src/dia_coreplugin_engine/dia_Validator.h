/*!
 * \file
 *
 * \brief      Base class for diagnostic service validation. A chain with concrete validators
 *             is used for validation and concrete validators are derived from this base class. To
 *             facilitate the validation some information is collected and is made available to all
 *             validators via class attributes (static members), so that not every validator needs
 *             to collect this information on its own
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_PLUGIN_ENGINE_VALIDATOR__
#define __INCLUDED_DIA_PLUGIN_ENGINE_VALIDATOR__

#include <dia_core.h>
#include <list>
#include <functional>
#include <dia_Logger.h>
#include <dia_ServiceAccessInfo.h>

namespace dia {

namespace security {

class SecurityLevel;

}
namespace engine {

class MessageBuffer;
class ServiceAccessInfo;
class Session;

class Validator
   : public ukernel::ObjectWithUID
{
public:
   //! class constructor
   Validator() = delete;

   //! class constructor
   Validator( std::string const& f_Name )
      : ObjectWithUID( f_Name )
   {
   }

   //! class destructor
   ~Validator() override
   {
   }

   //! method to be implemented by concrete handlers for processing incoming messages.
   //! Return value of DIA_SUCCESS indicates that the message was handled within the chain of handlers
   //! \param[in] f_msg   -- Reference to MessageBuffer containing Request
   virtual tDiaResult validateMessage( const MessageBuffer& f_msg ) = 0;

   //! method to handle validation-timeout
   virtual void onTimeout();

   //! method to handle validation-cancel
   virtual void onCancel();

   //!
   //! information is collected before starting the validation, so that it can be used by all validators
   //!

   //! clear the collected information
   static void resetCollectedInformation()
   {
      m_activeSessionID = 0;
      m_activeSession_p = nullptr;
      m_activeSecurityLevels.clear();
      m_accessInfoServiceLevel_sp       = nullptr;
      m_accessInfoSubFuncLevel_sp       = nullptr;
      m_ErrorCodeAccessInfoServiceLevel = DIA_FAILED;
      m_ErrorCodeAccessInfoSubFuncLevel = DIA_FAILED;
      m_diagRequest_p                   = nullptr;
   }

   //! reset the callback function for validation result
   static void resetOnValidationResultCallbackFunction()
   {
      m_OnValidationResultCallbackFunction = nullptr;
   }

   //! set currently active diagnostic session
   static void setActiveSession( uint8_t sessionID )
   {
      m_activeSessionID = sessionID;
   }

   //! provide information about the currently active diagnostic session
   static uint8_t getActiveSession()
   {
      return m_activeSessionID;
   }

   //! set currently active diagnostic session pointer
   static void setActiveSessionPtr( Session* pSession )
   {
      m_activeSession_p = pSession;
   }

   //! provide information about the currently active diagnostic session
   static const Session* getActiveSessionPtr()
   {
      return m_activeSession_p;
   }

   //! set information about the currently activated security levels
   static void setActiveSecurityLevels( std::list<std::shared_ptr<security::SecurityLevel>> secLevels )
   {
      m_activeSecurityLevels = secLevels;
   }

   //! provide information about the currently activated security levels
   static const std::list<std::shared_ptr<security::SecurityLevel>>& getActiveSecurityLevels()
   {
      return m_activeSecurityLevels;
   }

   //! set the access information for the received diagnostic service
   static void setAccessInformationSubFuncLevel( std::shared_ptr<ServiceAccessInfo> pAccessInfo )
   {
      m_accessInfoSubFuncLevel_sp = pAccessInfo;
   }

   //! set the error code for AccessInfoServiceLevel
   static void setErrorCodeAccessInfoServiceLevel( tDiaResult const value )
   {
      m_ErrorCodeAccessInfoServiceLevel = value;
   }

   //! get the error code for AccessInfoServiceLevel
   static tDiaResult getErrorCodeAccessInfoServiceLevel()
   {
      return m_ErrorCodeAccessInfoServiceLevel;
   }

   //! set the error code for AccessInfoSubFuncLevel
   static void setErrorCodeAccessInfoSubFuncLevel( tDiaResult const value )
   {
      DIA_TR_SCOPE();
      DIA_TR_INF( "set m_ErrorCodeAccessInfoSubFuncLevel to %u", value );
      m_ErrorCodeAccessInfoSubFuncLevel = value;
   }

   //! get the error code for AccessInfoSubFuncLevel
   static tDiaResult getErrorCodeAccessInfoSubFuncLevel()
   {
      return m_ErrorCodeAccessInfoSubFuncLevel;
   }

   //! provide the access information for the received diagnostic service (if available, otherwise a nullptr will be returned)
   static const std::shared_ptr<ServiceAccessInfo> getAccessInformationSubFuncLevel()
   {
      return m_accessInfoSubFuncLevel_sp;
   }

   //! set the access information for the received diagnostic service
   static void setAccessInformationServiceLevel( std::shared_ptr<ServiceAccessInfo> accessInfo_sp )
   {
      m_accessInfoServiceLevel_sp = accessInfo_sp;
   }

   //! provide the access information for the received diagnostic service (if available, otherwise nullptr)
   static const std::shared_ptr<ServiceAccessInfo> getAccessInformationServiceLevel()
   {
      return m_accessInfoServiceLevel_sp;
   }

   //! set information about the message to be validated
   static void setDiagnosticRequest( MessageBuffer& request )
   {
      m_diagRequest_p = &request;
   }

   //! provide information about the message to be validated
   static MessageBuffer* getDiagnosticRequest()
   {
      return m_diagRequest_p;
   }

   //! the validation result is delivered via a callback so the action to handle the result is transparent to the validator
   static void setValidationResultCallback( std::function<void ( tDiaResult validationResult )> cbFunc )
   {
      m_OnValidationResultCallbackFunction = cbFunc;
   }

   static bool validationResultCallbackAvailable()
   {
      return( nullptr != m_OnValidationResultCallbackFunction );
   }

   static tDiaResult validateProtocol( Validator const& validator, MessageBuffer const& msg );
   static tDiaResult validateMinimumLength( Validator const& validator, MessageBuffer const& request );
   static tDiaResult validateMaximumLength_0x22( Validator const& validator, MessageBuffer const& request );
   static tDiaResult validateTotalLength_0x14( Validator const& validator, MessageBuffer const& request );
   static tDiaResult validateTotalLength( Validator const& validator, MessageBuffer const& request );
   static tDiaResult validateSecurityAccessAllowedSubFunc( Validator const& validator, MessageBuffer const& msg );
   static tDiaResult validateSecurityAccessAllowedSID( Validator const& validator, MessageBuffer const& msg );
   static tDiaResult validateServiceSupported( Validator const& validator, MessageBuffer const& msg );
   static tDiaResult validateSubFunctionSupported( Validator const& validator, MessageBuffer const& msg );

   //static tDiaResult validateServiceSubFunctionSupported( Validator const& validator, MessageBuffer const& msg );
   static tDiaResult validateServiceSupportedInActiveSession( Validator const& validator, MessageBuffer const& msg );
   static tDiaResult validateSubFunctionSupportedInActiveSession( Validator const& validator, MessageBuffer const& msg );

protected:
   //! notify about the validation result
   virtual void sendValidationResult( tDiaResult f_Result );

protected:
   //! injected callback function used to deliver the validation result
   static std::function<void ( tDiaResult validationResult )> m_OnValidationResultCallbackFunction;
   static uint8_t                                             m_activeSessionID;
   static Session*                                            m_activeSession_p;
   static std::list<std::shared_ptr<security::SecurityLevel>> m_activeSecurityLevels;
   static std::shared_ptr<ServiceAccessInfo>                  m_accessInfoServiceLevel_sp;
   static tDiaResult                                          m_ErrorCodeAccessInfoServiceLevel;
   static std::shared_ptr<ServiceAccessInfo>                  m_accessInfoSubFuncLevel_sp;
   static tDiaResult                                          m_ErrorCodeAccessInfoSubFuncLevel;
   static MessageBuffer*                                      m_diagRequest_p;
};

} // namespace engine

} // namespace dia

#endif /* __INCLUDED_DIA_PLUGIN_ENGINE_VALIDATOR__ */
