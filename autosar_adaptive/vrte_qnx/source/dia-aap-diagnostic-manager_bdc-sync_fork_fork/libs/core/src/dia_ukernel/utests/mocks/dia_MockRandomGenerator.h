/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2013-2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_UCORE_DIA_MOCK_RANDOM_GENERATOR_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_RANDOM_GENERATOR_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_RandomGenerator.h>

namespace dia {

namespace ukernel {

class MockRandomGenerator
   : public RandomGenerator
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockRandomGenerator );

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;


   MockRandomGenerator()
   {
   }

   MOCK_METHOD0( getRandomNumber, uint32_t() );

   virtual ~MockRandomGenerator()
   {
   }
};

RandomGenerator* UTgetInstanceOfRandomGenerator();
void UTreleaseInstanceOfRandomGenerator();

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_DIA_MOCK_RANDOM_GENERATOR_H_INCLUDED
