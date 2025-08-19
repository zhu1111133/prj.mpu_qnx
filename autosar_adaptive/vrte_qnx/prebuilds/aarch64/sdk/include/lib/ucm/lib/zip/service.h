//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/zip/service.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_ZIP__SERVICE_H_
#define UCMS_PLATFORM__UCM_LIB_ZIP__SERVICE_H_

#include <array>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/zip/types.h"
#include "ucm/lib/zip/factory.h"
#include "ucm/lib/app/service.h"

/// @addtogroup bosch_vrte_ucm_lib_zip
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace zip {

/// @class Service service.h ucm/lib/zip/service.h
/// @ingroup bosch_vrte_ucm_lib_zip
/// @brief UCMS wide service for compression/decompression
///
/// UCMS supports a single instance of this class, made available throughout
/// the whole implementation. During their setup phase the modules can register
/// factories, that are able to instantiate a compressor/decompressor for a
/// given compression format. Later during its operation UCMS can select to
/// use such compressor/decompressor if required.
/// From SAFETY perspective no implementation should use dynamic memory.
///
class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_zip__Service, CTor);
    FRIEND_TEST(Test__ucm_lib_zip__Service, SetupNolock);
    FRIEND_TEST(Test__ucm_lib_zip__Service, StartoffNolock);
    FRIEND_TEST(Test__ucm_lib_zip__Service, ShutdownNolock);
#endif

    using Base           = app::Service;
    using unique_factory = std::unique_ptr<Factory>;

public:
    explicit Service() noexcept;

    Service(Service&&)                 = delete;
    Service(const Service&)            = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service()                         = default;

    bool add_factory(std::unique_ptr<Factory>&& factory) noexcept;

    Factory* get_factory(const char* algorithm, bool compressor) noexcept;

protected:
    bool setup_nolock() noexcept override;
    bool startoff_nolock() noexcept override;
    bool shutdown_nolock() noexcept override;

private:
    mutable std::mutex mutex_{};
    std::array<unique_factory, UCMS_MODULES_NUMBER> factories_{};
};

/// @}

}  // namespace zip
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_ZIP__SERVICE_H_
