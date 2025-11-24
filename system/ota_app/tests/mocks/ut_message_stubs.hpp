#pragma once
#include "mock_core_base.hpp"
#include "message.hpp"

// Include real header to have class PkgInfo and typedef Ptr
#include "../../src/app/otaclient/Components/FunctionManager/inc/pkginfo.hpp"

// Convenience alias (optional)
using OtacPkgInfoPtr = bosch::bsw::otaclient::PkgInfo::Ptr;

struct DaGetReadyReq : bosch::bsw::swupdate::com::Message {
    DaGetReadyReq() : Message({bosch::bsw::swupdate::com::MsgType::kPrcReq,
                               bosch::bsw::swupdate::com::MsgId::kDaGetReady}) {}
};
struct DaGetInfoRes : bosch::bsw::swupdate::com::Message {
    DaGetInfoRes() : Message({bosch::bsw::swupdate::com::MsgType::kPrcRes,
                              bosch::bsw::swupdate::com::MsgId::kDaGetInfo}) {}
    bosch::bsw::String getSoftwareVersionNumber() const { return "1.0.0"; }
};
struct DaGetResultInd : bosch::bsw::swupdate::com::Message {
    DaGetResultInd() : Message({bosch::bsw::swupdate::com::MsgType::kEvtInd,
                                bosch::bsw::swupdate::com::MsgId::kDaGetResultInd}) {}
    bosch::bsw::String getDetailInfo() const { return "detail"; }
};

struct FuncCheckModeRes { explicit FuncCheckModeRes(bool) {} };

struct FuncSystemModeChangeRes {};

struct FuncGetVehicleStatusRes : bosch::bsw::swupdate::com::Message {
    explicit FuncGetVehicleStatusRes(const bosch::bsw::otaclient::VectorVehicleData&)
        : Message({bosch::bsw::swupdate::com::MsgType::kPrcRes,
                   bosch::bsw::swupdate::com::MsgId::kFuncGetVehicleStatus}) {}
};

struct FuncTransferVehiclePackageReqProxy {};
struct FuncTransferVehiclePackageRes {
    explicit FuncTransferVehiclePackageRes(const std::array<unsigned char,16>&) {}
};

struct FuncTransferVehiclePackageDataReqProxy {};
struct FuncTransferVehiclePackageDataRes {};

struct FuncTransferSoftwarePackageDataReq : bosch::bsw::swupdate::com::Message {
    using Ptr = std::shared_ptr<FuncTransferSoftwarePackageDataReq>;
    FuncTransferSoftwarePackageDataReq()
        : Message({bosch::bsw::swupdate::com::MsgType::kPrcReq,
                   bosch::bsw::swupdate::com::MsgId::kFuncTransferSoftwarePackageData},
                  bosch::bsw::swupdate::com::kNewSeqId) {}
    OtacPkgInfoPtr getPkgInfoPtr() { return nullptr; } 
    bosch::bsw::UInt32 getSeqId() const { return 1; }
};

struct FuncTransferSoftwarePackageDataReqProxy {};
struct FuncTransferSoftwarePackageDataProxy {};
struct FuncTransferSoftwarePackageExitProxy {};
struct FuncTransferSoftwarePackageDataRes {
    explicit FuncTransferSoftwarePackageDataRes(OtacPkgInfoPtr) {}
};

struct FuncActiveProxy {};
struct FuncSystemModeChangeReq {
    enum class SystemModeType { kNormal=0 };
    explicit FuncSystemModeChangeReq(SystemModeType){}
};

struct UcmmUpdateFinishReq { explicit UcmmUpdateFinishReq(bool) {} };
struct FuncSystemRebootReq {};
struct UcmmVehiclePackageTransferReq {};
struct UcmmStartUpdatingReq {};
struct UcmmSoftwarePackageTransferReq { explicit UcmmSoftwarePackageTransferReq(const std::string&){} };
struct DiagUpgradeStartReq {
    DiagUpgradeStartReq(bool,bool,bool,bool,bool,bool,std::string&) {}
    DiagUpgradeStartReq(bool a,bool b,bool c,bool d,std::string& s)
        : DiagUpgradeStartReq(a,b,c,d,false,false,s) {}
};