//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <iostream>
#include <string>
#include <thread>

using namespace ara::core;

class Location {
   public:
    Location(double latitude, double longitude) : latitude_(latitude), longitude_(longitude) {
    }

    double GetLatitude() const {
        return latitude_;
    }

    double GetLongitude() const {
        return longitude_;
    }

   private:
    double latitude_;
    double longitude_;
};

class GPSReceiver {
   public:
    GPSReceiver() {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
    }

    Future<Location> GetLocation() {
        std::thread{&GPSReceiver::ConnectGPSSignalAndFetchLocation, this}.detach();
        return location_promise_.get_future();
    }

   private:
    Promise<Location> location_promise_;

    double GetRandomDouble(double min, double max) {
        if (min > max) {
            throw std::invalid_argument("Minimum value is greater than maximum value");
        }
        double range = max - min;
        return std::fmod(std::rand(), range) + min;
    }

    void ConnectGPSSignalAndFetchLocation() {
        // searching for GPS signal
        std::cout << "Searching for GPS signal...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(3000));
        std::cout << "GPS signal Found.\n";
        location_promise_.set_value(Location(GetRandomDouble(0, 100), GetRandomDouble(100, 500)));
    }
};

TEST(FutureThenTest, then_UpdatesGPSSignalStatusAndProcessesLocationData) {
    // Arrange
    std::string gps_signal_status;
    std::string expected_message1 = "Searching for GPS signal...";
    std::string expected_message2 = "GPS signal found.";
    GPSReceiver gps_receiver;

    auto process_location_data = [&](Future<Location> f) {
        auto location = f.get();
        std::cout << "Processing location data...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        std::cout << "Latitude: " << location.GetLatitude() << "\n";
        std::cout << "Longitude: " << location.GetLongitude() << "\n";
        std::cout << "Location data is processed.\n";
        return location;
    };

    auto update_signal_status = [&](Future<Location> f) {
        std::cout << "Updating status...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        gps_signal_status = expected_message2;
        std::cout << "Status updated successfully.\n";
        return f.get();
    };

    gps_signal_status = expected_message1;

    // start fetching location
    std::cout << "Fetching location from GPS receiver.\n";
    auto location_future = gps_receiver.GetLocation();

    // Act
    // Use 'then' function to update the signal status or to process data
    auto result_future = location_future.then(process_location_data).then(update_signal_status);
    ASSERT_TRUE(gps_signal_status == expected_message1);

    // perform other operations for 2 seconds or until location is fetched
    std::time_t start_time = std::time(nullptr);
    int distance_traveled = 0;
    while ((std::time(nullptr) - start_time < 2) || !result_future.is_ready()) {
        distance_traveled += 1;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    std::cout << "Distance travelled while fetching location: " << distance_traveled << "m.\n";

    // since there are no other operations to perform
    result_future.wait();

    // Assert
    ASSERT_TRUE(gps_signal_status == expected_message2);
}
