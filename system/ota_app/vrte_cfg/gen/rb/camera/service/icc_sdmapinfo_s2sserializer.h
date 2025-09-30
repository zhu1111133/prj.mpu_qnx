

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


#ifndef RB_CAMERA_SERVICE_ICC_SDMAPINFO_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ICC_SDMAPINFO_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_adas_strt_sdmapinfo_international.h"
#include "impl_type_struct_noa_sdmaplonginfo.h"
#include "impl_type_struct_noa_sdmapmetainfo.h"
#include "impl_type_struct_noa_sdmapposinfo.h"
#include "impl_type_struct_noa_sdmapsegmentinfo.h"
#include "impl_type_struct_noa_sdmapshortinfo.h"
#include "impl_type_struct_noa_sdmapstubinfo.h"
#include "impl_type_icc_strt_sdmaplaneinfo.h"
#include "impl_type_adas_strt_sdmapinfo.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_ICC_SDmapInfo_EventNtfSDmapInfo_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_SDmapInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_SDmapInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_SDmapInfo_EventNtfSDmapInfo_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_SDmapInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_SDmapInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_SDmapInfo>> getS2SEventSerializer_ICC_SDmapInfo_EventNtfSDmapInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_SDmapInfo>>(std::make_unique<S2S_Serialize_ICC_SDmapInfo_EventNtfSDmapInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_SDmapInfo>> getS2SEventDeserializer_ICC_SDmapInfo_EventNtfSDmapInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_SDmapInfo>>(std::make_unique<S2S_Deserialize_ICC_SDmapInfo_EventNtfSDmapInfo_Dummy>());
}

class S2S_Serialize_ICC_SDmapInfo_EventNotifyNOA_SDMapPosInfo_Dummy : public ::com::serializer::IS2SSerializer<Struct_NOA_SDMapPosInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const Struct_NOA_SDMapPosInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_SDmapInfo_EventNotifyNOA_SDMapPosInfo_Dummy : public ::com::serializer::IS2SDeserializer<Struct_NOA_SDMapPosInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, Struct_NOA_SDMapPosInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapPosInfo>> getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapPosInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapPosInfo>>(std::make_unique<S2S_Serialize_ICC_SDmapInfo_EventNotifyNOA_SDMapPosInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapPosInfo>> getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapPosInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapPosInfo>>(std::make_unique<S2S_Deserialize_ICC_SDmapInfo_EventNotifyNOA_SDMapPosInfo_Dummy>());
}

class S2S_Serialize_ICC_SDmapInfo_EventNotifyNOA_SDMapStubInfo_Dummy : public ::com::serializer::IS2SSerializer<Struct_NOA_SDMapStubInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const Struct_NOA_SDMapStubInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_SDmapInfo_EventNotifyNOA_SDMapStubInfo_Dummy : public ::com::serializer::IS2SDeserializer<Struct_NOA_SDMapStubInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, Struct_NOA_SDMapStubInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapStubInfo>> getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapStubInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapStubInfo>>(std::make_unique<S2S_Serialize_ICC_SDmapInfo_EventNotifyNOA_SDMapStubInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapStubInfo>> getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapStubInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapStubInfo>>(std::make_unique<S2S_Deserialize_ICC_SDmapInfo_EventNotifyNOA_SDMapStubInfo_Dummy>());
}

class S2S_Serialize_ICC_SDmapInfo_EventNotifyNOA_SDMapSegmentInfo_Dummy : public ::com::serializer::IS2SSerializer<Struct_NOA_SDMapSegmentInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const Struct_NOA_SDMapSegmentInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_SDmapInfo_EventNotifyNOA_SDMapSegmentInfo_Dummy : public ::com::serializer::IS2SDeserializer<Struct_NOA_SDMapSegmentInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, Struct_NOA_SDMapSegmentInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapSegmentInfo>> getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapSegmentInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapSegmentInfo>>(std::make_unique<S2S_Serialize_ICC_SDmapInfo_EventNotifyNOA_SDMapSegmentInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapSegmentInfo>> getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapSegmentInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapSegmentInfo>>(std::make_unique<S2S_Deserialize_ICC_SDmapInfo_EventNotifyNOA_SDMapSegmentInfo_Dummy>());
}

