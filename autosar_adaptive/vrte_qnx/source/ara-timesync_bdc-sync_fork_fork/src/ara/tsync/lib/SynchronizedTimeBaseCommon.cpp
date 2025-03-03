// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#include "SynchronizedTimeBaseCommon.h"

#include <mutex>

#include "bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib.h"
#include "tsync-utility-lib/ITimeBaseReader.h"
#include "tsync-utility-lib/TsyncIdMappingsHandler.h"

using namespace std::chrono;

namespace ara {
namespace tsync {
TsyncIdMappingsHandler mappings_handler;

static TSync_VirtualLocalTimeType operator-(const TSync_VirtualLocalTimeType& v1, const TSync_VirtualLocalTimeType& v2);
static TSync_TimeStampType operator+(const TSync_TimeStampType& v1, const TSync_VirtualLocalTimeType& v2);

const std::size_t MAX_USERDATA_SIZE = 3;

// The constants are derived from the macros from ptp lib.
constexpr TSync_TimeBaseStatusType kGlobalSyncBit =
    static_cast<TSync_TimeBaseStatusType>(1u << TIMEBASE_STATUS_BIT_GLOBAL_SYNC);
constexpr TSync_TimeBaseStatusType kTimeoutBit =
    static_cast<TSync_TimeBaseStatusType>(1u << TIMEBASE_STATUS_BIT_TIMEOUT);
constexpr TSync_TimeBaseStatusType kSyncToGatewayBit =
    static_cast<TSync_TimeBaseStatusType>(1u << TIMEBASE_STATUS_BIT_SYNC_TO_GATEWAY);

TSync_TimeBaseHandleType SynchronizedTimeBaseCommon::GetTimeBaseHandle(ara::core::StringView timebase_name) {
    auto domain_name = timebase_name.front() == '/' ? ara::core::StringView(timebase_name.data() + 1, timebase_name.length() - 1) : timebase_name;
    auto id = mappings_handler.GetDomainId(domain_name);

    if (id && TSync_Open() == E_OK) {
        return TSync_OpenTimebase(static_cast<TSync_SynchronizedTimeBaseType>(*id));
    } else {
        std::cerr << "SynchronizedTimeBaseCommon::GetTimeBaseHandle(): could not retrieve domain id for " << domain_name << std::endl;
    }

    return TSYNC_INVALID_HANDLE;
}

Timestamp SynchronizedTimeBaseCommon::GetCurrentTime(TSync_TimeBaseHandleType timebase_handle,
                                                     const std::unique_ptr<ITimeBaseReader>& reader) {
    reader->GetAccessor().Open();
    TSync_TimeStampType ts;
    TSync_VirtualLocalTimeType lt;
    {
        std::lock_guard<ITimeBaseReader> lock(*reader);
        auto rs = reader->Read(ts);
        if (!rs) {
            return Timestamp(Timestamp::duration::zero());
        }

        rs = reader->Read(lt);
        if (!rs) {
            return Timestamp(Timestamp::duration::zero());
        }
    }

    return GetInterpolatedTimestamp(timebase_handle, ts, lt);
}

Timestamp SynchronizedTimeBaseCommon::GetInterpolatedTimestamp(TSync_TimeBaseHandleType h,
                                                               const TSync_TimeStampType& ts,
                                                               const TSync_VirtualLocalTimeType& vlt) {
    TSync_VirtualLocalTimeType current_lt;
    auto  rs = TSync_GetCurrentVirtualLocalTime(h, &current_lt);
    if (rs == E_NOT_OK) {
        return Timestamp(Timestamp::duration::zero());
    }

    TSync_TimeStampType ts_int = ts + (current_lt - vlt);
    std::chrono::nanoseconds ns = GetNsFromTimeStamp(ts_int);
    auto d = duration_cast<Timestamp::duration>(ns);
    return Timestamp(d);
}

std::chrono::nanoseconds SynchronizedTimeBaseCommon::GetNsFromTimeStamp(const TSync_TimeStampType& v) {
    auto s = GetSecondsPartFromTimeStamp(v);
    auto ns = GetNsPartFromTimeStamp(v);
    return duration_cast<std::chrono::nanoseconds>(s) + ns;
}

std::chrono::seconds SynchronizedTimeBaseCommon::GetSecondsPartFromTimeStamp(const TSync_TimeStampType& v) {
    return std::chrono::seconds((static_cast<std::chrono::seconds::rep>(v.secondsHi) << 32) | v.seconds);
}

std::chrono::nanoseconds SynchronizedTimeBaseCommon::GetNsFromVlt(const TSync_VirtualLocalTimeType& v) {
    return std::chrono::nanoseconds((static_cast<std::chrono::nanoseconds::rep>(v.nanosecondsHi) << 32) |
                                    v.nanosecondsLo);
}

TSync_VirtualLocalTimeType SynchronizedTimeBaseCommon::GetVltFromNs(const std::chrono::nanoseconds& ns) {
    TSync_VirtualLocalTimeType vRes;
    vRes.nanosecondsHi = static_cast<uint32_t>(ns.count() >> 32);
    vRes.nanosecondsLo = static_cast<uint32_t>(ns.count() & 0xffffffff);

    return vRes;
}

std::chrono::nanoseconds SynchronizedTimeBaseCommon::GetNsPartFromTimeStamp(const TSync_TimeStampType& v) {
    return std::chrono::nanoseconds(static_cast<std::chrono::nanoseconds::rep>(v.nanoseconds));
}

TSync_TimeStampType SynchronizedTimeBaseCommon::GetTimestampFromNs(const std::chrono::nanoseconds& v) {
    auto s = duration_cast<std::chrono::seconds>(v);
    auto nsRemainder = v - duration_cast<std::chrono::nanoseconds>(s);

    TSync_TimeStampType ts;

    ts.timeBaseStatus = 0;
    ts.seconds = static_cast<uint32_t>(s.count() & 0xffffffff);
    ts.secondsHi = static_cast<uint16_t>((s.count() >> 32) & 0xffff);
    ts.nanoseconds = static_cast<uint32_t>(nsRemainder.count());

    return ts;
}

static TSync_VirtualLocalTimeType operator-(const TSync_VirtualLocalTimeType& v1,
                                            const TSync_VirtualLocalTimeType& v2) {
    auto ns1 = SynchronizedTimeBaseCommon::GetNsFromVlt(v1);
    auto ns2 = SynchronizedTimeBaseCommon::GetNsFromVlt(v2);
    auto nsRes = ns1 - ns2;

    return SynchronizedTimeBaseCommon::GetVltFromNs(nsRes);
}

static TSync_TimeStampType operator+(const TSync_TimeStampType& v1, const TSync_VirtualLocalTimeType& v2) {
    auto nsV1 = SynchronizedTimeBaseCommon::GetNsFromTimeStamp(v1);
    auto nsV2 = SynchronizedTimeBaseCommon::GetNsFromVlt(v2);

    return SynchronizedTimeBaseCommon::GetTimestampFromNs(nsV1 + nsV2);
}

ara::core::Span<const ara::core::Byte> SynchronizedTimeBaseCommon::GetUserData(
    const std::unique_ptr<ITimeBaseReader>& reader) {
    reader->GetAccessor().Open();
    std::lock_guard<ITimeBaseReader> lock(*reader);
    ara::core::Span<const ara::core::Byte> byte_span;
    if (AlignedSkip<ITimeBaseReader, TSync_TimeStampType>(*reader) && AlignedSkip<ITimeBaseReader, TSync_VirtualLocalTimeType>(*reader) && reader->Read(byte_span)) {
        return byte_span;
    }

    std::cerr << "SynchronizedTimeBaseCommon::GetUserData(): Error reading user data" << std::endl;

    return ara::core::Span<const ara::core::Byte>();
}

ara::core::Span<const ara::core::Byte> SynchronizedTimeBaseCommon::SanitizeUserData(
    const ara::core::Span<const ara::core::Byte>& ud) {
    return (ud.size() <= MAX_USERDATA_SIZE ? ud : ud.first(MAX_USERDATA_SIZE));
}

SynchronizationStatus SynchronizedTimeBaseCommon::GetSynchronizationStatus(
    const std::unique_ptr<ITimeBaseReader>& reader) {
    reader->GetAccessor().Open();
    TSync_TimeBaseStatusType tsync_status;
    SynchronizationStatus sync_status = SynchronizationStatus::kNotSynchronizedUntilStartup;
    {
        std::lock_guard<ITimeBaseReader> lock(*reader);
        bool rs = reader->Read(tsync_status);
        if (!rs) {
            return sync_status;  // Invalid value to return?
        }
    }

    if (kTimeoutBit == (tsync_status & kTimeoutBit)) {
        sync_status = SynchronizationStatus::kTimeOut;
    } else if (kSyncToGatewayBit == (tsync_status & kSyncToGatewayBit)) {
        sync_status = SynchronizationStatus::kSynchToGateway;
    } else if (kGlobalSyncBit == (tsync_status & kGlobalSyncBit)) {
        sync_status = SynchronizationStatus::kSynchronized;
    }

    return sync_status;
}

}  // namespace tsync
}  // namespace ara
