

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


#ifndef RB_CAMERA_SERVICE_EHMI_PARKINGUI_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_EHMI_PARKINGUI_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_adas_enum_svssts.h"
#include "impl_type_icc_enum_mraoperationid.h"
#include "impl_type_icc_enum_parkingfuncmodreq.h"
#include "impl_type_icc_strt_vpafcnoperating.h"
#include "impl_type_icc_strt_aparpafcnoperating.h"
#include "impl_type_icc_strt_hpafcnoperating.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_eHMI_ParkingUI_EventNtfParkingFuncModReq_Dummy : public ::com::serializer::IS2SSerializer<ICC_enum_ParkingFuncModReq>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ICC_enum_ParkingFuncModReq* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_eHMI_ParkingUI_EventNtfParkingFuncModReq_Dummy : public ::com::serializer::IS2SDeserializer<ICC_enum_ParkingFuncModReq>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ICC_enum_ParkingFuncModReq* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_enum_ParkingFuncModReq>> getS2SEventSerializer_eHMI_ParkingUI_EventNtfParkingFuncModReq(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_enum_ParkingFuncModReq>>(std::make_unique<S2S_Serialize_eHMI_ParkingUI_EventNtfParkingFuncModReq_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_enum_ParkingFuncModReq>> getS2SEventDeserializer_eHMI_ParkingUI_EventNtfParkingFuncModReq(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_enum_ParkingFuncModReq>>(std::make_unique<S2S_Deserialize_eHMI_ParkingUI_EventNtfParkingFuncModReq_Dummy>());
}

class S2S_Serialize_eHMI_ParkingUI_EventNtfApaRpaFcnOperating_Dummy : public ::com::serializer::IS2SSerializer<ICC_strt_ApaRpaFcnOperating>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ICC_strt_ApaRpaFcnOperating* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_eHMI_ParkingUI_EventNtfApaRpaFcnOperating_Dummy : public ::com::serializer::IS2SDeserializer<ICC_strt_ApaRpaFcnOperating>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ICC_strt_ApaRpaFcnOperating* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_ApaRpaFcnOperating>> getS2SEventSerializer_eHMI_ParkingUI_EventNtfApaRpaFcnOperating(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_ApaRpaFcnOperating>>(std::make_unique<S2S_Serialize_eHMI_ParkingUI_EventNtfApaRpaFcnOperating_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_ApaRpaFcnOperating>> getS2SEventDeserializer_eHMI_ParkingUI_EventNtfApaRpaFcnOperating(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_ApaRpaFcnOperating>>(std::make_unique<S2S_Deserialize_eHMI_ParkingUI_EventNtfApaRpaFcnOperating_Dummy>());
}

class S2S_Serialize_eHMI_ParkingUI_EventNtfHpaFcnOperating_Dummy : public ::com::serializer::IS2SSerializer<ICC_strt_HpaFcnOperating>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ICC_strt_HpaFcnOperating* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_eHMI_ParkingUI_EventNtfHpaFcnOperating_Dummy : public ::com::serializer::IS2SDeserializer<ICC_strt_HpaFcnOperating>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ICC_strt_HpaFcnOperating* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_HpaFcnOperating>> getS2SEventSerializer_eHMI_ParkingUI_EventNtfHpaFcnOperating(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_HpaFcnOperating>>(std::make_unique<S2S_Serialize_eHMI_ParkingUI_EventNtfHpaFcnOperating_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_HpaFcnOperating>> getS2SEventDeserializer_eHMI_ParkingUI_EventNtfHpaFcnOperating(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_HpaFcnOperating>>(std::make_unique<S2S_Deserialize_eHMI_ParkingUI_EventNtfHpaFcnOperating_Dummy>());
}

class S2S_Serialize_eHMI_ParkingUI_EventNtfVpaFcnOperating_Dummy : public ::com::serializer::IS2SSerializer<ICC_strt_VpaFcnOperating>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ICC_strt_VpaFcnOperating* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_eHMI_ParkingUI_EventNtfVpaFcnOperating_Dummy : public ::com::serializer::IS2SDeserializer<ICC_strt_VpaFcnOperating>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ICC_strt_VpaFcnOperating* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_VpaFcnOperating>> getS2SEventSerializer_eHMI_ParkingUI_EventNtfVpaFcnOperating(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_VpaFcnOperating>>(std::make_unique<S2S_Serialize_eHMI_ParkingUI_EventNtfVpaFcnOperating_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_VpaFcnOperating>> getS2SEventDeserializer_eHMI_ParkingUI_EventNtfVpaFcnOperating(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_VpaFcnOperating>>(std::make_unique<S2S_Deserialize_eHMI_ParkingUI_EventNtfVpaFcnOperating_Dummy>());
}

class S2S_Serialize_eHMI_ParkingUI_EventNtfMraFcnOperating_Dummy : public ::com::serializer::IS2SSerializer<ICC_enum_MRAOperationId>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ICC_enum_MRAOperationId* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_eHMI_ParkingUI_EventNtfMraFcnOperating_Dummy : public ::com::serializer::IS2SDeserializer<ICC_enum_MRAOperationId>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ICC_enum_MRAOperationId* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_enum_MRAOperationId>> getS2SEventSerializer_eHMI_ParkingUI_EventNtfMraFcnOperating(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_enum_MRAOperationId>>(std::make_unique<S2S_Serialize_eHMI_ParkingUI_EventNtfMraFcnOperating_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_enum_MRAOperationId>> getS2SEventDeserializer_eHMI_ParkingUI_EventNtfMraFcnOperating(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_enum_MRAOperationId>>(std::make_unique<S2S_Deserialize_eHMI_ParkingUI_EventNtfMraFcnOperating_Dummy>());
}

class S2S_Serialize_eHMI_ParkingUI_EventNtfSVSStatus_Dummy : public ::com::serializer::IS2SSerializer<ADAS_enum_SVSSts>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_enum_SVSSts* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_eHMI_ParkingUI_EventNtfSVSStatus_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_enum_SVSSts>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_enum_SVSSts* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_SVSSts>> getS2SEventSerializer_eHMI_ParkingUI_EventNtfSVSStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_SVSSts>>(std::make_unique<S2S_Serialize_eHMI_ParkingUI_EventNtfSVSStatus_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_SVSSts>> getS2SEventDeserializer_eHMI_ParkingUI_EventNtfSVSStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_SVSSts>>(std::make_unique<S2S_Deserialize_eHMI_ParkingUI_EventNtfSVSStatus_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_EHMI_PARKINGUI_S2S_SERIALIZER_HPP_INCLUDED
