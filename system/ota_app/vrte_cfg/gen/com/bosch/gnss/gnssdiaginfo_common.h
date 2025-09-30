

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
/**
 * \\file  gnssdiaginfo_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for GnssDiagInfo
 *
 */
#ifndef COM_BOSCH_GNSS_GNSSDIAGINFO_H_INCLUDED
#define COM_BOSCH_GNSS_GNSSDIAGINFO_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_cimubiasinterface.h"
#include "impl_type_cimurbvcalibrinterface.h"
#include "impl_type_gnssrawdatainterface.h"
#include "impl_type_imurawdatainterface.h"
#include "impl_type_insinterface.h"
#include "impl_type_idt_struct_gnss_medata.h"
#include "impl_type_imucorrectiondatainterface.h"
#include "impl_type_idt_struct_gnss_pmpmondata.h"


namespace com {
namespace bosch {
namespace gnss {

/**
 * Definition of output structures for methods.
 */
/** Output structure for getGnssInfo. **/
using OutputgetGnssInfo = struct OutputgetGnssInfo {
	  GNSSRawDataInterface gnssdata{};
	};
/** Output structure for getINSInfo. **/
using OutputgetINSInfo = struct OutputgetINSInfo {
	  INSInterface INSdata{};
	};
/** Output structure for getImuInfo. **/
using OutputgetImuInfo = struct OutputgetImuInfo {
	  ImuRawDataInterface imudata{};
	};
/** Output structure for getImubiasInfo. **/
using OutputgetImubiasInfo = struct OutputgetImubiasInfo {
	  CImuBiasInterface imubias{};
	};
/** Output structure for getImuCorrectionInfo. **/
using OutputgetImuCorrectionInfo = struct OutputgetImuCorrectionInfo {
	  ImuCorrectionDataInterface imubias{};
	};
/** Output structure for getImuRbvCalibInfo. **/
using OutputgetImuRbvCalibInfo = struct OutputgetImuRbvCalibInfo {
	  CImuRbvCalibrInterface imuRbv{};
	};
/** Output structure for getGnssLBandInfo. **/
using OutputgetGnssLBandInfo = struct OutputgetGnssLBandInfo {
	  IDT_Struct_Gnss_PmpMonData lbanddata{};
	};
/** Output structure for getGnssMEDataInfo. **/
using OutputgetGnssMEDataInfo = struct OutputgetGnssMEDataInfo {
	  IDT_Struct_Gnss_MEData medata{};
	};

class GnssDiagInfo
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("com.bosch.gnss.GnssDiagInfo")};
        return identifier;
    }
};

} // namespace gnss
} // namespace bosch
} // namespace com

#endif
