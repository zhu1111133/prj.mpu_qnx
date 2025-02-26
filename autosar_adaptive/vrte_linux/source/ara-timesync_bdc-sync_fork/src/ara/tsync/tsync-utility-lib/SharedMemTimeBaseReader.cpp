// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "internal/SharedMemTimeBaseReader.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cstddef>
#include <iostream>
#include <mutex>
#include <sstream>
#include <thread>

#include "ara/core/abort.h"
#include "internal/SharedMemLayout.h"
#include "internal/SysCalls.h"
#include "internal/TsyncConfigTypes.h"

namespace ara {
namespace tsync {

SharedMemTimeBaseReader::SharedMemTimeBaseReader(ara::core::StringView name) noexcept : time_base_name_(name) {
    if (time_base_name_.front() != '/') {
        shm_name_ = ara::core::String("/") + time_base_name_.data();
    } else if (time_base_name_.front() == '/') {
        shm_name_ = time_base_name_;
    }
}

SharedMemTimeBaseReader::~SharedMemTimeBaseReader() /* noexcept */
{
    Close();
}

void SharedMemTimeBaseReader::Open() /* noexcept */
{
    if (state_ == State::Open) {
        // allow Open() to be called repeatedly with (almost) no runtime
        // penalty
        return;
    }

    auto fileDescriptor = OsShmOpen(shm_name_.data(), O_RDWR, S_IROTH | S_IRWXG | S_IRWXU);
    if (fileDescriptor < 0) {
        // TODO: log stuff (errno)
        std::stringstream ss;
        ss << "SharedMemTimeBaseReader::Open() - "
           << "Unable to open shared memory file"
           << " for " << shm_name_.c_str();
        ara::core::Abort(ss.str().c_str());
    }

    // Open with write access to be able to create the TsyncReadWriteLock instance in
    // shared memory
    addr_ = OsMmap(nullptr, kSharedMemPageSize, PROT_WRITE, MAP_SHARED, fileDescriptor, 0);
    if (!addr_) {
        OsClose(fileDescriptor);
        std::stringstream ss;
        ss << "SharedMemTimeBaseReader::Open() - OsMmap failed"
           << " for " << shm_name_.c_str();
        ara::core::Abort(ss.str().c_str());
    }
    rw_lock_.Open(static_cast<pthread_rwlock_t*>(addr_), TsyncReadWriteLock::LockMode::Read);
    // Now map shared mem again with readonly access
    addr_read_only_ = OsMmap(nullptr, kSharedMemPageSize, PROT_READ, MAP_SHARED, fileDescriptor, 0);
    OsClose(fileDescriptor);
    if (!addr_read_only_) {
        std::stringstream ss;
        ss << "SharedMemTimeBaseReader::Open() - OsMmap failed"
           << " for " << shm_name_.c_str();
        ara::core::Abort(ss.str().c_str());
    }

    current_read_offset_ = sizeof(TsyncReadWriteLock) + kSharedMemTimebaseDataOffset;
    state_ = State::Open;
    std::cout << "SharedMemTimeBaseReader::Open() - "
                 "Successfully opened shared memory file for timebase "
              << time_base_name_ << "\n";
}

ITimeBaseAccessor& SharedMemTimeBaseReader::GetAccessor() /* noexcept */
{
    return *this;
}

bool SharedMemTimeBaseReader::Read(std::uint8_t& data) /* noexcept */
{
    return (ReadField<std::uint8_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::uint16_t& data) /* noexcept */
{
    return (ReadField<std::uint16_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::uint32_t& data) /* noexcept */
{
    return (ReadField<std::uint32_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::uint64_t& data) /* noexcept */
{
    return (ReadField<std::uint64_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::int8_t& data) /* noexcept */
{
    return (ReadField<std::int8_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::int16_t& data) /* noexcept */
{
    return (ReadField<std::int16_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::int32_t& data) /* noexcept */
{
    return (ReadField<std::int32_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::int64_t& data) /* noexcept */
{
    return (ReadField<std::int64_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(float& data) /* noexcept */
{
    return (ReadField<float>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(double& data) /* noexcept */
{
    return (ReadField<double>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(ara::core::Span<const ara::core::Byte>& data) /* noexcept */
{
    uint8_t spanSize;
    if (ReadField(spanSize) > 0) {
        const ara::core::Byte* pBytes = static_cast<const ara::core::Byte*>(addr_read_only_) + current_read_offset_;
        data = ara::core::Span<const ara::core::Byte>(pBytes, spanSize);
        current_read_offset_ += spanSize;
        return true;
    }
    return false;
}

bool SharedMemTimeBaseReader::Read(TSync_TimeStampType& data) /* noexcept */
{
    if (state_ == State::Open && current_read_offset_ + sizeof(data) <= kSharedMemPageSize) {
        data.timeBaseStatus = *(static_cast<uint8_t*>(addr_read_only_) + current_read_offset_);
        current_read_offset_ += sizeof(data.timeBaseStatus);
        data.nanoseconds = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(addr_read_only_) + current_read_offset_);
        current_read_offset_ += sizeof(data.nanoseconds);
        data.seconds = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(addr_read_only_) + current_read_offset_);
        current_read_offset_ += sizeof(data.seconds);
        data.secondsHi = *reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(addr_read_only_) + current_read_offset_);
        current_read_offset_ += sizeof(data.secondsHi);

        return true;
    }
    return false;
}

bool SharedMemTimeBaseReader::Read(TSync_VirtualLocalTimeType& data) /* noexcept */
{
    if (state_ == State::Open && current_read_offset_ + sizeof(data) <= kSharedMemPageSize) {
        data.nanosecondsLo =
            *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(addr_read_only_) + current_read_offset_);
        current_read_offset_ += sizeof(data.nanosecondsLo);
        data.nanosecondsHi =
            *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(addr_read_only_) + current_read_offset_);
        current_read_offset_ += sizeof(data.nanosecondsHi);

        return true;
    }

    return false;
}

bool SharedMemTimeBaseReader::Read(TSync_UserDataType& data) /* noexcept */
{
    if (state_ == State::Open && current_read_offset_ + sizeof(data) <= kSharedMemPageSize) {
        uint8_t* p = static_cast<uint8_t*>(addr_read_only_) + current_read_offset_;
        data.userDataLength = *p;
        data.userByte0 = *(p + 1);
        data.userByte1 = *(p + 2);
        data.userByte2 = *(p + 3);
        current_read_offset_ += sizeof(TSync_UserDataType);
        return true;
    }

    return false;
}

bool SharedMemTimeBaseReader::Read(void** p, uint32_t numBytes) /* noexcept */
{
    if (state_ == State::Open && current_read_offset_ + numBytes <= kSharedMemPageSize) {
        *p = static_cast<uint8_t*>(addr_read_only_) + current_read_offset_;
        current_read_offset_ += numBytes;
        return true;
    }

    return false;
}

template <typename FIELDTYPE>
std::size_t SharedMemTimeBaseReader::ReadField(FIELDTYPE& data) /* noexcept */
{
    if (state_ == State::Open && current_read_offset_ + sizeof(FIELDTYPE) <= kSharedMemPageSize) {
        data = *reinterpret_cast<FIELDTYPE*>(static_cast<uint8_t*>(addr_read_only_) + current_read_offset_);
        current_read_offset_ += sizeof(FIELDTYPE);
        return sizeof(FIELDTYPE);
    }
    return 0;
}

bool SharedMemTimeBaseReader::Read(TsyncConsumerConfig& data) /* noexcept */ {
    bool res = false;

    if (state_ == State::Open) {
        std::size_t pos = current_read_offset_;
        res = (SetPosition(kSharedMemTimebaseConsumerConfigOffset) && (ReadField<TsyncConsumerConfig>(data) != 0));
        static_cast<void>(SetPosition(pos));
    }

    return res;
}

bool SharedMemTimeBaseReader::Read(TsyncProviderConfig& data) /* noexcept */ {
    bool res = false;

    if (state_ == State::Open) {
        std::size_t pos = current_read_offset_;

        res = (SetPosition(kSharedMemTimebaseProviderConfigOffset) && (ReadField<TsyncProviderConfig>(data) != 0));
        static_cast<void>(SetPosition(pos));
    }

    return res;
}

bool SharedMemTimeBaseReader::Skip(std::size_t num_bytes) /* noexcept */
{
    if ((state_ == State::Open) && (current_read_offset_ + num_bytes < kSharedMemPageSize)) {
        current_read_offset_ += num_bytes;
        return true;
    }

    return false;
}

bool SharedMemTimeBaseReader::SetPosition(std::size_t pos) /* noexcept */ {
    if (state_ == State::Open && pos < kSharedMemPageSize) {
        current_read_offset_ = pos;
        return true;
    }

    return false;
}

void SharedMemTimeBaseReader::lock(void) /* noexcept */
{
    rw_lock_.lock();
    current_read_offset_ = sizeof(pthread_rwlock_t) + kSharedMemTimebaseDataOffset;
}

void SharedMemTimeBaseReader::unlock(void) /* noexcept */
{
    rw_lock_.unlock();
}

void SharedMemTimeBaseReader::Close(void) /* noexcept */
{
    if (state_ == ITimeBaseAccessor::State::Open) {
        state_ = ITimeBaseAccessor::State::Closed;
        rw_lock_.Close();

        if (addr_) {
            if (OsMunmap(addr_, kSharedMemPageSize) < 0) {
                std::cerr << "SharedMemTimeBaseReader::Close - munmap failed with " << errno << "\n";
            } else {
                addr_ = nullptr;
            }
        }

        if (addr_read_only_) {
            if (OsMunmap(addr_read_only_, kSharedMemPageSize) < 0) {
                std::cerr << "SharedMemTimeBaseReader::Close - munmap failed with " << errno << "\n";
            } else {
                addr_read_only_ = nullptr;
            }
        }
    }
}

ara::core::StringView SharedMemTimeBaseReader::GetName(void) const /* noexcept */
{
    return time_base_name_;
}

ITimeBaseAccessor::State SharedMemTimeBaseReader::GetState(void) const /* noexcept */
{
    return state_;
}

}  // namespace tsync
}  // namespace ara
