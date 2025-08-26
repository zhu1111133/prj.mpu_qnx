/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_persistence_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_PersistenceManager.h>
#include <dia_MockPersistenceManager.h>
#include "dia_MockInitialize_persistence.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace persistence {

/*
 * Initialize all function pointers for mocked classes of dem here
 */
void initializeMocks_persistence()
{
   setPersistenceManagerFunctionPointers
   (
      UTgetInstanceOfPersistenceManager,
      UTreleaseInstanceOfPersistenceManager
   );
}

} // namespace persistence

} // namespace dia
