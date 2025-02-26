/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_PIPE_FACTORY_H
#define MOCK_PIPE_FACTORY_H

#include "pipeline/pipe_factory.h"
#include "utils/pmr.h"

#include <gmock/gmock.h>

using pipeline::CBlk2Io;
using pipeline::CIPipe;
using utils::ExtnOpenMode;

class MockPipeFactory
{
public:
    MOCK_METHOD(std::unique_ptr<CIPipe>,
                createKvsPipe,
                (const config::KeyValueStorage&, const ara::core::pmr::polymorphic_allocator<void>& alloc));

    MOCK_METHOD(std::unique_ptr<CBlk2Io>,
                createFsPipe,
                (const utils::pmr::String&,
                 const ExtnOpenMode&,
                 const config::FileStorage&,
                 const ara::core::pmr::polymorphic_allocator<void>& alloc));
};

MockPipeFactory* mockPipeFactoryPtr = nullptr;

namespace pipeline
{

std::unique_ptr<CIPipe>
PipeFactory::createKvsPipe(const config::KeyValueStorage& kvsConfig, const ara::core::pmr::polymorphic_allocator<void>& alloc)
{
    return mockPipeFactoryPtr->createKvsPipe(kvsConfig, alloc);
}

std::unique_ptr<CBlk2Io>
PipeFactory::createFsPipe(const utils::pmr::String& name,
                          const ExtnOpenMode& openMode,
                          const config::FileStorage& fsConfig,
                          const ara::core::pmr::polymorphic_allocator<void>& alloc)
{
    return mockPipeFactoryPtr->createFsPipe(name, openMode, fsConfig, alloc);
}

}  // namespace pipeline

#endif  // MOCK_PIPE_FACTORY_H
