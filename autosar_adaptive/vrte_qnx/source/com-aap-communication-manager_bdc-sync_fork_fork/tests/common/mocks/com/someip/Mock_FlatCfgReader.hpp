/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_TESTING_MOCK_FLATCFGREADER_HPP
#define COM_SOMEIP_TESTING_MOCK_FLATCFGREADER_HPP

#include "ServiceDefinitionConfig.hpp"

#include <gmock/gmock.h>

namespace com
{
namespace someip
{
namespace testing
{
class Mock_FlatCfgReader
{
public:
    MOCK_METHOD0(prepareServiceInstances, bool());

    MOCK_METHOD0(getServiceInstances, std::vector<ServiceDefinition>&());
};

} // namespace testing
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_TESTING_MOCK_FLATCFGREADER_HPP
