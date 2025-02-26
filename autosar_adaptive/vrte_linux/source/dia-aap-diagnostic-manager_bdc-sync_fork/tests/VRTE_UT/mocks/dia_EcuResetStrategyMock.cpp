
#include "dia_IEcuResetListener.h"
#include "dia_EcuResetStrategy.h"
#include <dia_HashCalculator.h>
#include <dia_InterfaceManager.h>

namespace dia {
namespace ecureset {

EcuResetStrategy::EcuResetStrategy ( std::string const& f_name, ResetType f_resetType)
   : ObjectWithUID( f_name ),
     mName(f_name),mResetType(f_resetType)
{
   mUID = ukernel::getHashCodeFromString (mName);
}

//------------------------------------------------------------------------------

EcuResetStrategy::~EcuResetStrategy ( )
{
}

//------------------------------------------------------------------------------

ResetType EcuResetStrategy::getResetType ( ) const
{
   return mResetType;
}

void EcuResetStrategy::notifyEcuResetResult (tDiaResult resultCode, uint8_t resetType , uint8_t powerDownTime)
{
   DIA_TR_SCOPE();
   IEcuResetListener* pListener = nullptr;


   if ((DIA_SUCCESS == ukernel::queryListener<IEcuResetListener>(&pListener)) && pListener)
   {
       if (DIA_SUCCESS == resultCode)
       {
           pListener->vOnEcuResetPositiveUpdate(resetType,powerDownTime );
       }
       else
       {
           pListener->vOnEcuResetNegativeUpdate(DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_CALIBRATION);
       }
   }
   else
   {
       DIA_TR_ERR("EcuResetStrategy::notifyEcuResetResult ---  NULLPTR!!!!");
   }
}
} // namespace ecureset
} // namespace dia
