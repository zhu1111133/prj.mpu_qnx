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

#ifndef _TESTGATEWAY_H_
#define _TESTGATEWAY_H_   /*PRQA S 5003 ++*/

/* Include std libraries */
#include <array>
#include <csignal>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <vector>
/* Include generated proxy-skeletons and impl_types*/

/* Include ara-libs */
#include "DiagType.h"
#include "com/bosch/gnss/gnssdiaginfo_skeleton.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

using com::bosch::gnss::OutputgetGnssInfo;
using com::bosch::gnss::OutputgetImuInfo;
using com::bosch::gnss::OutputgetINSInfo;
using com::bosch::gnss::OutputgetImubiasInfo;
using com::bosch::gnss::OutputgetImuCorrectionInfo;
using com::bosch::gnss::OutputgetImuRbvCalibInfo;
using com::bosch::gnss::OutputgetGnssLBandInfo;
using com::bosch::gnss::OutputgetGnssMEDataInfo;

class Testgateway : public com::bosch::gnss::skeleton::GnssDiagInfoSkeleton
{
private:
    Testgateway(const ara::com::InstanceIdentifier& f_instance);
    Testgateway(const Testgateway&) = delete;
    Testgateway& operator=(const Testgateway&) = delete;

public:
    ~Testgateway();
    static Testgateway& getInstance();
    ara::core::Future<OutputgetGnssInfo> getGnssInfo(void) override;
    ara::core::Future<OutputgetImuInfo> getImuInfo(void) override;
    ara::core::Future<OutputgetINSInfo> getINSInfo(void) override;
    ara::core::Future<OutputgetImubiasInfo> getImubiasInfo(void) override;
    ara::core::Future<OutputgetImuCorrectionInfo> getImuCorrectionInfo(void) override;
    ara::core::Future<OutputgetImuRbvCalibInfo> getImuRbvCalibInfo(void) override;
    ara::core::Future<OutputgetGnssLBandInfo> getGnssLBandInfo(void) override;
    ara::core::Future<OutputgetGnssMEDataInfo> getGnssMEDataInfo(void) override;
};

#endif
