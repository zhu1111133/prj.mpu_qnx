// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
#include "SynchronizedTimeBaseCommon.h"

#include <mutex>

#include "bosch/vrte/tsync/tsync_ptp_lib.h"
#include "internal/ITimeBaseReader.h"
#include "internal/TsyncIdMappingsHandler.h"

using namespace std::chrono;

namespace ara {
namespace tsync {
static TsyncIdMappingsHandler id_mappings_handler;

static TSync_VirtualLocalTimeType operator-(const TSync_VirtualLocalTimeType& v1, const TSync_VirtualLocalTimeType& v2);
static TSync_TimeStampType operator+(const TSync_TimeStampType& v1, const TSync_VirtualLocalTimeType& v2);

const std::size_t MAX_USERDATA_SIZE = 3;

TSync_TimeBaseHandleType SynchronizedTimeBaseCommon::GetTimeBaseHandle(ara::core::StringView timebase_name) {
    auto id = id_mappings_handler.GetTimeBaseId(timebase_name);
    if (id && TSync_Open() == E_OK) {
        return TSync_OpenTimebase(static_cast<TSync_SynchronizedTimeBaseType>(*id));
    }

    return TSYNC_INVALID_HANDLE;
}

Timestamp SynchronizedTimeBaseCommon::GetCurrentTime(TSync_TimeBaseHandleType timebase_handle,
                                                     const std::unique_ptr<ITimeBaseReader>& reader) {
    reader->GetAccessor().Open();
    TSync_TimeStampType* ts = nullptr;
    TSync_VirtualLocalTimeType* lt = nullptr;
    {
        std::lock_guard<ITimeBaseReader> lockR(*reader);
        // zero-copy read operations follow, hence the ugly pointer stuff
        void* v;
        bool rs = reader->Read(&v, sizeof(TSync_TimeStampType));
        if (!rs) {
            return Timestamp(Timestamp::duration::zero());
        }
        ts = static_cast<TSync_TimeStampType*>(v);

        rs = reader->Read(&v, sizeof(TSync_VirtualLocalTimeType));
        if (!rs) {
            return Timestamp(Timestamp::duration::zero());
        }

        lt = static_cast<TSync_VirtualLocalTimeType*>(v);
    }

    return GetInterpolatedTimestamp(timebase_handle, *ts, *lt);
}

Timestamp SynchronizedTimeBaseCommon::GetInterpolatedTimestamp(TSync_TimeBaseHandleType h,
                                                               const TSync_TimeStampType& ts,
                                                               const TSync_VirtualLocalTimeType& vlt) {
    TSync_VirtualLocalTimeType current_lt;
    TSync_ReturnType rs = TSync_GetCurrentVirtualLocalTime(h, &current_lt);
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

TSync_UserDataType SynchronizedTimeBaseCommon::GetUserDataFromByteSpan(
    const ara::core::Span<const ara::core::Byte>& byteSpan) {
    TSync_UserDataType ud = {0, 0, 0, 0};
    ud.userDataLength = static_cast<uint8_t>(byteSpan.size() > MAX_USERDATA_SIZE ? MAX_USERDATA_SIZE : byteSpan.size());

    switch (ud.userDataLength) {
        case 1:
            ud.userByte0 = static_cast<unsigned char>(byteSpan[0]);
            break;
        case 2:
            ud.userByte0 = static_cast<unsigned char>(byteSpan[0]);
            ud.userByte1 = static_cast<unsigned char>(byteSpan[1]);
            break;
        case 3:
            ud.userByte0 = static_cast<unsigned char>(byteSpan[0]);
            ud.userByte1 = static_cast<unsigned char>(byteSpan[1]);
            ud.userByte2 = static_cast<unsigned char>(byteSpan[2]);
            break;
    }

    return ud;
}

ara::core::Span<const ara::core::Byte> SynchronizedTimeBaseCommon::GetUserData(
    const std::unique_ptr<ITimeBaseReader>& reader) {
    reader->GetAccessor().Open();
    std::lock_guard<ITimeBaseReader> lockR(*reader);
    ara::core::Span<const ara::core::Byte> byteSpan;
    if (reader->Skip(sizeof(TSync_TimeStampType) + sizeof(TSync_VirtualLocalTimeType)) && reader->Read(byteSpan)) {
        return byteSpan;
    }

    return ara::core::Span<const ara::core::Byte>();
}

ara::core::Span<const ara::core::Byte> SynchronizedTimeBaseCommon::SanitizeUserData(
    const ara::core::Span<const ara::core::Byte>& ud) {
    return (ud.size() <= MAX_USERDATA_SIZE ? ud : ud.first(MAX_USERDATA_SIZE));
}

}  // namespace tsync
}  // namespace ara
