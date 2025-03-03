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
#include <ara/tsync/synchronized_time_base_provider.h>
#include <ara/tsync/tsync_error_domain.h>

#include <chrono>

#include "SynchronizedTimeBaseCommon.h"
#include "bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib.h"
#include "tsync-utility-lib/SharedMemTimeBaseReader.h"
#include "tsync-utility-lib/SharedMemTimeBaseWriter.h"
#include "tsync-utility-lib/TimeBaseReaderFactory.h"
#include "tsync-utility-lib/TimeBaseWriterFactory.h"
#include "tsync-utility-lib/TsyncIdMappingsHandler.h"

namespace ara {
namespace tsync {

// this is defined in SynchronizedTimeBaseCommon.cpp
extern TsyncIdMappingsHandler mappings_handler;

SynchronizedTimeBaseProvider::SynchronizedTimeBaseProvider(const ara::core::InstanceSpecifier& specifier) noexcept {
    auto domain_name = mappings_handler.GetDomainNameForProvider(specifier.ToString());
    if(domain_name) {
        time_base_reader_ = TimeBaseReaderFactory::Create(*domain_name, kSharedMemPageSize);
    }
    else {
        ara::core::Abort("SynchronizedTimeBaseProvider ctor: couldn't find time domain for provider");
    }

    time_base_writer_ = TimeBaseWriterFactory::Create(*domain_name, kSharedMemPageSize);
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

    if (time_base_handle_ == TSYNC_INVALID_HANDLE) {
        time_base_handle_ = SynchronizedTimeBaseCommon::GetTimeBaseHandle(time_base_writer_->GetAccessor().GetName());
    }

    ara::core::Span<const ara::core::Byte> sanitized_ud = SynchronizedTimeBaseCommon::SanitizeUserData(userData);

    if (time_base_handle_ != TSYNC_INVALID_HANDLE) {
        time_base_writer_->GetAccessor().Open();
        auto ts = SynchronizedTimeBaseCommon::GetTimestampFromNs(timePoint.time_since_epoch());
        TSync_VirtualLocalTimeType vlt;
        auto rt = TSync_GetCurrentVirtualLocalTime(time_base_handle_, &vlt);
        if (rt == E_OK) {
            std::lock_guard<ITimeBaseWriter> lock(*time_base_writer_);
            if (time_base_writer_->Write(ts) && time_base_writer_->Write(vlt) &&
                time_base_writer_->Write(sanitized_ud)) {
                result = ara::core::Result<void>::FromValue();
            }
        }
    }

    return result;
}

ara::tsync::Timestamp SynchronizedTimeBaseProvider::GetCurrentTime() const noexcept {
    if (time_base_handle_ == TSYNC_INVALID_HANDLE) {
        time_base_handle_ = SynchronizedTimeBaseCommon::GetTimeBaseHandle(time_base_reader_->GetAccessor().GetName());

        if (time_base_handle_ == TSYNC_INVALID_HANDLE) {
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
    auto result = ara::core::Result<void>::FromError(ara::tsync::TsyncErrc::kDaemonConnectionLost);

    time_base_writer_->GetAccessor().Open();
    std::lock_guard<ITimeBaseWriter> l(*time_base_writer_);
    
    if (AlignedSkip<ITimeBaseWriter, TSync_TimeStampType>(*time_base_writer_) && AlignedSkip<ITimeBaseWriter, TSync_VirtualLocalTimeType>(*time_base_writer_) && 
        time_base_writer_->Write(userData)) {
            result = ara::core::Result<void>();            
    }

    return result;
}

ara::core::Span<const ara::core::Byte> SynchronizedTimeBaseProvider::GetUserData() const noexcept {
    return SynchronizedTimeBaseCommon::GetUserData(time_base_reader_);
}

void SynchronizedTimeBaseProvider::RegisterTimeValidationNotification(
    ProviderTimeBaseValidationNotification&) noexcept {
}

void SynchronizedTimeBaseProvider::UnregisterTimeValidationNotification() noexcept {
}

}  // namespace tsync
}  // namespace ara
