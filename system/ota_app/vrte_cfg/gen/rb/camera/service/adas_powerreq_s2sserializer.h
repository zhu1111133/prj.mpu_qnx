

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


#ifndef RB_CAMERA_SERVICE_ADAS_POWERREQ_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ADAS_POWERREQ_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_adas_highbeamreq.h"
#include "impl_type_adas_rearviewreq.h"
#include "impl_type_adas_turnlightreq.h"
#include "impl_type_adasrpapoweroffreq.h"
#include "impl_type_adas_strt_parkinggenaralinfo.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_ADAS_PowerReq_EventNotifyADASRpaPowerOFFReq_Dummy : public ::com::serializer::IS2SSerializer<ADASRpaPowerOFFReq>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADASRpaPowerOFFReq* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADAS_PowerReq_EventNotifyADASRpaPowerOFFReq_Dummy : public ::com::serializer::IS2SDeserializer<ADASRpaPowerOFFReq>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADASRpaPowerOFFReq* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADASRpaPowerOFFReq>> getS2SEventSerializer_ADAS_PowerReq_EventNotifyADASRpaPowerOFFReq(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADASRpaPowerOFFReq>>(std::make_unique<S2S_Serialize_ADAS_PowerReq_EventNotifyADASRpaPowerOFFReq_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADASRpaPowerOFFReq>> getS2SEventDeserializer_ADAS_PowerReq_EventNotifyADASRpaPowerOFFReq(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADASRpaPowerOFFReq>>(std::make_unique<S2S_Deserialize_ADAS_PowerReq_EventNotifyADASRpaPowerOFFReq_Dummy>());
}

class S2S_Serialize_ADAS_PowerReq_EventNtfParkingGenaralInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_ParkingGenaralInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_ParkingGenaralInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADAS_PowerReq_EventNtfParkingGenaralInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_ParkingGenaralInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_ParkingGenaralInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ParkingGenaralInfo>> getS2SEventSerializer_ADAS_PowerReq_EventNtfParkingGenaralInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ParkingGenaralInfo>>(std::make_unique<S2S_Serialize_ADAS_PowerReq_EventNtfParkingGenaralInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ParkingGenaralInfo>> getS2SEventDeserializer_ADAS_PowerReq_EventNtfParkingGenaralInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ParkingGenaralInfo>>(std::make_unique<S2S_Deserialize_ADAS_PowerReq_EventNtfParkingGenaralInfo_Dummy>());
}

class S2S_Serialize_ADAS_PowerReq_EventNotifyADAS_TurnLightReq_Dummy : public ::com::serializer::IS2SSerializer<ADAS_TurnLightReq>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_TurnLightReq* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADAS_PowerReq_EventNotifyADAS_TurnLightReq_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_TurnLightReq>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_TurnLightReq* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_TurnLightReq>> getS2SEventSerializer_ADAS_PowerReq_EventNotifyADAS_TurnLightReq(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_TurnLightReq>>(std::make_unique<S2S_Serialize_ADAS_PowerReq_EventNotifyADAS_TurnLightReq_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_TurnLightReq>> getS2SEventDeserializer_ADAS_PowerReq_EventNotifyADAS_TurnLightReq(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_TurnLightReq>>(std::make_unique<S2S_Deserialize_ADAS_PowerReq_EventNotifyADAS_TurnLightReq_Dummy>());
}

class S2S_Serialize_ADAS_PowerReq_EventNotifyADAS_HighBeamReq_Dummy : public ::com::serializer::IS2SSerializer<ADAS_HighBeamReq>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_HighBeamReq* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADAS_PowerReq_EventNotifyADAS_HighBeamReq_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_HighBeamReq>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_HighBeamReq* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_HighBeamReq>> getS2SEventSerializer_ADAS_PowerReq_EventNotifyADAS_HighBeamReq(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_HighBeamReq>>(std::make_unique<S2S_Serialize_ADAS_PowerReq_EventNotifyADAS_HighBeamReq_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_HighBeamReq>> getS2SEventDeserializer_ADAS_PowerReq_EventNotifyADAS_HighBeamReq(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_HighBeamReq>>(std::make_unique<S2S_Deserialize_ADAS_PowerReq_EventNotifyADAS_HighBeamReq_Dummy>());
}

class S2S_Serialize_ADAS_PowerReq_EventNotifyADAS_RearViewReq_Dummy : public ::com::serializer::IS2SSerializer<ADAS_RearViewReq>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_RearViewReq* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADAS_PowerReq_EventNotifyADAS_RearViewReq_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_RearViewReq>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_RearViewReq* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_RearViewReq>> getS2SEventSerializer_ADAS_PowerReq_EventNotifyADAS_RearViewReq(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_RearViewReq>>(std::make_unique<S2S_Serialize_ADAS_PowerReq_EventNotifyADAS_RearViewReq_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_RearViewReq>> getS2SEventDeserializer_ADAS_PowerReq_EventNotifyADAS_RearViewReq(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_RearViewReq>>(std::make_unique<S2S_Deserialize_ADAS_PowerReq_EventNotifyADAS_RearViewReq_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_ADAS_POWERREQ_S2S_SERIALIZER_HPP_INCLUDED
