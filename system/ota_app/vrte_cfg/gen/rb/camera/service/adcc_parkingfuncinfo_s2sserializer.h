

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


#ifndef RB_CAMERA_SERVICE_ADCC_PARKINGFUNCINFO_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ADCC_PARKINGFUNCINFO_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_adas_enum_maasts.h"
#include "impl_type_adas_enum_mebsts.h"
#include "impl_type_adas_strt_parkinggenaralinfo.h"
#include "impl_type_adas_strt_vpaselfbuildmapdate.h"
#include "impl_type_adas_strt_advanceparkinginfo.h"
#include "impl_type_adas_strt_aparpainfo.h"
#include "impl_type_adas_strt_mrainfo.h"
#include "impl_type_adas_arr_hpapathdetail.h"
#include "impl_type_adas_strt_hparepalypathinfo.h"
#include "impl_type_adas_strt_hpatrainingpathinfo.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfParkingGenaralInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_ParkingGenaralInfo>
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

class S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfParkingGenaralInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_ParkingGenaralInfo>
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

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ParkingGenaralInfo>> getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfParkingGenaralInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_ParkingGenaralInfo>>(std::make_unique<S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfParkingGenaralInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ParkingGenaralInfo>> getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfParkingGenaralInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_ParkingGenaralInfo>>(std::make_unique<S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfParkingGenaralInfo_Dummy>());
}

class S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfAPARPAInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_APARPAInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_APARPAInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfAPARPAInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_APARPAInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_APARPAInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_APARPAInfo>> getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfAPARPAInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_APARPAInfo>>(std::make_unique<S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfAPARPAInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_APARPAInfo>> getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfAPARPAInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_APARPAInfo>>(std::make_unique<S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfAPARPAInfo_Dummy>());
}

class S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfAdvanceParkingInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_AdvanceParkingInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_AdvanceParkingInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfAdvanceParkingInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_AdvanceParkingInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_AdvanceParkingInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_AdvanceParkingInfo>> getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfAdvanceParkingInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_AdvanceParkingInfo>>(std::make_unique<S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfAdvanceParkingInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_AdvanceParkingInfo>> getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfAdvanceParkingInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_AdvanceParkingInfo>>(std::make_unique<S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfAdvanceParkingInfo_Dummy>());
}

class S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfHPAPathDetail_Dummy : public ::com::serializer::IS2SSerializer<ADAS_arr_HPAPathDetail>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_arr_HPAPathDetail* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfHPAPathDetail_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_arr_HPAPathDetail>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_arr_HPAPathDetail* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_HPAPathDetail>> getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfHPAPathDetail(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_arr_HPAPathDetail>>(std::make_unique<S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfHPAPathDetail_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_HPAPathDetail>> getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfHPAPathDetail(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_arr_HPAPathDetail>>(std::make_unique<S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfHPAPathDetail_Dummy>());
}

class S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfHPATrainigPathInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_HPATrainingPathInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_HPATrainingPathInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfHPATrainigPathInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_HPATrainingPathInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_HPATrainingPathInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HPATrainingPathInfo>> getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfHPATrainigPathInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HPATrainingPathInfo>>(std::make_unique<S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfHPATrainigPathInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HPATrainingPathInfo>> getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfHPATrainigPathInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HPATrainingPathInfo>>(std::make_unique<S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfHPATrainigPathInfo_Dummy>());
}

class S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfVPASelfBuildMapDate_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_VPASelfBuildMapDate>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_VPASelfBuildMapDate* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfVPASelfBuildMapDate_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_VPASelfBuildMapDate>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_VPASelfBuildMapDate* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_VPASelfBuildMapDate>> getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfVPASelfBuildMapDate(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_VPASelfBuildMapDate>>(std::make_unique<S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfVPASelfBuildMapDate_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_VPASelfBuildMapDate>> getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfVPASelfBuildMapDate(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_VPASelfBuildMapDate>>(std::make_unique<S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfVPASelfBuildMapDate_Dummy>());
}

class S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfMRAInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_MRAInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_MRAInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfMRAInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_MRAInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_MRAInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_MRAInfo>> getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfMRAInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_MRAInfo>>(std::make_unique<S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfMRAInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_MRAInfo>> getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfMRAInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_MRAInfo>>(std::make_unique<S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfMRAInfo_Dummy>());
}

class S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfMEBInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_enum_MEBSts>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_enum_MEBSts* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfMEBInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_enum_MEBSts>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_enum_MEBSts* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_MEBSts>> getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfMEBInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_MEBSts>>(std::make_unique<S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfMEBInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_MEBSts>> getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfMEBInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_MEBSts>>(std::make_unique<S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfMEBInfo_Dummy>());
}

class S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfMAAInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_enum_MAASts>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_enum_MAASts* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfMAAInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_enum_MAASts>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_enum_MAASts* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_MAASts>> getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfMAAInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_enum_MAASts>>(std::make_unique<S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfMAAInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_MAASts>> getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfMAAInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_enum_MAASts>>(std::make_unique<S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfMAAInfo_Dummy>());
}

class S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfHPARepalyPathInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_HPARepalyPathInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_HPARepalyPathInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfHPARepalyPathInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_HPARepalyPathInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_HPARepalyPathInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HPARepalyPathInfo>> getS2SEventSerializer_ADCC_ParkingFuncInfo_EventNtfHPARepalyPathInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_HPARepalyPathInfo>>(std::make_unique<S2S_Serialize_ADCC_ParkingFuncInfo_EventNtfHPARepalyPathInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HPARepalyPathInfo>> getS2SEventDeserializer_ADCC_ParkingFuncInfo_EventNtfHPARepalyPathInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_HPARepalyPathInfo>>(std::make_unique<S2S_Deserialize_ADCC_ParkingFuncInfo_EventNtfHPARepalyPathInfo_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_ADCC_PARKINGFUNCINFO_S2S_SERIALIZER_HPP_INCLUDED
