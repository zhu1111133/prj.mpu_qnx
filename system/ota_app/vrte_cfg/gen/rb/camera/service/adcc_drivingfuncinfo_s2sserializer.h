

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


#ifndef RB_CAMERA_SERVICE_ADCC_DRIVINGFUNCINFO_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_DRIVINGFUNCINFO_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_adas_strt_accinfo.h"
#include "impl_type_adas_strt_alcinfo.h"
#include "impl_type_adas_strt_daiinfo.h"
#include "impl_type_adas_strt_essinfo.h"
#include "impl_type_adas_strt_hoddmsinfo.h"
#include "impl_type_adas_strt_icainfo.h"
#include "impl_type_adas_strt_intelligentevasioninfo.h"
#include "impl_type_adas_strt_isliinfo.h"
#include "impl_type_adas_strt_lssinfo.h"
#include "impl_type_adas_strt_trafficsign.h"
#include "impl_type_adas_strt_hnopfunctioninfo.h"
#include "impl_type_adas_struct_nrainfo.h"
#include "impl_type_adas_strt_unopfunctioninfo.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfTrafficSign_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_TrafficSign>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_TrafficSign* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfTrafficSign_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_TrafficSign>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_TrafficSign* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_TrafficSign>> getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfTrafficSign(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_TrafficSign>>(std::make_unique<S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfTrafficSign_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_TrafficSign>> getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfTrafficSign(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_TrafficSign>>(std::make_unique<S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfTrafficSign_Dummy>());
}

class S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfISLIInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_ISLIInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_ISLIInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfISLIInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_ISLIInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_ISLIInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ISLIInfo>> getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfISLIInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ISLIInfo>>(std::make_unique<S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfISLIInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ISLIInfo>> getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfISLIInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ISLIInfo>>(std::make_unique<S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfISLIInfo_Dummy>());
}

class S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfACCInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_ACCInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_ACCInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfACCInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_ACCInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_ACCInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ACCInfo>> getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfACCInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ACCInfo>>(std::make_unique<S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfACCInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ACCInfo>> getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfACCInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ACCInfo>>(std::make_unique<S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfACCInfo_Dummy>());
}

class S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfALCInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_ALCInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_ALCInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfALCInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_ALCInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_ALCInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ALCInfo>> getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfALCInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ALCInfo>>(std::make_unique<S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfALCInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ALCInfo>> getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfALCInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ALCInfo>>(std::make_unique<S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfALCInfo_Dummy>());
}

class S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfICAInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_ICAInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_ICAInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfICAInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_ICAInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_ICAInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ICAInfo>> getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfICAInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ICAInfo>>(std::make_unique<S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfICAInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ICAInfo>> getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfICAInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ICAInfo>>(std::make_unique<S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfICAInfo_Dummy>());
}

class S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfIntelligentEvasionInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_IntelligentEvasionInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_IntelligentEvasionInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfIntelligentEvasionInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_IntelligentEvasionInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_IntelligentEvasionInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_IntelligentEvasionInfo>> getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfIntelligentEvasionInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_IntelligentEvasionInfo>>(std::make_unique<S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfIntelligentEvasionInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_IntelligentEvasionInfo>> getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfIntelligentEvasionInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_IntelligentEvasionInfo>>(std::make_unique<S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfIntelligentEvasionInfo_Dummy>());
}

class S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfHNOPfunctionInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_HNOPfunctionInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_HNOPfunctionInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfHNOPfunctionInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_HNOPfunctionInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_HNOPfunctionInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HNOPfunctionInfo>> getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfHNOPfunctionInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HNOPfunctionInfo>>(std::make_unique<S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfHNOPfunctionInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HNOPfunctionInfo>> getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfHNOPfunctionInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HNOPfunctionInfo>>(std::make_unique<S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfHNOPfunctionInfo_Dummy>());
}

class S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfUNOPfunctionInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_UNOPfunctionInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_UNOPfunctionInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfUNOPfunctionInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_UNOPfunctionInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_UNOPfunctionInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_UNOPfunctionInfo>> getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfUNOPfunctionInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_UNOPfunctionInfo>>(std::make_unique<S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfUNOPfunctionInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_UNOPfunctionInfo>> getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfUNOPfunctionInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_UNOPfunctionInfo>>(std::make_unique<S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfUNOPfunctionInfo_Dummy>());
}

class S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfHodDmsInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_HodDmsInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_HodDmsInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfHodDmsInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_HodDmsInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_HodDmsInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HodDmsInfo>> getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfHodDmsInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HodDmsInfo>>(std::make_unique<S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfHodDmsInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HodDmsInfo>> getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfHodDmsInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HodDmsInfo>>(std::make_unique<S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfHodDmsInfo_Dummy>());
}

class S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfLSSInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_LSSInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_LSSInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfLSSInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_LSSInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_LSSInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_LSSInfo>> getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfLSSInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_LSSInfo>>(std::make_unique<S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfLSSInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_LSSInfo>> getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfLSSInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_LSSInfo>>(std::make_unique<S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfLSSInfo_Dummy>());
}

class S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfESSInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_ESSInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_ESSInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfESSInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_ESSInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_ESSInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ESSInfo>> getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfESSInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ESSInfo>>(std::make_unique<S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfESSInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ESSInfo>> getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfESSInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ESSInfo>>(std::make_unique<S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfESSInfo_Dummy>());
}

class S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfDAIInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_DAIInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_DAIInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfDAIInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_DAIInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_DAIInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_DAIInfo>> getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfDAIInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_DAIInfo>>(std::make_unique<S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfDAIInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_DAIInfo>> getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfDAIInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_DAIInfo>>(std::make_unique<S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfDAIInfo_Dummy>());
}

class S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfNRAInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_struct_NRAInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_struct_NRAInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfNRAInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_struct_NRAInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_struct_NRAInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_struct_NRAInfo>> getS2SEventSerializer_ADCC_DrivingFuncInfo_EventNtfNRAInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_struct_NRAInfo>>(std::make_unique<S2S_Serialize_ADCC_DrivingFuncInfo_EventNtfNRAInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_struct_NRAInfo>> getS2SEventDeserializer_ADCC_DrivingFuncInfo_EventNtfNRAInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_struct_NRAInfo>>(std::make_unique<S2S_Deserialize_ADCC_DrivingFuncInfo_EventNtfNRAInfo_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_ADCC_DRIVINGFUNCINFO_S2S_SERIALIZER_HPP_INCLUDED
