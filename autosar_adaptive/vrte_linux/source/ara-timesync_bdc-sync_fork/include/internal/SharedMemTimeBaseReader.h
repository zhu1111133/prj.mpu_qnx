// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_INTERNAL_SHAREDMEMTIMEBASEREADER_H_
#define ARA_TSYNC_INTERNAL_SHAREDMEMTIMEBASEREADER_H_

#include "TsyncReadWriteLock.h"
#include "internal/ITimeBaseAccessor.h"
#include "internal/ITimeBaseReader.h"

namespace ara {
namespace tsync {

class SharedMemTimeBaseReader final : public ITimeBaseAccessor, public ITimeBaseReader {
   public:
    explicit SharedMemTimeBaseReader(ara::core::StringView name) noexcept;
    ~SharedMemTimeBaseReader() noexcept;
    SharedMemTimeBaseReader() = delete;
    SharedMemTimeBaseReader(const SharedMemTimeBaseReader&) = delete;
    SharedMemTimeBaseReader& operator=(const SharedMemTimeBaseReader&) = delete;

    // ITimeBaseReader
    ITimeBaseAccessor& GetAccessor() /* noexcept */ override;

    bool Read(std::uint8_t& data) /* noexcept */ override;
    bool Read(std::uint16_t& data) /* noexcept */ override;
    bool Read(std::uint32_t& data) /* noexcept */ override;
    bool Read(std::uint64_t& data) /* noexcept */ override;
    bool Read(std::int8_t& data) /* noexcept */ override;
    bool Read(std::int16_t& data) /* noexcept */ override;
    bool Read(std::int32_t& data) /* noexcept */ override;
    bool Read(std::int64_t& data) /* noexcept */ override;
    bool Read(float& data) /* noexcept */ override;
    bool Read(double& data) /* noexcept */ override;
    bool Read(ara::core::Span<const ara::core::Byte>& data) /* noexcept */ override;
    bool Read(void** p, uint32_t numBytes) /* noexcept */ override;
    bool Read(TSync_TimeStampType& data) /* noexcept */ override;
    bool Read(TSync_VirtualLocalTimeType& data) /* noexcept */ override;
    bool Read(TSync_UserDataType& data) /* noexcept */ override;

    bool Read(TsyncConsumerConfig& data) /* noexcept */ override;
    bool Read(TsyncProviderConfig& data) /* noexcept */ override;

    bool Skip(std::size_t num_bytes) /* noexcept */ override;
    bool SetPosition(std::size_t pos) /* noexcept */ override;

    void lock(void) /* noexcept */ override;
    void unlock(void) /* noexcept */ override;

    // ITimeBaseAccessor
    void Open() /* noexcept */ override;
    void Close(void) /* noexcept */ override;
    ara::core::StringView GetName(void) const /* noexcept */ override;
    State GetState(void) const /* noexcept */ override;

   private:
    template <typename FIELDTYPE>
    std::size_t ReadField(FIELDTYPE& data) /* noexcept */;

    ara::core::String time_base_name_;
    ara::core::String shm_name_;
    TsyncReadWriteLock rw_lock_;
    void* addr_ = nullptr;
    void* addr_read_only_ = nullptr;
    std::size_t current_read_offset_ = 0;
    State state_ = State::Closed;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_SHAREDMEMTIMEBASEREADER_H_
