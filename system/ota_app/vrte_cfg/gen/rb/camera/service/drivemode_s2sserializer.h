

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


#ifndef RB_CAMERA_SERVICE_DRIVEMODE_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_DRIVEMODE_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_airconditionmode.h"
#include "impl_type_brakepedalfeel.h"
#include "impl_type_drivemode_u8.h"
#include "impl_type_espmode.h"
#include "impl_type_failureremind.h"
#include "impl_type_propulsionmode.h"
#include "impl_type_steeringmode.h"
#include "impl_type_suspensiondamping.h"
#include "impl_type_suspensionheight.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_DriveMode_EventNotifyDriveModeStatus_Dummy : public ::com::serializer::IS2SSerializer<DriveMode_u8>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const DriveMode_u8* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_DriveMode_EventNotifyDriveModeStatus_Dummy : public ::com::serializer::IS2SDeserializer<DriveMode_u8>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, DriveMode_u8* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<DriveMode_u8>> getS2SEventSerializer_DriveMode_EventNotifyDriveModeStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<DriveMode_u8>>(std::make_unique<S2S_Serialize_DriveMode_EventNotifyDriveModeStatus_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<DriveMode_u8>> getS2SEventDeserializer_DriveMode_EventNotifyDriveModeStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<DriveMode_u8>>(std::make_unique<S2S_Deserialize_DriveMode_EventNotifyDriveModeStatus_Dummy>());
}

