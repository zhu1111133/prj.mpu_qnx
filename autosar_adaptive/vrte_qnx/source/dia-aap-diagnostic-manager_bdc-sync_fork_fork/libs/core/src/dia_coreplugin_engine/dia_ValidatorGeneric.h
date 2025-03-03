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

#ifndef __INCLUDED_DIA_VALIDATOR_GENERIC__
#define __INCLUDED_DIA_VALIDATOR_GENERIC__

#include <dia_core.h>
#include <dia_Validator.h>

namespace dia {

namespace engine {

class ValidatorGeneric
   : public virtual Validator
{
public:
   ValidatorGeneric() = delete;

   ValidatorGeneric( std::string const& f_Name )
      : ukernel::Object(),
        Validator( f_Name ),
        m_ValidationFunc{ nullptr }
   {
   }

   ValidatorGeneric( std::string const& f_Name, std::function<tDiaResult ( MessageBuffer const& msg )> validationFunc )
      : ukernel::Object(),
        Validator( f_Name ),
        m_ValidationFunc{ validationFunc }
   {
   }

   ~ValidatorGeneric() override;

   void setValidationFunction( std::function<tDiaResult ( MessageBuffer const& msg )> f_validationFunc )
   {
      m_ValidationFunc = f_validationFunc;
   }

   //! Method to be implemented by concrete handlers for processing incoming messages. Return value of
   //! DIA_SUCCESS indicates that the message was handled within the chain of handlers.
   //!
   //! \param[in] f_msg -- Message which shall be validated
   //!
   //! \return DIA_SUCCESS in case correct validation
   tDiaResult validateMessage( MessageBuffer const& f_msg ) override;

private:
   std::function<tDiaResult ( MessageBuffer const& msg )> m_ValidationFunc;
};

} // namespace engine

} // namespace dia

#endif /* __INCLUDED_DIA_VALIDATOR_GENERIC__ */
