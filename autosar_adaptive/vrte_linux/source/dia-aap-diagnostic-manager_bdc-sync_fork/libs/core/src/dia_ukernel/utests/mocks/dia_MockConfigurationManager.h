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

   MOCK_CONST_METHOD1( queryConfigurationItem, std::shared_ptr<ConfigurationItem const> const ( std::vector<std::string> const& ) );
   MOCK_METHOD2( addConfiguration, tDiaResult( std::string const&, Configuration* ) );
   MOCK_METHOD0( loadConfigurations, tDiaResult() );
   MOCK_CONST_METHOD1( getAppendedSubstrings, std::string( std::vector<std::string> const& ) );
};

ConfigurationManager* UTgetInstanceOfConfigurationManager();
void UTreleaseInstanceOfConfigurationManager();

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_DIA_MOCK_CONFIGURATION_MANAGER_H_INCLUDED