class S2S_Serialize_ICC_SDmapInfo_EventNotifyNOA_SDMapShortInfo_Dummy : public ::com::serializer::IS2SSerializer<Struct_NOA_SDMapShortInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const Struct_NOA_SDMapShortInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_SDmapInfo_EventNotifyNOA_SDMapShortInfo_Dummy : public ::com::serializer::IS2SDeserializer<Struct_NOA_SDMapShortInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, Struct_NOA_SDMapShortInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapShortInfo>> getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapShortInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapShortInfo>>(std::make_unique<S2S_Serialize_ICC_SDmapInfo_EventNotifyNOA_SDMapShortInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapShortInfo>> getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapShortInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapShortInfo>>(std::make_unique<S2S_Deserialize_ICC_SDmapInfo_EventNotifyNOA_SDMapShortInfo_Dummy>());
}

class S2S_Serialize_ICC_SDmapInfo_EventNotifyNOA_SDMapLongInfo_Dummy : public ::com::serializer::IS2SSerializer<Struct_NOA_SDMapLongInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const Struct_NOA_SDMapLongInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_SDmapInfo_EventNotifyNOA_SDMapLongInfo_Dummy : public ::com::serializer::IS2SDeserializer<Struct_NOA_SDMapLongInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, Struct_NOA_SDMapLongInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapLongInfo>> getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapLongInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapLongInfo>>(std::make_unique<S2S_Serialize_ICC_SDmapInfo_EventNotifyNOA_SDMapLongInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapLongInfo>> getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapLongInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapLongInfo>>(std::make_unique<S2S_Deserialize_ICC_SDmapInfo_EventNotifyNOA_SDMapLongInfo_Dummy>());
}

class S2S_Serialize_ICC_SDmapInfo_EventNotifyNOA_SDMapMetaInfo_Dummy : public ::com::serializer::IS2SSerializer<Struct_NOA_SDMapMetaInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const Struct_NOA_SDMapMetaInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_SDmapInfo_EventNotifyNOA_SDMapMetaInfo_Dummy : public ::com::serializer::IS2SDeserializer<Struct_NOA_SDMapMetaInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, Struct_NOA_SDMapMetaInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapMetaInfo>> getS2SEventSerializer_ICC_SDmapInfo_EventNotifyNOA_SDMapMetaInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NOA_SDMapMetaInfo>>(std::make_unique<S2S_Serialize_ICC_SDmapInfo_EventNotifyNOA_SDMapMetaInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapMetaInfo>> getS2SEventDeserializer_ICC_SDmapInfo_EventNotifyNOA_SDMapMetaInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NOA_SDMapMetaInfo>>(std::make_unique<S2S_Deserialize_ICC_SDmapInfo_EventNotifyNOA_SDMapMetaInfo_Dummy>());
}

class S2S_Serialize_ICC_SDmapInfo_EventNtfSDmapInfo_international_Dummy : public ::com::serializer::IS2SSerializer<ADAS_strt_SDmapInfo_international>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ADAS_strt_SDmapInfo_international* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_SDmapInfo_EventNtfSDmapInfo_international_Dummy : public ::com::serializer::IS2SDeserializer<ADAS_strt_SDmapInfo_international>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ADAS_strt_SDmapInfo_international* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_SDmapInfo_international>> getS2SEventSerializer_ICC_SDmapInfo_EventNtfSDmapInfo_international(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ADAS_strt_SDmapInfo_international>>(std::make_unique<S2S_Serialize_ICC_SDmapInfo_EventNtfSDmapInfo_international_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_SDmapInfo_international>> getS2SEventDeserializer_ICC_SDmapInfo_EventNtfSDmapInfo_international(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ADAS_strt_SDmapInfo_international>>(std::make_unique<S2S_Deserialize_ICC_SDmapInfo_EventNtfSDmapInfo_international_Dummy>());
}

class S2S_Serialize_ICC_SDmapInfo_EventNtfSDmapLaneInfo_Dummy : public ::com::serializer::IS2SSerializer<ICC_strt_SDmapLaneInfo>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ICC_strt_SDmapLaneInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_SDmapInfo_EventNtfSDmapLaneInfo_Dummy : public ::com::serializer::IS2SDeserializer<ICC_strt_SDmapLaneInfo>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ICC_strt_SDmapLaneInfo* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_SDmapLaneInfo>> getS2SEventSerializer_ICC_SDmapInfo_EventNtfSDmapLaneInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICC_strt_SDmapLaneInfo>>(std::make_unique<S2S_Serialize_ICC_SDmapInfo_EventNtfSDmapLaneInfo_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_SDmapLaneInfo>> getS2SEventDeserializer_ICC_SDmapInfo_EventNtfSDmapLaneInfo(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICC_strt_SDmapLaneInfo>>(std::make_unique<S2S_Deserialize_ICC_SDmapInfo_EventNtfSDmapLaneInfo_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_ICC_SDMAPINFO_S2S_SERIALIZER_HPP_INCLUDED
