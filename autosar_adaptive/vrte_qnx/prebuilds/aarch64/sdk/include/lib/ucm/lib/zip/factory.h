//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/zip/factory.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_ZIP__FACTORY_H_
#define UCMS_PLATFORM__UCM_LIB_ZIP__FACTORY_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/zip/info.h"
#include "ucm/lib/zip/types.h"
#include "ucm/lib/zip/worker.h"

/// @addtogroup bosch_vrte_ucm_lib_zip
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace zip {

/// @class Factory factory.h ucm/lib/zip/factory.h
/// @ingroup bosch_vrte_ucm_lib_zip
/// @brief API class for a compression/decompression factory.
///
class Factory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_zip__Factory, CTor);
#endif

public:
    explicit Factory() noexcept                                      = default;

    Factory(Factory&&)                                               = default;
    Factory(const Factory&)                                          = default;

    Factory& operator=(Factory&&)                                    = default;
    Factory& operator=(Factory const&)                               = default;

    virtual ~Factory()                                               = default;

    /// @brief Determine if the requested format is supported by the factory.
    /// @returns true if supported, false otherwise
    virtual bool is_supported(const char* algorithm,
                              bool compressor) noexcept              = 0;

    virtual std::unique_ptr<Worker> create(const char* algorithm,
                                           bool compressor) noexcept = 0;
};

/// @}

}  // namespace zip
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_ZIP__FACTORY_H_
