/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_PIPE_FACTORY_H
#define PIPELINE_PIPE_FACTORY_H

#include "blk2io.h"
#include "idriver.h"
#include "pipe.h"

#include "config/file_storage.h"
#include "config/key_value_storage.h"

#include <ara/per/file_storage.h>

#include <ara/core/string.h>

#include <memory>

namespace pipeline
{

class PipeFactory
{
public:
    PipeFactory() = delete;
    /// create pipe for KVS
    /// \param[in] kvsConfig Configuration instance of KVS
    /// \return  CIPipe unique_ptr
    static std::unique_ptr<CIPipe>
    createKvsPipe(const config::KeyValueStorage& kvsConfig);

    /// create pipe for FS
    /// \param[in] filePath path to the file
    /// \param[in] openMode file extnopen mode
    /// \param[in] fsConfig Configuration instance of FS
    /// \return  CBlk2Io unique_ptr
    static std::unique_ptr<CBlk2Io>
    createFsPipe(const ara::core::String& filePath, const ExtnOpenMode& openMode, const config::FileStorage& fsConfig);
};

}  // namespace pipeline

#endif  // PIPELINE_PIPE_FACTORY_H
