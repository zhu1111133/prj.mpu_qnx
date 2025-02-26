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
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_RANDOM_GENERATOR_H_INCLUDED
#define DIA_UCORE_RANDOM_GENERATOR_H_INCLUDED

#include <dia_core.h>

namespace dia {

namespace ukernel {

class RandomGenerator
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( RandomGenerator );

public:
   //! class destructor
   virtual ~RandomGenerator() = default;

   //! return random number
   virtual uint32_t getRandomNumber();

protected:
   //! default constructor
   RandomGenerator() = default;
};

RandomGenerator* getInstanceOfRandomGenerator();
void releaseInstanceOfRandomGenerator();

using t_GetRandomGeneratorFP     = RandomGenerator * ( * ) ();
using t_ReleaseRandomGeneratorFP = void ( * ) ();

extern t_GetRandomGeneratorFP     g_GetInstanceOfRandomGeneratorFP;
extern t_ReleaseRandomGeneratorFP g_ReleaseInstanceOfRandomGeneratorFP;

void setRandomGeneratorFunctionPointers(
   t_GetRandomGeneratorFP     getInstanceOfRandomGenerator,
   t_ReleaseRandomGeneratorFP releaseInstanceOfRandomGenerator
   );

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_RANDOM_GENERATOR_H_INCLUDED