class S2S_Serialize_DriveMode_EventNotifyFailureRemind_Dummy : public ::com::serializer::IS2SSerializer<FailureRemind>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const FailureRemind* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_DriveMode_EventNotifyFailureRemind_Dummy : public ::com::serializer::IS2SDeserializer<FailureRemind>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, FailureRemind* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<FailureRemind>> getS2SEventSerializer_DriveMode_EventNotifyFailureRemind(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<FailureRemind>>(std::make_unique<S2S_Serialize_DriveMode_EventNotifyFailureRemind_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<FailureRemind>> getS2SEventDeserializer_DriveMode_EventNotifyFailureRemind(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<FailureRemind>>(std::make_unique<S2S_Deserialize_DriveMode_EventNotifyFailureRemind_Dummy>());
}

class S2S_Serialize_DriveMode_EventNotifyPropulsionModeStatus_Dummy : public ::com::serializer::IS2SSerializer<PropulsionMode>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const PropulsionMode* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_DriveMode_EventNotifyPropulsionModeStatus_Dummy : public ::com::serializer::IS2SDeserializer<PropulsionMode>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, PropulsionMode* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<PropulsionMode>> getS2SEventSerializer_DriveMode_EventNotifyPropulsionModeStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<PropulsionMode>>(std::make_unique<S2S_Serialize_DriveMode_EventNotifyPropulsionModeStatus_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PropulsionMode>> getS2SEventDeserializer_DriveMode_EventNotifyPropulsionModeStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PropulsionMode>>(std::make_unique<S2S_Deserialize_DriveMode_EventNotifyPropulsionModeStatus_Dummy>());
}

class S2S_Serialize_DriveMode_EventNotifySteeringModeStatus_Dummy : public ::com::serializer::IS2SSerializer<SteeringMode>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const SteeringMode* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_DriveMode_EventNotifySteeringModeStatus_Dummy : public ::com::serializer::IS2SDeserializer<SteeringMode>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, SteeringMode* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<SteeringMode>> getS2SEventSerializer_DriveMode_EventNotifySteeringModeStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<SteeringMode>>(std::make_unique<S2S_Serialize_DriveMode_EventNotifySteeringModeStatus_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SteeringMode>> getS2SEventDeserializer_DriveMode_EventNotifySteeringModeStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SteeringMode>>(std::make_unique<S2S_Deserialize_DriveMode_EventNotifySteeringModeStatus_Dummy>());
}

class S2S_Serialize_DriveMode_EventNotifySuspensionDamping_Dummy : public ::com::serializer::IS2SSerializer<SuspensionDamping>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const SuspensionDamping* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_DriveMode_EventNotifySuspensionDamping_Dummy : public ::com::serializer::IS2SDeserializer<SuspensionDamping>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, SuspensionDamping* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<SuspensionDamping>> getS2SEventSerializer_DriveMode_EventNotifySuspensionDamping(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<SuspensionDamping>>(std::make_unique<S2S_Serialize_DriveMode_EventNotifySuspensionDamping_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SuspensionDamping>> getS2SEventDeserializer_DriveMode_EventNotifySuspensionDamping(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SuspensionDamping>>(std::make_unique<S2S_Deserialize_DriveMode_EventNotifySuspensionDamping_Dummy>());
}

class S2S_Serialize_DriveMode_EventNotifySuspensionHeight_Dummy : public ::com::serializer::IS2SSerializer<SuspensionHeight>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const SuspensionHeight* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_DriveMode_EventNotifySuspensionHeight_Dummy : public ::com::serializer::IS2SDeserializer<SuspensionHeight>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, SuspensionHeight* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<SuspensionHeight>> getS2SEventSerializer_DriveMode_EventNotifySuspensionHeight(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<SuspensionHeight>>(std::make_unique<S2S_Serialize_DriveMode_EventNotifySuspensionHeight_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SuspensionHeight>> getS2SEventDeserializer_DriveMode_EventNotifySuspensionHeight(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SuspensionHeight>>(std::make_unique<S2S_Deserialize_DriveMode_EventNotifySuspensionHeight_Dummy>());
}

class S2S_Serialize_DriveMode_EventNotifyESPMode_Dummy : public ::com::serializer::IS2SSerializer<ESPMode>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ESPMode* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_DriveMode_EventNotifyESPMode_Dummy : public ::com::serializer::IS2SDeserializer<ESPMode>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ESPMode* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ESPMode>> getS2SEventSerializer_DriveMode_EventNotifyESPMode(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ESPMode>>(std::make_unique<S2S_Serialize_DriveMode_EventNotifyESPMode_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ESPMode>> getS2SEventDeserializer_DriveMode_EventNotifyESPMode(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ESPMode>>(std::make_unique<S2S_Deserialize_DriveMode_EventNotifyESPMode_Dummy>());
}

class S2S_Serialize_DriveMode_EventNotifyAirconditionMode_Dummy : public ::com::serializer::IS2SSerializer<AirconditionMode>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const AirconditionMode* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_DriveMode_EventNotifyAirconditionMode_Dummy : public ::com::serializer::IS2SDeserializer<AirconditionMode>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, AirconditionMode* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<AirconditionMode>> getS2SEventSerializer_DriveMode_EventNotifyAirconditionMode(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<AirconditionMode>>(std::make_unique<S2S_Serialize_DriveMode_EventNotifyAirconditionMode_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<AirconditionMode>> getS2SEventDeserializer_DriveMode_EventNotifyAirconditionMode(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<AirconditionMode>>(std::make_unique<S2S_Deserialize_DriveMode_EventNotifyAirconditionMode_Dummy>());
}

class S2S_Serialize_DriveMode_EventNotifyBrakePedalFeelMode_Dummy : public ::com::serializer::IS2SSerializer<BrakePedalFeel>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const BrakePedalFeel* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_DriveMode_EventNotifyBrakePedalFeelMode_Dummy : public ::com::serializer::IS2SDeserializer<BrakePedalFeel>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, BrakePedalFeel* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<BrakePedalFeel>> getS2SEventSerializer_DriveMode_EventNotifyBrakePedalFeelMode(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<BrakePedalFeel>>(std::make_unique<S2S_Serialize_DriveMode_EventNotifyBrakePedalFeelMode_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<BrakePedalFeel>> getS2SEventDeserializer_DriveMode_EventNotifyBrakePedalFeelMode(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<BrakePedalFeel>>(std::make_unique<S2S_Deserialize_DriveMode_EventNotifyBrakePedalFeelMode_Dummy>());
}

class S2S_Serialize_DriveMode_EventNotifySetBrakePedalFeelMode_Dummy : public ::com::serializer::IS2SSerializer<BrakePedalFeel>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const BrakePedalFeel* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_DriveMode_EventNotifySetBrakePedalFeelMode_Dummy : public ::com::serializer::IS2SDeserializer<BrakePedalFeel>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, BrakePedalFeel* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<BrakePedalFeel>> getS2SEventSerializer_DriveMode_EventNotifySetBrakePedalFeelMode(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<BrakePedalFeel>>(std::make_unique<S2S_Serialize_DriveMode_EventNotifySetBrakePedalFeelMode_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<BrakePedalFeel>> getS2SEventDeserializer_DriveMode_EventNotifySetBrakePedalFeelMode(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<BrakePedalFeel>>(std::make_unique<S2S_Deserialize_DriveMode_EventNotifySetBrakePedalFeelMode_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_DRIVEMODE_S2S_SERIALIZER_HPP_INCLUDED
