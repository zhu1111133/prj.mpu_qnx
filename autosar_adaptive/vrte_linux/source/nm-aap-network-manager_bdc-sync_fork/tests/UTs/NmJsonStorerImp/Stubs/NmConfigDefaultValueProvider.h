#ifndef NMCONFIGDEFAULTVALUEPROVIDER_H_INCLUDED
#define NMCONFIGDEFAULTVALUEPROVIDER_H_INCLUDED

#include <ara/core/string.h>
#include <ara/core/map.h>
#include <config_types.h>

#include "gmock/gmock.h"

namespace nm
{
class  CNmConfigDefaultValueProvider
{
public:
    MOCK_CONST_METHOD2(getDefaultValue, bool(const ara::core::String&, int32_t&));
    MOCK_CONST_METHOD2(getDefaultValue, bool(const ara::core::String&, uint32_t&));
    MOCK_CONST_METHOD2(getDefaultValue, bool(const ara::core::String&, double&));
    MOCK_CONST_METHOD2(getDefaultValue, bool(const ara::core::String&, bool&));
    MOCK_CONST_METHOD2(getDefaultValue, bool(const ara::core::String&, ara::core::String&));
};
} // namespace nm

#endif
