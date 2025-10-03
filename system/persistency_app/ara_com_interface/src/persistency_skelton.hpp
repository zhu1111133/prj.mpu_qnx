#ifndef PERSISTENCY_SKELTON_HPP
#define PERSISTENCY_SKELTON_HPP
#include "vrte/com/vehicleinfoservice_if_skeleton.h"
namespace pdm
{
    class PersistencyServicePublisher {
    public:
        PersistencyServicePublisher()
            : vehicleInfoSkeleton(ara::com::InstanceIdentifier("1")) // or your actual instance id
        {}

        void OfferAllServices();
        void StopAllServices();

        vrte::com::skeleton::VehicleInfoService_ifSkeleton vehicleInfoSkeleton;
        // vrte::com::skeleton::CalibrationData_ifSkeleton calibrationSkeleton;
    };

}

#endif