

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

/// @file         src/app/Ucm/Common/message_fun.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGEFUN_HPP
#define MESSAGEFUN_HPP

#include "message.hpp"
#include "messageinfo.hpp"
#include "common_type.hpp"
#include "upgradehistory.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using swupdate::com::ErrorCode;
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

class MessageFunc : public Message
{
public:
    explicit MessageFunc(const MessageInfo& msgInfo)
        : Message{msgInfo}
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

class FuncGetVariantInfoReq : public MessageFunc
{
public:
    FuncGetVariantInfoReq()
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetVariantInfo)}
    {
    }
};

class FuncGetVariantInfoRes : public MessageFunc
{
public:
    FuncGetVariantInfoRes(const String& softwareVersionNumber, const String& hardwareNumber, const String& serialNumber, const String& sparePartNumber, const String& supplierIdentifier)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVariantInfo)}
        , m_softwareVersionNumber{softwareVersionNumber}
        , m_hardwareNumber{hardwareNumber}
        , m_serialNumber{serialNumber}
        , m_sparePartNumber{sparePartNumber}
        , m_supplierIdentifier{supplierIdentifier}
    {
    }
    String getSoftwareVersionNumber() const
    {
        return m_softwareVersionNumber;
    }
    String getHardwareNumber() const
    {
        return m_hardwareNumber;
    }
    String getSerialNumber() const
    {
        return m_serialNumber;
    }
    String getSparePartNumber() const
    {
        return m_sparePartNumber;
    }
    String getSupplierIdentifier() const
    {
        return m_supplierIdentifier;
    }

private:
    String m_softwareVersionNumber{"00.10.00"};  // DID: 0xF189 Variant service
    String m_hardwareNumber{"0.0.1"};            // DID: 0xF089 board id Mapping
    String m_serialNumber{"FF"};                 // DID:0xF18C Persistency
    String m_sparePartNumber{"702000045AA"};     // DID:0xF187 persistency
    String m_supplierIdentifier{"1ME"};          // DID: 0xF18A Variant service
};

class FuncGetMCUInfoReq : public MessageFunc
{
public:
    FuncGetMCUInfoReq()
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetMCUInfo)}
    {
    }
};

class FuncGetMCUInfoRes : public MessageFunc
{
public:
    FuncGetMCUInfoRes()
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetMCUInfo)}
    {
    }
};

class FuncGetVehicleStatusReq : public MessageFunc
{
public:
    FuncGetVehicleStatusReq()
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncGetVehicleStatus)}
    {
    }
};

class FuncGetVehicleStatusRes : public MessageFunc
{
public:
    FuncGetVehicleStatusRes()
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncGetVehicleStatus)}
    {
    }
};

class FuncSystemModeChangeReq : public MessageFunc
{
public:
    using SystemModeType = enum class SystemModeType : uint8_t {
        kSWUpdate = 0x00U,
        kNormal = 0x01U
    };
    explicit FuncSystemModeChangeReq(SystemModeType sysmode)
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncChangeSystemMode)}
        , m_sysMode{sysmode}
    {
    }

    SystemModeType getsysMode() const
    {
        return m_sysMode;
    }

private:
    SystemModeType m_sysMode;
};

class FuncSystemModeChangeRes : public MessageFunc
{
public:
    FuncSystemModeChangeRes()
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncChangeSystemMode)}
    {
    }
};

class FuncStartVehiclePackageReq : public MessageFunc
{
public:
    FuncStartVehiclePackageReq()
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartVehiclePackage)}
    {
    }
};

class FuncStartVehiclePackageRes : public MessageFunc
{
public:
    FuncStartVehiclePackageRes()
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartVehiclePackage)}
    {
    }
};

class FuncTransferVehiclePackageRes : public MessageFunc
{
public:
    explicit FuncTransferVehiclePackageRes(const Array<UInt8, 16>& vehiclePackageId)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncTransferVehiclePackage)}
        , m_vehiclePackageId{vehiclePackageId}
    {
    }

private:
    Array<UInt8, 16> m_vehiclePackageId;
};

class FuncTransferVehiclePackageDataRes : public MessageFunc
{
public:
    FuncTransferVehiclePackageDataRes()
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncTransferVehiclePackageData)}
    {
    }
};

