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

#include "TsyncIdMappingsHandler.h"
#include "SysCalls.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <algorithm>
#include <cstring>
#include <mutex>


namespace ara {
namespace tsync {

constexpr uint64_t kConsumerMappingStartMagic = 0xabcddcbaabcddcba;
constexpr uint64_t kProviderMappingStartMagic = 0x1122334444332211;

TsyncIdMappingsHandler::TsyncIdMappingsHandler(TsyncIdMappingsHandler&& rhs) {
    writer_= std::move(rhs.writer_);
    reader_ = std::move(rhs.reader_);
    time_domains_ = std::move(rhs.time_domains_);
    consumer_to_time_domain_mappings_ = std::move(consumer_to_time_domain_mappings_);
    provider_to_time_domain_mappings_ = std::move(provider_to_time_domain_mappings_);
}

TsyncIdMappingsHandler& TsyncIdMappingsHandler::operator=(TsyncIdMappingsHandler&& rhs) {
    writer_= std::move(rhs.writer_);
    reader_ = std::move(rhs.reader_);
    time_domains_ = std::move(rhs.time_domains_);
    consumer_to_time_domain_mappings_ = std::move(consumer_to_time_domain_mappings_);
    provider_to_time_domain_mappings_ = std::move(provider_to_time_domain_mappings_);
    return *this;
}

TsyncIdMappingsHandler::iterator TsyncIdMappingsHandler::begin() noexcept {
    return time_domains_.begin();
}

TsyncIdMappingsHandler::const_iterator TsyncIdMappingsHandler::cbegin() const noexcept {
    return time_domains_.cbegin();
}

TsyncIdMappingsHandler::iterator TsyncIdMappingsHandler::end() noexcept {
    return time_domains_.end();
}

TsyncIdMappingsHandler::const_iterator TsyncIdMappingsHandler::cend() const noexcept {
    return time_domains_.cend();
}

bool TsyncIdMappingsHandler::AddDomainMapping(uint32_t domain_id, ara::core::StringView domain_name) noexcept {
    return time_domains_.insert({domain_id, domain_name}).second;
}

bool TsyncIdMappingsHandler::AddDomainMapping(const TimeDomainMapping& mapping) noexcept {
    return time_domains_.insert(mapping).second;
}

bool TsyncIdMappingsHandler::AddConsumerToDomain(ara::core::StringView domain_name, ara::core::StringView consumer_name) noexcept {
    auto id = GetDomainId(domain_name);
    if(id) {
        auto it = consumer_to_time_domain_mappings_.insert(TimeConsumerToTimeDomainMapping(consumer_name, TimeDomainMapping(*id,  domain_name)));
        return it.second;
    }

    return false;
}

bool TsyncIdMappingsHandler::AddConsumerToDomain(uint32_t domain_id, ara::core::StringView consumer_name) noexcept {
    auto domain_name = GetDomainName(domain_id);
    if(domain_name) {
        auto it = consumer_to_time_domain_mappings_.insert(TimeConsumerToTimeDomainMapping(consumer_name, TimeDomainMapping(domain_id,  *domain_name)));
        return it.second;
    }

    return false;
}

ara::core::Optional<ara::core::StringView> TsyncIdMappingsHandler::GetDomainNameForConsumer(ara::core::StringView consumer_name) {
    if(DoSharedMemoryRead()) {
        auto it = consumer_to_time_domain_mappings_.find(consumer_name);
        if(it != consumer_to_time_domain_mappings_.end()) {
            return it->second.second;
        }
    }
    return ara::core::nullopt;
}

ara::core::Optional<uint32_t> TsyncIdMappingsHandler::GetDomainIdForConsumer(ara::core::StringView consumer_name) {
    if(DoSharedMemoryRead()) {
        auto it = consumer_to_time_domain_mappings_.find(consumer_name);
        if(it != consumer_to_time_domain_mappings_.end()) {
            return it->second.first;
        }
    }
    return ara::core::nullopt;
}

bool TsyncIdMappingsHandler::AddProviderToDomain(ara::core::StringView domain_name, ara::core::StringView provider_name) noexcept {
    auto id = GetDomainId(domain_name);
    if(id) {
        auto prov = GetProviderForDomain(*id);
        if(!prov) {
            auto it = provider_to_time_domain_mappings_.insert(TimeProviderToTimeDomainMapping(provider_name, TimeDomainMapping(*id,  domain_name)));
            return it.second;
        }
    }

    return false;
}

bool TsyncIdMappingsHandler::AddProviderToDomain(uint32_t domain_id, ara::core::StringView provider_name) noexcept {
    auto domain_name = GetDomainName(domain_id);
    if(domain_name) {
        auto prov = GetProviderForDomain(*domain_name);
        if(!prov) {
            auto it = provider_to_time_domain_mappings_.insert(TimeProviderToTimeDomainMapping(provider_name, TimeDomainMapping(domain_id,  *domain_name)));
            return it.second;
        }
    }

    return false;
}

ara::core::Optional<ara::core::StringView> TsyncIdMappingsHandler::GetProviderForDomain(ara::core::StringView domain_name) noexcept {
    if(DoSharedMemoryRead()) {
        auto res = std::find_if(provider_to_time_domain_mappings_.begin(), 
                    provider_to_time_domain_mappings_.end(), 
                    [domain_name](const auto& it) {
                        return (it.second.second == domain_name);
                    }
                    );
        if(res != provider_to_time_domain_mappings_.end()) {
            return res->first;
        }
    }    
    return ara::core::nullopt;
}

ara::core::Optional<ara::core::StringView> TsyncIdMappingsHandler::GetProviderForDomain(uint32_t domain_id) noexcept {
    if(DoSharedMemoryRead()) {
        auto res = std::find_if(provider_to_time_domain_mappings_.begin(), 
                    provider_to_time_domain_mappings_.end(), 
                    [domain_id](const auto& it) {
                        return (it.second.first == domain_id);
                    }
                    );

        if(res != provider_to_time_domain_mappings_.end()) {
            return res->first;
        }
    }
    return ara::core::nullopt;
}

ara::core::Optional<ara::core::StringView> TsyncIdMappingsHandler::GetDomainNameForProvider(ara::core::StringView provider_name) {
    if(DoSharedMemoryRead()) {
        auto it = provider_to_time_domain_mappings_.find(provider_name);
        if(it != provider_to_time_domain_mappings_.end()) {
            return it->second.second;
        }
    }
    return ara::core::nullopt;
}

ara::core::Optional<uint32_t> TsyncIdMappingsHandler::GetDomainIdForProvider(ara::core::StringView provider_name) {
    if(DoSharedMemoryRead()) {
        auto it = provider_to_time_domain_mappings_.find(provider_name);
        if(it != provider_to_time_domain_mappings_.end()) {
            return it->second.first;
        }
    }
    return ara::core::nullopt;
}

void TsyncIdMappingsHandler::Clear() {
    writer_.reset();
    reader_.reset();
    provider_to_time_domain_mappings_.clear();
    consumer_to_time_domain_mappings_.clear();
    time_domains_.clear();
}

ara::core::Optional<uint32_t> TsyncIdMappingsHandler::GetDomainId(ara::core::StringView domain_name) noexcept {
    if(DoSharedMemoryRead()) {
        for(auto it : time_domains_) {
            if(it.second == domain_name) {
                return ara::core::Optional<uint32_t>(it.first);
            }
        }
    }
    return ara::core::nullopt;
}

ara::core::Optional<ara::core::StringView> TsyncIdMappingsHandler::GetDomainName(uint32_t domain_id) noexcept {
    if(DoSharedMemoryRead()) {
        auto it = time_domains_.find(domain_id);
        if(it != time_domains_.end()) {
            return ara::core::Optional<ara::core::StringView>(it->second);
        }
    }
    return ara::core::nullopt;
}

bool TsyncIdMappingsHandler::CommitMappingsToSharedMemory() noexcept {
    bool res = false;
    if(!writer_) {
        writer_ = TimeBaseWriterFactory::Create(TSYNC_ID_MAPPING_SHMEM_FILENAME, TSYNC_ID_MAPPING_SHMEM_SIZE, true);
    }

    writer_->GetAccessor().Open();
    
    {
        std::lock_guard<ITimeBaseWriter> lock(*writer_);
        res = writer_->Write(static_cast<uint32_t>(time_domains_.size()));
        auto it = time_domains_.begin();
        while(res && it != time_domains_.end()) {
            res = (writer_->Write(it->first) && writer_->Write(it->second));
            ++it;
        }

        if(res) {
            res = (writer_->Write(kConsumerMappingStartMagic) && 
                    writer_->Write(static_cast<uint32_t>(consumer_to_time_domain_mappings_.size())));
            auto consumer_it = consumer_to_time_domain_mappings_.begin();
            while(res && consumer_it != consumer_to_time_domain_mappings_.end()) {
                // storing the consumer name and the id of the time domain
                res = (writer_->Write(consumer_it->first) && writer_->Write(consumer_it->second.first));
                ++consumer_it;
            }
        }
        
        if(res) {
            res = (writer_->Write(kProviderMappingStartMagic) && 
                    writer_->Write(static_cast<uint32_t>(provider_to_time_domain_mappings_.size())));
            auto provider_it = provider_to_time_domain_mappings_.begin();
            while(res && provider_it != provider_to_time_domain_mappings_.end()) {
                // storing the provider name and the id of the time domain
                res = (writer_->Write(provider_it->first) && writer_->Write(provider_it->second.first));
                ++provider_it;
            }
        }
    }
    
    return res;
}

bool TsyncIdMappingsHandler::DoSharedMemoryRead() noexcept {
    bool res = true;    
    if(IsEmpty()) {
        if(!reader_) {
            reader_ = std::move(TimeBaseReaderFactory::Create(TSYNC_ID_MAPPING_SHMEM_FILENAME, TSYNC_ID_MAPPING_SHMEM_SIZE));
        }
        reader_->GetAccessor().Open();
        {
            std::lock_guard<ITimeBaseReader> lock(*reader_);
            uint32_t num_domains = 0U;
            res = reader_->Read(num_domains);

            if(num_domains == 0U) {
                return false;
            }

            while(res && (num_domains-- != 0U)) {
                ara::core::StringView sv;
                uint32_t id;
                res = (reader_->Read(id) && reader_->Read(sv));
                if(res) {
                    AddDomainMapping(id, sv);
                }           
            }
            
            uint64_t magic = 0ULL;
            uint32_t num_mappings = 0U;

            if(res) {
                res = (reader_->Read(magic) && reader_->Read(num_mappings));

                if(res && (magic == kConsumerMappingStartMagic) && (num_mappings > 0)) {
                    while (res && (num_mappings-- != 0)) {
                        ara::core::StringView consumer_name;
                        uint32_t domain_id;

                        res = (reader_->Read(consumer_name) && reader_->Read(domain_id));
                        if(res) {
                            res = AddConsumerToDomain(domain_id, consumer_name);
                        } else {
                            std::cerr << "TsyncIdMappingsHandler::DoSharedMemoryRead(): error reading consumer details." << std::endl;
                            break;
                        }
                    }
                } else {
                    consumer_to_time_domain_mappings_.clear();
                }
            }

            if(res) {
                res = (reader_->Read(magic) && reader_->Read(num_mappings));
                if(res && (magic == kProviderMappingStartMagic) && num_mappings > 0) {
                    while (res && (num_mappings-- != 0)) {
                        ara::core::StringView provider_name;
                        uint32_t domain_id;
                        res = (reader_->Read(provider_name) && reader_->Read(domain_id));
                        if(res) {
                            res = AddProviderToDomain(domain_id, provider_name);
                        } else {
                            std::cerr << "TsyncIdMappingsHandler::DoSharedMemoryRead(): error reading provider details." << std::endl;
                        }
                    }
                } else {
                    provider_to_time_domain_mappings_.clear();
                }
            }
        }
    }

    return res;
}

void TsyncIdMappingsHandler::DumpMappings() const {
    std::cerr << "Time domains:" << std::endl;
    std::cerr << "-------------" << std::endl;
    for(auto& it : time_domains_) {
        std::cerr << "Domain id: " << it.first << " Domain name: " << it.second << std::endl;
    }

    std::cerr << "Consumer to time domain mappings:" << std::endl;
    std::cerr << "---------------------------------" << std::endl;
    for(auto it : consumer_to_time_domain_mappings_ ) {
        std::cerr << "Consumer name: " << it.first << "Domain name: " << it.second.second << std::endl;
    }

    std::cerr << "Provider to time domain mappings:" << std::endl;
    std::cerr << "---------------------------------" << std::endl;
    for(auto it : provider_to_time_domain_mappings_ ) {
        std::cerr << "Provider name: " << it.first << "Domain name: " << it.second.second << std::endl;
    }
}

}  // namespace tsync
}  // namespace ara
