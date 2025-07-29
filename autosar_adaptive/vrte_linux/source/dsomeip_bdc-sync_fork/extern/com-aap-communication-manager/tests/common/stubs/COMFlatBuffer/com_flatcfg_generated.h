#ifndef FLATBUFFERS_GENERATED_COMFLATCFG_COMFLATBUFFER_H_
#define FLATBUFFERS_GENERATED_COMFLATCFG_COMFLATBUFFER_H_
#include "mocks/COMFlatBuffer/mock_com_flatcfg_generated.h"

#include <gmock/gmock.h>
#include <stdint.h>
#include <string>

namespace flatbuffers {
namespace vrte {

struct COM {
};

}  // namespace vrte
}  // namespace flatbuffers

namespace COMFlatBuffer
{
using TransportLayerProtocolEnum = testing::Mock_TransportLayerProtocolEnum;
using TransportLayerProtocolEnum::TransportLayerProtocolEnum_Tcp;
using TransportLayerProtocolEnum::TransportLayerProtocolEnum_Udp;

using SomeipEventDeployment                             = testing::Mock_SomeipEventDeployment;
using SomeipMethodDeployment                            = testing::Mock_SomeipMethodDeployment;
using SomeipFieldDeployment                             = testing::Mock_SomeipFieldDeployment;
using ServiceInterfaceField                             = testing::Mock_ServiceInterfaceField;
using ServiceInterfaceEvent                             = testing::Mock_ServiceInterfaceEvent;
using EventGroupId                                      = testing::Mock_EventGroupId;
using EventGroup                                        = testing::Mock_EventGroup;
using ServiceInterfaceElementSecureComConfig            = testing::Mock_ServiceInterfaceElementSecureComConfig;
using ComSecOcToCryptoKeySlotMapping                    = testing::Mock_ComSecOcToCryptoKeySlotMapping;
using SecOcSecureComProps                               = testing::Mock_SecOcSecureComProps;
using SomeipServiceInterfaceDeployment                  = testing::Mock_SomeipServiceInterfaceDeployment;
using SomeipServiceInstance                             = testing::Mock_SomeipServiceInstance;
using SomeipServiceVersion                              = testing::Mock_SomeipServiceVersion;
using ServiceInstanceRef                                = testing::Mock_ServiceInstanceRef;
using ISignalTriggering                                 = testing::Mock_ISignalTriggering;
using ISignalTriggeringRef                              = testing::Mock_ISignalTriggeringRef;
using SignalBasedEventElementToISignalTriggeringMapping = testing::Mock_SignalBasedEventElementToISignalTriggeringMapping;
using ServiceInstanceToSignalMapping                    = testing::Mock_ServiceInstanceToSignalMapping;
using SomeipServiceInstanceToMachineMapping             = testing::Mock_SomeipServiceInstanceToMachineMapping;
using SecuredIPdu                                       = testing::Mock_SecuredIPdu;
using PduTriggering                                     = testing::Mock_PduTriggering;
using COMEcuCfg                                         = testing::Mock_COMEcuCfg;

inline const COMFlatBuffer::COMEcuCfg* GetCOMEcuCfg(const void* buf)
{
    return (COMFlatBuffer::COMEcuCfg*)buf;
}
} // namespace COMFlatBuffer

#endif // FLATBUFFERS_GENERATED_COMFLATCFG_COMFLATBUFFER_H_
