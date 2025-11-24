#pragma once
#include "mock_core_base.hpp"
#include <array>
#include <memory>

struct FuncCheckModeRes {
    explicit FuncCheckModeRes(bool) {}
};

struct FuncSystemModeChangeRes {};

struct FuncGetVehicleStatusRes {
    explicit FuncGetVehicleStatusRes(const int&) {}
};

struct FuncTransferVehiclePackageReqProxy {};
struct FuncTransferVehiclePackageRes {
    explicit FuncTransferVehiclePackageRes(const std::array<unsigned char,16>&) {}
};

struct FuncTransferVehiclePackageDataReqProxy {};
struct FuncTransferVehiclePackageDataRes {};

struct FuncTransferSoftwarePackageDataReq {
    using Ptr = std::shared_ptr<FuncTransferSoftwarePackageDataReq>;
    std::shared_ptr<void> getPkgInfoPtr(){ return nullptr; }
    UInt32 getSeqId() const { return 1; }
};
struct FuncTransferSoftwarePackageDataReqProxy {};
struct FuncTransferSoftwarePackageDataProxy {};
struct FuncTransferSoftwarePackageExitProxy {};
struct FuncTransferSoftwarePackageDataRes {
    explicit FuncTransferSoftwarePackageDataRes(std::shared_ptr<void>) {}
};

struct FuncActiveProxy {};

struct FuncSystemModeChangeReq {
    enum class SystemModeType { kNormal=0 };
    explicit FuncSystemModeChangeReq(SystemModeType) {}
};

struct UcmmUpdateFinishReq {
    explicit UcmmUpdateFinishReq(bool) {}
};

struct FuncSystemRebootReq {};
struct UcmmVehiclePackageTransferReq {};
struct UcmmStartUpdatingReq {};
struct UcmmSoftwarePackageTransferReq {
    explicit UcmmSoftwarePackageTransferReq(const std::string&) {}
};

struct DiagUpgradeStartReq {
    DiagUpgradeStartReq(bool,bool,bool,bool,std::string&) {}
    DiagUpgradeStartReq(bool,bool,bool,bool,bool,bool,std::string&) {}
};

struct PkgInfo { using Ptr = std::shared_ptr<PkgInfo>; };