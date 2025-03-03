// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <chrono>

#include "SynchronizedTimeBaseCommon.h"
#include "ara/tsync/synchronized_time_base_consumer.h"
#include "bosch/vrte/tsync/tsync_ptp_lib.h"
#include "internal/ITimeBaseReader.h"
#include "internal/TimeBaseReaderFactory.h"
#include "internal/TsyncAccessMediator.h"

using namespace std::chrono;

namespace ara {
namespace tsync {
SynchronizedTimeBaseConsumer::SynchronizedTimeBaseConsumer(const ara::core::InstanceSpecifier& specifier) noexcept
    : time_base_reader_(TimeBaseReaderFactory::Create(ara::core::String(specifier.ToString()))) {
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
    Timestamp ts_now(std::chrono::system_clock::now().time_since_epoch());

    TsyncAccessMediator::SetSynchronizedTimeBaseStatusCreationTime(status, ts_now);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusUserData(
        status, SynchronizedTimeBaseCommon::GetUserData(time_base_reader_));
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
