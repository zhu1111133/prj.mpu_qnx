

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Common/messagefun.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGEFUN_HPP
#define MESSAGEFUN_HPP

#include "message.hpp"
#include "messageinfo.hpp"
#include "pkginfo.hpp"
#include "logger.hpp"
namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

class MessageFunc : public Message
{
public:
    explicit MessageFunc(const MessageInfo& msgInfo)
        : Message(msgInfo)
    {
    }

    /// Copy Semantics
    MessageFunc(const MessageFunc&) = default;
    /// Move Semantics
    MessageFunc(MessageFunc&& that) noexcept = delete;
    /// Copy Semantics
    MessageFunc& operator=(const MessageFunc& that) = default;
    /// Move Semantics
    MessageFunc& operator=(MessageFunc&&) = delete;
    ~MessageFunc() override = default; /*PRQA S 0204 EOF*/
};

class FuncUpdateResultInd : public MessageFunc
{
    /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
public:
    explicit FuncUpdateResultInd(swupdate::com::UpgradeResultType result = swupdate::com::UpgradeResultType::kIdle, String info = {""}, ErrorCode code = ErrorCode::Ok)
        : MessageFunc(MessageInfo(MsgType::kEvtInd, MsgId::kFuncUpdateResult))
        , m_result(result)
        , m_info(std::move(info))
        , m_code(code)
    {
    }
    ~FuncUpdateResultInd() override = default;
    swupdate::com::UpgradeResultType getResult() const
    {
        return m_result;
    }

    String getInfo() const
    {
        return m_info;
    }

    ErrorCode getCode() const
    {
        return m_code;
    }

private:
    swupdate::com::UpgradeResultType m_result;
    String m_info;
    ErrorCode m_code;
};

class FuncGetVariantInfoReq : public MessageFunc
{
public:
    FuncGetVariantInfoReq(UInt16 didKey)
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetVariantInfo))
        , m_didKey(didKey)
    {
    }
    ~FuncGetVariantInfoReq() override = default;

    UInt16 getDidKey() const
    {
        return m_didKey;
    }

private:
    UInt16 m_didKey;
};

class FuncGetVariantInfoRes : public MessageFunc
{
public:
    explicit FuncGetVariantInfoRes(UInt16 didKey, const String& softwareVersionNumber, const String& hardwareNumber, const String& bootSoftwareIdentification, const String& serialNumber, const String& sparePartNumber, const String& supplierIdentifier, const String& logisticSoftwarePartNumber, const String& vinDataIdentifier)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVariantInfo))
        , m_didKey(didKey)
        , m_softwareVersionNumber{softwareVersionNumber}
        , m_hardwareNumber{hardwareNumber}
        , m_bootSoftwareIdentification{bootSoftwareIdentification}
        , m_serialNumber{serialNumber}
        , m_sparePartNumber{sparePartNumber}
        , m_supplierIdentifier{supplierIdentifier}
        , m_logisticSoftwarePartNumber{logisticSoftwarePartNumber}
        , m_vinDataIdentifier{vinDataIdentifier}
    {
    }
    ~FuncGetVariantInfoRes() override = default;
    UInt16 getDidKey() const
    {
        return m_didKey;
    }
    const String& getSoftwareVersionNumber() const
    {
        return m_softwareVersionNumber;
    }
    const String& getHardwareNumber() const
    {
        return m_hardwareNumber;
    }
    const String& getBootSoftwareIdentification() const
    {
        return m_bootSoftwareIdentification;
    }
    const String& getSerialNumber() const
    {
        return m_serialNumber;
    }
    const String& getSparePartNumber() const
    {
        return m_sparePartNumber;
    }
    const String& getSupplierIdentifier() const
    {
        return m_supplierIdentifier;
    }
    const String& getLogisticSoftwarePartNumber() const
    {
        return m_logisticSoftwarePartNumber;
    }
    const String& getVinDataIdentifier() const
    {
        return m_vinDataIdentifier;
    }

