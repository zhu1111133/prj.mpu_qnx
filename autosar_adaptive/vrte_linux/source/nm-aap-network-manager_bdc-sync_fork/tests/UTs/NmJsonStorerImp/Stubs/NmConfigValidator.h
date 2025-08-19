#ifndef NMCONFIGVALIDATOR_H_INCLUDED
#define NMCONFIGVALIDATOR_H_INCLUDED

#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <ara/core/map.h>
#include <config_types.h>
#include <functional>

#include "gmock/gmock.h"

namespace nm
{
#define CFG_NUMERIC "0123456789"  ///< Defines the macro for valid numeric characters.
#define CFG_HEX "abcdefABCDEF"    ///< Defines the macro for valid hex characters.

class CNmConfigValidator
{
public:
    CNmConfigValidator() {}

    MOCK_CONST_METHOD2(checkValidation, bool(const ara::core::String&, const int32_t));
    MOCK_CONST_METHOD2(checkValidation, bool(const ara::core::String&, const uint32_t));
    MOCK_CONST_METHOD2(checkValidation, bool(const ara::core::String&, const double));
    MOCK_CONST_METHOD2(checkValidation, bool(const ara::core::String&, const ara::core::String&));
    MOCK_CONST_METHOD2(checkValidation, bool(const ara::core::String&, const bool));
    MOCK_CONST_METHOD5(checkValidation, bool(CMachineDesignConfig&,
                                        ara::core::Vector<CNmInstantiationConfig>&,
                                        ara::core::Vector<CUdpNmClusterConfig>&,
                                        CSystemConfig&,
                                        ara::core::Vector<CPncMappingConfig>&));
};

class CNmConfigValidatorExt : public CNmConfigValidator
{
public:
    CNmConfigValidatorExt() : CNmConfigValidator() {}
};

} // namespace nm

#endif
