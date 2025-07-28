#ifndef FLATBUFFERS_GENERATED_COMCLIENTFLATCFG_COMCLIENTFLATBUFFER_H_
#define FLATBUFFERS_GENERATED_COMCLIENTFLATCFG_COMCLIENTFLATBUFFER_H_
#include "mocks/COMClientFlatBuffer/mock_comclient_flatcfg_generated.h"

#include <gmock/gmock.h>
#include <stdint.h>
#include <string>

namespace flatbuffers {
namespace vrte {

struct COMCLIENT {
};

}  // namespace vrte
}  // namespace flatbuffers

namespace COMCLIENTFlatBuffer
{
using COMCLIENTEcuCfg            = testing::Mock_COMCLIENTEcuCfg;
using SomeipDeployment           = testing::Mock_SomeipDeployment;
using IpcDeployment              = testing::Mock_IpcDeployment;
using ProvidedSomeipInstance     = testing::Mock_ProvidedSomeipInstance;
using ProvidedIpcInstance        = testing::Mock_ProvidedIpcInstance;
using RequiredSomeipInstance     = testing::Mock_RequiredSomeipInstance;
using RequiredIpcInstance        = testing::Mock_RequiredIpcInstance;
using SomeipEvent                = testing::Mock_SomeipEvent;
using IpcEvent                   = testing::Mock_IpcEvent;
using SomeipMethod               = testing::Mock_SomeipMethod;
using IpcMethod                  = testing::Mock_IpcMethod;
using SomeipField                = testing::Mock_SomeipField;
using IpcField                   = testing::Mock_IpcField;
using BlacklistVersion           = testing::Mock_BlacklistVersion;
using E2EProtectionProps         = testing::Mock_E2EProtectionProps;
using E2EProfileConfig           = testing::Mock_E2EProfileConfig;
using SignalTriggeringToEventMap = testing::Mock_SignalTriggeringToEventMap;
using ISignalTriggering          = testing::Mock_ISignalTriggering;
using ISignal                    = testing::Mock_ISignal;
using ISignalRefs                = testing::Mock_ISignalRefs;
using ISignalGroup               = testing::Mock_ISignalGroup;
using ISignalIPdu                = testing::Mock_ISignalIPdu;
using ISignalIPduMapping         = testing::Mock_ISignalIPduMapping;
using InstanceSpecifier          = testing::Mock_InstanceSpecifier;

using TransportLayerProtocolEnum = testing::Mock_TransportLayerProtocolEnum;
using DataIdModeEnum             = testing::Mock_DataIdModeEnum;
using ISignalTypeEnum            = testing::Mock_ISignalTypeEnum;
using ByteOrderEnum              = testing::Mock_ByteOrderEnum;
using DeploymentType             = testing::Mock_DeploymentType;

inline const COMCLIENTFlatBuffer::COMCLIENTEcuCfg* GetCOMCLIENTEcuCfg(const void* buf)
{
    return (COMCLIENTFlatBuffer::COMCLIENTEcuCfg*)buf;
}
} // namespace COMCLIENTFlatBuffer

#endif // FLATBUFFERS_GENERATED_COMCLIENTFLATCFG_COMCLIENTFLATBUFFER_H_
