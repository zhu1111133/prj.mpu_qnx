/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */
/* PRQA S 1-9999 EOF # test process, do not include any feature */
#include "Testgateway.h"
#include "DiagLog.h"



Testgateway::Testgateway(const ara::com::InstanceIdentifier &f_instance)
    : com::bosch::gnss::skeleton::GnssDiagInfoSkeleton::GnssDiagInfoSkeleton(f_instance)
{
    DIAG_LOG_I << "Testgateway Construct called.";
    try
    {
        this->OfferService();
    }
    catch(...)
    {
        DIAG_LOG_E << "Testgateway: offerService got an excepetion";
    }
}

Testgateway::~Testgateway()
{
    DIAG_LOG_I << "Testgateway Desconstruct called.";
    this->StopOfferService();
}

Testgateway& Testgateway::getInstance()
{
    #ifdef VRTE_R2408
    ara::com::InstanceIdentifier gnss("1");
    #else
    ara::com::InstanceIdentifier gnss("gnss");
    #endif
    static Testgateway s_Instance(gnss);
    return s_Instance;
}

ara::core::Future<OutputgetGnssInfo> Testgateway::getGnssInfo(void)
{
    DIAG_LOG_D << "getGnssInfo()";
    ara::core::Promise<OutputgetGnssInfo> promise;

    OutputgetGnssInfo ret{};
    ret.gnssdata.m_gnss_num_sats = 0x05;
    ret.gnssdata.m_gnss_num_sats_used = 0x05;
    ret.gnssdata.m_snr_avg = 0x60;
    ret.gnssdata.m_pos_type = 0x04;
    ret.gnssdata.m_longitude = 100.5678;
    ret.gnssdata.m_latitude = 50.5678;
    ret.gnssdata.gnss_antenna_status = 0x00;

    promise.set_value(ret);

    return promise.get_future();
}

ara::core::Future<OutputgetImuInfo> Testgateway::getImuInfo(void)
{
    DIAG_LOG_D << "getImuInfo()";
    ara::core::Promise<OutputgetImuInfo> promise;

    OutputgetImuInfo ret{};
    ret.imudata.angular_velocity[0] = 0.1234f;
    ret.imudata.angular_velocity[1] = 1.1234f;
    ret.imudata.angular_velocity[2] = 2.1234f;

    ret.imudata.linear_acceleration[0] = 10.1234f;
    ret.imudata.linear_acceleration[1] = 21.1234f;
    ret.imudata.linear_acceleration[2] = 32.1234f;

    ret.imudata.imu_status = 0x00;

    promise.set_value(ret);

    return promise.get_future();
}

ara::core::Future<OutputgetINSInfo> Testgateway::getINSInfo(void)
{
    DIAG_LOG_D << "getINSInfo()";
    ara::core::Promise<OutputgetINSInfo> promise;

    OutputgetINSInfo ret{};

    promise.set_value(ret);

    return promise.get_future();
}

ara::core::Future<OutputgetImubiasInfo> Testgateway::getImubiasInfo(void)
{
    DIAG_LOG_D << "getImubiasInfo()";
    ara::core::Promise<OutputgetImubiasInfo> promise;

    OutputgetImubiasInfo ret{};

    promise.set_value(ret);

    return promise.get_future();
}

ara::core::Future<OutputgetImuCorrectionInfo> Testgateway::getImuCorrectionInfo(void)
{
    DIAG_LOG_D << "getImuCorrectionInfo()";
    ara::core::Promise<OutputgetImuCorrectionInfo> promise;

    OutputgetImuCorrectionInfo ret{};

    promise.set_value(ret);

    return promise.get_future();
}

ara::core::Future<OutputgetImuRbvCalibInfo> Testgateway::getImuRbvCalibInfo(void)
{
    DIAG_LOG_D << "getImuRbvCalibInfo()";
    ara::core::Promise<OutputgetImuRbvCalibInfo> promise;

    OutputgetImuRbvCalibInfo ret{};

    promise.set_value(ret);

    return promise.get_future();
}

ara::core::Future<OutputgetGnssLBandInfo> Testgateway::getGnssLBandInfo(void)
{
    DIAG_LOG_D << "getGnssLBandInfo()";
    ara::core::Promise<OutputgetGnssLBandInfo> promise;

    OutputgetGnssLBandInfo info{};

    info.lbanddata.MonEntries[0].Cno = 0x64;

    promise.set_value(info);

    return promise.get_future();
}

ara::core::Future<OutputgetGnssMEDataInfo> Testgateway::getGnssMEDataInfo(void)
{
     DIAG_LOG_D << "getGnssLBandInfo()";
    ara::core::Promise<OutputgetGnssMEDataInfo> promise;

    OutputgetGnssMEDataInfo info{};

    info.medata.TrackedSats_L1 = 0x64;
    info.medata.ObsCno_L1 = 0x64;
    info.medata.TrackedSats_L5 = 0x64;
    info.medata.ObsCno_L5 = 0x64;
    
    promise.set_value(info);

    return promise.get_future();
}