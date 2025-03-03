/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "blk2io.h"
#include "blockdriver.h"
#include "pipe_factory.h"
#include "redundancy.h"

#include "utils/ccrc_factory.h"
#include "utils/chrono_measurement.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"

#include <ara/core/pmr/memory_resource.h>

namespace pipeline
{

using namespace ara::per;

using utils::ExtnOpenMode;

std::unique_ptr<CIPipe>
PipeFactory::createKvsPipe(const config::KeyValueStorage& kvsConfig, const ara::core::pmr::polymorphic_allocator<void>& alloc)
{
    CHRONO_MEASUREMENT;

    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    ExtnOpenMode openMode { ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn };

    // Wiring of objects - start
    // construct the block and connect the pipe
    auto driver { std::make_shared<CBlockDriver>(
        utils::PerElementHelper::getStorageUserDataPath(kvsConfig.mainDeploymentUri().data()), openMode, alloc) };
    // after overloading malloc in a test and returning a null pointer, an exception was thrown
    // after overloading the new operator in a test and returning a null pointer, the "make_shared" itself crashes
    // So this check seems to be senseless
    if (!driver)
    {
        ARA_PER_LOG_ERROR() << "CBlockDriver could not be created. Aborting";
        return nullptr;
    }

    auto redundancyPipe { std::make_unique<Redundancy>(alloc) };
    // after overloading malloc in a test and returning a null pointer, an exception was thrown
    // after overloading the new operator in a test and returning a null pointer, the "make_shared" itself crashes
    // So this check seems to be senseless
    if (!redundancyPipe)
    {
        ARA_PER_LOG_ERROR() << "KvsRedundancy could not be created. Aborting";
        return nullptr;
    }

    auto parseResult { redundancyPipe->parseConfig(kvsConfig) };
    if (!parseResult)
    {
        ARA_PER_LOG_ERROR() << "Could not parse redundancy config. Aborting";
        return nullptr;
    }

    auto connectResult { redundancyPipe->connectDriver(driver) };
    if (!connectResult)
    {
        ARA_PER_LOG_ERROR() << "Could not connect driver to redundancy pipe. Aborting";
        return nullptr;
    }

    // Ensure that the driver opens the file descriptors before returning
    redundancyPipe->ioctl(pipeline::PipeIoctl::REOPEN, &openMode);

    return redundancyPipe;
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
std::unique_ptr<CBlk2Io>
PipeFactory::createFsPipe(const utils::pmr::String& filePath,
                          const ExtnOpenMode& openMode,
                          const config::FileStorage& fsConfig,
                          const ara::core::pmr::polymorphic_allocator<void>& alloc)
{
    // Creates the pipeline
    // +--------------- Pipeline --------------+
    // | CBlk2IO -> Redundancy -> CBlockDriver | -> WorkTransaction
    // +---------------------------------------+
    CHRONO_MEASUREMENT;

    //////////////////////////////////////creation of objects//////////////////////////////
    auto Blkioobj { std::make_unique<CBlk2Io>(filePath, openMode, alloc) };
    // after overloading malloc in a test and returning a null pointer, an exception was thrown
    // after overloading the new operator in a test and returning a null pointer, the "make_unique" itself crashes
    // So this check seems to be senseless
    if (!Blkioobj)
    {
        ARA_PER_LOG_ERROR() << "PipeFactory::createFsPipe : CBlk2Io could not be created. Aborting";
        return nullptr;
    }

    std::shared_ptr<CBlockDriver> cblockdrivobj { std::make_shared<CBlockDriver>(filePath, openMode, alloc) };
    // after overloading malloc in a test and returning a null pointer, an exception was thrown
    // after overloading the new operator in a test and returning a null pointer, the "make_shared" itself crashes
    // So this check seems to be senseless
    if (!cblockdrivobj)
    {
        ARA_PER_LOG_ERROR() << "PipeFactory::createFsPipe : CBlockDriver could not be created. Aborting";
        return nullptr;
    }

    auto redundancyPipe { std::make_unique<pipeline::Redundancy>(alloc) };
    // after overloading malloc in a test and returning a null pointer, an exception was thrown
    // after overloading the new operator in a test and returning a null pointer, the "make_unique" itself crashes
    // So this check seems to be senseless
    if (!redundancyPipe)
    {
        ARA_PER_LOG_ERROR() << "Redundancy could not be created. Aborting";
        return nullptr;
    }

    auto parseResult { redundancyPipe->parseConfig(fsConfig) };
    if (!parseResult)
    {
        ARA_PER_LOG_ERROR() << "Could not parse redundancy config. Aborting";
        return nullptr;
    }

    auto connectResult { redundancyPipe->connectDriver(cblockdrivobj) };
    if (!connectResult)
    {
        ARA_PER_LOG_ERROR() << "Could not connect driver to redundancy pipe. Aborting";
        return nullptr;
    }

    ExtnOpenMode openModeArgs { openMode };
    redundancyPipe->ioctl(pipeline::PipeIoctl::REOPEN, &openModeArgs);

    return (Blkioobj->connectPipe(std::move(redundancyPipe))) ? std::move(Blkioobj) : nullptr;
}

}  // namespace pipeline
