
// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "TimeBaseReaderFactory.h"

#include "ara/core/string_view.h"
#include "SharedMemTimeBaseReader.h"

namespace ara {
namespace tsync {

std::unique_ptr<ITimeBaseReader> TimeBaseReaderFactory::Create(ara::core::StringView name, std::size_t max_size) {
    return std::make_unique<SharedMemTimeBaseReader>(name, max_size);
}

}  // namespace tsync
}  // namespace ara
