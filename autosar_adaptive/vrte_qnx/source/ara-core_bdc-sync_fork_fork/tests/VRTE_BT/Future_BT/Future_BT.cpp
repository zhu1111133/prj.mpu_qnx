//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <ara/core/abort.h>
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <atomic>
#include <iostream>
#include <memory>
#include <string>
#include <thread>

#include "alloc_helpers.h"
#include "ara/core/pmr/safe_memory_resource.h"

// type aliases using the polymorphic allocator
using ara::core::Future;
using ara::core::Promise;
using string = std::basic_string<char, std::char_traits<char>, ara::core::pmr::polymorphic_allocator<char>>;

// 1 or 2 allocations from std::promise (THIS IS IMPLEMENTATION DEPENDENT) plus 1 from State
// Value of EXP_ALLO is defined in CMakeLists.txt and depends on the target
constexpr std::size_t EXPECTED_NR_ALLOCS = EXP_ALLO;

namespace core_future_bt {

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
    GPSReceiver() : memory_resource_ (kBufferSize),
                    allocator_(&memory_resource_),
                    location_promise_(std::allocator_arg, allocator_) {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
    }

    Future<Location> GetLocation() {
        std::thread{&GPSReceiver::ConnectGPSSignalAndFetchLocation, this}.detach();
        return location_promise_.get_future();
    }

    ara::core::pmr::safe_memory_resource* GetMemoryResource() {
        return &memory_resource_;
    }

   private:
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

    static constexpr std::size_t kBufferSize = 4096u;
    ara::core::pmr::safe_memory_resource memory_resource_;
    ara::core::pmr::polymorphic_allocator<Location> allocator_;
    Promise<Location> location_promise_;
};

// this test environment is instantiated in main before any test fixtures
class FutureThenTestEnvironment : public ::testing::Environment {
     public:
      ~FutureThenTestEnvironment() override {}

      void SetUp() override {
        // The default memory resource is used by strings.
        // We do not want potential allocations done to be visible
        // in our new/delete call statistics
        constexpr std::size_t kDefaultPoolSize = 4096;
        ara::core::pmr::create_default_memory_resource<ara::core::pmr::safe_memory_resource>(kDefaultPoolSize);
      }

      void TearDown() override {
        ara::core::pmr::destroy_default_memory_resource();
      }
};

class FutureThenTestFixture : public ::testing::Test {
   public:
    Location ProcessLocationData(Future<Location> f) {
            auto location = f.get();
            std::cout << "Processing location data...\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            std::cout << "Latitude: " << location.GetLatitude() << "\n";
            std::cout << "Longitude: " << location.GetLongitude() << "\n";
            std::cout << "Location data is processed.\n";
            return location;
    }

    Location UpdateSignalStatus(Future<Location> f) {
            std::cout << "Updating status...\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            gps_signal_status_ = &kExpectedMessage2;
            std::cout << "Status updated successfully.\n";
            return f.get();
    }

   protected:
    void SetUp() override {
        gps_receiver_ = std::make_shared<GPSReceiver>();
        gps_signal_status_ = &kExpectedMessage1;
        NewDeleteCallCounter::Get().ResetCounter();
        current_fixture_instance_ = this;
    }

    void TearDown() override {
        gps_receiver_.reset();
    }

