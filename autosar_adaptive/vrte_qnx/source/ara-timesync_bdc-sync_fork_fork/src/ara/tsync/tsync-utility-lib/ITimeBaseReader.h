// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
// (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================
#ifndef ARA_TSYNC_INTERNAL_ITIMEBASEREADER_H_
#define ARA_TSYNC_INTERNAL_ITIMEBASEREADER_H_

#include <chrono>
#include <cstdint>

#include "ITimeBaseAccessor.h"

#include <ara/core/span.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include "bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib_types.h"
#include "internal/TsyncConfigTypes.h" 


namespace ara {
namespace tsync {

class ITimeBaseAccessor;
struct TsyncConsumerConfig;
struct TsyncProviderConfig;
class ITimeBaseReader {
   public:
    virtual ~ITimeBaseReader() noexcept {};

    virtual ITimeBaseAccessor& GetAccessor() /* noexcept */ = 0;

    virtual bool Read(std::uint8_t& data) /* noexcept */ = 0;
    virtual bool Read(std::uint16_t& data) /* noexcept */ = 0;
    virtual bool Read(std::uint32_t& data) /* noexcept */ = 0;
    virtual bool Read(std::uint64_t& data) /* noexcept */ = 0;
    virtual bool Read(std::int8_t& data) /* noexcept */ = 0;
    virtual bool Read(std::int16_t& data) /* noexcept */ = 0;
    virtual bool Read(std::int32_t& data) /* noexcept */ = 0;
    virtual bool Read(std::int64_t& data) /* noexcept */ = 0;
    // these may not be portable
    virtual bool Read(float& data) /* noexcept */ = 0;
    virtual bool Read(double& data) /* noexcept */ = 0;

    virtual bool Read(ara::core::Span<const ara::core::Byte>& data) /* noexcept */ = 0;
    virtual bool Read(ara::core::String& data) /* noexcept */ = 0;
    // the StringView instance will become invalid when the reader is closed.
    virtual bool Read(ara::core::StringView& data) /* noexcept */ = 0;
    virtual bool Read(TSync_TimeStampType& data) /* noexcept */ = 0;
    virtual bool Read(TSync_VirtualLocalTimeType& data) /* noexcept */ = 0;
    virtual bool Read(TSync_UserDataType& data) /* noexcept */ = 0;

    // zero-copy read, performance vs. type-safety
    virtual bool Read(void** p, std::size_t numBytes) /* noexcept */ = 0;

    virtual bool Read(TsyncTimeDomainConfig& data) /* noexcept */ = 0;
    virtual bool Read(TsyncConsumerConfig& data) /* noexcept */ = 0;
    virtual bool Read(TsyncProviderConfig& data) /* noexcept */ = 0;

    virtual bool Skip(std::size_t numBytes) /* noexcept */ = 0;
    virtual bool SetPosition(std::size_t pos) /* noexcept */ = 0;
    virtual std::size_t GetPosition() const /* noexcept */ = 0;
    virtual std::size_t GetMaxSize() const /* noexcept */ = 0;

    // std::BasicLockable requirements
    virtual void lock(void) /* noexcept */ = 0;
    virtual void unlock(void) /* noexcept */ = 0;
};

}  // namespace tsync
}  // namespace ara
#endif  // ARA_TSYNC_INTERNAL_ITIMEBASEREADER_H_
