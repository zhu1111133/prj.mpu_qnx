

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


#ifndef RB_CAMERA_SERVICE_ICC_OUTSERVICE_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_ICC_OUTSERVICE_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_iccvincode.h"
#include "impl_type_selfclearing.h"
#include "impl_type_totalodometerbackupenable.h"
#include "impl_type_driveinfo_on.h"
#include "impl_type_vehegymng_speedcalcn.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_ICC_OutService_EventNotifyspeedCalcn_Dummy : public ::com::serializer::IS2SSerializer<VehEgyMng_speedCalcn>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const VehEgyMng_speedCalcn* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_OutService_EventNotifyspeedCalcn_Dummy : public ::com::serializer::IS2SDeserializer<VehEgyMng_speedCalcn>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, VehEgyMng_speedCalcn* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<VehEgyMng_speedCalcn>> getS2SEventSerializer_ICC_OutService_EventNotifyspeedCalcn(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<VehEgyMng_speedCalcn>>(std::make_unique<S2S_Serialize_ICC_OutService_EventNotifyspeedCalcn_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<VehEgyMng_speedCalcn>> getS2SEventDeserializer_ICC_OutService_EventNotifyspeedCalcn(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<VehEgyMng_speedCalcn>>(std::make_unique<S2S_Deserialize_ICC_OutService_EventNotifyspeedCalcn_Dummy>());
}

class S2S_Serialize_ICC_OutService_EventNotifyTotalodometerbackupEnable_Dummy : public ::com::serializer::IS2SSerializer<TotalodometerbackupEnable>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const TotalodometerbackupEnable* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_OutService_EventNotifyTotalodometerbackupEnable_Dummy : public ::com::serializer::IS2SDeserializer<TotalodometerbackupEnable>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, TotalodometerbackupEnable* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<TotalodometerbackupEnable>> getS2SEventSerializer_ICC_OutService_EventNotifyTotalodometerbackupEnable(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<TotalodometerbackupEnable>>(std::make_unique<S2S_Serialize_ICC_OutService_EventNotifyTotalodometerbackupEnable_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TotalodometerbackupEnable>> getS2SEventDeserializer_ICC_OutService_EventNotifyTotalodometerbackupEnable(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<TotalodometerbackupEnable>>(std::make_unique<S2S_Deserialize_ICC_OutService_EventNotifyTotalodometerbackupEnable_Dummy>());
}

class S2S_Serialize_ICC_OutService_EventNotifyVINcode_Dummy : public ::com::serializer::IS2SSerializer<ICCVINCode>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const ICCVINCode* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_OutService_EventNotifyVINcode_Dummy : public ::com::serializer::IS2SDeserializer<ICCVINCode>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, ICCVINCode* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICCVINCode>> getS2SEventSerializer_ICC_OutService_EventNotifyVINcode(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<ICCVINCode>>(std::make_unique<S2S_Serialize_ICC_OutService_EventNotifyVINcode_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICCVINCode>> getS2SEventDeserializer_ICC_OutService_EventNotifyVINcode(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<ICCVINCode>>(std::make_unique<S2S_Deserialize_ICC_OutService_EventNotifyVINcode_Dummy>());
}

class S2S_Serialize_ICC_OutService_EventNotifyDriveInfo_ON_Dummy : public ::com::serializer::IS2SSerializer<DriveInfo_ON>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const DriveInfo_ON* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_OutService_EventNotifyDriveInfo_ON_Dummy : public ::com::serializer::IS2SDeserializer<DriveInfo_ON>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, DriveInfo_ON* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<DriveInfo_ON>> getS2SEventSerializer_ICC_OutService_EventNotifyDriveInfo_ON(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<DriveInfo_ON>>(std::make_unique<S2S_Serialize_ICC_OutService_EventNotifyDriveInfo_ON_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<DriveInfo_ON>> getS2SEventDeserializer_ICC_OutService_EventNotifyDriveInfo_ON(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<DriveInfo_ON>>(std::make_unique<S2S_Deserialize_ICC_OutService_EventNotifyDriveInfo_ON_Dummy>());
}

class S2S_Serialize_ICC_OutService_EventNotifySelfClearing_Dummy : public ::com::serializer::IS2SSerializer<SelfClearing>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const SelfClearing* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_ICC_OutService_EventNotifySelfClearing_Dummy : public ::com::serializer::IS2SDeserializer<SelfClearing>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, SelfClearing* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<SelfClearing>> getS2SEventSerializer_ICC_OutService_EventNotifySelfClearing(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<SelfClearing>>(std::make_unique<S2S_Serialize_ICC_OutService_EventNotifySelfClearing_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SelfClearing>> getS2SEventDeserializer_ICC_OutService_EventNotifySelfClearing(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<SelfClearing>>(std::make_unique<S2S_Deserialize_ICC_OutService_EventNotifySelfClearing_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_ICC_OUTSERVICE_S2S_SERIALIZER_HPP_INCLUDED
