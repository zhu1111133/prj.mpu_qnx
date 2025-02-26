/*!
 * \file
 *
 * \brief      Listener for Validation Result
 *
 * \details    Listener for Validation Result
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_IVALIDATION_RESULT_LISTENER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_IVALIDATION_RESULT_LISTENER_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_MessageBuffer.h>
#include <dia_Listener.h>
#include <dia_Notifier.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

constexpr IID IID_VALIDATION_RESULT_LISTENER = 0x7dfcbd42U;  //

/// @brief IValidationResultListener class
/// @version IValidationResultListener_MAJOR_1
/// @version IValidationResultListener_MINOR_0
class IValidationResultListener
   : public virtual ukernel::Listener
{
   DIA_DECL_INTERFACE_IID( IID_VALIDATION_RESULT_LISTENER )

public:
   //! Validated Request Result
   //!
   //! \param[in] f_validatedRequestResult -- validated request result
   //! \param[in] f_request                -- Request message buffer
   virtual void vOnValidatedRequestResult( const tDiaResult f_validatedRequestResult, MessageBuffer const& f_request ) = 0;

protected:
   //! virtual base class destructor
   ~IValidationResultListener() override
   {
   }
};

/**
 *
 *  \class IValidationResultNotifier
 *
 */
class IValidationResultNotifier
   : public IValidationResultListener,
     public ukernel::Notifier<IValidationResultListener>
{
public:
   DIA_M_ADD_NOTIFIER_TWO_ARG( vOnValidatedRequestResult, const tDiaResult, MessageBuffer const& )
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_IVALIDATION_RESULT_LISTENER_H_INCLUDED
