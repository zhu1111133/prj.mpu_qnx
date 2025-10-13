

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


#ifndef COM_BOSCH_WAVE3_EINC_EINCINTERFACE_S2S_SERIALIZER_HPP_INCLUDED
#define COM_BOSCH_WAVE3_EINC_EINCINTERFACE_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include <cstdint>
#include "impl_type_string.h"
#include "impl_type_cyclicmsgtimeoutind.h"
#include "impl_type_incstatus.h"
#include "impl_type_incstatusmastermcuind.h"
#include "impl_type_incstatusslavemcuind.h"
#include "impl_type_vector_uint8_t.h"
#include "impl_type_incdata.h"

namespace com {
namespace bosch {
namespace wave3 {
namespace einc {

class S2S_Serialize_EincInterface_EventIncData_Dummy : public ::com::serializer::IS2SSerializer<IncData>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const IncData* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_EincInterface_EventIncData_Dummy : public ::com::serializer::IS2SDeserializer<IncData>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, IncData* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncData>> getS2SEventSerializer_EincInterface_EventIncData(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncData>>(std::make_unique<S2S_Serialize_EincInterface_EventIncData_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncData>> getS2SEventDeserializer_EincInterface_EventIncData(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncData>>(std::make_unique<S2S_Deserialize_EincInterface_EventIncData_Dummy>());
}

class S2S_Serialize_EincInterface_EventIncStatus_Dummy : public ::com::serializer::IS2SSerializer<IncStatus>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const IncStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_EincInterface_EventIncStatus_Dummy : public ::com::serializer::IS2SDeserializer<IncStatus>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, IncStatus* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatus>> getS2SEventSerializer_EincInterface_EventIncStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatus>>(std::make_unique<S2S_Serialize_EincInterface_EventIncStatus_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatus>> getS2SEventDeserializer_EincInterface_EventIncStatus(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatus>>(std::make_unique<S2S_Deserialize_EincInterface_EventIncStatus_Dummy>());
}

class S2S_Serialize_EincInterface_EventIncStatusMasterMcuInd_Dummy : public ::com::serializer::IS2SSerializer<IncStatusMasterMcuInd>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const IncStatusMasterMcuInd* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_EincInterface_EventIncStatusMasterMcuInd_Dummy : public ::com::serializer::IS2SDeserializer<IncStatusMasterMcuInd>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, IncStatusMasterMcuInd* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatusMasterMcuInd>> getS2SEventSerializer_EincInterface_EventIncStatusMasterMcuInd(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatusMasterMcuInd>>(std::make_unique<S2S_Serialize_EincInterface_EventIncStatusMasterMcuInd_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatusMasterMcuInd>> getS2SEventDeserializer_EincInterface_EventIncStatusMasterMcuInd(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatusMasterMcuInd>>(std::make_unique<S2S_Deserialize_EincInterface_EventIncStatusMasterMcuInd_Dummy>());
}

class S2S_Serialize_EincInterface_EventIncStatusSlaveMcuInd_Dummy : public ::com::serializer::IS2SSerializer<IncStatusSlaveMcuInd>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const IncStatusSlaveMcuInd* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_EincInterface_EventIncStatusSlaveMcuInd_Dummy : public ::com::serializer::IS2SDeserializer<IncStatusSlaveMcuInd>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, IncStatusSlaveMcuInd* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatusSlaveMcuInd>> getS2SEventSerializer_EincInterface_EventIncStatusSlaveMcuInd(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<IncStatusSlaveMcuInd>>(std::make_unique<S2S_Serialize_EincInterface_EventIncStatusSlaveMcuInd_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatusSlaveMcuInd>> getS2SEventDeserializer_EincInterface_EventIncStatusSlaveMcuInd(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<IncStatusSlaveMcuInd>>(std::make_unique<S2S_Deserialize_EincInterface_EventIncStatusSlaveMcuInd_Dummy>());
}

class S2S_Serialize_EincInterface_EventCyclicMsgTimeoutInd_Dummy : public ::com::serializer::IS2SSerializer<CyclicMsgTimeoutInd>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const CyclicMsgTimeoutInd* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_EincInterface_EventCyclicMsgTimeoutInd_Dummy : public ::com::serializer::IS2SDeserializer<CyclicMsgTimeoutInd>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, CyclicMsgTimeoutInd* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<CyclicMsgTimeoutInd>> getS2SEventSerializer_EincInterface_EventCyclicMsgTimeoutInd(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<CyclicMsgTimeoutInd>>(std::make_unique<S2S_Serialize_EincInterface_EventCyclicMsgTimeoutInd_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CyclicMsgTimeoutInd>> getS2SEventDeserializer_EincInterface_EventCyclicMsgTimeoutInd(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<CyclicMsgTimeoutInd>>(std::make_unique<S2S_Deserialize_EincInterface_EventCyclicMsgTimeoutInd_Dummy>());
}



} // namespace einc
} // namespace wave3
} // namespace bosch
} // namespace com


#endif // SERVICE_EINCINTERFACE_S2S_SERIALIZER_HPP_INCLUDED
