#ifndef DIAGCOMGATEWAY_H_
#define DIAGCOMGATEWAY_H_
#include "hd/map/data/svi_hdmapdatadatatransfer_proxy.h"
#include "com/bosch/wave3/calibration/calibrationinterface_proxy.h"
#include "rb/aradiaggw/calibration_proxy.h"
#include "com/bosch/gnss/gnssdiaginfo_proxy.h"


namespace diag {
namespace rbcommon {
namespace proxy {

using SensorId = com::bosch::wave3::calibration::SensorId;
using CalibError = com::bosch::wave3::calibration::CalibError;
using imu_CalibError = com::bosch::wave3::calibration::imu_CalibError;
using DeltaSensorExtrinsic = com::bosch::wave3::calibration::DeltaSensorExtrinsic;
using ResultStatus = com::bosch::wave3::calibration::ResultStatus;

using CalibStatus = rb::aradiaggw::CalibStatus;
using RoutineID = rb::aradiaggw::RoutineID;
using SubFunction = rb::aradiaggw::SubFunction;
using GwSensorId = rb::aradiaggw::SensorId;
using DignoseRequest = rb::aradiaggw::DignoseRequest;
using DignoseResponse = rb::aradiaggw::DignoseResponse;

class DiagComGatewayClient
{
private:
    static std::unique_ptr<hd::map::data::proxy::Svi_HdMapDataDataTransferProxy> m_HdMapData_proxy;
    static std::unique_ptr<com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy> m_calibrationInterface_proxy;
    static std::unique_ptr<rb::aradiaggw::proxy::CalibrationProxy> m_Calibration_Proxy;
    static std::unique_ptr<com::bosch::gnss::proxy::GnssDiagInfoProxy> m_Gnss_Proxy;
    
    DiagComGatewayClient();
    ~DiagComGatewayClient();
    DiagComGatewayClient(const DiagComGatewayClient& copy) = delete;
    DiagComGatewayClient& operator=(const DiagComGatewayClient& assign) = delete;
    bool findAndSubscribeToHdMap();
    bool findAndSubscribeToCalib();
    bool findAndSubscribeToComGateway();
    bool findAndSubscribeToGnss();
    uint16_t convertSensorId(const std::vector<SensorId>& ids);
    uint32_t convertCameraCalibError(const std::vector<CalibError>& calibError);
    uint32_t convertImuCalibError(const std::vector<imu_CalibError>& imu_calibError);
    void convertVectorSensorToVectorU8(const DeltaSensorExtrinsic& input, const ResultStatus& input1, std::vector<uint8_t>& output);
    uint16_t convertdoubleRxRyRzToUint16_t(const double& in);   /*PRQA S 2446 # RB_DEVIATION_PJ-W3_qac_2446*/
    uint16_t convertdoubleTxTyTzToUint16_t(const double& in);   /*PRQA S 2446 # RB_DEVIATION_PJ-W3_qac_2446*/
    uint32_t convertdoubleGnsslongitudeToUint32_t(const double& in);  /*PRQA S 2446 # RB_DEVIATION_PJ-W3_qac_2446*/
    uint32_t convertdoubleGnsslatitudeToUint32_t(const double& in);   /*PRQA S 2446 # RB_DEVIATION_PJ-W3_qac_2446*/
    uint16_t convertdoubleGyroxyzToUint16_t(const double& in);   /*PRQA S 2446 # RB_DEVIATION_PJ-W3_qac_2446*/
    uint32_t convertdoubleAccxyzToUint32_t(const double& in);   /*PRQA S 2446 # RB_DEVIATION_PJ-W3_qac_2446*/
    bool CaliabrationVRequest(RoutineID id, SubFunction sub, const std::vector<uint8_t>& dt, DignoseResponse& vResult);
    uint8_t CalibrationResult(CalibStatus st);
    uint8_t CalibrationOverAllResult(CalibStatus st);

public:    
    static DiagComGatewayClient& getInstance()
    {
        static DiagComGatewayClient instance;
        return instance;
    }

    //DID
    bool getHdMapAccountErrorData(uint32_t& mapError);
    bool getEolCalibResult(std::vector<uint8_t>& status);
    bool getImuCalibResult(std::vector<uint8_t>& status);
    bool getGnssInfo(std::vector<uint8_t>& gnssInfo);
    bool getImuInfo(std::vector<uint8_t>& imuInfo);
    bool getGnssLBandInfo(std::vector<uint8_t>& data);
    #ifdef jetour_qnx
    bool getGnssMEDataInfo(std::vector<uint8_t>& data);
    #endif
    //RID
    bool calibrationEolAlignment(const std::vector<uint8_t>& sensorinfo, std::vector<uint8_t>& eolcalibresult);
    bool calibrationEolAlignmentResult(std::vector<uint8_t>& eolcalibresult);
    bool calibrationAfterSaleAlignment(const std::vector<uint8_t>& sensorinfo, std::vector<uint8_t>& salecalibresult);
    bool calibrationAfterSaleAlignmentResult(std::vector<uint8_t>& salecalibresult);
    bool calibrationTargetInquire(const std::vector<uint8_t>& sensorinfo, std::vector<uint8_t>& inquireresult);
    bool calibrationDynamicAlignment(const std::vector<uint8_t>& sensorinfo, std::vector<uint8_t>& dynamicresult);
    bool calibrationDynamicAlignmentResult(std::vector<uint8_t>& dynamiccalibresult);
    bool calibrationTargetColliection(const std::vector<uint8_t>& sensorinfo, std::vector<uint8_t>& colliectionResult);
    bool calibrationTargetColliectionResult(std::vector<uint8_t>& colliectionResult);

    // raw
    bool calibration(const DignoseRequest& req, DignoseResponse& resp);
};

} //proxy
} //rbcommon
} //diag
#endif
