/*!
 * \file
 *
 * \brief      Mock for Factory Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MockFactory.h"
#include <dia_Factory.h>

namespace dia {

namespace ukernel {

DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( MockFactory )

// ----------------------------------------------------------------------------------------------------------------- //

Factory* getInstanceOfFactory()
{
   return MockFactory::getInstance();
}

// ----------------------------------------------------------------------------------------------------------------- //

void releaseInstanceOfFactory()
{
   MockFactory::deleteInstance();
}

// ----------------------------------------------------------------------------------------------------------------- //

// tDiaResult MockFactory::setup()
// {
//    return DIA_SUCCESS;
// }

// ----------------------------------------------------------------------------------------------------------------- //

// tDiaResult MockFactory::tearDown() const
// {
//    return DIA_SUCCESS;
// }

} // namespace ukernel

} // namespace dia
