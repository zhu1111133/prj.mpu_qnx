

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


#ifndef RB_CAMERA_SERVICE_TMS_TEMP_AMB_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_TMS_TEMP_AMB_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_sensorerror.h"
#include "impl_type_tms_rawtemp.h"
#include "impl_type_tms_temp.h"
#include "impl_type_tms_tempf.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_TMS_Temp_Amb_EventNotifyTemp_Dummy : public ::com::serializer::IS2SSerializer<TMS_Temp>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TMS_Temp* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_TMS_Temp_Amb_EventNotifyTemp_Dummy : public ::com::serializer::IS2SDeserializer<TMS_Temp>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TMS_Temp* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TMS_Temp>> getS2SEventSerializer_TMS_Temp_Amb_EventNotifyTemp(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TMS_Temp>>(std::make_unique<S2S_Serialize_TMS_Temp_Amb_EventNotifyTemp_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TMS_Temp>> getS2SEventDeserializer_TMS_Temp_Amb_EventNotifyTemp(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TMS_Temp>>(std::make_unique<S2S_Deserialize_TMS_Temp_Amb_EventNotifyTemp_Dummy>());
}

class S2S_Serialize_TMS_Temp_Amb_EventNotifyTempError_Dummy : public ::com::serializer::IS2SSerializer<SensorError>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const SensorError* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_TMS_Temp_Amb_EventNotifyTempError_Dummy : public ::com::serializer::IS2SDeserializer<SensorError>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, SensorError* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<SensorError>> getS2SEventSerializer_TMS_Temp_Amb_EventNotifyTempError(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<SensorError>>(std::make_unique<S2S_Serialize_TMS_Temp_Amb_EventNotifyTempError_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SensorError>> getS2SEventDeserializer_TMS_Temp_Amb_EventNotifyTempError(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SensorError>>(std::make_unique<S2S_Deserialize_TMS_Temp_Amb_EventNotifyTempError_Dummy>());
}

class S2S_Serialize_TMS_Temp_Amb_EventNotifyRawTemp_Dummy : public ::com::serializer::IS2SSerializer<TMS_RawTemp>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TMS_RawTemp* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_TMS_Temp_Amb_EventNotifyRawTemp_Dummy : public ::com::serializer::IS2SDeserializer<TMS_RawTemp>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TMS_RawTemp* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TMS_RawTemp>> getS2SEventSerializer_TMS_Temp_Amb_EventNotifyRawTemp(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TMS_RawTemp>>(std::make_unique<S2S_Serialize_TMS_Temp_Amb_EventNotifyRawTemp_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TMS_RawTemp>> getS2SEventDeserializer_TMS_Temp_Amb_EventNotifyRawTemp(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TMS_RawTemp>>(std::make_unique<S2S_Deserialize_TMS_Temp_Amb_EventNotifyRawTemp_Dummy>());
}

class S2S_Serialize_TMS_Temp_Amb_EventNotifyTempF_Dummy : public ::com::serializer::IS2SSerializer<TMS_TempF>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TMS_TempF* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_TMS_Temp_Amb_EventNotifyTempF_Dummy : public ::com::serializer::IS2SDeserializer<TMS_TempF>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TMS_TempF* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TMS_TempF>> getS2SEventSerializer_TMS_Temp_Amb_EventNotifyTempF(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TMS_TempF>>(std::make_unique<S2S_Serialize_TMS_Temp_Amb_EventNotifyTempF_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TMS_TempF>> getS2SEventDeserializer_TMS_Temp_Amb_EventNotifyTempF(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TMS_TempF>>(std::make_unique<S2S_Deserialize_TMS_Temp_Amb_EventNotifyTempF_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_TMS_TEMP_AMB_S2S_SERIALIZER_HPP_INCLUDED
