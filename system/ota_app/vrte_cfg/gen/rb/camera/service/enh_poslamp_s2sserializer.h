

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


#ifndef RB_CAMERA_SERVICE_ENH_POSLAMP_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ENH_POSLAMP_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_bcm_returncode_e.h"
#include "impl_type_lightfaults_e.h"
#include "impl_type_poslampenablestatus.h"
#include "impl_type_switchsts_e.h"
#include "impl_type_poslampreq_s.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_Enh_PosLamp_EventNtf_PosLampSt_Dummy : public ::com::serializer::IS2SSerializer<SwitchSts_E>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const SwitchSts_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Enh_PosLamp_EventNtf_PosLampSt_Dummy : public ::com::serializer::IS2SDeserializer<SwitchSts_E>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, SwitchSts_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>> getS2SEventSerializer_Enh_PosLamp_EventNtf_PosLampSt(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(std::make_unique<S2S_Serialize_Enh_PosLamp_EventNtf_PosLampSt_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>> getS2SEventDeserializer_Enh_PosLamp_EventNtf_PosLampSt(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(std::make_unique<S2S_Deserialize_Enh_PosLamp_EventNtf_PosLampSt_Dummy>());
}

class S2S_Serialize_Enh_PosLamp_EventNotifyPosLampEnableStatus_Dummy : public ::com::serializer::IS2SSerializer<PosLampEnableStatus>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const PosLampEnableStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Enh_PosLamp_EventNotifyPosLampEnableStatus_Dummy : public ::com::serializer::IS2SDeserializer<PosLampEnableStatus>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, PosLampEnableStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<PosLampEnableStatus>> getS2SEventSerializer_Enh_PosLamp_EventNotifyPosLampEnableStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<PosLampEnableStatus>>(std::make_unique<S2S_Serialize_Enh_PosLamp_EventNotifyPosLampEnableStatus_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PosLampEnableStatus>> getS2SEventDeserializer_Enh_PosLamp_EventNotifyPosLampEnableStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PosLampEnableStatus>>(std::make_unique<S2S_Deserialize_Enh_PosLamp_EventNotifyPosLampEnableStatus_Dummy>());
}

class S2S_Serialize_Enh_PosLamp_EventNotifyPosLampFaults_Dummy : public ::com::serializer::IS2SSerializer<LightFaults_E>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const LightFaults_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Enh_PosLamp_EventNotifyPosLampFaults_Dummy : public ::com::serializer::IS2SDeserializer<LightFaults_E>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, LightFaults_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<LightFaults_E>> getS2SEventSerializer_Enh_PosLamp_EventNotifyPosLampFaults(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<LightFaults_E>>(std::make_unique<S2S_Serialize_Enh_PosLamp_EventNotifyPosLampFaults_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<LightFaults_E>> getS2SEventDeserializer_Enh_PosLamp_EventNotifyPosLampFaults(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<LightFaults_E>>(std::make_unique<S2S_Deserialize_Enh_PosLamp_EventNotifyPosLampFaults_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_ENH_POSLAMP_S2S_SERIALIZER_HPP_INCLUDED
