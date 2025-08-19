/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef FLATCFG_READER_HPP
#define FLATCFG_READER_HPP

#include "mocks/com/someip/Mock_FlatCfgReader.hpp"

namespace com
{
namespace someip
{
namespace testing
{
Mock_FlatCfgReader* MockFlatCfgReader;
}
inline namespace mockin_static
{
class FlatCfgReader
{
public:
    bool prepareServiceInstances()
    {
        return testing::MockFlatCfgReader->prepareServiceInstances();
    }

    std::vector<ServiceDefinition>& getServiceInstances()
    {
        return testing::MockFlatCfgReader->getServiceInstances();
    }
};

} // namespace mockin_static
} // namespace someip
} // namespace com

#endif // FLATCFG_READER_HPP
