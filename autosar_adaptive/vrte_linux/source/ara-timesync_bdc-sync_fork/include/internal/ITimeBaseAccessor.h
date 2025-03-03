// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_INTERNAL_ITIMEBASEACCESSOR_H_
#define ARA_TSYNC_INTERNAL_ITIMEBASEACCESSOR_H_

#include <ara/core/string.h>
#include <ara/core/string_view.h>

#include <chrono>
#include <functional>

namespace ara {
namespace tsync {

class ITimeBaseAccessor {
   public:
    enum class State : uint32_t { Open, Closed };

    ITimeBaseAccessor() noexcept = default;
    virtual ~ITimeBaseAccessor() noexcept = default;
    ITimeBaseAccessor(const ITimeBaseAccessor&) = delete;
    ITimeBaseAccessor& operator=(const ITimeBaseAccessor&) = delete;
    virtual void Open() /* noexcept */ = 0;
    virtual void Close(void) /* noexcept */ = 0;
    virtual State GetState(void) const /* noexcept */ = 0;
    virtual ara::core::StringView GetName(void) const /* noexcept */ = 0;
};

}  // namespace tsync
}  // namespace ara
#endif  // ARA_TSYNC_INTERNAL_ITIMEBASEACCESSOR_H_
