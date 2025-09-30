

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


#ifndef COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_S2S_SERIALIZER_HPP_INCLUDED
#define COM_BOSCH_VRTE_SOMEIPETS_SVI_SOMEIPETS_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include <cstdint>
#include "impl_type_string.h"
#include "impl_type_uint8_array.h"
#include "impl_type_uint8_vector.h"
#include "impl_type_uint8_vector2dim.h"
#include "impl_type_union_type.h"

namespace com {
namespace bosch {
namespace vrte {
namespace someipets {



class S2S_Serialize_Svi_SomeipEts_TestEventUINT8_Dummy : public ::com::serializer::IS2SSerializer<uint8_t>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const uint8_t* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Svi_SomeipEts_TestEventUINT8_Dummy : public ::com::serializer::IS2SDeserializer<uint8_t>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, uint8_t* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>> getS2SEventSerializer_Svi_SomeipEts_TestEventUINT8(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>>(std::make_unique<S2S_Serialize_Svi_SomeipEts_TestEventUINT8_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>> getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(std::make_unique<S2S_Deserialize_Svi_SomeipEts_TestEventUINT8_Dummy>());
}

class S2S_Serialize_Svi_SomeipEts_TestEventUINT8Array_Dummy : public ::com::serializer::IS2SSerializer<UINT8_Vector>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const UINT8_Vector* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Svi_SomeipEts_TestEventUINT8Array_Dummy : public ::com::serializer::IS2SDeserializer<UINT8_Vector>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, UINT8_Vector* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<UINT8_Vector>> getS2SEventSerializer_Svi_SomeipEts_TestEventUINT8Array(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<UINT8_Vector>>(std::make_unique<S2S_Serialize_Svi_SomeipEts_TestEventUINT8Array_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<UINT8_Vector>> getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8Array(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<UINT8_Vector>>(std::make_unique<S2S_Deserialize_Svi_SomeipEts_TestEventUINT8Array_Dummy>());
}

class S2S_Serialize_Svi_SomeipEts_TestEventUINT8E2E_Dummy : public ::com::serializer::IS2SSerializer<uint8_t>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const uint8_t* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Svi_SomeipEts_TestEventUINT8E2E_Dummy : public ::com::serializer::IS2SDeserializer<uint8_t>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, uint8_t* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>> getS2SEventSerializer_Svi_SomeipEts_TestEventUINT8E2E(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>>(std::make_unique<S2S_Serialize_Svi_SomeipEts_TestEventUINT8E2E_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>> getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8E2E(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(std::make_unique<S2S_Deserialize_Svi_SomeipEts_TestEventUINT8E2E_Dummy>());
}

class S2S_Serialize_Svi_SomeipEts_TestEventUINT8Reliable_Dummy : public ::com::serializer::IS2SSerializer<uint8_t>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const uint8_t* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Svi_SomeipEts_TestEventUINT8Reliable_Dummy : public ::com::serializer::IS2SDeserializer<uint8_t>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, uint8_t* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>> getS2SEventSerializer_Svi_SomeipEts_TestEventUINT8Reliable(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>>(std::make_unique<S2S_Serialize_Svi_SomeipEts_TestEventUINT8Reliable_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>> getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8Reliable(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(std::make_unique<S2S_Deserialize_Svi_SomeipEts_TestEventUINT8Reliable_Dummy>());
}

class S2S_Serialize_Svi_SomeipEts_TestEventUINT8Multicast_Dummy : public ::com::serializer::IS2SSerializer<uint8_t>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const uint8_t* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_Svi_SomeipEts_TestEventUINT8Multicast_Dummy : public ::com::serializer::IS2SDeserializer<uint8_t>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, uint8_t* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>> getS2SEventSerializer_Svi_SomeipEts_TestEventUINT8Multicast(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<uint8_t>>(std::make_unique<S2S_Serialize_Svi_SomeipEts_TestEventUINT8Multicast_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>> getS2SEventDeserializer_Svi_SomeipEts_TestEventUINT8Multicast(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<uint8_t>>(std::make_unique<S2S_Deserialize_Svi_SomeipEts_TestEventUINT8Multicast_Dummy>());
}



} // namespace someipets
} // namespace vrte
} // namespace bosch
} // namespace com


#endif // SERVICE_SVI_SOMEIPETS_S2S_SERIALIZER_HPP_INCLUDED
