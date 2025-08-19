// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "internal/TsyncIdMappingsHandler.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

#include <algorithm>
#include <cstring>

#include "internal/SysCalls.h"

namespace ara {
namespace tsync {

TsyncIdMappingsHandler::~TsyncIdMappingsHandler() {
    UnmapSharedMemory();
}

TsyncIdMappingsHandler::TsyncIdMappingsHandler(TsyncIdMappingsHandler&& rhs) {
    id_mappings_ = std::move(rhs.id_mappings_);
    num_mappings_ = std::move(rhs.num_mappings_);
}

TsyncIdMappingsHandler& TsyncIdMappingsHandler::operator=(TsyncIdMappingsHandler&& rhs) {
    id_mappings_ = std::move(rhs.id_mappings_);
    num_mappings_ = std::move(rhs.num_mappings_);

    return *this;
}

bool TsyncIdMappingsHandler::AddMapping(uint32_t tbId, ara::core::StringView tbName) noexcept {
    std::cout << "TsyncIdMappingsHandler::AddMapping(): " << tbId << "::" << tbName << "\n";

    if (num_mappings_ < MAX_IDENTIFIERS) {
        id_mappings_[num_mappings_].timeBaseId = static_cast<uint16_t>(tbId);
        std::strncpy(id_mappings_[num_mappings_].instanceSpecifier, tbName.data(), TSYNC_INSTANCE_SPECIFIER_MAX_SIZE);
        id_mappings_[num_mappings_].instanceSpecifier[TSYNC_INSTANCE_SPECIFIER_MAX_SIZE] = 0;
        ++num_mappings_;
        return true;
    }

    return false;
}

ara::core::Optional<uint32_t> TsyncIdMappingsHandler::GetTimeBaseId(ara::core::StringView tbName) noexcept {
    if (num_mappings_) {
        // This instance holds the original mapping values, so there's no reason to access shared memory
        ara::core::Array<TSync_TimeBaseIdentifierMappingType, MAX_IDENTIFIERS>::const_iterator it = std::find_if(
            id_mappings_.begin(), id_mappings_.end(),
            [tbName](const TSync_TimeBaseIdentifierMappingType& v) { return (tbName == v.instanceSpecifier); });
        if (it != id_mappings_.cend()) {
            return it->timeBaseId;
        }
    } else {
        PrepareSharedMemoryRead();
        if (shared_mem_) {
            for (uint16_t i = 0; i < shared_mem_->numMappings; ++i) {
                if (tbName == shared_mem_->mappings[i].instanceSpecifier) {
                    return shared_mem_->mappings[i].timeBaseId;
                }
            }
        }
    }

    return {};
}

ara::core::Optional<ara::core::StringView> TsyncIdMappingsHandler::GetTimeBaseName(uint32_t tbId) noexcept {
    if (num_mappings_) {
        // This instance holds the original mapping values, so there's no reason to access shared memory
        ara::core::Array<TSync_TimeBaseIdentifierMappingType, MAX_IDENTIFIERS>::const_iterator it =
            std::find_if(id_mappings_.begin(), id_mappings_.end(),
                         [tbId](const TSync_TimeBaseIdentifierMappingType& v) { return (tbId == v.timeBaseId); });
        if (it != id_mappings_.cend()) {
            return ara::core::Optional<ara::core::StringView>(it->instanceSpecifier);
        }
    } else {
        PrepareSharedMemoryRead();
        if (shared_mem_) {
            for (uint16_t i = 0; i < shared_mem_->numMappings; ++i) {
                if (tbId == shared_mem_->mappings[i].timeBaseId) {
                    return ara::core::Optional<ara::core::StringView>(shared_mem_->mappings[i].instanceSpecifier);
                }
            }
        }
    }
    return ara::core::nullopt;
}

bool TsyncIdMappingsHandler::CommitMappingsToSharedMemory() noexcept {
    int fileDescriptor = OsShmOpen(TSYNC_ID_MAPPING_SHMEM_FILENAME, O_RDWR | O_CREAT, S_IROTH | S_IRWXG | S_IRWXU);
    if (fileDescriptor < 0) {
        return false;
    }

    if (OsFtruncate(fileDescriptor, TSYNC_ID_MAPPING_SHMEM_SIZE) != 0) {
        return false;
    }

    void* p = OsMmap(NULL, TSYNC_ID_MAPPING_SHMEM_SIZE, PROT_WRITE, MAP_SHARED, fileDescriptor, 0);

    OsClose(fileDescriptor);

    if (!p) {
        return false;
    }

    TSync_TimeBaseIdentifierMappingLayoutType* m = static_cast<TSync_TimeBaseIdentifierMappingLayoutType*>(p);
    m->numMappings = static_cast<uint16_t>(num_mappings_);
    TSync_TimeBaseIdentifierMappingType* mappings = &m->mappings[0];

    for (uint32_t i = 0; i < num_mappings_; ++i) {
        mappings->timeBaseId = id_mappings_[i].timeBaseId;
        std::strncpy(mappings->instanceSpecifier, id_mappings_[i].instanceSpecifier, TSYNC_INSTANCE_SPECIFIER_MAX_SIZE);
        mappings->instanceSpecifier[TSYNC_INSTANCE_SPECIFIER_MAX_SIZE] = 0;
        mappings++;
    }

    OsMunmap(p, TSYNC_TIMEBASE_SHMEM_SIZE);

    return true;
}

void TsyncIdMappingsHandler::UnlinkSharedMemory() noexcept {
    UnmapSharedMemory();
    OsShmUnlink(TSYNC_ID_MAPPING_SHMEM_FILENAME);
}

void TsyncIdMappingsHandler::PrepareSharedMemoryRead() noexcept {
    if (shared_mem_ == nullptr) {
        int fileDescriptor = OsShmOpen(TSYNC_ID_MAPPING_SHMEM_FILENAME, O_RDONLY, S_IROTH | S_IRWXG | S_IRWXU);
        if (fileDescriptor < 0) {
            return;
        }

        /* map shared mem with readonly access */
        void* p = OsMmap(NULL, TSYNC_ID_MAPPING_SHMEM_SIZE, PROT_READ, MAP_SHARED, fileDescriptor, 0);
        OsClose(fileDescriptor);
        if (p) {
            shared_mem_ = static_cast<TSync_TimeBaseIdentifierMappingLayoutType*>(p);
        }
    }
}

void TsyncIdMappingsHandler::UnmapSharedMemory() noexcept {
    if (shared_mem_) {
        OsMunmap(shared_mem_, TSYNC_ID_MAPPING_SHMEM_SIZE);
        shared_mem_ = nullptr;
    }
}

}  // namespace tsync
}  // namespace ara
