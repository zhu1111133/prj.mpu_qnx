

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


#ifndef RB_CAMERA_SERVICE_ENH_TRUNLIGHT_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ENH_TRUNLIGHT_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_bcm_returncode_e.h"
#include "impl_type_cpdclosedwarning.h"
#include "impl_type_cpdenablestatus.h"
#include "impl_type_flowlampenablestatus.h"
#include "impl_type_lightfaults_e.h"
#include "impl_type_switchsts_e.h"
#include "impl_type_trunsrc_e.h"
#include "impl_type_turnlightreq_s.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_Enh_TrunLight_EventNtf_LHTrunLightSts_Dummy : public ::com::serializer::IS2SSerializer<SwitchSts_E>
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

class S2S_Deserialize_Enh_TrunLight_EventNtf_LHTrunLightSts_Dummy : public ::com::serializer::IS2SDeserializer<SwitchSts_E>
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

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>> getS2SEventSerializer_Enh_TrunLight_EventNtf_LHTrunLightSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(std::make_unique<S2S_Serialize_Enh_TrunLight_EventNtf_LHTrunLightSts_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>> getS2SEventDeserializer_Enh_TrunLight_EventNtf_LHTrunLightSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(std::make_unique<S2S_Deserialize_Enh_TrunLight_EventNtf_LHTrunLightSts_Dummy>());
}

class S2S_Serialize_Enh_TrunLight_EventNtf_RHTrunLightSts_Dummy : public ::com::serializer::IS2SSerializer<SwitchSts_E>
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

class S2S_Deserialize_Enh_TrunLight_EventNtf_RHTrunLightSts_Dummy : public ::com::serializer::IS2SDeserializer<SwitchSts_E>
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

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>> getS2SEventSerializer_Enh_TrunLight_EventNtf_RHTrunLightSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(std::make_unique<S2S_Serialize_Enh_TrunLight_EventNtf_RHTrunLightSts_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>> getS2SEventDeserializer_Enh_TrunLight_EventNtf_RHTrunLightSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(std::make_unique<S2S_Deserialize_Enh_TrunLight_EventNtf_RHTrunLightSts_Dummy>());
}

class S2S_Serialize_Enh_TrunLight_EventNtf_DirectionIndLeft_Dummy : public ::com::serializer::IS2SSerializer<SwitchSts_E>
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

