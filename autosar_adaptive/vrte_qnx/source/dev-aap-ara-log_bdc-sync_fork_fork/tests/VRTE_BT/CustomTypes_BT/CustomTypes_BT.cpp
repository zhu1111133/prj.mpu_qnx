//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ara/core/initialization.h>
#include <ara/log/log_stream.h>
#include <ara/log/logger.h>
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

using namespace ara::log;
int main() {
    ara::core::Initialize();

    bosch::vrte::log::heap::Tracer::Enable();

    Logger& main_ctx = CreateLogger("CTBT", "Testing Custom Types", LogLevel::kInfo);
    std::uint8_t data_uint8{127};
    std::uint16_t data_uint16{14};
    std::uint32_t data_uint32{10};
    std::uint64_t data_uint64{9223372036854775807};

    // Representation of hexadecimal value data types
    main_ctx.LogInfo() << "Representation of 8 bit hexadecimal value (" << data_uint8 << "):" << LogHex8{data_uint8};
    main_ctx.LogInfo() << "Representation of 16 bit hexadecimal value (" << data_uint16 << "):" << LogHex16{data_uint16};
    main_ctx.LogInfo() << "Representation of 32 bit hexadecimal value (" << data_uint32 << "):" << LogHex32{data_uint32};
    main_ctx.LogInfo() << "Representation of 64 bit hexadecimal value (" << data_uint64 << "):" << LogHex64{data_uint64};

    // Representation of binary value data types
    main_ctx.LogInfo() << "Representation of 8 bit binary value (" << data_uint8 << "):" << LogBin8{data_uint8};
    main_ctx.LogInfo() << "Representation of 16 bit binary value (" << data_uint16 << "):" << LogBin16{data_uint16};
    main_ctx.LogInfo() << "Representation of 32 bit binary value (" << data_uint32 << "):" << LogBin32{data_uint32};
    main_ctx.LogInfo() << "Representation of 64 bit binary value (" << data_uint64 << "):" << LogBin64{data_uint64};

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
    return 0;
}
