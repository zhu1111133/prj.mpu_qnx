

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


#ifndef RB_CAMERA_SERVICE_TBOX_SYSTEMINFO_S2S_SERIALIZER_HPP_INCLUDED
#define RB_CAMERA_SERVICE_TBOX_SYSTEMINFO_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_enum_antstate.h"
#include "impl_type_enum_kl15state.h"
#include "impl_type_enum_micstate.h"
#include "impl_type_enum_simcardregistraionstatus.h"
#include "impl_type_enum_spkstate.h"
#include "impl_type_enum_tspconnectionstate.h"
#include "impl_type_enum_vehiclediag.h"
#include "impl_type_enum_workmodel.h"
#include "impl_type_strvar_canconfig.h"
#include "impl_type_strvar_imeiinfo.h"
#include "impl_type_strvar_vin.h"
#include "impl_type_struct_certificateissuedmark.h"
#include "impl_type_struct_currenmonthtalktime.h"
#include "impl_type_struct_vehiclediagstatus.h"
#include "impl_type_struct_blemoduleinfo.h"
#include "impl_type_struct_cellinfo.h"
#include "impl_type_struct_ecuversion.h"
#include "impl_type_struct_networkstatus.h"
#include "impl_type_struct_setcallnumber1.h"
#include "impl_type_struct_setcallnumber2.h"
#include "impl_type_struct_simcardinfo.h"
#include "impl_type_struct_tboxversioninfo.h"
#include "impl_type_arrfix_callnumberlist.h"

namespace rb {
namespace camera {
namespace service {



class S2S_Serialize_TBOX_SystemInfo_EventEvent_NetworkStatus_Dummy : public ::com::serializer::IS2SSerializer<Struct_NetworkStatus>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const Struct_NetworkStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_TBOX_SystemInfo_EventEvent_NetworkStatus_Dummy : public ::com::serializer::IS2SDeserializer<Struct_NetworkStatus>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, Struct_NetworkStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NetworkStatus>> getS2SEventSerializer_TBOX_SystemInfo_EventEvent_NetworkStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_NetworkStatus>>(std::make_unique<S2S_Serialize_TBOX_SystemInfo_EventEvent_NetworkStatus_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NetworkStatus>> getS2SEventDeserializer_TBOX_SystemInfo_EventEvent_NetworkStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_NetworkStatus>>(std::make_unique<S2S_Deserialize_TBOX_SystemInfo_EventEvent_NetworkStatus_Dummy>());
}

class S2S_Serialize_TBOX_SystemInfo_EventEvent_VehicleDiagStatus_Dummy : public ::com::serializer::IS2SSerializer<Struct_VehicleDiagStatus>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const Struct_VehicleDiagStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_TBOX_SystemInfo_EventEvent_VehicleDiagStatus_Dummy : public ::com::serializer::IS2SDeserializer<Struct_VehicleDiagStatus>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, Struct_VehicleDiagStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_VehicleDiagStatus>> getS2SEventSerializer_TBOX_SystemInfo_EventEvent_VehicleDiagStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<Struct_VehicleDiagStatus>>(std::make_unique<S2S_Serialize_TBOX_SystemInfo_EventEvent_VehicleDiagStatus_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_VehicleDiagStatus>> getS2SEventDeserializer_TBOX_SystemInfo_EventEvent_VehicleDiagStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Struct_VehicleDiagStatus>>(std::make_unique<S2S_Deserialize_TBOX_SystemInfo_EventEvent_VehicleDiagStatus_Dummy>());
}

class S2S_Serialize_TBOX_SystemInfo_EventEvent_SimCardRegistraionSts_Dummy : public ::com::serializer::IS2SSerializer<Enum_SimCardRegistraionStatus>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const Enum_SimCardRegistraionStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_TBOX_SystemInfo_EventEvent_SimCardRegistraionSts_Dummy : public ::com::serializer::IS2SDeserializer<Enum_SimCardRegistraionStatus>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, Enum_SimCardRegistraionStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<Enum_SimCardRegistraionStatus>> getS2SEventSerializer_TBOX_SystemInfo_EventEvent_SimCardRegistraionSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<Enum_SimCardRegistraionStatus>>(std::make_unique<S2S_Serialize_TBOX_SystemInfo_EventEvent_SimCardRegistraionSts_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Enum_SimCardRegistraionStatus>> getS2SEventDeserializer_TBOX_SystemInfo_EventEvent_SimCardRegistraionSts(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<Enum_SimCardRegistraionStatus>>(std::make_unique<S2S_Deserialize_TBOX_SystemInfo_EventEvent_SimCardRegistraionSts_Dummy>());
}



} // namespace service
} // namespace camera
} // namespace rb


#endif // SERVICE_TBOX_SYSTEMINFO_S2S_SERIALIZER_HPP_INCLUDED
