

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


#ifndef RB_CAMERA_SERVICE_VCU_ACU_STS_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_VCU_ACU_STS_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_acucrashoutputsts.h"
#include "impl_type_aculateralacceleration.h"
#include "impl_type_aculongitudinalacceleration.h"
#include "impl_type_acuyawrate.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_VCU_ACU_Sts_EventNotifyLateralAcceleration_Dummy : public ::com::serializer::IS2SSerializer<ACULateralAcceleration>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ACULateralAcceleration* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_VCU_ACU_Sts_EventNotifyLateralAcceleration_Dummy : public ::com::serializer::IS2SDeserializer<ACULateralAcceleration>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ACULateralAcceleration* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACULateralAcceleration>> getS2SEventSerializer_VCU_ACU_Sts_EventNotifyLateralAcceleration(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACULateralAcceleration>>(std::make_unique<S2S_Serialize_VCU_ACU_Sts_EventNotifyLateralAcceleration_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACULateralAcceleration>> getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyLateralAcceleration(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACULateralAcceleration>>(std::make_unique<S2S_Deserialize_VCU_ACU_Sts_EventNotifyLateralAcceleration_Dummy>());
}

class S2S_Serialize_VCU_ACU_Sts_EventNotifyLongitudinalAcceleration_Dummy : public ::com::serializer::IS2SSerializer<ACULongitudinalAcceleration>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ACULongitudinalAcceleration* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_VCU_ACU_Sts_EventNotifyLongitudinalAcceleration_Dummy : public ::com::serializer::IS2SDeserializer<ACULongitudinalAcceleration>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ACULongitudinalAcceleration* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACULongitudinalAcceleration>> getS2SEventSerializer_VCU_ACU_Sts_EventNotifyLongitudinalAcceleration(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACULongitudinalAcceleration>>(std::make_unique<S2S_Serialize_VCU_ACU_Sts_EventNotifyLongitudinalAcceleration_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACULongitudinalAcceleration>> getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyLongitudinalAcceleration(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACULongitudinalAcceleration>>(std::make_unique<S2S_Deserialize_VCU_ACU_Sts_EventNotifyLongitudinalAcceleration_Dummy>());
}

class S2S_Serialize_VCU_ACU_Sts_EventNotifyYawRate_Dummy : public ::com::serializer::IS2SSerializer<ACUYawRate>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ACUYawRate* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_VCU_ACU_Sts_EventNotifyYawRate_Dummy : public ::com::serializer::IS2SDeserializer<ACUYawRate>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ACUYawRate* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACUYawRate>> getS2SEventSerializer_VCU_ACU_Sts_EventNotifyYawRate(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACUYawRate>>(std::make_unique<S2S_Serialize_VCU_ACU_Sts_EventNotifyYawRate_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACUYawRate>> getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyYawRate(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACUYawRate>>(std::make_unique<S2S_Deserialize_VCU_ACU_Sts_EventNotifyYawRate_Dummy>());
}

class S2S_Serialize_VCU_ACU_Sts_EventNotifyCrashOutputSts_Dummy : public ::com::serializer::IS2SSerializer<ACUCrashOutputSts>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ACUCrashOutputSts* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_VCU_ACU_Sts_EventNotifyCrashOutputSts_Dummy : public ::com::serializer::IS2SDeserializer<ACUCrashOutputSts>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ACUCrashOutputSts* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACUCrashOutputSts>> getS2SEventSerializer_VCU_ACU_Sts_EventNotifyCrashOutputSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ACUCrashOutputSts>>(std::make_unique<S2S_Serialize_VCU_ACU_Sts_EventNotifyCrashOutputSts_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACUCrashOutputSts>> getS2SEventDeserializer_VCU_ACU_Sts_EventNotifyCrashOutputSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ACUCrashOutputSts>>(std::make_unique<S2S_Deserialize_VCU_ACU_Sts_EventNotifyCrashOutputSts_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_VCU_ACU_STS_S2S_SERIALIZER_HPP_INCLUDED
