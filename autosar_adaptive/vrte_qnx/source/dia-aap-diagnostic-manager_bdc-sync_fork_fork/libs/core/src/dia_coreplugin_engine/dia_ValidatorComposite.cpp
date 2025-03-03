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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_ValidatorComposite.h>


namespace dia {

namespace engine {

//-------------------------------------------------------------------------------------------------

tDiaResult ValidatorComposite::validateMessage( const MessageBuffer& f_msg )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   m_isComplete = false;

   if( nullptr != m_ValidationFunc )
   {
      retCode = m_ValidationFunc( f_msg );

      //! \todo: Validator story: m_isComplete needs to be set in m_ValidationFunc. Otherwise the second condition does not have any effect
      if( ( DIA_SUCCESS == retCode ) && ( !m_isComplete ) )
      {
         retCode = subValidateMessage( f_msg );
      }
   }
   else
   {
      retCode = subValidateMessage( f_msg );
   }

   DIA_TR_INF( "Validator \"%s\": result: %s", getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

   return retCode;
}

//-------------------------------------------------------------------------------------------------

tDiaResult ValidatorComposite::subValidateMessage( const MessageBuffer& f_msg )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   for( auto item : m_subValidators )
   {
      // store actual validator -- needed if we get timeout or cancel
      if( item )
      {
         m_activeValidator = item;
         retCode           = item->validateMessage( f_msg );
         DIA_TR_INF( "Validator \"%s\": result: %s", item->getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

         if( DIA_SUCCESS != retCode )
         {
            break;
         }
      }
      else
      {
         DIA_TR_ERR( "subValidator is nullptr" );
         retCode = DIA_E_INVALID_POINTER;
      }
   }

   return retCode;
}

//-------------------------------------------------------------------------------------------------

tDiaResult ValidatorComposite::addValidator( std::shared_ptr<Validator> f_subValidator )
{
   DIA_TR_SCOPE();

   // \todo check to not insert validators multiple times
   DIA_TR_INF( "Adding validator with name = %s", f_subValidator->getName() );
   m_subValidators.push_back( f_subValidator );

   return DIA_SUCCESS;
}

//-------------------------------------------------------------------------------------------------

void ValidatorComposite::onTimeout()
{
   DIA_TR_SCOPE();

   if( nullptr != m_activeValidator )
   {
      m_activeValidator->onTimeout();
   }
   else
   {
      Validator::onTimeout();
   }
}

//-------------------------------------------------------------------------------------------------

void ValidatorComposite::onCancel()
{
   DIA_TR_SCOPE();

   if( nullptr != m_activeValidator )
   {
      m_activeValidator->onCancel();
   }
   else
   {
      Validator::onCancel();
   }
}

//-------------------------------------------------------------------------------------------------

} // namespace engine

} // namespace dia
