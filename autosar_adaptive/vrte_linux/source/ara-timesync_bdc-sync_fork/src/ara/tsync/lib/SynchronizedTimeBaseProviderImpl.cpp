// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <ara/tsync/synchronized_time_base_provider.h>
#include <ara/tsync/tsync_error_domain.h>

#include <chrono>

#include "SynchronizedTimeBaseCommon.h"
#include "bosch/vrte/tsync/tsync_ptp_lib.h"
#include "internal/SharedMemTimeBaseReader.h"
#include "internal/SharedMemTimeBaseWriter.h"
#include "internal/TimeBaseReaderFactory.h"
#include "internal/TimeBaseWriterFactory.h"

namespace ara {
namespace tsync {
SynchronizedTimeBaseProvider::SynchronizedTimeBaseProvider(const ara::core::InstanceSpecifier& specifier) noexcept
    : time_base_writer_(TimeBaseWriterFactory::Create(ara::core::String(specifier.ToString()))),
      time_base_reader_(TimeBaseReaderFactory::Create(ara::core::String(specifier.ToString()))) {
}

SynchronizedTimeBaseProvider::SynchronizedTimeBaseProvider(SynchronizedTimeBaseProvider&& stbc) noexcept
    : time_base_writer_(std::move(stbc.time_base_writer_)), time_base_reader_(std::move(stbc.time_base_reader_)) {
}

SynchronizedTimeBaseProvider& SynchronizedTimeBaseProvider::operator=(SynchronizedTimeBaseProvider&& stbc) & noexcept {
    time_base_writer_ = std::move(stbc.time_base_writer_);
    time_base_reader_ = std::move(stbc.time_base_reader_);
    return *this;
}

SynchronizedTimeBaseProvider::~SynchronizedTimeBaseProvider() noexcept {
    if (time_base_handle_) {
        TSync_CloseTimebase(time_base_handle_);
    }
}

ara::core::Result<void> SynchronizedTimeBaseProvider::SetTime(
    ara::tsync::Timestamp timePoint, ara::core::Span<const ara::core::Byte> userData) noexcept {
    ara::core::Result<void> result = UpdateTime(timePoint, userData);

    if (result.HasValue()) {
        auto rt = TSync_TransmitGlobalTime(time_base_handle_);
        if (rt == E_NOT_OK) {
            result = ara::core::Result<void>::FromError(ara::tsync::TsyncErrc::kDaemonConnectionLost);
        }
    }

    return result;
}

ara::core::Result<void> SynchronizedTimeBaseProvider::UpdateTime(
    ara::tsync::Timestamp timePoint, ara::core::Span<const ara::core::Byte> userData) noexcept {
    ara::core::Result<void> result;

    result = ara::core::Result<void>::FromError(ara::tsync::TsyncErrc::kDaemonConnectionLost);

    if (!time_base_handle_) {
        time_base_handle_ = SynchronizedTimeBaseCommon::GetTimeBaseHandle(time_base_writer_->GetAccessor().GetName());
    }

    ara::core::Span<const ara::core::Byte> sanitized_ud = SynchronizedTimeBaseCommon::SanitizeUserData(userData);

    if (time_base_handle_) {
        time_base_writer_->GetAccessor().Open();
        auto ts = SynchronizedTimeBaseCommon::GetTimestampFromNs(timePoint.time_since_epoch());
        TSync_VirtualLocalTimeType vlt;
        auto rt = TSync_GetCurrentVirtualLocalTime(time_base_handle_, &vlt);
        if (rt == E_OK) {
            std::lock_guard<ITimeBaseWriter> lockR(*time_base_writer_);
            if (time_base_writer_->Write(ts) && time_base_writer_->Write(vlt) &&
                time_base_writer_->Write(sanitized_ud)) {
                result = ara::core::Result<void>::FromValue();
            }
        }
    }

    return result;
}

ara::tsync::Timestamp SynchronizedTimeBaseProvider::GetCurrentTime() const noexcept {
    if (!time_base_handle_) {
        time_base_handle_ = SynchronizedTimeBaseCommon::GetTimeBaseHandle(time_base_reader_->GetAccessor().GetName());

        if (!time_base_handle_) {
            return Timestamp(Timestamp::duration::zero());
        }
    }

    return SynchronizedTimeBaseCommon::GetCurrentTime(time_base_handle_, time_base_reader_);
}

ara::core::Result<void> SynchronizedTimeBaseProvider::SetRateCorrection(double /* rateCorrection */) noexcept {
    return ara::core::Result<void>();
}

double SynchronizedTimeBaseProvider::GetRateDeviation() const noexcept {
    return 0.0;
}

ara::core::Result<void> SynchronizedTimeBaseProvider::SetUserData(
    ara::core::Span<const ara::core::Byte> userData) noexcept {
    time_base_writer_->GetAccessor().Open();
    std::lock_guard<ITimeBaseWriter> l(*time_base_writer_);
    if (time_base_writer_->Skip(sizeof(TSync_TimeStampType) + sizeof(TSync_VirtualLocalTimeType))) {
        time_base_writer_->Write(SynchronizedTimeBaseCommon::GetUserDataFromByteSpan(userData));
    }

    return ara::core::Result<void>();
}

ara::core::Span<const ara::core::Byte> SynchronizedTimeBaseProvider::GetUserData() const noexcept {
    return SynchronizedTimeBaseCommon::GetUserData(time_base_reader_);
}

void SynchronizedTimeBaseProvider::UnregisterTimeValidationNotification() noexcept {
}

void SynchronizedTimeBaseProvider::UpdateConsumers(void) noexcept {
    std::lock_guard<ITimeBaseWriter> lockW(*time_base_writer_);
}

}  // namespace tsync
}  // namespace ara
