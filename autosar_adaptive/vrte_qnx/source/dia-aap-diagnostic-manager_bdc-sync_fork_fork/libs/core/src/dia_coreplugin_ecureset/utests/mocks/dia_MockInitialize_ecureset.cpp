/**
 * \file
 *
 * \brief      contains init functionality for ecureset mock classes
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_MockInitialize_ecureset.h"
#include "dia_MockEcuResetManager.h"

namespace dia {

namespace ecureset {

/*
 * Initialize all function pointers for mocked classes of engine here
 */
void initializeMocks_ecureset()
{
   // initialize mocks of NRCGenerator
   setEcuResetManagerFunctionPointers
   (
      UTgetInstanceOfEcuResetManager,
      UTreleaseInstanceOfEcuResetManager
   );
}

} // namespace ecureset

} // namespace dia
