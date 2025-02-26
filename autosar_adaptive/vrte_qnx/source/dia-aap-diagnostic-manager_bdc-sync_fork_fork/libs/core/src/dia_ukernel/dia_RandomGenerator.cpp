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
// project headers
#include <dia_RandomGenerator.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

t_GetRandomGeneratorFP g_GetInstanceOfRandomGeneratorFP { RandomGenerator::getInstance };
t_ReleaseRandomGeneratorFP g_ReleaseInstanceOfRandomGeneratorFP { RandomGenerator::deleteInstance };

// ----------------------------------------------------------------------------

void setRandomGeneratorFunctionPointers( t_GetRandomGeneratorFP f_GetInstanceOfRandomGenerator, t_ReleaseRandomGeneratorFP f_ReleaseInstanceOfRandomGenerator )
{
   g_GetInstanceOfRandomGeneratorFP     = f_GetInstanceOfRandomGenerator;
   g_ReleaseInstanceOfRandomGeneratorFP = f_ReleaseInstanceOfRandomGenerator;
}

// ----------------------------------------------------------------------------

RandomGenerator* getInstanceOfRandomGenerator()
{
   return g_GetInstanceOfRandomGeneratorFP();
}

// ----------------------------------------------------------------------------

void releaseInstanceOfRandomGenerator()
{
   return g_ReleaseInstanceOfRandomGeneratorFP();
}

// ----------------------------------------------------------------------------

// \todo Check why RandomGenerator::getRandomNumber always returns a constant value but no random number !
uint32_t RandomGenerator::getRandomNumber()
{
   return 0xFFFFFFFFU;
}

// ----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
