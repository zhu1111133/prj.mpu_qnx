// C O P Y R I G H T

#ifndef _MOCK_IRESOURCEGROUPSTATICDATAACCESSOR_HPP_
#define _MOCK_IRESOURCEGROUPSTATICDATAACCESSOR_HPP_

#include <stdint.h>

#include "prd_base/IResourceGroupStaticDataAccessor.hpp"
#include "gmock/gmock.h"

#include "utils/StdReturnType.hpp"

namespace exm
{
namespace testing
{

class Mock_IResourceGroupStaticDataAccessor : public prd::IResourceGroupStaticDataAccessor
{
public:
    MOCK_METHOD2(GetResourceGroup, StdReturnType(uint32_t index, utils::ResourceGroup& rgroup));
    MOCK_METHOD0(GetNumberOfResourceGroups, uint32_t());
    MOCK_METHOD0(GetWindowSize, uint16_t());
};

} // namespace testing
} // namespace exm

#endif