class S2S_Deserialize_Enh_TrunLight_EventNtf_DirectionIndLeft_Dummy : public ::com::serializer::IS2SDeserializer<SwitchSts_E>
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

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>> getS2SEventSerializer_Enh_TrunLight_EventNtf_DirectionIndLeft(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(std::make_unique<S2S_Serialize_Enh_TrunLight_EventNtf_DirectionIndLeft_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>> getS2SEventDeserializer_Enh_TrunLight_EventNtf_DirectionIndLeft(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(std::make_unique<S2S_Deserialize_Enh_TrunLight_EventNtf_DirectionIndLeft_Dummy>());
}

class S2S_Serialize_Enh_TrunLight_EventNtf_DirectionIndRight_Dummy : public ::com::serializer::IS2SSerializer<SwitchSts_E>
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

class S2S_Deserialize_Enh_TrunLight_EventNtf_DirectionIndRight_Dummy : public ::com::serializer::IS2SDeserializer<SwitchSts_E>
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

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>> getS2SEventSerializer_Enh_TrunLight_EventNtf_DirectionIndRight(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(std::make_unique<S2S_Serialize_Enh_TrunLight_EventNtf_DirectionIndRight_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>> getS2SEventDeserializer_Enh_TrunLight_EventNtf_DirectionIndRight(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(std::make_unique<S2S_Deserialize_Enh_TrunLight_EventNtf_DirectionIndRight_Dummy>());
}

class S2S_Serialize_Enh_TrunLight_EventNotifytFlowLampEnableStatus_Dummy : public ::com::serializer::IS2SSerializer<FlowLampEnableStatus>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const FlowLampEnableStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Enh_TrunLight_EventNotifytFlowLampEnableStatus_Dummy : public ::com::serializer::IS2SDeserializer<FlowLampEnableStatus>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, FlowLampEnableStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<FlowLampEnableStatus>> getS2SEventSerializer_Enh_TrunLight_EventNotifytFlowLampEnableStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<FlowLampEnableStatus>>(std::make_unique<S2S_Serialize_Enh_TrunLight_EventNotifytFlowLampEnableStatus_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<FlowLampEnableStatus>> getS2SEventDeserializer_Enh_TrunLight_EventNotifytFlowLampEnableStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<FlowLampEnableStatus>>(std::make_unique<S2S_Deserialize_Enh_TrunLight_EventNotifytFlowLampEnableStatus_Dummy>());
}

class S2S_Serialize_Enh_TrunLight_EventNtf_TrunLightSrc_Dummy : public ::com::serializer::IS2SSerializer<TrunSrc_E>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TrunSrc_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Enh_TrunLight_EventNtf_TrunLightSrc_Dummy : public ::com::serializer::IS2SDeserializer<TrunSrc_E>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TrunSrc_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TrunSrc_E>> getS2SEventSerializer_Enh_TrunLight_EventNtf_TrunLightSrc(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TrunSrc_E>>(std::make_unique<S2S_Serialize_Enh_TrunLight_EventNtf_TrunLightSrc_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TrunSrc_E>> getS2SEventDeserializer_Enh_TrunLight_EventNtf_TrunLightSrc(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TrunSrc_E>>(std::make_unique<S2S_Deserialize_Enh_TrunLight_EventNtf_TrunLightSrc_Dummy>());
}

class S2S_Serialize_Enh_TrunLight_EventNotifyTrunLightFaults_Dummy : public ::com::serializer::IS2SSerializer<LightFaults_E>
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

class S2S_Deserialize_Enh_TrunLight_EventNotifyTrunLightFaults_Dummy : public ::com::serializer::IS2SDeserializer<LightFaults_E>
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

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<LightFaults_E>> getS2SEventSerializer_Enh_TrunLight_EventNotifyTrunLightFaults(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<LightFaults_E>>(std::make_unique<S2S_Serialize_Enh_TrunLight_EventNotifyTrunLightFaults_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<LightFaults_E>> getS2SEventDeserializer_Enh_TrunLight_EventNotifyTrunLightFaults(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<LightFaults_E>>(std::make_unique<S2S_Deserialize_Enh_TrunLight_EventNotifyTrunLightFaults_Dummy>());
}

class S2S_Serialize_Enh_TrunLight_EventNotifyLHTurnLiDrvSts_Dummy : public ::com::serializer::IS2SSerializer<SwitchSts_E>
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

class S2S_Deserialize_Enh_TrunLight_EventNotifyLHTurnLiDrvSts_Dummy : public ::com::serializer::IS2SDeserializer<SwitchSts_E>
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

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>> getS2SEventSerializer_Enh_TrunLight_EventNotifyLHTurnLiDrvSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(std::make_unique<S2S_Serialize_Enh_TrunLight_EventNotifyLHTurnLiDrvSts_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>> getS2SEventDeserializer_Enh_TrunLight_EventNotifyLHTurnLiDrvSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(std::make_unique<S2S_Deserialize_Enh_TrunLight_EventNotifyLHTurnLiDrvSts_Dummy>());
}

class S2S_Serialize_Enh_TrunLight_EventNotifyRHTurnLiDrvSts_Dummy : public ::com::serializer::IS2SSerializer<SwitchSts_E>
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

class S2S_Deserialize_Enh_TrunLight_EventNotifyRHTurnLiDrvSts_Dummy : public ::com::serializer::IS2SDeserializer<SwitchSts_E>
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

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>> getS2SEventSerializer_Enh_TrunLight_EventNotifyRHTurnLiDrvSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<SwitchSts_E>>(std::make_unique<S2S_Serialize_Enh_TrunLight_EventNotifyRHTurnLiDrvSts_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>> getS2SEventDeserializer_Enh_TrunLight_EventNotifyRHTurnLiDrvSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SwitchSts_E>>(std::make_unique<S2S_Deserialize_Enh_TrunLight_EventNotifyRHTurnLiDrvSts_Dummy>());
}

class S2S_Serialize_Enh_TrunLight_EventNotifyCPDClosedWarning_Dummy : public ::com::serializer::IS2SSerializer<CPDClosedWarning>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const CPDClosedWarning* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Enh_TrunLight_EventNotifyCPDClosedWarning_Dummy : public ::com::serializer::IS2SDeserializer<CPDClosedWarning>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, CPDClosedWarning* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<CPDClosedWarning>> getS2SEventSerializer_Enh_TrunLight_EventNotifyCPDClosedWarning(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<CPDClosedWarning>>(std::make_unique<S2S_Serialize_Enh_TrunLight_EventNotifyCPDClosedWarning_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CPDClosedWarning>> getS2SEventDeserializer_Enh_TrunLight_EventNotifyCPDClosedWarning(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CPDClosedWarning>>(std::make_unique<S2S_Deserialize_Enh_TrunLight_EventNotifyCPDClosedWarning_Dummy>());
}

class S2S_Serialize_Enh_TrunLight_EventNotifyCPDEnableStatus_Dummy : public ::com::serializer::IS2SSerializer<CPDEnableStatus>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const CPDEnableStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Enh_TrunLight_EventNotifyCPDEnableStatus_Dummy : public ::com::serializer::IS2SDeserializer<CPDEnableStatus>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, CPDEnableStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<CPDEnableStatus>> getS2SEventSerializer_Enh_TrunLight_EventNotifyCPDEnableStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<CPDEnableStatus>>(std::make_unique<S2S_Serialize_Enh_TrunLight_EventNotifyCPDEnableStatus_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CPDEnableStatus>> getS2SEventDeserializer_Enh_TrunLight_EventNotifyCPDEnableStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CPDEnableStatus>>(std::make_unique<S2S_Deserialize_Enh_TrunLight_EventNotifyCPDEnableStatus_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_ENH_TRUNLIGHT_S2S_SERIALIZER_HPP_INCLUDED
