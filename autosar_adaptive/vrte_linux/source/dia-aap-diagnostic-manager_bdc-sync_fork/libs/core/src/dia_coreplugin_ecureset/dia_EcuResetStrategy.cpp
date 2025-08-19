/*!
 * \file
 *
 * \brief      ECUReset Strategy base class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_IEcuResetListener.h"
#include "dia_EcuResetStrategy.h"
#include <dia_HashCalculator.h>
#include <dia_InterfaceManager.h>

namespace dia {

namespace ecureset {

EcuResetStrategy::EcuResetStrategy( const std::string& f_name, ResetType f_resetType )
   : ObjectWithUID( f_name ),
     std::enable_shared_from_this<EcuResetStrategy>(),
     mName( f_name ),
     mResetType( f_resetType )
{
   mUID = ukernel::getHashCodeFromString( mName );
}

//------------------------------------------------------------------------------

EcuResetStrategy::~EcuResetStrategy()
{
}

//------------------------------------------------------------------------------

ResetType EcuResetStrategy::getResetType() const
{
   return mResetType;
}

void EcuResetStrategy::notifyEcuResetResult( tDiaResult resultCode, uint8_t resetType, uint8_t powerDownTime )
{
   DIA_TR_SCOPE();
   IEcuResetListener* pListener = nullptr;

   if( ( DIA_SUCCESS == ukernel::queryListener<IEcuResetListener>( &pListener ) ) && pListener )
   {
      if( DIA_SUCCESS == resultCode )
      {
         pListener->vOnEcuResetPositiveUpdate( resetType, powerDownTime );
      }
      else
      {
         pListener->vOnEcuResetNegativeUpdate( resultCode );
      }
   }
   else
   {
      DIA_TR_ERR( "queryListener returns nullptr" );
   }
}

} // namespace ecureset

} // namespace dia
