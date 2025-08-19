
// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "TimeBaseWriterFactory.h"

#include "ara/core/string_view.h"
#include "SharedMemTimeBaseWriter.h"

namespace ara {
namespace tsync {

std::unique_ptr<ITimeBaseWriter> TimeBaseWriterFactory::Create(ara::core::StringView name, std::size_t max_size, bool is_owner) {
    return std::make_unique<SharedMemTimeBaseWriter>(name, max_size, is_owner);
}

}  // namespace tsync
}  // namespace ara