private:
    UInt16 m_didKey;
    String m_softwareVersionNumber{"00.10.00"};  // DID: 0xF189 Variant service
    String m_hardwareNumber{"0.0.1"};            // DID: 0xF089 board id Mapping
    String m_bootSoftwareIdentification{"FF"};   // DID:0xF180 MCU
    String m_serialNumber{"FF"};                 // DID:0xF18C Persistency
    String m_sparePartNumber{"702000045AA"};     // DID:0xF187 persistency
    String m_supplierIdentifier{"1ME"};          // DID: 0xF18A Variant service
    String m_logisticSoftwarePartNumber{"FF"};   // DID: 0xF013 logistic software part number
    String m_vinDataIdentifier{"FF"};            // DID: 0xF190 vin
};

class FuncGetParameterVersionNumberReq : public MessageFunc
{
public:
    FuncGetParameterVersionNumberReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetParameterVersionNumber))
    {
    }
    ~FuncGetParameterVersionNumberReq() override = default;
};

class FuncGetParameterVersionNumberRes : public MessageFunc
{
public:
    explicit FuncGetParameterVersionNumberRes(const String& parameterVersionNumber)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetParameterVersionNumber))
        , m_parameterVersionNumber{parameterVersionNumber}
    {
    }
    ~FuncGetParameterVersionNumberRes() override = default;
    const String& getParameterVersionNumber() const
    {
        return m_parameterVersionNumber;
    }

private:
    String m_parameterVersionNumber{};
};

class FuncGetCampaignStateReq : public MessageFunc
{
public:
    FuncGetCampaignStateReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetCampaignState))
    {
    }
    ~FuncGetCampaignStateReq() override = default;
};

using VdaCampaignStateType = enum class CampaignState : uint8_t {
    kIdle = 0x00U,
    kSyncing = 0x01U,
    kVehiclePackageTransferring = 0x02U,
    kTransferApproving = 0x03U,
    kTransferring = 0x04U,
    kProcessApproving = 0x05U,
    kProcessing = 0x06U,
    kActivateApproving = 0x07U,
    kActivating = 0x08U,
    kVehicleChecking = 0x09U,
    kRollingBack = 0x10U
};

class FuncGetCampaignStateRes : public MessageFunc
{
public:
    explicit FuncGetCampaignStateRes(VdaCampaignStateType type)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetCampaignState))
        , m_vdaCampaignStateType{type}
    {
    }
    ~FuncGetCampaignStateRes() override = default;

private:
    VdaCampaignStateType m_vdaCampaignStateType{VdaCampaignStateType::kIdle};
};

class FuncGetMCUInfoReq : public MessageFunc
{
public:
    FuncGetMCUInfoReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetMCUInfo))
    {
    }
    ~FuncGetMCUInfoReq() override = default;
};

class FuncGetMCUInfoRes : public MessageFunc
{
public:
    FuncGetMCUInfoRes()
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetMCUInfo))
    {
    }
    ~FuncGetMCUInfoRes() override = default;
};

struct VehicleData
{
    String key;
    String value;
};

using VectorVehicleData = Vector<VehicleData>;

class FuncGetVehicleStatusReq : public MessageFunc
{
public:
    FuncGetVehicleStatusReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetVehicleStatus))
    {
    }
    ~FuncGetVehicleStatusReq() override = default;
};

class FuncGetVehicleStatusRes : public MessageFunc
{
public:
    explicit FuncGetVehicleStatusRes(const VectorVehicleData& vehicleDatas)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVehicleStatus))
        , m_vehicleDatas{vehicleDatas}
    {
    }
    ~FuncGetVehicleStatusRes() override = default;
    VectorVehicleData getVehicleDatas() const
    {
        return m_vehicleDatas;
    }

private:
    VectorVehicleData m_vehicleDatas;
};

class FuncStopQueryVehicleStatusReq : public MessageFunc
{
public:
    FuncStopQueryVehicleStatusReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStopQueryVehicleStatus))
    {
    }
    ~FuncStopQueryVehicleStatusReq() override = default;
};

class FuncStopQueryVehicleStatusRes : public MessageFunc
{
public:
    explicit FuncStopQueryVehicleStatusRes()
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncStopQueryVehicleStatus))
    {
    }
    ~FuncStopQueryVehicleStatusRes() override = default;
};

