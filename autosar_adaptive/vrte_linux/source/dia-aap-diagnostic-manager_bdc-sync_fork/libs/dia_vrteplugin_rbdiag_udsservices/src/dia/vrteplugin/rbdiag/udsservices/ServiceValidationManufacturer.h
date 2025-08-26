/*!
 * \file
 *
 * \brief     ServiceValidationManufacturer class header
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_vrteplugin_rbdiag_udsservices
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SERVICEVALIDATIONMANUFACTURER_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SERVICEVALIDATIONMANUFACTURER_H_

#include <dia_MessageBuffer.h>
#include <dia_IPermissionCheckManufacturer.h>
#include <dia/vrteplugin/rbdiag/udsservices/IActivatable.h>
#include <ara/core/string.h>
#include "ServiceValidation.h"

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

/**
 * @class
 *
 * @brief Service Validation for Manufacturer
 */
class ServiceValidationManufacturer
   : public engine::IPermissionCheckManufacturer,
     public IActivatable,
     public ServiceValidation
{
public:

   /**
    * @brief Constructor
    */
   using ServiceValidation::ServiceValidation;

   /**
    * @brief Destructor
    */
   ~ServiceValidationManufacturer() override;

   /**
    * @brief Requests permission validation for Manufacturer to AA
    *
    * @details This method calls common permission validation method in parent class
    *
    * @param[in] f_MsgBuffer Includes UDS message correspond to this validation
    * @retval DIA_FAILED  failed
    * @retval DIA_SUCCESS success
    */
   tDiaResult validatePermissionCheckManufacturer( engine::MessageBuffer const& f_MsgBuffer ) override;

   /**
    * @brief Requests permission confirmation for Manufacturer to AA
    *
    * @details This method calls common permission confirmation method in parent class
    *
    * @param[in] f_ConfirmationStatusType  Includes Confirmation Status Type
    *
    * @retval DIA_FAILED  failed
    * @retval DIA_SUCCESS success
    */
   tDiaResult confirmPermissionCheckManufacturer( uint8_t const f_ConfirmationStatusType ) override;

   /**
    * @brief Activate this class
    *
    * @details This method activates / initializes this class
    *
    * @retval DIA_FAILED  failed
    * @retval DIA_SUCCESS success
    */
   tDiaResult activate() override;

   /**
    * @brief Deactivate this class
    *
    * @details This method deactivates / deinitializes this class
    *
    * @retval DIA_FAILED  failed
    * @retval DIA_SUCCESS success
    */
   tDiaResult deactivate() override;

   /**
    * @brief Timeout method
    *
    * @details This method calls common Timeout method in parent class
    *
    * @retval DIA_FAILED  failed
    * @retval DIA_SUCCESS success
    */
   tDiaResult onTimeout() override;

   /**
    * @brief Cancel method
    *
    * @details This method calls common Cancel method in parent class
    *
    * @return Result of cancelling validataion
    * @retval DIA_FAILED  failed
    * @retval DIA_SUCCESS success
    */
   tDiaResult onCancel() override;

protected:

   /**
    * @brief Notifies engine layer of return code
    *
    * @details This method calls engine::IPermissionCheckManufacturerListener::onPermissionCheckManufacturerResult asynchronously
    *
    * @param[in] retCode Returns the status back to the engine layer when response from ara::com is obtained
    * @note Asynchronous call of the Listener is WorkAround for ara::com limitation
    */
   void callPermissionCheckListener( tDiaResult retCode ) override;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
