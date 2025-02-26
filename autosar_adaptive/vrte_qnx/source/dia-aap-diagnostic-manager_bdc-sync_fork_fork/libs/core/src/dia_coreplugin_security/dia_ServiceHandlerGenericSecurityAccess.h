/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_SECURITY_DIA_SERVICE_HANDLER_GENERIC_SECURITY_ACCESS_H_INCLUDED
#define DIA_PLUGIN_SECURITY_DIA_SERVICE_HANDLER_GENERIC_SECURITY_ACCESS_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_ISecurityManagerListener.h>
#include <dia_LookupKey.h>

namespace dia {

namespace security {

class SecurityLevel;

class ServiceHandlerGenericSecurityAccess
   : public engine::ServiceHandlerUDSWithSPR,
     public security::ISecurityManagerListenerImpl
{
   DECL_DEFAULT_CONSTRUCTOR_AND_DESTRUCTOR( ServiceHandlerGenericSecurityAccess );
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericSecurityAccess );

public:
   //! process the received request
   void vProcessRequest( std::vector<tArgsType> const& f_VecArgs ) override;

   //! return the lookup keys for service requests processed by this handler
   tDiaResult makeLookupKeys( std::vector<engine::LookupKey*>& f_Keys ) override;

   //! implementation for timeout notifications (initiates negative response 0x22)
   void vOnTimeout() override;

   //! \brief Cancel the request
   //!
   //! \details called when cancelling the request
   void vOnCancel() override;

   static void onSeedResult( tDiaResult& f_ResultCode, const std::vector<uint8_t>& f_SedValue, const security::SecurityLevel& f_SecLevel );

   static void onKeyValidationResult( tDiaResult f_ResultCode, const security::SecurityLevel& f_SecLevel );

   //! \brief Cancellation confirmed notification
   //!
   //! \param[in] secLevel - SecurityLevel
   //!
   //! \details there was an service processing cancellation confirmed of the given secLevel
   static void onCancellationConfirmed( const security::SecurityLevel& f_SecLevel );

protected:
   //! initialize processing
   virtual void reset();

   //! validate the data of the security access, e.g. for valid length, seed or key request ...
   virtual tDiaResult validateRequest( const std::vector<uint8_t>& f_Data );

protected:
   static ServiceHandlerGenericSecurityAccess* mpInstance;                           //!< pointer to the active service handler
   uint8_t                                     mLevelID { 0x00U };                   //!< level identifier
   bool                                        mIsSeedRequest { false };             //!< flag to indicate whether a validated request refers to a seed or key request
   bool                                        mIsWaitingForSeed { false };          //!< flag to indicate that a seed was requested but the response is pending
   bool                                        mIsWaitingForKeyValidation { false }; //!< flag to indicate that a key was sent but the validation result is pending
   bool                                        mIsWaitingForCancellation { false };  //!< flag to indicate that cancellation was requested but the response is pending
};

} // namespace security

} // namespace dia
#endif // DIA_PLUGIN_SECURITY_DIA_SERVICE_HANDLER_GENERIC_SECURITY_ACCESS_H_INCLUDED
