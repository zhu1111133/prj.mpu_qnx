//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SERVICEVALIDATION_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SERVICEVALIDATION_H_INCLUDED

#include <dia_MessageBuffer.h>
#include <dia_IPermissionCheckSupplier.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceListener.h>
#include <ara/core/string.h>

#include <chrono>
#include <condition_variable>
#include <memory>
#include <queue>
#include <thread>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

/**
 * @class
 * @brief Common ServiceValidation class
 */
class ServiceValidation
   : public dia::vrte::rbdiag::diagnosticservices::IUdsServiceListener
{
public:

   /**
    * @brief Constructor
    *
    * @param[in] process_proxy This proxy is used when method of this class request to AA
    * @param[in] ara_diag_instance_specifier This instance specifier is used as argument of method of process_proxy
    */
   ServiceValidation( std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier );

   /**
    * @brief Destructor
    */
   ~ServiceValidation() override;

   /**
    * @brief Service response which is called from AA via proxy
    *
    * @details if this method is called as response of Validation then it calls callPermissionCheckListener<br>
    * if it is called as response of Confirmation then it does not call any function.
    *
    * @param[in] serviceResponse Response of Validate request and Confirmation request
    */
   void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse ) override;

protected:

   /**
    * @brief Common method which requests permission validattion to AA via proxy
    *
    * @details This method calls process() method of m_processProxy with UdsServiceRequestType::Validate and f_MsgBuffer
    *
    * @param[in] f_MsgBuffer Includes UDS message correspond to this validation
    * @retval DIA_FAILED  failed
    * @retval DIA_SUCCESS success
    */
   tDiaResult validatePermissionCheck( engine::MessageBuffer const& f_MsgBuffer );

   /**
    * @brief Common method which requests permission confirmation to AA via proxy
    *
    * @details This method calls process() method of m_processProxy with UdsServiceRequestType::Confirmation and f_ConfirmationStatusType
    *
    * @param[in] f_ConfirmationStatusType  Includes Confirmation Status Type
    * @param[in] f_message_sp  contains meta data
    * @retval DIA_FAILED  failed
    * @retval DIA_SUCCESS success
    */
   tDiaResult confirmPermissionCheck( uint8_t const f_ConfirmationStatusType, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr );

   /**
    * @brief Common Timeout method
    *
    * @details This method calls cancel() method of m_processProxy
    *
    * @retval DIA_FAILED  failed
    * @retval DIA_SUCCESS success
    */
   tDiaResult onTimeoutCommon();

   /**
    * @brief Common Cancel method
    *
    * @details This method calls cancel() method of m_processProxy
    *
    * @return Result of cancelling validataion
    * @retval DIA_FAILED  failed
    * @retval DIA_SUCCESS success
    */
   tDiaResult onCancelCommon();

   /**
    * @brief Abstract method which notifies engine layer of return code
    * @details This method is called from onServiceResponse
    * and it is expected that call of engine::IPermissionCheckXXXListener is implemented in child classes
    *
    * @param[in] retCode Return code this layer return to engine layer
    */
   virtual void callPermissionCheckListener( tDiaResult retCode ) = 0;

   //! \brief Post the CancellationConfirmed Event
   //!
   //! \details Method to post the CancellationConfirmed Event
   void vCancellationConfirmed();

private:

   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> m_processProxy;             /// Proxy for request
   ara::core::String                                                                 m_araDiagInstanceSpecifier; /// Instance specifier for method call of proxy
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SERVICEVALIDATION_H_INCLUDED
