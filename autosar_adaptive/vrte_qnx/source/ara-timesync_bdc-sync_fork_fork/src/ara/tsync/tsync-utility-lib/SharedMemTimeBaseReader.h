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
#ifndef ARA_TSYNC_INTERNAL_SHAREDMEMTIMEBASEREADER_H_
#define ARA_TSYNC_INTERNAL_SHAREDMEMTIMEBASEREADER_H_

#include "TsyncReadWriteLock.h"
#include "ITimeBaseAccessor.h"
#include "ITimeBaseReader.h"
#include "internal/SharedMemLayout.h"

namespace ara {
namespace tsync {

class SharedMemTimeBaseReader final : public ITimeBaseAccessor, public ITimeBaseReader {
   public:
    SharedMemTimeBaseReader(ara::core::StringView name, std::size_t max_size) noexcept;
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
    bool Read(ara::core::String& data) /* noexcept */ override;
    bool Read(ara::core::StringView& data) /* noexcept */ override;
    bool Read(void** p, std::size_t numBytes) /* noexcept */ override;
    bool Read(TSync_TimeStampType& data) /* noexcept */ override;
    bool Read(TSync_VirtualLocalTimeType& data) /* noexcept */ override;
    bool Read(TSync_UserDataType& data) /* noexcept */ override;

    bool Read(TsyncTimeDomainConfig& data) /* noexcept */ override;
    bool Read(TsyncConsumerConfig& data) /* noexcept */ override;
    bool Read(TsyncProviderConfig& data) /* noexcept */ override;

    bool Skip(std::size_t num_bytes) /* noexcept */ override;
    bool SetPosition(std::size_t pos) /* noexcept */ override;
    std::size_t GetPosition() const /* noexcept */ override;
    std::size_t GetMaxSize() const/* noexcept */ override;

    void lock(void) /* noexcept */ override;
    void unlock(void) /* noexcept */ override;

    // ITimeBaseAccessor
    void Open() /* noexcept */ override;
    void Close(void) /* noexcept */ override;
    ara::core::StringView GetName(void) const /* noexcept */ override;
    State GetState(void) const /* noexcept */ override;

   private:
    template <typename FIELDTYPE>
    std::size_t ReadField(FIELDTYPE& data) /* noexcept */ {
        if (state_ == State::Open) {
            std::size_t remaining_space = max_size_ - current_read_offset_;
            void *p_unaligned = static_cast<std::uint8_t*>(addr_read_only_) + current_read_offset_;
            void *p_aligned = std::align(std::alignment_of<FIELDTYPE>(), 
                                            sizeof(FIELDTYPE), 
                                            p_unaligned, 
                                            remaining_space);

            if(p_aligned != nullptr) {
                current_read_offset_ = static_cast<std::size_t>(static_cast<uint8_t*>(p_aligned) - static_cast<uint8_t*>(addr_read_only_));
                data = *reinterpret_cast<FIELDTYPE*>(p_aligned);
                current_read_offset_ += sizeof(FIELDTYPE);
                return sizeof(FIELDTYPE);
            }
        }
        return 0u;
    }

    const ara::core::String time_base_name_;
    ara::core::String shm_name_;
    TsyncReadWriteLock rw_lock_;
    const std::size_t max_size_;
    void* addr_ = nullptr;
    void* addr_read_only_ = nullptr;
    std::size_t current_read_offset_ = 0;
    State state_ = State::Closed;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_SHAREDMEMTIMEBASEREADER_H_
