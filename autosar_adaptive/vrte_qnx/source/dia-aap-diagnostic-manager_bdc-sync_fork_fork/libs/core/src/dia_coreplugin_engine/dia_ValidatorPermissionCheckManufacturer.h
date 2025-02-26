/*!
 * \file
 *
 * \brief      Manufacturer Permission Check Validator
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_VALIDATOR_PERMISSION_CHECK_MANUFACTURER__
#define __INCLUDED_DIA_VALIDATOR_PERMISSION_CHECK_MANUFACTURER__

#include <dia_core.h>
#include <dia_Validator.h>
#include "dia_IPermissionCheckManufacturerListener.h"
#include "dia_IPermissionCheckManufacturer.h"

namespace dia {

namespace engine {

class ValidatorPermissionCheckManufacturer
   : public Validator,
     public IPermissionCheckManufacturerListener
{
public:
   ValidatorPermissionCheckManufacturer() = delete;

   ValidatorPermissionCheckManufacturer( std::string const& f_Name )
      : ukernel::Object(),
        ukernel::Listener(),
        Validator( f_Name ),
        engine::IPermissionCheckManufacturerListener()
   {
   }

   ~ValidatorPermissionCheckManufacturer() override;

   //! method to be implemented by concrete handlers for processing incoming messages. Return value of
   //! DIA_SUCCESS indicates that the message was handled within the chain of handlers
   tDiaResult validateMessage( MessageBuffer const& msg ) override;

   //! method overridden from listener, triggered when the result of the Manufacturer Permission Check is sent
   void onPermissionCheckManufacturerResult( tDiaResult const f_Response ) override;

   //! method to handle validation-timeout
   void onTimeout() override;

   //! method to handle validation-cancel
   void onCancel() override;

protected:
   //!method to send confirmation back to Application after Permission check validation
   virtual void confirmPermissionCheck( uint8_t f_ConfResult, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr );
   void sendValidationResult( tDiaResult f_Result ) override;
};

} // namespace engine

} // namespace dia

#endif /* __INCLUDED_DIA_VALIDATOR_PERMISSION_CHECK_MANUFACTURER__ */