    void WaitForResultFuture(Future<Location> fut) {
        // perform other operations for 2 seconds or until location is fetched
        std::time_t start_time = std::time(nullptr);
        int distance_traveled = 0;
        while ((std::time(nullptr) - start_time < 2) || !fut.is_ready()) {
            distance_traveled += 1;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        std::cout << "Distance traveled while fetching location: " << distance_traveled << "m.\n";

        // since there are no other operations to perform
        fut.wait();
    }

    // static methods for testing function pointers as continuations
    static Location Process(Future<Location> f) {
        return current_fixture_instance_->ProcessLocationData(std::move(f));
    }

    static Location Update(Future<Location> f) {
        return current_fixture_instance_->UpdateSignalStatus(std::move(f));
    }

    std::shared_ptr<GPSReceiver> gps_receiver_;
    std::atomic<const string*> gps_signal_status_;
    const string kExpectedMessage1 = "Searching for GPS signal...";
    const string kExpectedMessage2 = "GPS signal found.";
    // These are the expected allocation counts due to std::thread usage
#ifdef __QNX__
    const std::size_t kExpectedAllocationCount = 3u;
#else // Linux
    const std::size_t kExpectedAllocationCount = 1u;
#endif

    static FutureThenTestFixture *current_fixture_instance_;
};

FutureThenTestFixture* FutureThenTestFixture::current_fixture_instance_ = nullptr;


TEST_F(FutureThenTestFixture, ThenAPI_UpdateGPSSignalStatusAndProcessLocationDataWithLambda) {
    ara::core::pmr::polymorphic_allocator<Location> alloc{gps_receiver_->GetMemoryResource()};
    // prepare continuations for Future::then()
    auto process_location_data = [this](Future<Location> f) {
        return this->ProcessLocationData(std::move(f));
    };

    auto update_signal_status = [this](Future<Location> f) {
        return this->UpdateSignalStatus(std::move(f));
    };

    // start fetching location
    std::cout << "Fetching location from GPS receiver.\n";
    auto location_future = gps_receiver_->GetLocation();

    // Act
    // Use 'then' function to update the signal status or to process data
    auto result_future = location_future.then(alloc, process_location_data).then(alloc, update_signal_status);
    ASSERT_TRUE(gps_signal_status_ == &kExpectedMessage1);

    WaitForResultFuture(std::move(result_future));

    // Assert
    ASSERT_TRUE(gps_signal_status_ == &kExpectedMessage2);
    // We expect to find 1 allocation here that is caused by the thread that is
    // being started by the code above. It is not possible to parametrize std::thread
    // with a custom allocator
    ASSERT_EQ(NewDeleteCallCounter::Get().AllocationCount(), kExpectedAllocationCount);
}

TEST_F(FutureThenTestFixture, ThenAPI_UpdateGPSSignalStatusAndProcessLocationDataWithBind) {
    ara::core::pmr::polymorphic_allocator<Location> alloc{gps_receiver_->GetMemoryResource()};
    // prepare continuations for Future::then()
    auto process_location_data = std::bind(&FutureThenTestFixture::ProcessLocationData, this,  std::placeholders::_1);
    auto update_signal_status = std::bind(&FutureThenTestFixture::UpdateSignalStatus, this, std::placeholders::_1);

    // start fetching location
    std::cout << "Fetching location from GPS receiver." << std::endl;
    auto location_future = gps_receiver_->GetLocation();

    // Act
    // Use 'then' function to update the signal status or to process data
    auto result_future = location_future.then(alloc, process_location_data).then(alloc, update_signal_status);
    ASSERT_TRUE(gps_signal_status_ == &kExpectedMessage1);

    WaitForResultFuture(std::move(result_future));

    // Assert
    ASSERT_TRUE(gps_signal_status_ == &kExpectedMessage2);
    // We expect to find 1 allocation here that is caused by the thread that is
    // being started by the code above. It is not possible to parametrize std::thread
    // with a custom allocator
    ASSERT_EQ(NewDeleteCallCounter::Get().AllocationCount(), kExpectedAllocationCount);
}

TEST_F(FutureThenTestFixture, ThenAPI_UpdateGPSSignalStatusAndProcessLocationDataWithFunctionPointer) {
    ara::core::pmr::polymorphic_allocator<Location> alloc{gps_receiver_->GetMemoryResource()};
    // prepare continuations for Future::then()
    auto process_location_data = &Process;
    auto update_signal_status = &Update;

    // start fetching location
    std::cout << "Fetching location from GPS receiver." << std::endl;
    auto location_future = gps_receiver_->GetLocation();

    // Act
    // Use 'then' function to update the signal status or to process data
    auto result_future = location_future.then(alloc, process_location_data).then(alloc, update_signal_status);
    ASSERT_TRUE(gps_signal_status_ == &kExpectedMessage1);

    WaitForResultFuture(std::move(result_future));

    // Assert
    ASSERT_TRUE(gps_signal_status_ == &kExpectedMessage2);
    // We expect to find 1 allocation here that is caused by the thread that is
    // being started by the code above. It is not possible to parametrize std::thread
    // with a custom allocator
    ASSERT_EQ(NewDeleteCallCounter::Get().AllocationCount(), kExpectedAllocationCount);
}

TEST_F(FutureThenTestFixture, ThenApi_NoAllocatorPassedToThen_AllocatesOnHeap) {
    auto process_location_data = &Process;
    auto update_signal_status = &Update;

    // start fetching location
    std::cout << "Fetching location from GPS receiver." << std::endl;
    auto location_future = gps_receiver_->GetLocation();

    // Act
    // Use 'then' function to update the signal status or to process data
    // Since no allocator is passed to then, it will allocate on the heap
    auto result_future = location_future.then(process_location_data).then(update_signal_status);
    ASSERT_TRUE(gps_signal_status_ == &kExpectedMessage1);

    WaitForResultFuture(std::move(result_future));

    // Assert
    ASSERT_TRUE(gps_signal_status_ == &kExpectedMessage2);
    // We expect to find 9 (or 7) allocations here: 1 from the thread and four (or 3) from each continuation
    // (2 or 3 from ara::core::Promise and 1 to store the continuation)
    ASSERT_EQ(NewDeleteCallCounter::Get().AllocationCount(), kExpectedAllocationCount + 2 * (EXPECTED_NR_ALLOCS + 1));
}

} // namespace core_future_bt

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    ::testing::AddGlobalTestEnvironment(new core_future_bt::FutureThenTestEnvironment());
    return RUN_ALL_TESTS();
}