class FuncSystemModeChangeReq : public MessageFunc
{
public:
    using SystemModeType = enum class SystemModeType : uint8_t {
        kSWUpdate = 0x00U,
        kNormal = 0x01U
    };
    explicit FuncSystemModeChangeReq(SystemModeType sysmode)
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncChangeSystemMode))
        , m_sysMode{sysmode}
    {
    }
    ~FuncSystemModeChangeReq() override = default;

    SystemModeType getsysMode() const
    {
        return m_sysMode;
    }

private:
    SystemModeType m_sysMode;
};

class FuncSystemRebootReq : public MessageFunc
{
public:
    FuncSystemRebootReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncSystemReboot))
    {
    }
    ~FuncSystemRebootReq() override = default;

private:
};
class FuncSystemRebootRes : public MessageFunc
{
public:
    FuncSystemRebootRes()
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncSystemReboot))
    {
    }
    ~FuncSystemRebootRes() override = default;

private:
};

class FuncSystemModeChangeRes : public MessageFunc
{
public:
    FuncSystemModeChangeRes()
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncChangeSystemMode))
    {
    }
    ~FuncSystemModeChangeRes() override = default;
};

class FuncStartVehiclePackageReq : public MessageFunc
{
public:
    FuncStartVehiclePackageReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartVehiclePackage))
    {
    }
    ~FuncStartVehiclePackageReq() override = default;
};

class FuncStartVehiclePackageRes : public MessageFunc
{
public:
    FuncStartVehiclePackageRes()
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartVehiclePackage))
    {
    }
    ~FuncStartVehiclePackageRes() override = default;
};

class FuncTransferVehiclePackageReq : public MessageFunc /*PRQA S 2118 EOF*/
{
public:
    /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
    explicit FuncTransferVehiclePackageReq(PkgInfo::Ptr pkgInfo, Bool enableRollback)
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferVehiclePackage))
        , m_pkgInfoPtr(pkgInfo)
        , m_enableRollback(enableRollback)
    {
    }
    FuncTransferVehiclePackageReq(const FuncTransferVehiclePackageReq& other) = default;
    FuncTransferVehiclePackageReq& operator=(const FuncTransferVehiclePackageReq& that) = default;
    ~FuncTransferVehiclePackageReq() override = default;

    PkgInfo::Ptr getPkgInfoPtr() const
    {
        return m_pkgInfoPtr;
    }

    Bool getEnableRollback() const
    {
        return m_enableRollback;
    }

private:
    PkgInfo::Ptr m_pkgInfoPtr;
    Bool m_enableRollback;
};

class FuncTransferVehiclePackageReqProxy : public MessageFunc /*PRQA S 2118 EOF*/
{
    public:
    FuncTransferVehiclePackageReqProxy()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferVehiclePackage))
    {
    }
    ~FuncTransferVehiclePackageReqProxy() override = default;
};


class FuncTransferVehiclePackageRes : public MessageFunc
{
public:
    explicit FuncTransferVehiclePackageRes(const Array<UInt8, 16>& vehiclePackageId)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncTransferVehiclePackage))
        , m_vehiclePackageId{vehiclePackageId}
    {
    }
    ~FuncTransferVehiclePackageRes() override = default;

private:
    Array<UInt8, 16> m_vehiclePackageId;
};


class FuncTransferVehiclePackageDataReqProxy : public MessageFunc /*PRQA S 2118 EOF*/
{
    public:
    FuncTransferVehiclePackageDataReqProxy()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferVehiclePackageData))
    {
    }
    ~FuncTransferVehiclePackageDataReqProxy() override = default;
};



class FuncTransferVehiclePackageDataReq : public MessageFunc
{
public:
    /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
    explicit FuncTransferVehiclePackageDataReq(PkgInfo::Ptr pkgInfo)
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferVehiclePackageData))
        , m_pkgInfoPtr(pkgInfo)
    {
    }
    FuncTransferVehiclePackageDataReq(const FuncTransferVehiclePackageDataReq& other) = default;
    FuncTransferVehiclePackageDataReq& operator=(const FuncTransferVehiclePackageDataReq& that) = default;
    ~FuncTransferVehiclePackageDataReq() override = default;

    PkgInfo::Ptr getPkgInfoPtr() const
    {
        return m_pkgInfoPtr;
    }

private:
    PkgInfo::Ptr m_pkgInfoPtr;
};

