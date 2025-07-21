//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/zip/sink.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_ZIP__SINK_H_
#define UCMS_PLATFORM__UCM_LIB_ZIP__SINK_H_

#include <mutex>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/zip/info.h"

/// @addtogroup bosch_vrte_ucm_lib_zip
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace zip {

/// @class Sink sink.h ucm/lib/zip/sink.h
/// @ingroup bosch_vrte_ucm_lib_zip
/// @brief API class for a "sink" for the Comressor/Decompressor
///
class Sink
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_zip__Sink, CTor);
#endif

protected:
    explicit Sink() noexcept = default;

public:
    Sink(Sink&&)      = default;
    Sink(const Sink&) = default;

    Sink& operator=(Sink&&)      = default;
    Sink& operator=(Sink const&) = default;

    virtual ~Sink() = default;

    /// @brief Flush the Sink to the underlying storage.
    /// @param[in] currsz Bytes written to the underlying storage.
    virtual bool flush(size_t currsz) = 0;

    /// @brief Maximum size of the underlying storage.
    virtual size_t size() const noexcept = 0;

    /// @brief Accessor to the underlying storage
    virtual void* buff() noexcept = 0;

    /// @brief Accessor to the underlying storage (const context)
    virtual const void* buff() const noexcept = 0;
};

/// @}

}  // namespace zip
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_ZIP__SINK_H_
