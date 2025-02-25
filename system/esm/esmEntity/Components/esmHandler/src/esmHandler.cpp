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

#include "esmHandler.h"

using localEsm::esmHandler;
using localEsm::esmHandlerDiagIf;
using localEsm::TcpdumpDstPort;

/************************************************************************************************
 *                                  Constant Definition
*************************************************************************************************/

/***************************************************************************************
 * Summary:Constructor
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
esmHandler::esmHandler(const ara::com::InstanceIdentifier &f_instance)
    :   com::bosch::wave3::esm::skeleton::EsmInterfaceSkeleton(f_instance, ara::com::MethodCallProcessingMode::kEventSingleThread),
        mDiagIf(esmHandlerDiagIf::getInstance())
        
{
    ;
}
/***************************************************************************************
 * Summary: Destructor
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
esmHandler::~esmHandler()
{
    ESM_LOG_I() << "ESM stop offer service.";
    this->StopOfferService();
}

/***************************************************************************************
 * Summary:
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
esmHandler& esmHandler::getInstance()
{
    const ara::com::InstanceIdentifier fid("1");
    static esmHandler esmHandlerInstance(fid);   /* PRQA S 2328 #RB_DEVIATION_PJ-W3_qac_2328 */
    
    return esmHandlerInstance;
}

