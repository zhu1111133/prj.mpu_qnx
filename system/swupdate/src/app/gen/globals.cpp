/// @file globals.cpp
/// @copyright 2022 DENSO Corporation. All rights reserved.

#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_skeleton.h"
//#include "ara/ucm/pkgmgr/vdi/vehicledriverapplication_api.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_skeleton.h"

#include "ara/ucm/pkgmgr/vehiclestatemanager_skeleton.h"
//#include "ara/ucm/pkgmgr/vehiclestatemanager_api.h"

#include "ara/ucm/pkgmgr/packagemanagement_proxy.h"
//#include "SWUP_UT/mocks/ara/com/mock_instanceidentifier.h"

//#include "utl/ucmerrordomain_error_domain.h"

const ara::com::InstanceIdentifier ara::com::InstanceIdentifier::Any("65535");
namespace ara
{
namespace ucm
{
namespace pkgmgr
{
namespace proxy
{
bool PackageManagementProxy::invalidateOutput = false;
static const ara::core::ErrorDomain::SupportDataType kUcmErrSupportDataType{0};
bool PackageManagementProxy::StopFindService_throw{false};
bool PackageManagementProxy::StopFindService_custom_throw_{false};

void PackageManagementProxy::StopFindService(ara::com::FindServiceHandle)
{
    if (StopFindService_throw)
        throw std::runtime_error("Global variable induced exception");
    if (StopFindService_custom_throw_)
        throw "Global variable induced custom exception";
}

ara::core::Result<ara::com::ServiceHandleContainer<PackageManagementProxy::HandleType>> PackageManagementProxy::FindService(
    ara::com::InstanceIdentifier)
{
    if (invalidateOutput) {
        return ara::core::Result<ara::com::ServiceHandleContainer<PackageManagementProxy::HandleType>>::FromError(ara::ucm::pkgmgr::MakeErrorCode(
            ara::ucm::pkgmgr::UCMErrorDomainErrc::InvalidPackageManifest, kUcmErrSupportDataType));
    }
    else {
        return ara::core::Result<ara::com::ServiceHandleContainer<PackageManagementProxy::HandleType>>::FromValue(ara::com::ServiceHandleContainer<PackageManagementProxy::HandleType>({500, 456, 555}));
    }
}

ara::core::Result<ara::com::ServiceHandleContainer<PackageManagementProxy::HandleType>> PackageManagementProxy::FindService()
{
    if (invalidateOutput) {
        return ara::core::Result<ara::com::ServiceHandleContainer<PackageManagementProxy::HandleType>>::FromError(ara::ucm::pkgmgr::MakeErrorCode(
            ara::ucm::pkgmgr::UCMErrorDomainErrc::InvalidPackageManifest, kUcmErrSupportDataType));
    }
    else {
        return ara::core::Result<ara::com::ServiceHandleContainer<PackageManagementProxy::HandleType>>::FromValue(ara::com::ServiceHandleContainer<PackageManagementProxy::HandleType>({500, 456, 555}));
    }
}

}  // namespace proxy
}  // namespace pkgmgr
namespace vpkgmgr
{
namespace skeleton
{
bool VehiclePackageManagementSkeleton::OfferService_throw_{false};
bool VehiclePackageManagementSkeleton::OfferService_custom_throw_{false};

void VehiclePackageManagementSkeleton::OfferService()
{
    if (OfferService_throw_)
        throw std::runtime_error("Global variable induced exception");
    if (OfferService_custom_throw_)
        throw "Global variable induced custom exception";
}

void VehiclePackageManagementSkeleton::StopOfferService()
{
    if (OfferService_throw_)
        throw std::runtime_error("Global variable induced exception");
    if (OfferService_custom_throw_)
        throw "Global variable induced custom exception";
}

}  // namespace skeleton
}  // namespace vpkgmgr

namespace pkgmgr
{
namespace vdi
{
namespace skeleton
{
bool VehicleDriverApplicationSkeleton::OfferService_throw_{false};
bool VehicleDriverApplicationSkeleton::OfferService_custom_throw_{false};

void VehicleDriverApplicationSkeleton::OfferService()
{
    if (OfferService_throw_)
        throw std::runtime_error("Global variable induced exception");
    if (OfferService_custom_throw_)
        throw "Global variable induced custom exception";
}

void VehicleDriverApplicationSkeleton::StopOfferService()
{
    if (OfferService_throw_)
        throw std::runtime_error("Global variable induced exception");
    if (OfferService_custom_throw_)
        throw "Global variable induced custom exception";
}

}  // namespace skeleton
}  // namespace vdi

namespace skeleton
{
bool VehicleStateManagerSkeleton::OfferService_throw_{false};
bool VehicleStateManagerSkeleton::OfferService_custom_throw_{false};

void VehicleStateManagerSkeleton::OfferService()
{
    if (OfferService_throw_)
        throw std::runtime_error("Global variable induced exception");
    if (OfferService_custom_throw_)
        throw "Global variable induced custom exception";
}

void VehicleStateManagerSkeleton::StopOfferService()
{
    if (OfferService_throw_)
        throw std::runtime_error("Global variable induced exception");
    if (OfferService_custom_throw_)
        throw "Global variable induced custom exception";
}

}  // namespace skeleton
}  // namespace pkgmgr

}  // namespace ucm
}  // namespace ara
