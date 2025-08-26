/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_HashCalculator.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

DIA_IMPL_SINGLETON( HashCalculator )

t_HashCalculatorFP getInstanceOfHashCalculatorFP { HashCalculator::getInstance };
t_voidFP releaseInstanceOfHashCalculatorFP { HashCalculator::deleteInstance };

//-----------------------------------------------------------------------------

void setHashCalculatorFunctionPointers
(
   t_HashCalculatorFP getInstanceOfHashCalculator,
   t_voidFP           releaseInstanceOfHashCalculator
)
{
   getInstanceOfHashCalculatorFP     = getInstanceOfHashCalculator;
   releaseInstanceOfHashCalculatorFP = releaseInstanceOfHashCalculator;
}

//-----------------------------------------------------------------------------

HashCalculator* getInstanceOfHashCalculator()
{
   return getInstanceOfHashCalculatorFP();
}

//-----------------------------------------------------------------------------

void releaseInstanceOfHashCalculator()
{
   releaseInstanceOfHashCalculatorFP();
}

//-----------------------------------------------------------------------------

uint32_t HashCalculator::getHashCode( const std::string& f_string )
{
//   return getHashCode((const uint8_t*) const_cast<std::string&>(str).c_str(), (uint16_t) str.size());

   uint32_t hashValue { DIA_C_U32_HASH_CODE_INITIAL };

   for( uint32_t currentIndex { 0U }; currentIndex < f_string.size(); ++currentIndex )
   {
      hashValue = ( hashValue * DIA_C_U32_HASH_CODE_MAGIC ) + static_cast<uint32_t>( f_string[currentIndex] );
   }

   return hashValue;

//   djb2
//   this algorithm (k=33) was first reported by dan bernstein many years ago in comp.lang.c. another version of this algorithm (now favored by bernstein) uses xor: hash(i) = hash(i - 1) * 33 ^ str[i]; the magic of number 33 (why it works better than many other constants, prime or not) has never been adequately explained.

//       unsigned long
//       hash(unsigned char *str)
//       {
//           unsigned long hash = 5381;
//           int c;
//
//           while (c = *str++)
//               hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
//
//           return hash;
//       }
}

//-----------------------------------------------------------------------------

uint32_t getHashCodeFromString( const std::string& f_string )
{
   uint32_t        returnValue { 0U };
   HashCalculator* hashCalc { getInstanceOfHashCalculator() };

   if( nullptr != hashCalc )
   {
      returnValue = hashCalc->getHashCode( f_string );
   }
   else
   {
      DIA_TR_ERR( "NO HASH CALCULATOR AVAILABLE TO CALCULATE HASH VALUE" );
   }

   return returnValue;
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
