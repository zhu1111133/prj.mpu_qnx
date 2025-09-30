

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


#ifndef RB_CAMERA_SERVICE_BCM_TPMS_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_BCM_TPMS_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_tpms_preval.h"
#include "impl_type_tpms_syserr.h"
#include "impl_type_tpms_temval.h"
#include "impl_type_tpms_testmodests.h"
#include "impl_type_tpms_warncan_e.h"
#include "impl_type_tpms_warnlampsts.h"
#include "impl_type_tpms_warn_s.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_BCM_TPMS_EventNotifySysErr_Dummy : public ::com::serializer::IS2SSerializer<TPMS_SysErr>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_SysErr* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifySysErr_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_SysErr>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_SysErr* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_SysErr>> getS2SEventSerializer_BCM_TPMS_EventNotifySysErr(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_SysErr>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifySysErr_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_SysErr>> getS2SEventDeserializer_BCM_TPMS_EventNotifySysErr(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_SysErr>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifySysErr_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyWarnLampSts_Dummy : public ::com::serializer::IS2SSerializer<TPMS_WarnLampSts>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_WarnLampSts* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyWarnLampSts_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_WarnLampSts>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_WarnLampSts* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnLampSts>> getS2SEventSerializer_BCM_TPMS_EventNotifyWarnLampSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnLampSts>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyWarnLampSts_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnLampSts>> getS2SEventDeserializer_BCM_TPMS_EventNotifyWarnLampSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnLampSts>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyWarnLampSts_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyFLWarnStuc_Dummy : public ::com::serializer::IS2SSerializer<TPMS_Warn_S>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_Warn_S* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyFLWarnStuc_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_Warn_S>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_Warn_S* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>> getS2SEventSerializer_BCM_TPMS_EventNotifyFLWarnStuc(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyFLWarnStuc_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>> getS2SEventDeserializer_BCM_TPMS_EventNotifyFLWarnStuc(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyFLWarnStuc_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyFRWarnStuc_Dummy : public ::com::serializer::IS2SSerializer<TPMS_Warn_S>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_Warn_S* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyFRWarnStuc_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_Warn_S>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_Warn_S* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>> getS2SEventSerializer_BCM_TPMS_EventNotifyFRWarnStuc(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyFRWarnStuc_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>> getS2SEventDeserializer_BCM_TPMS_EventNotifyFRWarnStuc(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyFRWarnStuc_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyRLWarnStuc_Dummy : public ::com::serializer::IS2SSerializer<TPMS_Warn_S>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_Warn_S* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyRLWarnStuc_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_Warn_S>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_Warn_S* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>> getS2SEventSerializer_BCM_TPMS_EventNotifyRLWarnStuc(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyRLWarnStuc_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>> getS2SEventDeserializer_BCM_TPMS_EventNotifyRLWarnStuc(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyRLWarnStuc_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyRRWarnStuc_Dummy : public ::com::serializer::IS2SSerializer<TPMS_Warn_S>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_Warn_S* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyRRWarnStuc_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_Warn_S>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_Warn_S* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>> getS2SEventSerializer_BCM_TPMS_EventNotifyRRWarnStuc(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_Warn_S>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyRRWarnStuc_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>> getS2SEventDeserializer_BCM_TPMS_EventNotifyRRWarnStuc(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_Warn_S>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyRRWarnStuc_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyFLWarnCANEnum_Dummy : public ::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_WarnCAN_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyFLWarnCANEnum_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_WarnCAN_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>> getS2SEventSerializer_BCM_TPMS_EventNotifyFLWarnCANEnum(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyFLWarnCANEnum_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>> getS2SEventDeserializer_BCM_TPMS_EventNotifyFLWarnCANEnum(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyFLWarnCANEnum_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyFRWarnCANEnum_Dummy : public ::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_WarnCAN_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyFRWarnCANEnum_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_WarnCAN_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>> getS2SEventSerializer_BCM_TPMS_EventNotifyFRWarnCANEnum(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyFRWarnCANEnum_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>> getS2SEventDeserializer_BCM_TPMS_EventNotifyFRWarnCANEnum(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyFRWarnCANEnum_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyRLWarnCANEnum_Dummy : public ::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_WarnCAN_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyRLWarnCANEnum_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_WarnCAN_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>> getS2SEventSerializer_BCM_TPMS_EventNotifyRLWarnCANEnum(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyRLWarnCANEnum_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>> getS2SEventDeserializer_BCM_TPMS_EventNotifyRLWarnCANEnum(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyRLWarnCANEnum_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyRRWarnCANEnum_Dummy : public ::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_WarnCAN_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyRRWarnCANEnum_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_WarnCAN_E* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>> getS2SEventSerializer_BCM_TPMS_EventNotifyRRWarnCANEnum(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_WarnCAN_E>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyRRWarnCANEnum_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>> getS2SEventDeserializer_BCM_TPMS_EventNotifyRRWarnCANEnum(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_WarnCAN_E>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyRRWarnCANEnum_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyFLTempCANCelcius_Dummy : public ::com::serializer::IS2SSerializer<TPMS_TemVal>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_TemVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyFLTempCANCelcius_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_TemVal>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_TemVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>> getS2SEventSerializer_BCM_TPMS_EventNotifyFLTempCANCelcius(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyFLTempCANCelcius_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>> getS2SEventDeserializer_BCM_TPMS_EventNotifyFLTempCANCelcius(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyFLTempCANCelcius_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyFRTempCANCelcius_Dummy : public ::com::serializer::IS2SSerializer<TPMS_TemVal>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_TemVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyFRTempCANCelcius_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_TemVal>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_TemVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>> getS2SEventSerializer_BCM_TPMS_EventNotifyFRTempCANCelcius(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyFRTempCANCelcius_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>> getS2SEventDeserializer_BCM_TPMS_EventNotifyFRTempCANCelcius(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyFRTempCANCelcius_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyRLTempCANCelcius_Dummy : public ::com::serializer::IS2SSerializer<TPMS_TemVal>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_TemVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyRLTempCANCelcius_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_TemVal>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_TemVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>> getS2SEventSerializer_BCM_TPMS_EventNotifyRLTempCANCelcius(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyRLTempCANCelcius_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>> getS2SEventDeserializer_BCM_TPMS_EventNotifyRLTempCANCelcius(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyRLTempCANCelcius_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyRRTempCANCelcius_Dummy : public ::com::serializer::IS2SSerializer<TPMS_TemVal>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_TemVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyRRTempCANCelcius_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_TemVal>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_TemVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>> getS2SEventSerializer_BCM_TPMS_EventNotifyRRTempCANCelcius(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TemVal>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyRRTempCANCelcius_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>> getS2SEventDeserializer_BCM_TPMS_EventNotifyRRTempCANCelcius(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TemVal>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyRRTempCANCelcius_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyFLPresCANKPa_Dummy : public ::com::serializer::IS2SSerializer<TPMS_PreVal>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_PreVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyFLPresCANKPa_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_PreVal>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_PreVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>> getS2SEventSerializer_BCM_TPMS_EventNotifyFLPresCANKPa(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyFLPresCANKPa_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>> getS2SEventDeserializer_BCM_TPMS_EventNotifyFLPresCANKPa(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyFLPresCANKPa_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyFRPresCANKPa_Dummy : public ::com::serializer::IS2SSerializer<TPMS_PreVal>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_PreVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyFRPresCANKPa_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_PreVal>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_PreVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>> getS2SEventSerializer_BCM_TPMS_EventNotifyFRPresCANKPa(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyFRPresCANKPa_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>> getS2SEventDeserializer_BCM_TPMS_EventNotifyFRPresCANKPa(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyFRPresCANKPa_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyRLPresCANKPa_Dummy : public ::com::serializer::IS2SSerializer<TPMS_PreVal>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_PreVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyRLPresCANKPa_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_PreVal>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_PreVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>> getS2SEventSerializer_BCM_TPMS_EventNotifyRLPresCANKPa(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyRLPresCANKPa_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>> getS2SEventDeserializer_BCM_TPMS_EventNotifyRLPresCANKPa(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyRLPresCANKPa_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyRRPresCANKPa_Dummy : public ::com::serializer::IS2SSerializer<TPMS_PreVal>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_PreVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyRRPresCANKPa_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_PreVal>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_PreVal* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>> getS2SEventSerializer_BCM_TPMS_EventNotifyRRPresCANKPa(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_PreVal>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyRRPresCANKPa_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>> getS2SEventDeserializer_BCM_TPMS_EventNotifyRRPresCANKPa(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_PreVal>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyRRPresCANKPa_Dummy>());
}

class S2S_Serialize_BCM_TPMS_EventNotifyTestModeSts_Dummy : public ::com::serializer::IS2SSerializer<TPMS_TestModeSts>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TPMS_TestModeSts* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_BCM_TPMS_EventNotifyTestModeSts_Dummy : public ::com::serializer::IS2SDeserializer<TPMS_TestModeSts>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TPMS_TestModeSts* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TestModeSts>> getS2SEventSerializer_BCM_TPMS_EventNotifyTestModeSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TPMS_TestModeSts>>(std::make_unique<S2S_Serialize_BCM_TPMS_EventNotifyTestModeSts_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TestModeSts>> getS2SEventDeserializer_BCM_TPMS_EventNotifyTestModeSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TPMS_TestModeSts>>(std::make_unique<S2S_Deserialize_BCM_TPMS_EventNotifyTestModeSts_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_BCM_TPMS_S2S_SERIALIZER_HPP_INCLUDED
