// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_E2E_TSYNCPROVIDERTESTRUNNER_HPP_INCLUDED
#define ARA_TSYNC_E2E_TSYNCPROVIDERTESTRUNNER_HPP_INCLUDED

#include "ArgParser.h"
#include "ara/core/string_view.h"
#include "ara/tsync/synchronized_time_base_provider.h"

namespace ara {
namespace tsync {
namespace e2e {

class TsyncProviderTestRunner final {
   public:
    TsyncProviderTestRunner() = delete;
    TsyncProviderTestRunner(const TsyncProviderTestRunner&) = delete;
    TsyncProviderTestRunner(const TsyncProviderTestRunner&&) = delete;
    TsyncProviderTestRunner& operator=(const TsyncProviderTestRunner&) = delete;
    TsyncProviderTestRunner& operator=(const TsyncProviderTestRunner&&) = delete;

    explicit TsyncProviderTestRunner(const ArgParser& args);
    ~TsyncProviderTestRunner() = default;

    void Run();

   private:
    ArgParser args_;
    ara::tsync::SynchronizedTimeBaseProvider provider_;
};

}  // namespace e2e
}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_E2E_TSYNCPROVIDERTESTRUNNER_HPP_INCLUDED