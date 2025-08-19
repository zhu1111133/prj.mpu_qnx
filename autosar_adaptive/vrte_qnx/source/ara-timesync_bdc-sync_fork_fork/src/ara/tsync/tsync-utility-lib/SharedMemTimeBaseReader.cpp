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
#include "SharedMemTimeBaseReader.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cstddef>
#include <cstring>
#include <iostream>
#include <mutex>
#include <sstream>
#include <thread>

#include "ara/core/abort.h"
#include "SysCalls.h"
#include "internal/TsyncConfigTypes.h"

namespace ara {
namespace tsync {

SharedMemTimeBaseReader::SharedMemTimeBaseReader(ara::core::StringView name, std::size_t max_size) noexcept : time_base_name_(name), max_size_(max_size) {
    shm_name_ = time_base_name_.front() != '/' ? ara::core::String("/") + time_base_name_ : time_base_name_;
}

SharedMemTimeBaseReader::~SharedMemTimeBaseReader() /* noexcept */ {
    Close();
}

void SharedMemTimeBaseReader::Open() /* noexcept */ {
    if (state_ == State::Open) {
        // allow Open() to be called repeatedly with (almost) no runtime
        // penalty
        return;
    }

    auto fileDescriptor = OsShmOpen(shm_name_.c_str(), O_RDWR, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP);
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
    addr_ = OsMmap(nullptr, max_size_, PROT_WRITE, MAP_SHARED, fileDescriptor, 0);
    if (addr_ == MAP_FAILED) {
        OsClose(fileDescriptor);
        std::stringstream ss;
        ss << "SharedMemTimeBaseReader::Open() - OsMmap failed"
           << " for " << shm_name_.c_str();
        ara::core::Abort(ss.str().c_str());
    }
    rw_lock_.Open(static_cast<pthread_rwlock_t*>(addr_), TsyncReadWriteLock::LockMode::Read, false);
    // Now map shared mem again with readonly access
    addr_read_only_ = OsMmap(nullptr, max_size_, PROT_READ, MAP_SHARED, fileDescriptor, 0);
    OsClose(fileDescriptor);
    if (addr_read_only_ == MAP_FAILED) {
        std::stringstream ss;
        ss << "SharedMemTimeBaseReader::Open() - OsMmap failed"
           << " for " << shm_name_.c_str();
        ara::core::Abort(ss.str().c_str());
    }

    current_read_offset_ = sizeof(TsyncReadWriteLock) + kSharedMemTimebaseDataOffset;
    state_ = State::Open;
}

ITimeBaseAccessor& SharedMemTimeBaseReader::GetAccessor() /* noexcept */ {
    return *this;
}

bool SharedMemTimeBaseReader::Read(std::uint8_t& data) /* noexcept */ {
    return (ReadField<std::uint8_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::uint16_t& data) /* noexcept */ {
    return (ReadField<std::uint16_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::uint32_t& data) /* noexcept */ {
    return (ReadField<std::uint32_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::uint64_t& data) /* noexcept */ {
    return (ReadField<std::uint64_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::int8_t& data) /* noexcept */ {
    return (ReadField<std::int8_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::int16_t& data) /* noexcept */ {
    return (ReadField<std::int16_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::int32_t& data) /* noexcept */ {
    return (ReadField<std::int32_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(std::int64_t& data) /* noexcept */ {
    return (ReadField<std::int64_t>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(float& data) /* noexcept */ {
    return (ReadField<float>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(double& data) /* noexcept */ {
    return (ReadField<double>(data) > 0);
}

bool SharedMemTimeBaseReader::Read(ara::core::Span<const ara::core::Byte>& data) /* noexcept */ {
    std::uint8_t span_size;

    if (ReadField(span_size) > 0) {
        const ara::core::Byte* bytes = static_cast<const ara::core::Byte*>(addr_read_only_) + current_read_offset_;
        data = ara::core::Span<const ara::core::Byte>(bytes, span_size);
        current_read_offset_ += span_size;
        return true;
    }
    return false;
}

bool SharedMemTimeBaseReader::Read(TSync_TimeStampType& data) /* noexcept */ {
    return (ReadField(data) > 0u);
}

bool SharedMemTimeBaseReader::Read(TSync_VirtualLocalTimeType& data) /* noexcept */ {
    return (ReadField(data) > 0u);
}

bool SharedMemTimeBaseReader::Read(TSync_UserDataType& data) /* noexcept */ {
    return (Read(data.userDataLength) &&
            Read(data.userByte0) &&
            Read(data.userByte1) &&
            Read(data.userByte2));
}

// Note: this only works for types that have an alignment of 1 since we've switched to aligned reads/writes
bool SharedMemTimeBaseReader::Read(void** p, std::size_t numBytes) /* noexcept */ {
    if (state_ == State::Open && current_read_offset_ + numBytes <= max_size_) {
        *p = static_cast<std::uint8_t*>(addr_read_only_) + current_read_offset_;
        current_read_offset_ += numBytes;
        return true;
    }

    return false;
}

bool SharedMemTimeBaseReader::Read(TsyncTimeDomainConfig& data) /* noexcept */ {
    bool res = false;

    if (state_ == State::Open) {
        std::size_t pos = current_read_offset_;
        res = (SetPosition(kSharedMemTimebaseDomainConfigOffset) &&
            (ReadField<TsyncEthTimeDomain>(data.eth_time_domain) != 0) &&
            Read(data.consumer_config) &&
            Read(data.provider_config) &&
            (ReadField<std::chrono::milliseconds>(data.sync_loss_timeout) != 0) &&
            (ReadField<std::chrono::milliseconds>(data.debounce_time) != 0) &&
            Read(data.domain_id));
        static_cast<void>(SetPosition(pos));
    }

    return res;
}


bool SharedMemTimeBaseReader::Read(TsyncConsumerConfig& data) /* noexcept */ {
    bool res = false;

    if (state_ == State::Open) {
        std::size_t pos = current_read_offset_;
        res = (SetPosition(kSharedMemTimebaseConsumerConfigOffset) &&
            Read(data.name) &&
            ReadField<TsyncTimeSlave>(data.time_slave_config) != 0);

        static_cast<void>(SetPosition(pos));
    }

    return res;
}

bool SharedMemTimeBaseReader::Read(TsyncProviderConfig& data) /* noexcept */ {
    bool res = false;

    if (state_ == State::Open) {
        std::size_t pos = current_read_offset_;

        res = (SetPosition(kSharedMemTimebaseProviderConfigOffset) &&
                Read(data.name) &&
                (ReadField<TsyncTimeMaster>(data.time_master_config) != 0) &&
                (ReadField<TsyncTimeSyncCorrection>(data.time_sync_correction_config) != 0));

        static_cast<void>(SetPosition(pos));
    }

    return res;
}

bool SharedMemTimeBaseReader::Read(ara::core::String& data) {
    bool res = false;

    if (state_ == State::Open) {
        std::uint32_t str_len = 0U;
        res = Read(str_len);
        if(res) {
            if(str_len > 0) {
                data.reserve(str_len + 1);
                void *p = nullptr;
                res = Read(&p, str_len + 1);
                if(res) {
                    data = static_cast<char*>(p);
                    if(data.size() != str_len) {
                        res = false;
                    }
                }
            } else {
                data.clear();
            }
        }
    }

    return res;
}

bool SharedMemTimeBaseReader::Read(ara::core::StringView& data) /* noexcept */ {
    bool res = false;

    if (state_ == State::Open) {
        std::uint32_t str_len = 0U;
        res = Read(str_len);
        if(res) {
            if(str_len > 0) {
                void *p = nullptr;
                res = Read(&p, str_len);
                if(res) {
                    data = ara::core::StringView(static_cast<ara::core::StringView::pointer>(p), str_len);
                }
            } else {
                data = ara::core::StringView();
            }
        }
    }

    return res;
}

bool SharedMemTimeBaseReader::Skip(std::size_t num_bytes) /* noexcept */ {
    if ((state_ == State::Open) && (current_read_offset_ + num_bytes < max_size_)) {
        current_read_offset_ += num_bytes;
        return true;
    }

    return false;
}

bool SharedMemTimeBaseReader::SetPosition(std::size_t pos) /* noexcept */ {
    if (state_ == State::Open && pos < max_size_) {
        current_read_offset_ = pos;
        return true;
    }

    return false;
}

std::size_t SharedMemTimeBaseReader::GetPosition() const /* noexcept */ {
    return current_read_offset_;
}

std::size_t SharedMemTimeBaseReader::GetMaxSize() const /* noexcept */ {
    return max_size_;
}

void SharedMemTimeBaseReader::lock(void) /* noexcept */ {
    rw_lock_.lock();
    current_read_offset_ = sizeof(pthread_rwlock_t) + kSharedMemTimebaseDataOffset;
}

void SharedMemTimeBaseReader::unlock(void) /* noexcept */
{
    rw_lock_.unlock();
}

void SharedMemTimeBaseReader::Close(void) /* noexcept */ {
    if (state_ == ITimeBaseAccessor::State::Open) {
        state_ = ITimeBaseAccessor::State::Closed;

        if (addr_) {
            if (OsMunmap(addr_, max_size_) < 0) {
                std::cerr << "SharedMemTimeBaseReader::Close - munmap failed with " << errno << "\n";
            } else {
                addr_ = nullptr;
            }
        }

        if (addr_read_only_) {
            if (OsMunmap(addr_read_only_, max_size_) < 0) {
                std::cerr << "SharedMemTimeBaseReader::Close - munmap failed with " << errno << "\n";
            } else {
                addr_read_only_ = nullptr;
            }
        }
    }
}

ara::core::StringView SharedMemTimeBaseReader::GetName(void) const /* noexcept */ {
    return time_base_name_;
}

ITimeBaseAccessor::State SharedMemTimeBaseReader::GetState(void) const /* noexcept */ {
    return state_;
}

}  // namespace tsync
}  // namespace ara
