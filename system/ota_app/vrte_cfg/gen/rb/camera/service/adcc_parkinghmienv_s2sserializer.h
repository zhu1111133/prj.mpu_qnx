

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


#ifndef RB_CAMERA_SERVICE_ADCC_PARKINGHMIENV_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_PARKINGHMIENV_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_adas_arr_parkingdynamicobjects.h"
#include "impl_type_adas_arr_parkingstaticobjects.h"
#include "impl_type_adas_arr_parkingslot.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_ADCC_ParkingHmiEnv_EventNtfDynamicObjectList_Dummy : public ::com::serializer::IS2SSerializer<ADAS_arr_ParkingDynamicObjects>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_arr_ParkingDynamicObjects* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_ParkingHmiEnv_EventNtfDynamicObjectList_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_arr_ParkingDynamicObjects>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_arr_ParkingDynamicObjects* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_ParkingDynamicObjects>> getS2SEventSerializer_ADCC_ParkingHmiEnv_EventNtfDynamicObjectList(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_ParkingDynamicObjects>>(std::make_unique<S2S_Serialize_ADCC_ParkingHmiEnv_EventNtfDynamicObjectList_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_ParkingDynamicObjects>> getS2SEventDeserializer_ADCC_ParkingHmiEnv_EventNtfDynamicObjectList(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_ParkingDynamicObjects>>(std::make_unique<S2S_Deserialize_ADCC_ParkingHmiEnv_EventNtfDynamicObjectList_Dummy>());
}

class S2S_Serialize_ADCC_ParkingHmiEnv_EventNtfStaticObjectList_Dummy : public ::com::serializer::IS2SSerializer<ADAS_arr_ParkingStaticObjects>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_arr_ParkingStaticObjects* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_ParkingHmiEnv_EventNtfStaticObjectList_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_arr_ParkingStaticObjects>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_arr_ParkingStaticObjects* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_ParkingStaticObjects>> getS2SEventSerializer_ADCC_ParkingHmiEnv_EventNtfStaticObjectList(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_ParkingStaticObjects>>(std::make_unique<S2S_Serialize_ADCC_ParkingHmiEnv_EventNtfStaticObjectList_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_ParkingStaticObjects>> getS2SEventDeserializer_ADCC_ParkingHmiEnv_EventNtfStaticObjectList(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_ParkingStaticObjects>>(std::make_unique<S2S_Deserialize_ADCC_ParkingHmiEnv_EventNtfStaticObjectList_Dummy>());
}

class S2S_Serialize_ADCC_ParkingHmiEnv_EventNtfParkingSlot_Dummy : public ::com::serializer::IS2SSerializer<ADAS_arr_ParkingSlot>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_arr_ParkingSlot* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_ParkingHmiEnv_EventNtfParkingSlot_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_arr_ParkingSlot>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_arr_ParkingSlot* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_ParkingSlot>> getS2SEventSerializer_ADCC_ParkingHmiEnv_EventNtfParkingSlot(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_ParkingSlot>>(std::make_unique<S2S_Serialize_ADCC_ParkingHmiEnv_EventNtfParkingSlot_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_ParkingSlot>> getS2SEventDeserializer_ADCC_ParkingHmiEnv_EventNtfParkingSlot(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_ParkingSlot>>(std::make_unique<S2S_Deserialize_ADCC_ParkingHmiEnv_EventNtfParkingSlot_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_ADCC_PARKINGHMIENV_S2S_SERIALIZER_HPP_INCLUDED
