/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MockInitialize_props.h"

#include <dia_PropertyManager.h>
#include <dia_MockPropertyManager.h>

namespace dia {

namespace props {

/*
 * Initialize all function pointers for mocked classes of ukernel here
 */
void initializeMocks_props()
{
   setPropertyManagerFunctionPointers
   (
      UTgetInstanceOfPropertyManager,
      UTreleaseInstanceOfPropertyManager
   );
}

} // namespace props

} // namespace dia
