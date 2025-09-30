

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


#ifndef SHADOW_MODE_DATA_SVI_SHADOWMODEDATATRANSFER_S2S_SERIALIZER_HPP_INCLUDED
#define SHADOW_MODE_DATA_SVI_SHADOWMODEDATATRANSFER_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_string.h"

namespace shadow {
namespace mode {
namespace data {

class S2S_Serialize_Svi_ShadowModeDataTransfer_DtcDataTransfer_Dummy : public ::com::serializer::IS2SSerializer<string>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const string* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Svi_ShadowModeDataTransfer_DtcDataTransfer_Dummy : public ::com::serializer::IS2SDeserializer<string>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, string* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<string>> getS2SEventSerializer_Svi_ShadowModeDataTransfer_DtcDataTransfer(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<string>>(std::make_unique<S2S_Serialize_Svi_ShadowModeDataTransfer_DtcDataTransfer_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<string>> getS2SEventDeserializer_Svi_ShadowModeDataTransfer_DtcDataTransfer(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<string>>(std::make_unique<S2S_Deserialize_Svi_ShadowModeDataTransfer_DtcDataTransfer_Dummy>());
}

class S2S_Serialize_Svi_ShadowModeDataTransfer_ItcDataTransfer_Dummy : public ::com::serializer::IS2SSerializer<string>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const string* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Svi_ShadowModeDataTransfer_ItcDataTransfer_Dummy : public ::com::serializer::IS2SDeserializer<string>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, string* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<string>> getS2SEventSerializer_Svi_ShadowModeDataTransfer_ItcDataTransfer(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<string>>(std::make_unique<S2S_Serialize_Svi_ShadowModeDataTransfer_ItcDataTransfer_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<string>> getS2SEventDeserializer_Svi_ShadowModeDataTransfer_ItcDataTransfer(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<string>>(std::make_unique<S2S_Deserialize_Svi_ShadowModeDataTransfer_ItcDataTransfer_Dummy>());
}



} // namespace data
} // namespace mode
} // namespace shadow


#endif // SERVICE_SVI_SHADOWMODEDATATRANSFER_S2S_SERIALIZER_HPP_INCLUDED