class FuncTransferVehiclePackageDataRes : public MessageFunc
{
public:
    FuncTransferVehiclePackageDataRes()
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncTransferVehiclePackageData))
    {
    }
};


class FuncTransferSoftwarePackageDataReqProxy : public MessageFunc /*PRQA S 2118 EOF*/
{
    public:
    FuncTransferSoftwarePackageDataReqProxy()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferSoftwarePackageData))
    {
    }
    ~FuncTransferSoftwarePackageDataReqProxy() override = default;
};


class FuncTransferSoftwarePackageDataProxy : public MessageFunc /*PRQA S 2118 EOF*/
{
    public:
    FuncTransferSoftwarePackageDataProxy()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferSoftwarePackageDataProxy))
    {
    }
    ~FuncTransferSoftwarePackageDataProxy() override = default;
};


class FuncActiveProxy : public MessageFunc /*PRQA S 2118 EOF*/
{
    public:
    FuncActiveProxy()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncActiveProxy))
    {
    }
    ~FuncActiveProxy() override = default;
};



class FuncTransferSoftwarePackageExitProxy : public MessageFunc /*PRQA S 2118 EOF*/
{
    public:
    FuncTransferSoftwarePackageExitProxy()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferSoftwarePackageExitProxy))
    {
    }
    ~FuncTransferSoftwarePackageExitProxy() override = default;
};


class FuncTransferSoftwarePackageDataReq : public MessageFunc
{
public:
    using Ptr = std::shared_ptr<FuncTransferSoftwarePackageDataReq>;
    /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
    explicit FuncTransferSoftwarePackageDataReq(PkgInfo::Ptr pkgInfo, UInt64 totalSize)
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncTransferSoftwarePackageData))
        , m_pkgInfoPtr(pkgInfo)
        , m_swpkgTotalSize(totalSize)
    {
    }

    FuncTransferSoftwarePackageDataReq& operator=(const FuncTransferSoftwarePackageDataReq& that) = default;
    FuncTransferSoftwarePackageDataReq(const FuncTransferSoftwarePackageDataReq& other) = default;
    ~FuncTransferSoftwarePackageDataReq() override = default;

    PkgInfo::Ptr getPkgInfoPtr() const
    {
        return m_pkgInfoPtr;
    }
    UInt64 getSwpkgTotalSize() const
    {
        return m_swpkgTotalSize;
    }

private:
    PkgInfo::Ptr m_pkgInfoPtr;
    UInt64 m_swpkgTotalSize;
};

class FuncTransferSoftwarePackageDataRes : public MessageFunc
{
public:
    /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
    explicit FuncTransferSoftwarePackageDataRes(PkgInfo::Ptr pkgInfo)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncTransferSoftwarePackageData))
        , m_pkgInfoPtr(pkgInfo)
    {
    }

    FuncTransferSoftwarePackageDataRes& operator=(const FuncTransferSoftwarePackageDataRes& that) = default;
    FuncTransferSoftwarePackageDataRes(const FuncTransferSoftwarePackageDataRes& other) = default;
    ~FuncTransferSoftwarePackageDataRes() override = default;

    PkgInfo::Ptr getPkgInfoPtr() const
    {
        return m_pkgInfoPtr;
    }

private:
    PkgInfo::Ptr m_pkgInfoPtr;
};

class FuncStartUpdatingReq : public MessageFunc
{
public:
    FuncStartUpdatingReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartUpdating))
    {
    }
};

class FuncStartUpdatingRes : public MessageFunc
{
public:
    FuncStartUpdatingRes()
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartUpdating))
    {
    }
};

class FuncStartActivatingReq : public MessageFunc
{
public:
    FuncStartActivatingReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartActivating))
    {
    }
};

class FuncStartActivatingRes : public MessageFunc
{
public:
    FuncStartActivatingRes()
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartActivating))
    {
    }
};

class FuncClearDTCReq : public MessageFunc
{
public:
    FuncClearDTCReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncClearDTC))
    {
    }
};

class FuncClearDTCRes : public MessageFunc
{
public:
    FuncClearDTCRes()
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncClearDTC))
    {
    }
};

class FuncResetInd : public MessageFunc
{
public:
    FuncResetInd()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncResetInd))
    {
    }
};

