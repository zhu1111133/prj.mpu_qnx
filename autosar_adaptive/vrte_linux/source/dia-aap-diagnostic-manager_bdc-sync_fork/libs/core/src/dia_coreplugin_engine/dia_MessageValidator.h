/*!
 * \file
 *
 * \brief      Validator interface class for message validation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_MESSAGE_VALIDATOR__
#define __INCLUDED_DIA_MESSAGE_VALIDATOR__

#include <dia_core.h>

namespace dia {

namespace engine {

//The validator levels corresponds to the order of validation of requests
constexpr uint8_t VALIDATOR_LEVEL_MANUFACTURER_PERMISSION = 0;     // validator level 0
constexpr uint8_t VALIDATOR_LEVEL_SUPPLIER_PERMISSION     = 1;     // validator level 1
constexpr uint8_t VALIDATOR_LEVEL_REQUEST_CHECK           = 2;     // validator level 2

class MessageBuffer;

class MessageValidator
{
public:
   //! class constructor
   MessageValidator()
   {
   }

   //! class destructor
   virtual ~MessageValidator()
   {
   }

   //! method to be implemented by concrete handlers for processing incoming messages.
   //! Return value of DIA_SUCCESS indicates that the message was handled within the chain of handlers
   //! \param[in] MessageBuffer   -- Reference to MessageBuffer containing Request
   //! \param[in] f_ValidatorLevel-- used to identify the level of validation (Manufacturer, Supplier and other Checks)
   virtual tDiaResult validateMessage( const MessageBuffer& msg, uint8_t const f_ValidatorLevel ) = 0;

   //! method to handle validation-timeout
   virtual void onTimeout() = 0;

   static tDiaResult m_ValidationResult;
};

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_MESSAGE_VALIDATOR__ */
