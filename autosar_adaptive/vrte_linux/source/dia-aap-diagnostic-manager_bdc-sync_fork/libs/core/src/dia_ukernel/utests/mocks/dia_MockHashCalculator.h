/*!
 * \file
 *
 * \brief      Mock for dia::ukernel::HashCalculator
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_HASH_CALCULATOR_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_HASH_CALCULATOR_H_INCLUDED

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_HashCalculator.h>

namespace dia {

namespace ukernel {

class MockHashCalculator
   : public HashCalculator
{
public:
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockHashCalculator );

   MOCK_METHOD1( getHashCode, uint32_t( const std::string& str ) );

   static bool preventSingletonCreation;
   static bool useMockSingleton;

protected:
   MockHashCalculator( void )
   {
   }

   virtual ~MockHashCalculator()
   {
   }
};

HashCalculator* UTgetInstanceOfHashCalculator();
void UTreleaseInstanceOfHashCalculator();

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_DIA_MOCK_HASH_CALCULATOR_H_INCLUDED
