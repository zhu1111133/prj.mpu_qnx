
// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "tsync-utility-lib/TimeBaseWriterFactory.h"
#include "tsync-utility-lib/SharedMemTimeBaseWriter.h"
#include "mocks/include/SharedMemTimeBaseWriterMock.h"
#include "mocks/include/TimeBaseWriterFactoryMock.h"

namespace ara {
namespace tsync {

extern std::unique_ptr<TimeBaseWriterFactoryMock> writer_factory_mock;
bool writer_factory_mock_return_real_writer = false;

std::unique_ptr<ITimeBaseWriter> TimeBaseWriterFactory::Create(ara::core::StringView name, std::size_t max_size, bool is_owner) {
    if(writer_factory_mock_return_real_writer) {
        return std::make_unique<SharedMemTimeBaseWriter>(name, max_size, is_owner);
    } else {
        return writer_factory_mock->Create(name, max_size, is_owner);
    }
}

}  // namespace tsync
}  // namespace ara
