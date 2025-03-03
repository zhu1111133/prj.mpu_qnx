/*!
 * \file
 *
 * \brief      Mock for Factory Class
 *
 * \details
 *
 * \todo try to use one mock factory class for all UTs
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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

} // namespace ukernel

} // namespace dia
