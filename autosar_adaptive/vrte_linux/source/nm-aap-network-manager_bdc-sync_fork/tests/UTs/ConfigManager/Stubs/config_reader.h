#ifndef CONFIG_READER_H_INCLUDED
#define CONFIG_READER_H_INCLUDED

#include <LogManager.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>
#include <gmock/gmock.h>

namespace nm
{
enum class EErrorCode : uint8_t
{
    ok = 0x00U,
    cannotOpen,
    cannotStartParsing,
    invalidFormat,
};

class CConfigReader
{
public:
    CConfigReader(){}
    virtual ~CConfigReader(){}

    MOCK_METHOD6(loadConfig,
                EErrorCode(const ara::core::String&, CMachineDesignConfig&, ara::core::Vector<CNmInstantiationConfig>&, ara::core::Vector<CUdpNmClusterConfig>&, CSystemConfig&, ara::core::Vector<CPncMappingConfig>&));
};
extern CConfigReader configReader;
} // namespace nm

#endif
