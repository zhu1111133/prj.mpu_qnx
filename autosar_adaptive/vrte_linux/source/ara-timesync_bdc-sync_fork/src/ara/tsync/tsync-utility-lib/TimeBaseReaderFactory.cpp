
// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "internal/TimeBaseReaderFactory.h"

#include "ara/core/string_view.h"
#include "internal/SharedMemTimeBaseReader.h"

namespace ara {
namespace tsync {

std::unique_ptr<ITimeBaseReader> TimeBaseReaderFactory::Create(ara::core::StringView name) {
    return std::make_unique<SharedMemTimeBaseReader>(name);
}

}  // namespace tsync
}  // namespace ara
