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
 * \\file   esminterface_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for EsmInterface
 *
 */
#include "com/bosch/wave3/esm/esminterface_factory.h"
#include "com/bosch/wave3/esm/esminterface_skeleton.h"
#include "com/bosch/wave3/esm/esminterface_mapping.h"
#include "com/bosch/wave3/esm/esminterface_serializer.h"
#include "com/bosch/wave3/esm/esminterface_e2econfig.h"
#include "com/bosch/wave3/esm/esminterface_s2smapping.h"
#include "com/bosch/wave3/esm/esminterface_s2sserializer.h"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
//using Logger = ::com::utils::Logger;

namespace bosch 
{
//using Logger = ::com::utils::Logger;

namespace wave3 
{
//using Logger = ::com::utils::Logger;

namespace esm 
{
//using Logger = ::com::utils::Logger;

namespace skeleton
{

EsmInterfaceSkeleton::EsmInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    //: BaseClass(instanceID, mode)
{
    //EXPECT_CALL(*this, OfferService).Times(1);
    //init();
}

EsmInterfaceSkeleton::~EsmInterfaceSkeleton()
{
    //::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), EsmInterfaceCfg);
    //BaseClass::deinit(this->executerInstanceGetEsmSwitchFwVersion, this->executerInstanceGetSwitchEfuseStatus, this->executerInstanceGetPortLinkStatus, this->executerInstanceGetPortCurSqiValue, this->executerInstanceGetPortMinSqiValue, this->executerInstanceGetPortPolarityStatus, this->executerInstanceGetPortMode, this->executerInstanceSetPortMode, this->executerInstanceGetPortSpeed, this->executerInstanceSetPortSpeed, this->executerInstanceGetPortTestMode, this->executerInstanceSetPortTestMode, this->executerInstanceGetPortLineStatus, this->executerInstanceGetPortDropPktNum, this->executerInstanceEnableTcpdump, this->executerInstanceDisableTcpDump, this->executerInstanceEnableSwitchPortMirror, this->executerInstanceDisableSwitchPortMirror, this->executerInstanceGetPortMibStatistics, this->executerInstanceGetMgbe0_0WorkState, this->executerInstanceReadSwitchReg, this->executerInstanceWriteSwitchReg, this->executerInstanceReadPhyReg, this->executerInstanceWritePhyReg, this->executerInstanceEthWildcardCmd, this->executerInstanceSwitchFwUpdate, this->executerInstanceGetSwitchFwUpdateState);
}

} // namespace skeleton
} // namespace esm
} // namespace wave3
} // namespace bosch
} // namespace com
