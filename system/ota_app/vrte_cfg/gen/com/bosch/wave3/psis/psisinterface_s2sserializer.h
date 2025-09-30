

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


#ifndef COM_BOSCH_WAVE3_PSIS_PSISINTERFACE_S2S_SERIALIZER_HPP_INCLUDED
#define COM_BOSCH_WAVE3_PSIS_PSISINTERFACE_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_string.h"
#include "impl_type_psisresettype.h"
#include "impl_type_psisresult.h"
#include "impl_type_psisfilecommonreq.h"
#include "impl_type_psisfilereadreq.h"
#include "impl_type_psisfilewritebinaryreq.h"
#include "impl_type_psisfilewritetextreq.h"
#include "impl_type_psiskeyreadreq.h"
#include "impl_type_psiskeyresetreq.h"
#include "impl_type_psisfilecommonres.h"
#include "impl_type_psisfilegetpositionres.h"
#include "impl_type_psisfilegetsizeres.h"
#include "impl_type_psisfileopenreq.h"
#include "impl_type_psisfilereadbinaryres.h"
#include "impl_type_psisfilereadtextres.h"
#include "impl_type_psisfilewriteres.h"
#include "impl_type_psiskeywriteres.h"
#include "impl_type_psiskeyreadres.h"
#include "impl_type_psiskeyresetres.h"
#include "impl_type_psiskeywritereq.h"
#include "impl_type_psiskeyupdate.h"

namespace com {
namespace bosch {
namespace wave3 {
namespace psis {

class S2S_Serialize_PsisInterface_KeyUpdateEvent_Dummy : public ::com::serializer::IS2SSerializer<PsisKeyUpdate>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const PsisKeyUpdate* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_PsisInterface_KeyUpdateEvent_Dummy : public ::com::serializer::IS2SDeserializer<PsisKeyUpdate>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, PsisKeyUpdate* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<PsisKeyUpdate>> getS2SEventSerializer_PsisInterface_KeyUpdateEvent(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<PsisKeyUpdate>>(std::make_unique<S2S_Serialize_PsisInterface_KeyUpdateEvent_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PsisKeyUpdate>> getS2SEventDeserializer_PsisInterface_KeyUpdateEvent(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<PsisKeyUpdate>>(std::make_unique<S2S_Deserialize_PsisInterface_KeyUpdateEvent_Dummy>());
}



} // namespace psis
} // namespace wave3
} // namespace bosch
} // namespace com


#endif // SERVICE_PSISINTERFACE_S2S_SERIALIZER_HPP_INCLUDED
