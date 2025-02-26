/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_PIPE_FACTORY_H
#define MOCK_PIPE_FACTORY_H

#include "pipeline/pipe_factory.h"

#include <gmock/gmock.h>

using ara::core::String;

using pipeline::CBlk2Io;
using pipeline::CIPipe;
using pipeline::ExtnOpenMode;

class MockPipeFactory
{
public:
    MOCK_METHOD(std::unique_ptr<CIPipe>, createKvsPipe, (const config::KeyValueStorage&));
    MOCK_METHOD(std::unique_ptr<CBlk2Io>, createFsPipe, (const String&, const ExtnOpenMode&, const config::FileStorage&));
};

MockPipeFactory* mockPipeFactoryPtr = nullptr;

namespace pipeline
{

std::unique_ptr<CIPipe>
PipeFactory::createKvsPipe(const config::KeyValueStorage& kvsConfig)
{
    return mockPipeFactoryPtr->createKvsPipe(kvsConfig);
}

std::unique_ptr<CBlk2Io>
PipeFactory::createFsPipe(const String& name, const ExtnOpenMode& openMode, const config::FileStorage& fsConfig)
{
    return mockPipeFactoryPtr->createFsPipe(name, openMode, fsConfig);
}

}  // namespace pipeline

#endif  // MOCK_PIPE_FACTORY_H
