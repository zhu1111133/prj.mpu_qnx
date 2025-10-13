

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/


#ifndef ARA_SM_TRIGGERINOUT_VMSTATE_S2S_SERIALIZER_HPP_INCLUDED
#define ARA_SM_TRIGGERINOUT_VMSTATE_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include <cstdint>
#include "impl_type_string.h"
#include "ara/sm/impl_type_vmclientreporttype.h"
#include "ara/sm/impl_type_vmstatetype.h"
#include "ara/sm/impl_type_vmservernotifydata.h"

namespace ara {
namespace sm {

class S2S_Serialize_TriggerInOut_VmState_Ev_NotifyVMStates_Dummy : public ::com::serializer::IS2SSerializer<ara::sm::VMServerNotifyData>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ara::sm::VMServerNotifyData* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_TriggerInOut_VmState_Ev_NotifyVMStates_Dummy : public ::com::serializer::IS2SDeserializer<ara::sm::VMServerNotifyData>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ara::sm::VMServerNotifyData* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ara::sm::VMServerNotifyData>> getS2SEventSerializer_TriggerInOut_VmState_Ev_NotifyVMStates(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ara::sm::VMServerNotifyData>>(std::make_unique<S2S_Serialize_TriggerInOut_VmState_Ev_NotifyVMStates_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ara::sm::VMServerNotifyData>> getS2SEventDeserializer_TriggerInOut_VmState_Ev_NotifyVMStates(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ara::sm::VMServerNotifyData>>(std::make_unique<S2S_Deserialize_TriggerInOut_VmState_Ev_NotifyVMStates_Dummy>());
}



} // namespace sm
} // namespace ara


#endif // SERVICE_TRIGGERINOUT_VMSTATE_S2S_SERIALIZER_HPP_INCLUDED