class FuncCheckModeReq : public MessageFunc
{
public:
    FuncCheckModeReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncCheckMode))
    {
    }
};

class FuncCheckModeRes : public MessageFunc
{
public:
    explicit FuncCheckModeRes(Bool bReady)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncCheckMode))
        , m_ready{bReady}
    {
    }
    ~FuncCheckModeRes() override = default;
    Bool getReady() const
    {
        return m_ready;
    }

private:
    Bool m_ready{false};
};

class FuncSwProcessProgressInd : public MessageFunc
{
public:
    FuncSwProcessProgressInd()
        : MessageFunc(MessageInfo(MsgType::kEvtInd, MsgId::kFuncSwProcessProgressInd))
    {
    }
};

class FuncCancelAsRevertReq : public MessageFunc
{
public:
    FuncCancelAsRevertReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncCancelAsRevert))
    {
    }
};

class FuncCancelAsRevertRes : public MessageFunc
{
public:
    FuncCancelAsRevertRes()
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRevert))
    {
    }
};

class FuncCancelAsRollbackReq : public MessageFunc
{
public:
    FuncCancelAsRollbackReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncCancelAsRollback))
    {
    }
};

class FuncCancelAsRollbackRes : public MessageFunc
{
public:
    FuncCancelAsRollbackRes()
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRollback))
    {
    }
};

class FuncGetCampaignHistoryReq : public MessageFunc
{
public:
    /// Parameterized constructor.
    explicit FuncGetCampaignHistoryReq(UInt64 timestampGE, UInt64 timestampLT)
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetCampaignHistory))
        , m_timestampGE(std::move(timestampGE))
        , m_timestampLT(std::move(timestampLT))
    {
    }

    UInt64 getTimestampGE() const
    {
        return m_timestampGE;
    }

    UInt64 getTimestampLT() const
    {
        return m_timestampLT;
    }

private:
    UInt64 m_timestampGE;
    UInt64 m_timestampLT;
};

class FuncGetCampaignHistoryRes : public MessageFunc
{
public:
    /// Parameterized constructor.
    explicit FuncGetCampaignHistoryRes(swupdate::com::OTACampaignHistoryType&& history)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetCampaignHistory))
        , m_history(std::move(history))
    {
    }

    swupdate::com::OTACampaignHistoryType getHistory() const
    {
        return m_history;
    }

    ErrorCode calculateFailureError() const
    {
        for (const auto& it : m_history.HistoryVector.HistoryVector) {
            /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
            ErrorCode code = static_cast<ErrorCode>(it.FailureError);
            if (code != ErrorCode::Ok) {
                // return the first error code we meet
                return code;
            }
        }
        return ErrorCode::Ok;
    }

private:
    swupdate::com::OTACampaignHistoryType m_history;
};

using ModuleGetActiveBootChainType = enum class ModuleGetActiveBootChain : UInt8
{
    kDaProvider = 0,
    kDiagProvider = 1,
};
class FuncGetActiveBootChainReq : public MessageFunc
{
public:
    explicit FuncGetActiveBootChainReq(ModuleGetActiveBootChainType type)
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetActiveBootChain))
        , m_moduleType(type)
    {
    }
    const ModuleGetActiveBootChainType& getModuleType() const
    {
        return m_moduleType;
    }

private:
    ModuleGetActiveBootChainType m_moduleType{};
};

class FuncGetActivateBootChainRes : public MessageFunc
{
public:
    explicit FuncGetActivateBootChainRes(const String& activeBootChain)
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetActiveBootChain))
        , m_activeBootChain(activeBootChain)
    {
    }

    const String& getActiveBootChain() const
    {
        return m_activeBootChain;
    }

private:
    String m_activeBootChain;
};

class FuncChangeBootChainReq : public MessageFunc
{
public:
    explicit FuncChangeBootChainReq()
        : MessageFunc(MessageInfo(MsgType::kPrcReq, MsgId::kFuncChangeBootChain))
    {
    }
};

class FuncChangeBootChainRes : public MessageFunc
{
public:
    explicit FuncChangeBootChainRes()
        : MessageFunc(MessageInfo(MsgType::kPrcRes, MsgId::kFuncChangeBootChain))
    {
    }
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGEFUN_HPP
