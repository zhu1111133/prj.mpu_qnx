/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/FlashAdapter/McuUpdater/inc/mcuupdaterequest.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       hhi2sgh
/// @version
/// @remarks

#ifndef MCU_UPDATER_MCU_UPDATE_REQUEST_HPP__
#define MCU_UPDATER_MCU_UPDATE_REQUEST_HPP__

#include "componentParameterRef.hpp"
#include "doipmessagedefine.hpp"
#include "mcuupdatermsgrequest.hpp"
#include "mcuupdaterparameters.hpp"
#include "mcuupdateresult.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
// according to the 36 cmd (chery
// Diagnostic_FBL_20220822_Input_ADCC_FBL_Diag_EEA5.0 ECU bootloader)
constexpr UInt16 TRANSFER_DATA_SEQUENCE_INITIAL_VALUE = 1;
constexpr UInt16 TRANSFER_DATA_SEQUENCE_RESET_VALUE = 0;

class McuUpdateRequest
{
public:
    using UpdateMsgReqPtr = std::unique_ptr<McuUpdateMessageRequest>;
    McuUpdateRequest(ComponentParameterRef& paraRef, UInt16 srcLogicalAddress, UInt16 dstLogicalAddress, String dstIpAddress, String printTag);
    McuUpdateRequest(McuUpdateRequest&) = default;
    McuUpdateRequest& operator=(const McuUpdateRequest&) = default;
    virtual ~McuUpdateRequest();

    Int32 initialize();
    McuUpdateResult doMcuUpgrade(const McuUpdateParameters& updateParas);

private:
    void printResCodeString(UdsResponseType type, const String& printTag);

    UpdateMsgReqPtr& getUpdateMsgRequest();

    // MsgHandlerPtr& getMcuUpdateMsgHandler();

    UdsResponseType getResponse(Vector<UInt8> expectData, const String& strTag, Vector<UInt8>& vGetData);

    void sessionControlReq();
    UdsResponseType sessionControlRes();

    void securityAccessReq_2711();
    UdsResponseType securityAccessRes_2711();

    void securityAccessReq_2712(Vector<UInt8> secKey);
    UdsResponseType securityAccessRes_2712();

    void writeFingPrintReq(UInt8 year, UInt8 month, UInt8 day, String fingerPrint);
    UdsResponseType writeFingPrintRes();

    void eraseMemoryReq(UInt32 memoryAddress, UInt32 memorySize);
    UdsResponseType eraseMemoryRes();

    void requestDownloadReq(UInt64 memoryAddress, UInt64 memorySize);
    UdsResponseType requestDownloadRes();

    // set/get m_sendDataPackagesCounter
    void setSendDataPackagesCounter(UInt64 counter);
    UInt64 getSendDataPackagesCounter() const;

    // set/get m_sendDataSeqCounter
    void setSendDataSeqCounter(UInt16 counter);
    UInt16 getSendDataSeqCounter() const;

    UdsResponseType requestTransferDataReq(Vector<UInt8> buffer, Int32 sendSize);
    UdsResponseType requestTransferDataRes();

    void requestTransferExitReq();
    UdsResponseType requestTransferExitRes();

    void securitySignVerifyReq();
    UdsResponseType securitySignVerifyRes();

    void programDependencyCheckReq();
    UdsResponseType programDependencyCheckRes();

    McuUpdateStatus mcuUpgradePreProcessInner(const McuUpdateParameters& updateParas);
    McuUpdateResult mcuUpgradePreProcess(const McuUpdateParameters& updateParas);

    McuUpdateStatus mcuUpgradeSingleHex(String pkgPath);
    McuUpdateResult mcuUpgradeProcessing(const McuUpdateParameters& updateParas);

    McuUpdateStatus mcuUpgradePostProcessInner();
    McuUpdateResult mcuUpgradePostProcess();
    McuUpdateResult handleUpgradeResult(McuUpdateStatus result);

    void setUpdateCounter(UInt8 num);
    UInt8 getUpdateCounter() const;
    String GetFileName(const String& filePath);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "MCUUpdateReq"; }

private:
    ComponentParameterRef& m_paraRef;
    UInt16 m_srcLogicalAddress;
    UInt16 m_dstLogicalAddress;
    String m_dstIpAddress;
    String m_printTag;
    UInt64 m_sendDataPackagesCounter;
    UInt16 m_sendDataSeqCounter;
    UInt8 m_updateCounter;
    UpdateMsgReqPtr m_updateMsgReqPtr{nullptr};
    McuUpdateStatus m_curUpdateStatus;
    std::mutex m_mutexPrintLog{};
    std::mutex m_mutexSetCounter{};
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  // MCU_UPDATER_MCU_UPDATE_REQUEST_HPP__
