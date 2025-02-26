/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_ENGINE_DIA_MOCK_VALIDATOR_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_MOCK_VALIDATOR_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_Validator.h>

namespace dia {

namespace engine {

class MockValidator
   : public Validator
{
public:
   MockValidator( std::string const& f_name )
      : Validator( f_name )
   {
   }

   virtual tDiaResult validateMessage( const MessageBuffer& )
   {
      return DIA_SUCCESS;
   }

   MOCK_METHOD0( onTimeout, void() );
   MOCK_METHOD0( onCancel, void() );
};

} // namespace engine

} // namespace dia
#endif // DIA_PLUGIN_ENGINE_DIA_MOCK_VALIDATOR_H_INCLUDED
