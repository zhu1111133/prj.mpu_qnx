#include "persistency_skelton.hpp"
//#include "instance_identifier.h"
#include <iostream>


namespace pdm {


void PersistencyServicePublisher::OfferAllServices() {
   auto offerResult1= this->vehicleInfoSkeleton.OfferService();
    if (!offerResult1.HasValue()) {
        std::cerr << "Failed to offer VehicleInfoService skeleton!" << std::endl;
    }
    // auto offerResult2 = calibrationSkeleton.OfferService();
    // if (!offerResult2.HasValue()) {
    //     std::cerr << "Failed to offer CalibrationData skeleton!" << std::endl;
    // }
    std::cout << "All services offered to clients." << std::endl;
}

void PersistencyServicePublisher::StopAllServices() {
    this->vehicleInfoSkeleton.StopOfferService();
   // calibrationSkeleton.StopOfferService();
    std::cout << "All services stopped." << std::endl;
}

}