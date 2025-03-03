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

#include "dia_ValidatorGeneric.h"

namespace dia {

namespace engine {

//---------------------------------------------------------------------------------------------------------------------

ValidatorGeneric::~ValidatorGeneric()
{
   DIA_TR_SCOPE();
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult ValidatorGeneric::validateMessage( MessageBuffer const& msg )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Validator \"%s\": validating diagnostic request", this->getName().c_str() );

   tDiaResult retCode { DIA_E_NOT_AVAILABLE };

   if( nullptr != m_ValidationFunc )
   {
      DIA_TR_INF( "ValidatorGeneric: calling validation function" );
      retCode = m_ValidationFunc( msg );
   }
   else
   {
      DIA_TR_ERR( "ValidatorGeneric: no validation function available" );
   }

   if( ( DIA_SUCCESS != retCode ) && ( DIA_E_VALIDATION_CAN_BE_STOPPED_AFTER_SUCCESS != retCode ) )
   {
      // we assume synchronous operation here
      DIA_TR_ERR( "ValidatorGeneric: validation processing error (code = 0x%08x)", retCode );
      //! \todo: Validator story: dead code needs to be clarified in follow-up story
      //      sendValidationResult(retCode);
   }
//   if( DIA_SUCCESS != retCode )
//   {
//      DIA_TR_INF( "ValidatorGeneric: validation failed (code = 0x%08x)", retCode);
//      sendValidationResult(retCode);
//   }

   return retCode;
}

} // namespace engine

} // namespace dia
