/*!
 * \file
 *
 * \brief      MOCK implementation for class HashCalcultor
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_HashCalculator.h>

namespace dia {

namespace ukernel {

DIA_IMPL_SINGLETON( HashCalculator )

t_HashCalculatorFP getInstanceOfHashCalculatorFP { HashCalculator::getInstance };
t_voidFP releaseInstanceOfHashCalculatorFP { HashCalculator::deleteInstance };

void setHashCalculatorFunctionPointers
(
   t_HashCalculatorFP getInstanceOfHashCalculator,
   t_voidFP           releaseInstanceOfHashCalculator
)
{
   getInstanceOfHashCalculatorFP     = getInstanceOfHashCalculator;
   releaseInstanceOfHashCalculatorFP = releaseInstanceOfHashCalculator;
}

HashCalculator* getInstanceOfHashCalculator()
{
   return getInstanceOfHashCalculatorFP();
}

void releaseInstanceOfHashCalculator()
{
   releaseInstanceOfHashCalculatorFP();
}

//-----------------------------------------------------------------------------

uint32_t HashCalculator::getHashCode( const std::string& f_String )
{
//   return getHashCode((const uint8_t*) const_cast<std::string&>(str).c_str(), (uint16_t) str.size());

   uint32_t hashValue { DIA_C_U32_HASH_CODE_INITIAL };

   for( uint32_t currentIndex { 0U }; currentIndex < f_String.size(); ++currentIndex )
   {
      hashValue = ( hashValue * DIA_C_U32_HASH_CODE_MAGIC ) + static_cast<uint32_t>( f_String[currentIndex] );
   }

   return hashValue;
}

//-----------------------------------------------------------------------------

uint32_t getHashCodeFromString( const std::string& f_String )
{
   uint32_t        returnValue { 0U };
   HashCalculator* hashCalc { getInstanceOfHashCalculator() };

   if( nullptr != hashCalc )
   {
      returnValue = hashCalc->getHashCode( f_String );
   }
   else
   {
      DIA_TR_ERR( "NO HASH CALCULATOR AVAILABLE TO CALCULATE HASH VALUE" );
   }

   return returnValue;
}

} // namespace ukernel

} // namespace dia
