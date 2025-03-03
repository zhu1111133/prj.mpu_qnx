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

#ifndef _ESM_HANDLER_H_
#define _ESM_HANDLER_H_

/* Include std libraries */
#include <array>
#include <csignal>  /* PRQA S 5187 #RB_DEVIATION_PJ-W3_ascm_5187 */
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <vector>
#include <fcntl.h>
/* Include generated proxy-skeletons and impl_types*/

/* Include ara-libs */
#include "ara/core/promise.h"
#include "esmType.h"
#include "ara/core/future.h"
#include "ara/log/logger.h"
#include "impl_type_portspeed.h"
#include "impl_type_vector_switchatu.h"
#include "esmLog.h"
//#include "com/bosch/wave3/esm/esminterface_skeleton.h"
#include "esmHandlerDiagIf.h"
//#include "impl_type_tcpdumpdstport.h"
//---
#include "ara/core/abort.h"
using localEsm::esmHandlerDiagIf;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

int32_t SwitchMgrStart();

namespace localEsm{

class esmHandler : public com::bosch::wave3::esm::skeleton::EsmInterfaceSkeleton      // PRQA S 2613
{
private:

    explicit esmHandler(const ara::com::InstanceIdentifier& f_instance);
    esmHandler & operator = (const esmHandler &)   /* PRQA S 4072,1724 #RB_DEVIATION_PJ-W3_qac_4072 #RB_DEVIATION_PJ-W3_rcma_1724 */
    {
        return *this;
    }

public:
    ~esmHandler();
    static esmHandler& getInstance();
    void OfferEsmService(void);
    esmHandlerDiagIf mDiagIf;
    
    ara::core::Future<com::bosch::wave3::esm::OutputGetEsmSwitchFwVersion> GetEsmSwitchFwVersion(void) override;
    ara::core::Future<com::bosch::wave3::esm::OutputGetSwitchEfuseStatus> GetSwitchEfuseStatus(void) override;
    ara::core::Future<com::bosch::wave3::esm::OutputGetPortLinkStatus> GetPortLinkStatus(const vector_uint8_t port) override;
    ara::core::Future<com::bosch::wave3::esm::OutputGetPortCurSqiValue> GetPortCurSqiValue(const vector_uint8_t port) override;
    ara::core::Future<com::bosch::wave3::esm::OutputGetPortMinSqiValue> GetPortMinSqiValue(const vector_uint8_t port) override;
    ara::core::Future<com::bosch::wave3::esm::OutputGetPortPolarityStatus> GetPortPolarityStatus(const vector_uint8_t port) override;
    ara::core::Future<com::bosch::wave3::esm::OutputGetPortMode> GetPortMode(const vector_uint8_t port) override;
    ara::core::Future<com::bosch::wave3::esm::OutputSetPortMode> SetPortMode(const vector_uint8_t port, const vector_PortMode mode) override;
    ara::core::Future<com::bosch::wave3::esm::OutputGetPortSpeed> GetPortSpeed(const vector_uint8_t port) override;
    ara::core::Future<com::bosch::wave3::esm::OutputSetPortSpeed> SetPortSpeed(const vector_uint8_t port, const vector_PortSpeed speed) override;
    ara::core::Future<com::bosch::wave3::esm::OutputGetPortTestMode> GetPortTestMode(const vector_uint8_t port) override;
    ara::core::Future<com::bosch::wave3::esm::OutputSetPortTestMode> SetPortTestMode(const vector_uint8_t port, const vector_uint8_t testMode) override;
    ara::core::Future<com::bosch::wave3::esm::OutputGetPortLineStatus> GetPortLineStatus(const vector_uint8_t port) override;
    ara::core::Future<com::bosch::wave3::esm::OutputGetPortDropPktNum> GetPortDropPktNum(const vector_uint8_t port) override;
    ara::core::Future<com::bosch::wave3::esm::OutputEnableTcpdump> EnableTcpdump(const uint8_t dumpPort, const uint16_t time) override;
    ara::core::Future<com::bosch::wave3::esm::OutputDisableTcpDump> DisableTcpDump(void) override;
    ara::core::Future<com::bosch::wave3::esm::OutputEnableSwitchPortMirror> EnableSwitchPortMirror(const uint8_t dstPort, const uint16_t srcPortMask, const uint16_t time) override;
    ara::core::Future<com::bosch::wave3::esm::OutputDisableSwitchPortMirror> DisableSwitchPortMirror(void) override;
    ara::core::Future<com::bosch::wave3::esm::OutputGetPortMibStatistics> GetPortMibStatistics(const uint8_t port) override;
    ara::core::Future<com::bosch::wave3::esm::OutputGetSwitchATU> GetSwitchATU(void) override;
    ara::core::Future<com::bosch::wave3::esm::OutputGetMgbe0_0WorkState> GetMgbe0_0WorkState(void) override;
    ara::core::Future<com::bosch::wave3::esm::OutputReadSwitchReg> ReadSwitchReg(const uint8_t port, const uint16_t regAddr) override;
    ara::core::Future<com::bosch::wave3::esm::OutputWriteSwitchReg> WriteSwitchReg(const uint8_t port, const uint16_t regAddr, const uint32_t regVal) override;
    ara::core::Future<com::bosch::wave3::esm::OutputReadPhyReg> ReadPhyReg(const uint8_t port, const uint8_t devAddr, const uint16_t regAddr) override;
    ara::core::Future<com::bosch::wave3::esm::OutputWritePhyReg> WritePhyReg(const uint8_t port, const uint8_t devAddr, const uint16_t regAddr, const uint32_t regVal) override;
    ara::core::Future<com::bosch::wave3::esm::OutputReadPortFramLoseRate> ReadPortFramLoseRate(const vector_uint8_t port) override;
    ara::core::Future<com::bosch::wave3::esm::OutputEthWildcardCmd> EthWildcardCmd(const string reqCmd) override;
	#ifdef VRTE_R2306
		void SwitchFwUpdate(const string FwFileName) override;
    #else
	ara::core::Future<void> SwitchFwUpdate(const string FwFileName) override;
	#endif
    ara::core::Future<com::bosch::wave3::esm::OutputGetSwitchFwUpdateState> GetSwitchFwUpdateState(void) override;
};

}

#endif
