/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_FLATCFG_H
#define MOCK_FLATCFG_H

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"

#include "gmock/gmock.h"

namespace flatcfg
{
namespace testing
{
class Mock_Flatcfg
{
public:
    MOCK_METHOD0(getSwClusterList, ara::core::Result<ara::core::Vector<ara::core::String>>());

    MOCK_METHOD1(load, ara::core::Result<std::shared_ptr<void>>(const ara::core::String& SwClusterName));
};

} // namespace testing
} // namespace flatcfg

#endif /* MOCK_FLATCFG_H */