class FuncStartUpdatingReq : public MessageFunc
{
public:
    FuncStartUpdatingReq(ArtifactType artifactType, const Vector<Map<String, String>>& vPkgPath)
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartUpdating)}
        , m_artifactType{artifactType}
        , m_vPkgPath{vPkgPath}
    {
    }
    ~FuncStartUpdatingReq() override = default;

    ArtifactType getType() const
    {
        return m_artifactType;
    }

    /* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
    /* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
    Bool getPkgPath(Vector<Map<String, String>>& vPkgPath) const
    {
        Bool ret{false};
        if (!m_vPkgPath.empty()) {
            ret = true;
            vPkgPath = m_vPkgPath;
        }
        return ret;
    }

private:
    ArtifactType m_artifactType{ArtifactType::Unknown};
    Vector<Map<String, String>> m_vPkgPath{};
};

class FuncStartUpdatingRes : public MessageFunc
{
public:
    using Result = enum class ResultDef : UInt8 {
        Updating = 0x01,
        Success = 0x02,
        Failed = 0x03,
        Unknown = 0xFF,
    };

    FuncStartUpdatingRes(ArtifactType artifactType, Result result)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartUpdating)}
        , m_artifactType{artifactType}
        , m_result{result}
    {
    }
    ~FuncStartUpdatingRes() override = default;

    Result getResult() const
    {
        return m_result;
    }
    ArtifactType getType() const
    {
        return m_artifactType;
    }

private:
    ArtifactType m_artifactType{ArtifactType::Unknown};
    Result m_result{Result::Unknown};
};

class FuncStartFinishingReq : public MessageFunc
{
public:
    FuncStartFinishingReq()
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncStartFinishing)}
    {
    }
    ~FuncStartFinishingReq() override = default;
};

class FuncStartFinishingRes : public MessageFunc
{
public:
    explicit FuncStartFinishingRes(Bool result)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncStartFinishing)}
        , m_result{result}
    {
    }
    ~FuncStartFinishingRes() override = default;

    Bool getResult() const
    {
        return m_result;
    }

private:
    Bool m_result;
};

class FuncClearDTCReq : public MessageFunc
{
public:
    FuncClearDTCReq()
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncClearDTC)}
    {
    }
    ~FuncClearDTCReq() override = default;
};

class FuncClearDTCRes : public MessageFunc
{
public:
    FuncClearDTCRes()
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncClearDTC)}
    {
    }
    ~FuncClearDTCRes() override = default;
};

class FuncCancelAsRevertReq : public MessageFunc
{
public:
    FuncCancelAsRevertReq(ArtifactType artifactType, const Vector<Map<String, String>>& vPkgPath)
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncCancelAsRevert)}
        , m_artifactType{artifactType}
        , m_vPkgPath(vPkgPath)
    {
    }

    ArtifactType getType() const
    {
        return m_artifactType;
    }
    Bool getPkgPath(Vector<Map<String, String>>& vPkgPath) const
    {
        Bool ret{false};
        if (!m_vPkgPath.empty()) {
            ret = true;
            vPkgPath = m_vPkgPath;
        }
        return ret;
    }

private:
    ArtifactType m_artifactType{ArtifactType::Unknown};
    Vector<Map<String, String>> m_vPkgPath{};
};

class FuncCancelAsRevertRes : public MessageFunc
{
public:
    using Result = enum class ResultDef : UInt8 {
        Updating = 0x01,
        Success = 0x02,
        Failed = 0x03,
        Unknown = 0xFF,
    };

    FuncCancelAsRevertRes(ArtifactType artifactType, Result result)
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRevert)}
        , m_artifactType{artifactType}
        , m_result{result}
    {
    }

    Result getResult() const
    {
        return m_result;
    }
    ArtifactType getType() const
    {
        return m_artifactType;
    }

private:
    ArtifactType m_artifactType{ArtifactType::Unknown};
    Result m_result{Result::Unknown};
};

class FuncCancelAsRollbackReq : public MessageFunc
{
public:
    FuncCancelAsRollbackReq()
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncCancelAsRollback)}
    {
    }
};

class FuncCancelAsRollbackRes : public MessageFunc
{
public:
    FuncCancelAsRollbackRes()
        : MessageFunc{MessageInfo(MsgType::kPrcRes, MsgId::kFuncCancelAsRollback)}
    {
    }
};

class FuncEthFuseStatusReadReq : public MessageFunc
{
public:
    FuncEthFuseStatusReadReq()
        : MessageFunc{MessageInfo(MsgType::kPrcReq, MsgId::kFuncEthEfuseStsReadReq)}
    {
    }
};

class FuncUpdateResultInd : public MessageFunc
{
public:
    explicit FuncUpdateResultInd(swupdate::com::UpgradeResultType result = swupdate::com::UpgradeResultType::kIdle, UInt8 progress = 0u, const String& info = {""}, ErrorCode code = ErrorCode::Ok)
        : MessageFunc{MessageInfo(MsgType::kEvtInd, MsgId::kFuncUpdateResult)}
        , m_result{result}
        , m_info{info}
        , m_code{code}
        , m_progress{progress}
    {
    }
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

    UInt8 getProgress() const
    {
        return m_progress;
    }

private:
    swupdate::com::UpgradeResultType m_result;
    String m_info;
    ErrorCode m_code;
    UInt8 m_progress;
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  //MESSAGEFUN_HPP
