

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


#ifndef RB_CAMERA_SERVICE_ADCC_DRIVINGHMIENV_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_DRIVINGHMIENV_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_adas_strt_egofusionpose.h"
#include "impl_type_adas_arr_dynamicobjects.h"
#include "impl_type_adas_arr_lanelinedata.h"
#include "impl_type_adas_arr_staticobjects.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_ADCC_DrivingHmiEnv_EventNtfDynamicObjectList_Dummy : public ::com::serializer::IS2SSerializer<ADAS_arr_DynamicObjects>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_arr_DynamicObjects* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingHmiEnv_EventNtfDynamicObjectList_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_arr_DynamicObjects>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_arr_DynamicObjects* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_DynamicObjects>> getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfDynamicObjectList(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_DynamicObjects>>(std::make_unique<S2S_Serialize_ADCC_DrivingHmiEnv_EventNtfDynamicObjectList_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_DynamicObjects>> getS2SEventDeserializer_ADCC_DrivingHmiEnv_EventNtfDynamicObjectList(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_DynamicObjects>>(std::make_unique<S2S_Deserialize_ADCC_DrivingHmiEnv_EventNtfDynamicObjectList_Dummy>());
}

class S2S_Serialize_ADCC_DrivingHmiEnv_EventNtfStaticObjectList_Dummy : public ::com::serializer::IS2SSerializer<ADAS_arr_StaticObjects>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_arr_StaticObjects* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingHmiEnv_EventNtfStaticObjectList_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_arr_StaticObjects>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_arr_StaticObjects* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_StaticObjects>> getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfStaticObjectList(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_StaticObjects>>(std::make_unique<S2S_Serialize_ADCC_DrivingHmiEnv_EventNtfStaticObjectList_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_StaticObjects>> getS2SEventDeserializer_ADCC_DrivingHmiEnv_EventNtfStaticObjectList(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_StaticObjects>>(std::make_unique<S2S_Deserialize_ADCC_DrivingHmiEnv_EventNtfStaticObjectList_Dummy>());
}

class S2S_Serialize_ADCC_DrivingHmiEnv_EventNtfLaneLineList_Dummy : public ::com::serializer::IS2SSerializer<ADAS_arr_LaneLineData>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_arr_LaneLineData* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingHmiEnv_EventNtfLaneLineList_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_arr_LaneLineData>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_arr_LaneLineData* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_LaneLineData>> getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfLaneLineList(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_LaneLineData>>(std::make_unique<S2S_Serialize_ADCC_DrivingHmiEnv_EventNtfLaneLineList_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_LaneLineData>> getS2SEventDeserializer_ADCC_DrivingHmiEnv_EventNtfLaneLineList(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_LaneLineData>>(std::make_unique<S2S_Deserialize_ADCC_DrivingHmiEnv_EventNtfLaneLineList_Dummy>());
}

class S2S_Serialize_ADCC_DrivingHmiEnv_EventNtfEgoFusionPose_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_EgoFusionPose>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_EgoFusionPose* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingHmiEnv_EventNtfEgoFusionPose_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_EgoFusionPose>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_EgoFusionPose* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_EgoFusionPose>> getS2SEventSerializer_ADCC_DrivingHmiEnv_EventNtfEgoFusionPose(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_EgoFusionPose>>(std::make_unique<S2S_Serialize_ADCC_DrivingHmiEnv_EventNtfEgoFusionPose_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_EgoFusionPose>> getS2SEventDeserializer_ADCC_DrivingHmiEnv_EventNtfEgoFusionPose(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_EgoFusionPose>>(std::make_unique<S2S_Deserialize_ADCC_DrivingHmiEnv_EventNtfEgoFusionPose_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_ADCC_DRIVINGHMIENV_S2S_SERIALIZER_HPP_INCLUDED