/***************************************************************************************
 * Summary:Constructor
 *   
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void esmHandler::OfferEsmService(void)
{
    ESM_LOG_I() << "ESM offer service.";
    static_cast<void>(this->OfferService());
}

/***************************************************************************************
 * Summary:
 *   Get switch firmware version
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetEsmSwitchFwVersion> esmHandler::GetEsmSwitchFwVersion(void)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetEsmSwitchFwVersion> promise;
    com::bosch::wave3::esm::OutputGetEsmSwitchFwVersion ret = { "" };

    ESM_LOG_I() << "Method GetEsmSwitchFwVersion() called.";

    ret.switchFwVer = mDiagIf.GetSwitchFwVersion();
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Get switch E-fuse status
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetSwitchEfuseStatus> esmHandler::GetSwitchEfuseStatus(void)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetSwitchEfuseStatus> promise;
    com::bosch::wave3::esm::OutputGetSwitchEfuseStatus ret = { EfuseStatus::NONE_EFUSE };

    ESM_LOG_I() << "Method GetSwitchEfuseStatus() called.";

    ret.status = mDiagIf.DiagIfGetSwitchEfuseStatus();
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Get all port(PHY) link status
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetPortLinkStatus> esmHandler::GetPortLinkStatus(const vector_uint8_t port)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetPortLinkStatus> promise;
    com::bosch::wave3::esm::OutputGetPortLinkStatus ret;

    ret.status.clear();

    ESM_LOG_I() << "Method GetPortLinkStatus() called.";

    mDiagIf.DiagIfGetPortLinkStatus(port, ret.status);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Get all port(PHY) current sqi value
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetPortCurSqiValue> esmHandler::GetPortCurSqiValue(const vector_uint8_t port)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetPortCurSqiValue> promise;
    com::bosch::wave3::esm::OutputGetPortCurSqiValue ret;

    ESM_LOG_I() << "Method GetPortCurSqiValue() called.";

    mDiagIf.DiagIfGetPortCurSqiValue(port, ret.sqi);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Get all port(PHY) min sqi value
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetPortMinSqiValue> esmHandler::GetPortMinSqiValue(const vector_uint8_t port)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetPortMinSqiValue> promise;
    com::bosch::wave3::esm::OutputGetPortMinSqiValue ret;

    ESM_LOG_I() << "Method GetPortMinSqiValue() called.";

    mDiagIf.DiagIfGetPortMinSqiValue(port, ret.sqi);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Get all port(PHY) polarity detection status
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetPortPolarityStatus> esmHandler::GetPortPolarityStatus(const vector_uint8_t port)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetPortPolarityStatus> promise;
    com::bosch::wave3::esm::OutputGetPortPolarityStatus ret;

    ESM_LOG_I() << "Method GetPortPolarityStatus() called.";

    mDiagIf.DiagIfGetPortPolarityStatus(port, ret.status);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Get all port(PHY) master/slave mode
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetPortMode> esmHandler::GetPortMode(const vector_uint8_t port)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetPortMode> promise;
    com::bosch::wave3::esm::OutputGetPortMode ret;

    ESM_LOG_I() << "Method GetPortMode() called.";

    mDiagIf.DiagIfGetPortMode(port, ret.mode);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Set port(PHY) master/slave mode
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputSetPortMode> esmHandler::SetPortMode(const vector_uint8_t port, const vector_PortMode mode)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputSetPortMode> promise;
    com::bosch::wave3::esm::OutputSetPortMode ret;

    ESM_LOG_I() << "Method SetPortMode() called.";

    mDiagIf.DiagIfSetPortMode(port, mode, ret.result);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Get all port(PHY) speed
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetPortSpeed> esmHandler::GetPortSpeed(const vector_uint8_t port)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetPortSpeed> promise;
    com::bosch::wave3::esm::OutputGetPortSpeed ret;

    ESM_LOG_I() << "Method GetPortSpeed() called.";

    mDiagIf.DiagIfGetPortSpeed(port, ret.speed);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Set port(PHY) speed
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputSetPortSpeed> esmHandler::SetPortSpeed(const vector_uint8_t port, const vector_PortSpeed speed)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputSetPortSpeed> promise;
    com::bosch::wave3::esm::OutputSetPortSpeed ret;

    ESM_LOG_I() << "Method SetPortSpeed() called.";

    mDiagIf.DiagIfSetPortSpeed(port, speed, ret.result);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Get all port(PHY) test mode
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetPortTestMode> esmHandler::GetPortTestMode(const vector_uint8_t port)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetPortTestMode> promise;
    com::bosch::wave3::esm::OutputGetPortTestMode ret;

    ESM_LOG_I() << "Method GetPortTestMode() called.";

    mDiagIf.DiagIfGetPortTestMode(port, ret.mode);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Set port(PHY) test mode
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputSetPortTestMode> esmHandler::SetPortTestMode(const vector_uint8_t port, const vector_uint8_t testMode)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputSetPortTestMode> promise;
    com::bosch::wave3::esm::OutputSetPortTestMode ret;

    ESM_LOG_I() << "Method SetPortTestMode() called.";

    mDiagIf.DiagIfSetPortTestMode(port, testMode, ret.result);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Get all port(PHY) line status(open/short)
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetPortLineStatus> esmHandler::GetPortLineStatus(const vector_uint8_t port)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetPortLineStatus> promise;
    com::bosch::wave3::esm::OutputGetPortLineStatus ret;

    ESM_LOG_I() << "Method GetPortLineStatus() called.";

    mDiagIf.DiagIfGetPortLineStatus(port, ret.status);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Get port drop packet number
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetPortDropPktNum> esmHandler::GetPortDropPktNum(const vector_uint8_t port)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetPortDropPktNum> promise;
    com::bosch::wave3::esm::OutputGetPortDropPktNum ret;

    ESM_LOG_I() << "Method GetPortDropPktNum() called.";

    mDiagIf.DiagIfGetPortDropPktNum(port, ret.pktNum);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Enable tcpdump
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputEnableTcpdump> esmHandler::EnableTcpdump(const uint8_t dumpPort, const uint16_t time)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputEnableTcpdump> promise;
    com::bosch::wave3::esm::OutputEnableTcpdump ret = { EsmResult::SUCCESS };

    ESM_LOG_I() << "Method EnableTcpdump() called.";

    mDiagIf.DiagIfEnableTcpdump(static_cast<TcpdumpDstPort>(dumpPort), time);   /* PRQA S 4899 #RB_DEVIATION_PJ-W3_qac_4899 */

    ret.result  = EsmResult::SUCCESS;
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Disable tcpdump
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputDisableTcpDump> esmHandler::DisableTcpDump(void)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputDisableTcpDump> promise;
    com::bosch::wave3::esm::OutputDisableTcpDump ret = { EsmResult::SUCCESS };

    ESM_LOG_I() << "Method DisableTcpDump() called.";

    mDiagIf.DiagIfDisableTcpDump();

    ret.result  = EsmResult::SUCCESS;
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Enable switch port mirror
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputEnableSwitchPortMirror> esmHandler::EnableSwitchPortMirror(const uint8_t dstPort, const uint16_t srcPortMask, const uint16_t time)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputEnableSwitchPortMirror> promise;
    com::bosch::wave3::esm::OutputEnableSwitchPortMirror ret = { EsmResult::SUCCESS };

    ESM_LOG_I() << "Method EnableSwitchPortMirror() called.";

    mDiagIf.DiagIfEnableSwitchPortMirror(dstPort, srcPortMask, time);
    
    ret.result  = EsmResult::SUCCESS;
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Disable switch port mirror
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputDisableSwitchPortMirror> esmHandler::DisableSwitchPortMirror(void)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputDisableSwitchPortMirror> promise;
    com::bosch::wave3::esm::OutputDisableSwitchPortMirror ret = { EsmResult::SUCCESS };

    ESM_LOG_I() << "Method DisableSwitchPortMirror() called.";

    mDiagIf.DiagIfDisableSwitchPortMirror();

    ret.result  = EsmResult::SUCCESS;
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Get port mib statistics
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetPortMibStatistics> esmHandler::GetPortMibStatistics(const uint8_t port)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetPortMibStatistics> promise;
    com::bosch::wave3::esm::OutputGetPortMibStatistics ret;
    
    ESM_LOG_I() << "Method GetPortMibStatistics() called.";

    mDiagIf.DiagIfGetPortMibStatistics(port, ret.mib);

    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Get switch ATU
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetSwitchATU> esmHandler::GetSwitchATU(void)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetSwitchATU> promise;
    com::bosch::wave3::esm::OutputGetSwitchATU ret;
    
    ESM_LOG_I() << "Method GetSwitchATU() called.";

    mDiagIf.DiagIfGetSwitchATU(ret.atu);

    promise.set_value(ret);

    return promise.get_future();
}

