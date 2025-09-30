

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


#ifndef RB_CAMERA_SERVICE_ICC_AOM_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ICC_AOM_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_enum_aomcommand.h"
#include "impl_type_array_datatype.h"
#include "impl_type_array_renderdata.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_ICC_Aom_EventNotifyADCC_Command_Dummy : public ::com::serializer::IS2SSerializer<Enum_AomCommand>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const Enum_AomCommand* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_Aom_EventNotifyADCC_Command_Dummy : public ::com::serializer::IS2SDeserializer<Enum_AomCommand>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, Enum_AomCommand* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<Enum_AomCommand>> getS2SEventSerializer_ICC_Aom_EventNotifyADCC_Command(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<Enum_AomCommand>>(std::make_unique<S2S_Serialize_ICC_Aom_EventNotifyADCC_Command_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Enum_AomCommand>> getS2SEventDeserializer_ICC_Aom_EventNotifyADCC_Command(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Enum_AomCommand>>(std::make_unique<S2S_Deserialize_ICC_Aom_EventNotifyADCC_Command_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_ICC_AOM_S2S_SERIALIZER_HPP_INCLUDED
