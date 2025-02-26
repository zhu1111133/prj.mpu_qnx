/*!
 * \file
 *
 * \brief   mock listener of IValidationResultListener
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_IMOCK_VALIDATION_RESULT_LISTENER_H_INCLUDED__
#define __DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_IMOCK_VALIDATION_RESULT_LISTENER_H_INCLUDED__

#include "gmock/gmock.h"   // Brings in Google Mock.
#include <dia_IValidationResultListener.h>

namespace dia {

namespace engine {

class IMockValidationResultListener
   : public IValidationResultListener
{
public:
   IMockValidationResultListener()
   {
   }

   virtual ~IMockValidationResultListener()
   {
   }

   MOCK_METHOD2( vOnValidatedRequestResult, void ( const tDiaResult, MessageBuffer const&) );
};

} // namespace engine

} // namespace dia
#endif /* __DIA_PLUGIN_ENGINE_UTESTS_MOCK_DIA_IMOCK_VALIDATION_RESULT_LISTENER_H_INCLUDED__ */
