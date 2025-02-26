/*!
 * \file       dia_MockInitialize_roe.cpp
 *
 * \brief      Util function for initializing all ROE related mocks
 *
 * \details    Util function for initializing all ROE related mocks
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MockInitialize_roe.h"

#include "dia_MockResponseOnEventManager.h"

namespace dia {

namespace roe {

//! Initialize all function pointers for mocked classes here
void initializeMocks_roe()
{
   setResponseOnEventManagerFunctionPointers
   (
      UTgetInstanceOfResponseOnEventManager,
      UTreleaseInstanceOfResponseOnEventManager
   );
}

} // namespace roe

} // namespace dia
