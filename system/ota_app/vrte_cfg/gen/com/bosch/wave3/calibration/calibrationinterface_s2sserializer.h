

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


#ifndef COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_S2S_SERIALIZER_HPP_INCLUDED
#define COM_BOSCH_WAVE3_CALIBRATION_CALIBRATIONINTERFACE_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

#include "impl_type_string.h"
#include "com/bosch/wave3/calibration/impl_type_result.h"
#include "com/bosch/wave3/calibration/impl_type_calibrationfilereadres.h"
#include "com/bosch/wave3/calibration/impl_type_eolcalibresult.h"
#include "com/bosch/wave3/calibration/impl_type_imu_calibrate_parameter.h"
#include "com/bosch/wave3/calibration/impl_type_provisiondatareadres.h"
#include "com/bosch/wave3/calibration/impl_type_eolcalibresultreadres.h"
#include "com/bosch/wave3/calibration/impl_type_imu_calibrate_parameterreadres.h"
#include "com/bosch/wave3/calibration/impl_type_sensorxxtrinsic.h"
#include "com/bosch/wave3/calibration/impl_type_sensorxxtrinsicreadres.h"

namespace com {
namespace bosch {
namespace wave3 {
namespace calibration {



class S2S_Serialize_CalibrationInterface_xxtrinsic_Dummy : public ::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const com::bosch::wave3::calibration::SensorXxtrinsic* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_CalibrationInterface_xxtrinsic_Dummy : public ::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, com::bosch::wave3::calibration::SensorXxtrinsic* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>> getS2SEventSerializer_CalibrationInterface_xxtrinsic(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<S2S_Serialize_CalibrationInterface_xxtrinsic_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>> getS2SEventDeserializer_CalibrationInterface_xxtrinsic(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<S2S_Deserialize_CalibrationInterface_xxtrinsic_Dummy>());
}

class S2S_Serialize_CalibrationInterface_onlinexxtrinsic_Dummy : public ::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>
{
public:
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const com::bosch::wave3::calibration::SensorXxtrinsic* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_CalibrationInterface_onlinexxtrinsic_Dummy : public ::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>
{
public:
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, com::bosch::wave3::calibration::SensorXxtrinsic* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>> getS2SEventSerializer_CalibrationInterface_onlinexxtrinsic(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<S2S_Serialize_CalibrationInterface_onlinexxtrinsic_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>> getS2SEventDeserializer_CalibrationInterface_onlinexxtrinsic(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<S2S_Deserialize_CalibrationInterface_onlinexxtrinsic_Dummy>());
}



} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com


#endif // SERVICE_CALIBRATIONINTERFACE_S2S_SERIALIZER_HPP_INCLUDED
