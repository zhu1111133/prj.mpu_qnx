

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


#ifndef RB_CAMERA_SERVICE_BCM_RLS_INFO_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_BCM_RLS_INFO_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_rlsst.h"
#include "impl_type_rlsfltst.h"
#include "impl_type_rlsinfo.h"
#include "impl_type_rlsctrlreqinfo.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_BCM_RLS_Info_EventNotifyRLSInfo_Dummy : public ::com::serializer::IS2SSerializer<RLSInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const RLSInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_RLS_Info_EventNotifyRLSInfo_Dummy : public ::com::serializer::IS2SDeserializer<RLSInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, RLSInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSInfo>> getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSInfo>>(std::make_unique<S2S_Serialize_BCM_RLS_Info_EventNotifyRLSInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSInfo>> getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSInfo>>(std::make_unique<S2S_Deserialize_BCM_RLS_Info_EventNotifyRLSInfo_Dummy>());
}

class S2S_Serialize_BCM_RLS_Info_EventNotifyRLSSt_Dummy : public ::com::serializer::IS2SSerializer<RLSSt>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const RLSSt* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_RLS_Info_EventNotifyRLSSt_Dummy : public ::com::serializer::IS2SDeserializer<RLSSt>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, RLSSt* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSSt>> getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSSt(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSSt>>(std::make_unique<S2S_Serialize_BCM_RLS_Info_EventNotifyRLSSt_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSSt>> getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSSt(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSSt>>(std::make_unique<S2S_Deserialize_BCM_RLS_Info_EventNotifyRLSSt_Dummy>());
}

class S2S_Serialize_BCM_RLS_Info_EventNotifyRLSFltSt_Dummy : public ::com::serializer::IS2SSerializer<RLSFltSt>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const RLSFltSt* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_RLS_Info_EventNotifyRLSFltSt_Dummy : public ::com::serializer::IS2SDeserializer<RLSFltSt>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, RLSFltSt* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSFltSt>> getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSFltSt(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSFltSt>>(std::make_unique<S2S_Serialize_BCM_RLS_Info_EventNotifyRLSFltSt_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSFltSt>> getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSFltSt(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSFltSt>>(std::make_unique<S2S_Deserialize_BCM_RLS_Info_EventNotifyRLSFltSt_Dummy>());
}

class S2S_Serialize_BCM_RLS_Info_EventNotifyRLSCtrlReqInfo_Dummy : public ::com::serializer::IS2SSerializer<RLSCtrlReqInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const RLSCtrlReqInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_RLS_Info_EventNotifyRLSCtrlReqInfo_Dummy : public ::com::serializer::IS2SDeserializer<RLSCtrlReqInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, RLSCtrlReqInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSCtrlReqInfo>> getS2SEventSerializer_BCM_RLS_Info_EventNotifyRLSCtrlReqInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<RLSCtrlReqInfo>>(std::make_unique<S2S_Serialize_BCM_RLS_Info_EventNotifyRLSCtrlReqInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSCtrlReqInfo>> getS2SEventDeserializer_BCM_RLS_Info_EventNotifyRLSCtrlReqInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<RLSCtrlReqInfo>>(std::make_unique<S2S_Deserialize_BCM_RLS_Info_EventNotifyRLSCtrlReqInfo_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_BCM_RLS_INFO_S2S_SERIALIZER_HPP_INCLUDED
