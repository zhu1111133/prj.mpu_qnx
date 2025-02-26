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
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PERSISTENCE_UTESTS_MOCKS_DIA_MOCK_PERSISTENCE_MODULE_FILE_H_INCLUDED
#define DIA_PLUGIN_PERSISTENCE_UTESTS_MOCKS_DIA_MOCK_PERSISTENCE_MODULE_FILE_H_INCLUDED
// project headers
#include <dia_PersistenceModuleFile.h>

// 3rd library headers
#include "gmock/gmock.h"

// C++ standard library headers


namespace dia {

namespace persistence {

// ----------------------------------------------------------------------------------------------------------------- //

class MockPersistenceModuleFile
   : public PersistenceModuleFile
{
public:
   MockPersistenceModuleFile()
   {
   }

   ~MockPersistenceModuleFile() override
   {
   }

   //mock methods
   MOCK_METHOD2( persist, tDiaResult( std::vector<uint8_t> const&, const std::string& ) );
   MOCK_METHOD2( restore, tDiaResult( std::vector<uint8_t>&, const std::string& ) );
};

} // namespace persistence

} // namespace dia

#endif // DIA_PLUGIN_PERSISTENCE_UTESTS_MOCKS_DIA_MOCK_PERSISTENCE_MODULE_FILE_H_INCLUDED