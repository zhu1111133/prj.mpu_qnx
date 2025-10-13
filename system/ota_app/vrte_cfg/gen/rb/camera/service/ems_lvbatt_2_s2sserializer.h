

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


#ifndef RB_CAMERA_SERVICE_EMS_LVBATT_2_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_EMS_LVBATT_2_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_ems_lvvoltage.h"
#include "impl_type_ems_percent.h"
#include "impl_type_ems_returncode.h"
#include "impl_type_ems_wh.h"
#include "impl_type_ems_lvbattaccustat.h"
#include "impl_type_ems_lvbattalarmevent.h"
#include "impl_type_ems_rrinppara.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_EMS_LVBatt_2_EventNotifySOC_Dummy : public ::com::serializer::IS2SSerializer<EMS_Percent>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const EMS_Percent* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_EMS_LVBatt_2_EventNotifySOC_Dummy : public ::com::serializer::IS2SDeserializer<EMS_Percent>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, EMS_Percent* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_Percent>> getS2SEventSerializer_EMS_LVBatt_2_EventNotifySOC(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_Percent>>(std::make_unique<S2S_Serialize_EMS_LVBatt_2_EventNotifySOC_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_Percent>> getS2SEventDeserializer_EMS_LVBatt_2_EventNotifySOC(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_Percent>>(std::make_unique<S2S_Deserialize_EMS_LVBatt_2_EventNotifySOC_Dummy>());
}

class S2S_Serialize_EMS_LVBatt_2_EventNotifySOE_Dummy : public ::com::serializer::IS2SSerializer<EMS_LvBattAccuStat>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const EMS_LvBattAccuStat* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_EMS_LVBatt_2_EventNotifySOE_Dummy : public ::com::serializer::IS2SDeserializer<EMS_LvBattAccuStat>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, EMS_LvBattAccuStat* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvBattAccuStat>> getS2SEventSerializer_EMS_LVBatt_2_EventNotifySOE(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvBattAccuStat>>(std::make_unique<S2S_Serialize_EMS_LVBatt_2_EventNotifySOE_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvBattAccuStat>> getS2SEventDeserializer_EMS_LVBatt_2_EventNotifySOE(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvBattAccuStat>>(std::make_unique<S2S_Deserialize_EMS_LVBatt_2_EventNotifySOE_Dummy>());
}

class S2S_Serialize_EMS_LVBatt_2_EventNotifySOH_Dummy : public ::com::serializer::IS2SSerializer<EMS_Percent>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const EMS_Percent* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_EMS_LVBatt_2_EventNotifySOH_Dummy : public ::com::serializer::IS2SDeserializer<EMS_Percent>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, EMS_Percent* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_Percent>> getS2SEventSerializer_EMS_LVBatt_2_EventNotifySOH(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_Percent>>(std::make_unique<S2S_Serialize_EMS_LVBatt_2_EventNotifySOH_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_Percent>> getS2SEventDeserializer_EMS_LVBatt_2_EventNotifySOH(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_Percent>>(std::make_unique<S2S_Deserialize_EMS_LVBatt_2_EventNotifySOH_Dummy>());
}

class S2S_Serialize_EMS_LVBatt_2_EventNotifyAlarm_Dummy : public ::com::serializer::IS2SSerializer<EMS_LvBattAlarmEvent>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const EMS_LvBattAlarmEvent* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_EMS_LVBatt_2_EventNotifyAlarm_Dummy : public ::com::serializer::IS2SDeserializer<EMS_LvBattAlarmEvent>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, EMS_LvBattAlarmEvent* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvBattAlarmEvent>> getS2SEventSerializer_EMS_LVBatt_2_EventNotifyAlarm(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvBattAlarmEvent>>(std::make_unique<S2S_Serialize_EMS_LVBatt_2_EventNotifyAlarm_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvBattAlarmEvent>> getS2SEventDeserializer_EMS_LVBatt_2_EventNotifyAlarm(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvBattAlarmEvent>>(std::make_unique<S2S_Deserialize_EMS_LVBatt_2_EventNotifyAlarm_Dummy>());
}

class S2S_Serialize_EMS_LVBatt_2_EventNotifyVolt_Dummy : public ::com::serializer::IS2SSerializer<EMS_LvVoltage>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const EMS_LvVoltage* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_EMS_LVBatt_2_EventNotifyVolt_Dummy : public ::com::serializer::IS2SDeserializer<EMS_LvVoltage>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, EMS_LvVoltage* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvVoltage>> getS2SEventSerializer_EMS_LVBatt_2_EventNotifyVolt(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<EMS_LvVoltage>>(std::make_unique<S2S_Serialize_EMS_LVBatt_2_EventNotifyVolt_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvVoltage>> getS2SEventDeserializer_EMS_LVBatt_2_EventNotifyVolt(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<EMS_LvVoltage>>(std::make_unique<S2S_Deserialize_EMS_LVBatt_2_EventNotifyVolt_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_EMS_LVBATT_2_S2S_SERIALIZER_HPP_INCLUDED