ara::core::Future<com::bosch::wave3::esm::OutputGetMgbe0_0WorkState> esmHandler::GetMgbe0_0WorkState(void)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetMgbe0_0WorkState> promise;
    com::bosch::wave3::esm::OutputGetMgbe0_0WorkState ret = { EsmResult::SUCCESS };

    ESM_LOG_I() << "Method GetMgbe0_0WorkState() called.";
    ret.result   = EsmResult::SUCCESS;

    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Read switch register
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputReadSwitchReg> esmHandler::ReadSwitchReg(const uint8_t port, const uint16_t regAddr)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputReadSwitchReg> promise;
    com::bosch::wave3::esm::OutputReadSwitchReg ret = { 0 };

    ESM_LOG_I() << "Method ReadSwitchReg() called.";

    ret.regVal  = mDiagIf.DiagIfReadSwitchReg(port, regAddr);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Write switch register
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputWriteSwitchReg> esmHandler::WriteSwitchReg
                      (const uint8_t port, const uint16_t regAddr, const uint32_t regVal)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputWriteSwitchReg> promise;
    com::bosch::wave3::esm::OutputWriteSwitchReg ret = { EsmResult::SUCCESS };

    ESM_LOG_I() << "Method WriteSwitchReg() called.";

    ret.result  = mDiagIf.DiagIfWriteSwitchReg(port, regAddr, regVal);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Read PHY register
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputReadPhyReg> esmHandler::ReadPhyReg
                           (const uint8_t port, const uint8_t devAddr, const uint16_t regAddr)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputReadPhyReg> promise;
    com::bosch::wave3::esm::OutputReadPhyReg ret = { 0 };

    ESM_LOG_I() << "Method ReadPhyReg() called.";

    ret.regVal  = mDiagIf.DiagIfReadPhyReg(port, devAddr, regAddr);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Write PHY register
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputWritePhyReg> esmHandler::WritePhyReg
                        (const uint8_t port, const uint8_t devAddr, const uint16_t regAddr, const uint32_t regVal)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputWritePhyReg> promise;
    com::bosch::wave3::esm::OutputWritePhyReg ret = { EsmResult::SUCCESS };

    ESM_LOG_I() << "Method WritePhyReg() called.";

    ret.result  = mDiagIf.DiagIfWritePhyReg(port, devAddr, regAddr, regVal);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Read port frame lose rate
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputReadPortFramLoseRate> esmHandler::ReadPortFramLoseRate(const vector_uint8_t port)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputReadPortFramLoseRate> promise;
    com::bosch::wave3::esm::OutputReadPortFramLoseRate ret;

    ESM_LOG_I() << "Method ReadPortFramLoseRate() called.";

    mDiagIf.DiagIfReadPortFramLoseRate(port, ret.rate);
    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Eth wildcard command
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputEthWildcardCmd> esmHandler::EthWildcardCmd(const string reqCmd)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<com::bosch::wave3::esm::OutputEthWildcardCmd> promise;
    com::bosch::wave3::esm::OutputEthWildcardCmd ret = { "" };

    ESM_LOG_I() << "Method EthWildcardCmd() called, reqcmd: " << reqCmd;

    mDiagIf.DiagIfEthWildcardCmd(reinterpret_cast<const std::string &>(reqCmd), reinterpret_cast<std::string &>(ret.rsp));  /* PRQA S 3031 #RB_DEVIATION_PJ-W3_qac_3031 */

    promise.set_value(ret);

    return promise.get_future();
}

/***************************************************************************************
 * Summary:
 *   Update switch firmware, File name must be an absolute path
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/

#ifdef VRTE_R2306
void esmHandler::SwitchFwUpdate(const string FwFileName)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ESM_LOG_I() << "Method SwitchFwUpdate() called, FwFile: " << FwFileName;

    mDiagIf.StartSwitchFwUpdate(FwFileName.c_str());
    return;
}
#else
ara::core::Future<void> esmHandler::SwitchFwUpdate(const string FwFileName)    /* PRQA S 2009 #RB_DEVIATION_PJ-W3_qac_2009 */
{
    ara::core::Promise<void> promise;

    ESM_LOG_I() << "Method SwitchFwUpdate() called, FwFile: " << FwFileName;

    mDiagIf.StartSwitchFwUpdate(FwFileName.c_str());
    
    promise.set_value();
    return promise.get_future();
}
#endif
/***************************************************************************************
 * Summary:
 *   Get switch firmware upgrade progress
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
ara::core::Future<com::bosch::wave3::esm::OutputGetSwitchFwUpdateState> esmHandler::GetSwitchFwUpdateState(void)
{
    ara::core::Promise<com::bosch::wave3::esm::OutputGetSwitchFwUpdateState> promise;
    com::bosch::wave3::esm::OutputGetSwitchFwUpdateState ret = { { FwUpdateCode::NORMAL, 0 } };
    FwUpdateState  updateState;

    ESM_LOG_I() << "Method GetSwitchFwUpdateState() called.";

    mDiagIf.SwitchFwUpdateState(updateState);

    ret.updateState = updateState;

    promise.set_value(ret);

    return promise.get_future();
}


