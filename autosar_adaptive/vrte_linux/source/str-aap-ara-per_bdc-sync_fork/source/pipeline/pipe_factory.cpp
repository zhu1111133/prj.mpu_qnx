/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "blk2io.h"
#include "blockdriver.h"
#include "pipe_factory.h"
#include "redundancy.h"

#include "utils/ccrc_factory.h"
#include "utils/chrono_measurement.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"

namespace pipeline
{

using namespace ara::per;
using utils::Log;

std::unique_ptr<CIPipe>
PipeFactory::createKvsPipe(const config::KeyValueStorage& kvsConfig)
{
    CHRONO_MEASUREMENT;

    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    constexpr ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;

    // Wiring of objects - start
    // construct the block and connect the pipe
    auto driver = std::make_shared<CBlockDriver>(
        utils::PerElementHelper::getStorageUserDataPath(kvsConfig.mainDeploymentUri().data()), openMode);
    // after overloading malloc in a test and returning a null pointer, an exception was thrown
    // after overloading the new operator in a test and returning a null pointer, the "make_shared" itself crashes
    // So this check seems to be senseless
    if (!driver)
    {
        Log.LogError() << "CBlockDriver could not be created. Aborting";
        return nullptr;
    }

    auto redundancyPipe = std::make_unique<Redundancy>();
    // after overloading malloc in a test and returning a null pointer, an exception was thrown
    // after overloading the new operator in a test and returning a null pointer, the "make_shared" itself crashes
    // So this check seems to be senseless
    if (!redundancyPipe)
    {
        Log.LogError() << "KvsRedundancy could not be created. Aborting";
        return nullptr;
    }

    auto parseResult = redundancyPipe->parseConfig(kvsConfig);
    if (!parseResult)
    {
        Log.LogError() << "Could not parse redundancy config. Aborting";
        return nullptr;
    }

    auto connectResult = redundancyPipe->connectDriver(driver);
    if (!connectResult)
    {
        Log.LogError() << "Could not connect driver to redundancy pipe. Aborting";
        return nullptr;
    }

    return redundancyPipe;
}

std::unique_ptr<CBlk2Io>
PipeFactory::createFsPipe(const ara::core::String& filePath,
                          const ExtnOpenMode& openMode,
                          const config::FileStorage& fsConfig)
{

    CHRONO_MEASUREMENT;

    //////////////////////////////////////creation of objects//////////////////////////////
    auto Blkioobj = std::make_unique<CBlk2Io>();
    // after overloading malloc in a test and returning a null pointer, an exception was thrown
    // after overloading the new operator in a test and returning a null pointer, the "make_unique" itself crashes
    // So this check seems to be senseless
    if (!Blkioobj)
    {
        Log.LogError() << "PipeFactory::createFsPipe : CBlk2Io could not be created. Aborting";
        return nullptr;
    }

    std::shared_ptr<CBlockDriver> cblockdrivobj = std::make_shared<CBlockDriver>(filePath, openMode);
    // after overloading malloc in a test and returning a null pointer, an exception was thrown
    // after overloading the new operator in a test and returning a null pointer, the "make_shared" itself crashes
    // So this check seems to be senseless
    if (!cblockdrivobj)
    {
        Log.LogError() << "PipeFactory::createFsPipe : CBlockDriver could not be created. Aborting";
        return nullptr;
    }

    auto redundancyPipe = std::make_unique<pipeline::Redundancy>();
    // after overloading malloc in a test and returning a null pointer, an exception was thrown
    // after overloading the new operator in a test and returning a null pointer, the "make_unique" itself crashes
    // So this check seems to be senseless
    if (!redundancyPipe)
    {
        Log.LogError() << "Redundancy could not be created. Aborting";
        return nullptr;
    }

    auto parseResult = redundancyPipe->parseConfig(fsConfig);
    if (!parseResult)
    {
        Log.LogError() << "Could not parse redundancy config. Aborting";
        return nullptr;
    }

    auto connectResult = redundancyPipe->connectDriver(cblockdrivobj);
    if (!connectResult)
    {
        Log.LogError() << "Could not connect driver to redundancy pipe. Aborting";
        return nullptr;
    }

    ExtnOpenMode openModeArgs = openMode;
    redundancyPipe->ioctl(pipeline::PipeIoctl::REOPEN, &openModeArgs);

    return (Blkioobj->connectPipe(std::move(redundancyPipe))) ? std::move(Blkioobj) : nullptr;
}

}  // namespace pipeline
