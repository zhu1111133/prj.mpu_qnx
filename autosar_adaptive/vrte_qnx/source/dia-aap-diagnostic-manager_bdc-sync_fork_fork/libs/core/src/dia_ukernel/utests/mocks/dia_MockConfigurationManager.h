/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_CONFIGURATION_MANAGER_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_CONFIGURATION_MANAGER_H_INCLUDED

#include "gmock/gmock.h"
#include <dia_ConfigurationManager.h>

namespace dia {

namespace ukernel {

class MockConfigurationManager
   : public ConfigurationManager
{
public:

   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockConfigurationManager );

   static bool preventSingletonCreation;
   static bool useMockSingleton;

   MOCK_METHOD( std::shared_ptr<ConfigurationItem const> const, queryConfigurationItem, ( std::vector<std::string> const& ), ( const, override ) );
   MOCK_METHOD( tDiaResult, addConfiguration, ( std::string const& f_nameString, std::unique_ptr<Configuration> ), ( override ) );
   MOCK_METHOD( tDiaResult, loadConfigurations, ( ), ( override ) );
   MOCK_METHOD( std::string, getAppendedSubstrings, ( const std::vector<std::string>& ), ( const, override ) );
};

ConfigurationManager* UTgetInstanceOfConfigurationManager();
void UTreleaseInstanceOfConfigurationManager();

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_DIA_MOCK_CONFIGURATION_MANAGER_H_INCLUDED
