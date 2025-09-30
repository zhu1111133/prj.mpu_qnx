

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


#ifndef RB_CAMERA_SERVICE_ENH_TURNLIGHTSW_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ENH_TURNLIGHTSW_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_turnlightswsts_e.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_Enh_TurnLightSW_EventNotifyLTurnSWStatus_Dummy : public ::com::serializer::IS2SSerializer<TurnLightSWSts_E>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TurnLightSWSts_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Enh_TurnLightSW_EventNotifyLTurnSWStatus_Dummy : public ::com::serializer::IS2SDeserializer<TurnLightSWSts_E>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TurnLightSWSts_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>> getS2SEventSerializer_Enh_TurnLightSW_EventNotifyLTurnSWStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>>(std::make_unique<S2S_Serialize_Enh_TurnLightSW_EventNotifyLTurnSWStatus_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TurnLightSWSts_E>> getS2SEventDeserializer_Enh_TurnLightSW_EventNotifyLTurnSWStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TurnLightSWSts_E>>(std::make_unique<S2S_Deserialize_Enh_TurnLightSW_EventNotifyLTurnSWStatus_Dummy>());
}

class S2S_Serialize_Enh_TurnLightSW_EventNotifyRTurnSWStatus_Dummy : public ::com::serializer::IS2SSerializer<TurnLightSWSts_E>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TurnLightSWSts_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Enh_TurnLightSW_EventNotifyRTurnSWStatus_Dummy : public ::com::serializer::IS2SDeserializer<TurnLightSWSts_E>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TurnLightSWSts_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>> getS2SEventSerializer_Enh_TurnLightSW_EventNotifyRTurnSWStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>>(std::make_unique<S2S_Serialize_Enh_TurnLightSW_EventNotifyRTurnSWStatus_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TurnLightSWSts_E>> getS2SEventDeserializer_Enh_TurnLightSW_EventNotifyRTurnSWStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TurnLightSWSts_E>>(std::make_unique<S2S_Deserialize_Enh_TurnLightSW_EventNotifyRTurnSWStatus_Dummy>());
}

class S2S_Serialize_Enh_TurnLightSW_EventNotifyHazardSWStatus_Dummy : public ::com::serializer::IS2SSerializer<TurnLightSWSts_E>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TurnLightSWSts_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Enh_TurnLightSW_EventNotifyHazardSWStatus_Dummy : public ::com::serializer::IS2SDeserializer<TurnLightSWSts_E>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TurnLightSWSts_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>> getS2SEventSerializer_Enh_TurnLightSW_EventNotifyHazardSWStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TurnLightSWSts_E>>(std::make_unique<S2S_Serialize_Enh_TurnLightSW_EventNotifyHazardSWStatus_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TurnLightSWSts_E>> getS2SEventDeserializer_Enh_TurnLightSW_EventNotifyHazardSWStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TurnLightSWSts_E>>(std::make_unique<S2S_Deserialize_Enh_TurnLightSW_EventNotifyHazardSWStatus_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_ENH_TURNLIGHTSW_S2S_SERIALIZER_HPP_INCLUDED
