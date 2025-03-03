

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
#include "com/bosch/wave3/calibration/impl_type_provisiondatareadres.h"
#include "com/bosch/wave3/calibration/impl_type_eolcalibresultreadres.h"
#include "com/bosch/wave3/calibration/impl_type_sensorxxtrinsic.h"
#include "com/bosch/wave3/calibration/impl_type_sensorxxtrinsicreadres.h"

namespace com {
namespace bosch {
namespace wave3 {
namespace calibration {






class S2S_Serialize_CalibrationInterface_xxtrinsic_Dummy : public ::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>
{
public:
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

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>> getS2SEventSerializer_CalibrationInterface_xxtrinsic(uint16_t instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<S2S_Serialize_CalibrationInterface_xxtrinsic_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>> getS2SEventDeserializer_CalibrationInterface_xxtrinsic(uint16_t instanceId)
{
    static_cast<void>(instanceId);
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<S2S_Deserialize_CalibrationInterface_xxtrinsic_Dummy>());
}



} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com


#endif // SERVICE_CALIBRATIONINTERFACE_S2S_SERIALIZER_HPP_INCLUDED
