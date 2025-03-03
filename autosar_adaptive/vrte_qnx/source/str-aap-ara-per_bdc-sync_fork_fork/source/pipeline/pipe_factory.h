/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_PIPE_FACTORY_H
#define PIPELINE_PIPE_FACTORY_H

#include "blk2io.h"
#include "idriver.h"
#include "pipe.h"

#include "config/file_storage.h"
#include "config/key_value_storage.h"

#include <ara/per/file_storage.h>

#include <ara/core/pmr/memory_resource.h>
#include <ara/core/string.h>

#include <utils/pmr.h>

#include <memory>

namespace pipeline
{
class PipeFactory
{
public:
    PipeFactory() = delete;

    /// Create pipe for a KeyValueStorage
    /// @param[in] kvsConfig Configuration instance of KVS
    /// @return Unique pointer to the first pipe element in the pipeline
    static std::unique_ptr<CIPipe>
    createKvsPipe(const config::KeyValueStorage& kvsConfig, const ara::core::pmr::polymorphic_allocator<void>& alloc);

    /// Create pipe for a FileStorage
    /// @param[in] filePath Path to the file
    /// @param[in] openMode Extended open mode of the file
    /// @param[in] fsConfig Configuration instance of FS
    /// @return Unique pointer to the first pipe element in the pipeline
    static std::unique_ptr<CBlk2Io>
    createFsPipe(const utils::pmr::String& filePath,
                 const utils::ExtnOpenMode& openMode,
                 const config::FileStorage& fsConfig,
                 const ara::core::pmr::polymorphic_allocator<void>& alloc);
};

}  // namespace pipeline

#endif  // PIPELINE_PIPE_FACTORY_H
