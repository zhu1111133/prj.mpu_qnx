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
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_RANDOM_GENERATOR_H_INCLUDED
#define DIA_UCORE_RANDOM_GENERATOR_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Singleton.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class RandomGenerator
   : public Singleton<RandomGenerator>
{
   //! Singleton can create this Manager
   friend Singleton;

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
