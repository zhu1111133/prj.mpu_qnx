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
 * \\file  vehicledriverapplication_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for VehicleDriverApplication
 *
 */
#ifndef SERVICE_VEHICLESTATEMANAGER_SKELETON_H_INCLUDED
#define SERVICE_VEHICLESTATEMANAGER_SKELETON_H_INCLUDED

#include <string>
#include <functional>

#include "types.hpp"

namespace ara
{
namespace ucm
{
namespace pkgmgr
{
/**
 * Definition of output structures for methods
 */
/** Output structure for SafetyState **/
using OutputSafetyState = struct OutputSafetyState
{
    ApplicationErrorType error_code;
};

/** Output structure for VehicleCheck **/
using OutputVehicleCheck = struct OutputVehicleCheck
{
    ApplicationErrorType error_code;
};

namespace skeleton
{
namespace fields
{
using SafeToUpdate = ara::com::Decorator<bool>;
using SafetyConditions = ara::com::Decorator<SafetyConditionsVectorType>;

}  // namespace fields

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
struct VehicleStateManagerSkeleton
{
    explicit VehicleStateManagerSkeleton(const ara::com::InstanceIdentifier&,
                                         ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        (void)mode;
    }

    ~VehicleStateManagerSkeleton() = default;

    void OfferService();

    void StopOfferService();

    fields::SafeToUpdate SafeToUpdate;
    fields::SafetyConditions SafetyConditions;

    virtual ara::core::Future<OutputSafetyState> SafetyState(const SafetyStatesVectorType SafetyState) = 0;
    virtual ara::core::Future<OutputVehicleCheck> VehicleCheck(const bool VehicleCheckResolution) = 0;

    static bool OfferService_throw_;
    static bool OfferService_custom_throw_;
};
#pragma GCC diagnostic pop

}  // namespace skeleton
}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

#endif  // SERVICE_VEHICLESTATEMANAGER_SKELETON_H_INCLUDED
