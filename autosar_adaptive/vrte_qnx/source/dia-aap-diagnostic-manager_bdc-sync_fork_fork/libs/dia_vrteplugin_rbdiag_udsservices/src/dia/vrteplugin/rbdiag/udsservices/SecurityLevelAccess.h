//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SECURITYLEVELACCESS_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SECURITYLEVELACCESS_H_INCLUDED


#include <memory>
#include <ara/core/string.h>

#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceListener.h>

#include <dia_IActivatable.h>
#include <dia_SecurityLevel.h>
#include <dia_SecurityManager.h>


namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class IActivatable_Helper
   : public dia::ukernel::IActivatable
{
public:
   ~IActivatable_Helper() override = default;

   virtual dia::tDiaResult IActivatable_activate()   = 0;
   virtual dia::tDiaResult IActivatable_deactivate() = 0;

   dia::tDiaResult activate() override
   {
      return IActivatable_activate();
   }

   dia::tDiaResult deactivate() override
   {
      return IActivatable_deactivate();
   }
};

class SecurityLevelAccess
   : public security::SecurityLevel,
     public dia::vrte::rbdiag::diagnosticservices::IUdsServiceListener,
     public IActivatable_Helper
{
public:
   SecurityLevelAccess( const std::string& name, std::unique_ptr<security::SecurityLevelConfiguration> config_shared_ptr,
                        std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier );

   ~SecurityLevelAccess() override;

   virtual tDiaResult getSeed() override;

   //! \brief method used to cancelling the request
   //!
   //! \details called when cancelling the request
   virtual void vOnCancel() override;

   void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse ) override;
   tDiaResult IActivatable_activate() override;
   tDiaResult IActivatable_deactivate() override;

   //! method used to deliver a key
   tDiaResult acceptKey( std::vector<uint8_t>& keyValue, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) override;

   //! method used if a key was denied by pre process evaluation
   tDiaResult denyKey( std::vector<uint8_t>& keyValue ) override;

   //! reply of sending key
   virtual void onKeyValidationResult( tDiaResult resultCode );

protected:
   void vFsmCalculateSeed( void* /*pArg*/ ) override;
   void vFsmSendSeed( void* pArg ) override;
   void vFsmEvaluateOperationMode( void* /*pArg*/ ) override;

   //! \brief method used to finish cancelling the request
   //!
   //! \param[in] pArg - (not used)
   //!
   //! \details called when finish cancelling the request
   void vFsmCancelConfirmed( void* pArg ) override;

   //! \brief method used to start cancelling the request
   //!
   //! \param[in] pArg - (not used)
   //!
   //! \details called when start cancelling the request
   void vFsmCancelProcessing( void* pArg ) override;

   //! \brief Check if the cancellation is in progress
   //!
   //! \param[in] pArg - (not used)
   //!
   //! \details Checks if the cancellation is in progress and returns the status in the return value
   //!
   //! \return Whether the cancellation is in progress or not
   //! \retval true  - Cancellation is in progress
   //! \retval false - Cancellation is not in progress
   bool isCanceled( void* pArg ) override;

private:
   void onServiceResponseInternal( const bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse );

   std::unique_ptr<security::SecurityLevelConfiguration> mmap_sec_level_config_ {};
   std::shared_ptr<SecurityLevel> getptr_sec();

   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> processProxy;
   ara::core::String                                                                 ara_diag_instance_specifier_ {};
   uint8_t                                                                           mRequestType;
   bool                                                                              mIsCanceled { false };
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SECURITYLEVELACCESS_H_INCLUDED
