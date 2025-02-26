// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#include <chrono>

#include "SynchronizedTimeBaseCommon.h"
#include "ara/tsync/synchronized_time_base_consumer.h"
#include "bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib.h"
#include "tsync-utility-lib/ITimeBaseReader.h"
#include "tsync-utility-lib/TimeBaseReaderFactory.h"
#include "lib/TsyncAccessMediator.h"
#include "internal/SharedMemLayout.h"
#include "tsync-utility-lib/TsyncIdMappingsHandler.h"

using namespace std::chrono;

namespace ara {
namespace tsync {

// this is defined in SynchronizedTimeBaseCommon.cpp
extern TsyncIdMappingsHandler mappings_handler;

SynchronizedTimeBaseConsumer::SynchronizedTimeBaseConsumer(const ara::core::InstanceSpecifier& specifier) noexcept {
    auto domain_name = mappings_handler.GetDomainNameForConsumer(specifier.ToString());
    if(domain_name) {
        time_base_reader_ = TimeBaseReaderFactory::Create(*domain_name, kSharedMemPageSize);
    }
    else {
        ara::core::Abort("SynchronizedTimeBaseConsumer ctor: couldn't find time domain for consumer");
    }
}

SynchronizedTimeBaseConsumer::~SynchronizedTimeBaseConsumer() noexcept {
    if (time_base_handle_) {
        TSync_CloseTimebase(time_base_handle_);
    }
}

SynchronizedTimeBaseConsumer::SynchronizedTimeBaseConsumer(SynchronizedTimeBaseConsumer&& stbc) noexcept
    : time_base_reader_(std::move(stbc.time_base_reader_)) {
}

SynchronizedTimeBaseConsumer& SynchronizedTimeBaseConsumer::operator=(SynchronizedTimeBaseConsumer&& stbc) & noexcept {
    time_base_reader_ = std::move(stbc.time_base_reader_);

    return *this;
}

Timestamp SynchronizedTimeBaseConsumer::GetCurrentTime() const noexcept {
    if (!time_base_handle_) {
        time_base_handle_ = SynchronizedTimeBaseCommon::GetTimeBaseHandle(time_base_reader_->GetAccessor().GetName());

        if (!time_base_handle_) {
            return Timestamp(Timestamp::duration::zero());
        }
    }

    return SynchronizedTimeBaseCommon::GetCurrentTime(time_base_handle_, time_base_reader_);
}

double SynchronizedTimeBaseConsumer::GetRateDeviation() const noexcept {
    return 0.0;
}

SynchronizedTimeBaseStatus SynchronizedTimeBaseConsumer::GetTimeWithStatus() const noexcept {
    SynchronizedTimeBaseStatus status = TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance();
    Timestamp ts_now = GetCurrentTime();

    TsyncAccessMediator::SetSynchronizedTimeBaseStatusCreationTime(status, ts_now);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusUserData(
        status, SynchronizedTimeBaseCommon::GetUserData(time_base_reader_));

    TsyncAccessMediator::SetSynchronizedTimeBaseStatusSynchronizationStatus(
        status, SynchronizedTimeBaseCommon::GetSynchronizationStatus(time_base_reader_));

    return status;
}

void SynchronizedTimeBaseConsumer::RegisterStatusChangeNotifier(
    std::function<void(const SynchronizedTimeBaseStatus&)> /* notifier */) noexcept {
}

void SynchronizedTimeBaseConsumer::UnregisterStatusChangeNotifier() noexcept {
}

void SynchronizedTimeBaseConsumer::RegisterSynchronizationStateChangeNotifier(
    std::function<void(const SynchronizationStatus&)> /* notifier */) noexcept {
}

void SynchronizedTimeBaseConsumer::UnregisterSynchronizationStateChangeNotifier() noexcept {
}

void SynchronizedTimeBaseConsumer::RegisterTimeLeapNotifier(
    std::function<void(const SynchronizedTimeBaseStatus&)> /* notifier */) noexcept {
}

void SynchronizedTimeBaseConsumer::UnregisterTimeLeapNotifier() noexcept {
}

void SynchronizedTimeBaseConsumer::RegisterTimeValidationNotification(
    ConsumerTimeBaseValidationNotification& /* timeBaseValidationNotification */) noexcept {
}

void SynchronizedTimeBaseConsumer::UnregisterTimeValidationNotification() noexcept {
}

void SynchronizedTimeBaseConsumer::RegisterTimePrecisionMeasurementNotifier(
    std::function<void(const TimePrecisionMeasurement&)> /* notifier */) noexcept {
}

void SynchronizedTimeBaseConsumer::UnregisterTimePrecisionMeasurementNotifier() noexcept {
}

}  // namespace tsync
}  // namespace ara
