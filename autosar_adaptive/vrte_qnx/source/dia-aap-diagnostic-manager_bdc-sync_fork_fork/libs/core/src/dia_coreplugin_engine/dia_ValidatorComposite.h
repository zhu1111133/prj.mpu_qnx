/*!
 * \file
 *
 * \brief      Base class for diagnostic service validation (multiple steps)
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_DIA_VALIDATOR_COMPOSITE_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_VALIDATOR_COMPOSITE_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_Validator.h>

// 3rd library headers

// C++ standard library headers
#include <list>


namespace dia {

namespace engine {

class ValidatorComposite
   : public Validator
{
public:
   ValidatorComposite() = delete;

   ValidatorComposite( std::string const& f_name )
      : ukernel::Object(),
        Validator( f_name ),
        m_ValidationFunc{ nullptr }
   {
   }

   ~ValidatorComposite() override
   {
      m_subValidators.clear();
   }

   void setValidationFunction( std::function<tDiaResult ( MessageBuffer const& msg )> f_validationFunc )
   {
      m_ValidationFunc = f_validationFunc;
   }

   //! method to be implemented by concrete handlers for processing incoming messages.
   //! Return value of DIA_SUCCESS indicates that the message was handled within the chain of handlers
   //! \param[in] f_msg -- Reference to MessageBuffer containing Request
   tDiaResult validateMessage( const MessageBuffer& f_msg ) override;

   tDiaResult addValidator( std::shared_ptr<Validator> f_subValidator );

   void setIsComplete( bool const f_value )
   {
      m_isComplete = f_value;
   }

   bool getIsComplete() const
   {
      return m_isComplete;
   }

   void onTimeout() override;

   void onCancel() override;

private:

   //! Validate message by sub-validators.
   //!
   //! \param[in] f_msg -- Message which shall be validated
   tDiaResult subValidateMessage( const MessageBuffer& f_msg );

protected:

   //! customizable validation method (optional) to be executed before the sub-validators are executed
   std::function<tDiaResult ( MessageBuffer const& msg )> m_ValidationFunc;
   //! list of sub-validators used to perform the validation
   std::list<std::shared_ptr<Validator>> m_subValidators;
   //! pointer to the actual processing validator (needed in case of a timeout)
   std::shared_ptr<Validator> m_activeValidator { nullptr };
   //! flag to indicate that the validation is done
   bool m_isComplete { false };
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_DIA_VALIDATOR_COMPOSITE_H_INCLUDED
