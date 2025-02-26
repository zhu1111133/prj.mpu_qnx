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

void test_conversion() {
    Logger& logger = CreateLogger("CBTN", "Conversion of Decimal Values", LogLevel::kInfo);

    std::uint8_t unsigned8_data{34};
    std::uint16_t unsigned16_data{44563};
    std::uint32_t unsigned32_data{147483647};
    std::uint64_t unsigned64_data{23372036854775807};

    std::int8_t signed8_data{-25};
    std::int16_t signed16_data{-24563};
    std::int32_t signed32_data{-147483647};
    std::int64_t signed64_data{-23372036854775807};

    // Binary Conversion
    logger.LogWarn() << "BinFormat(" << unsigned8_data << "):" << BinFormat(unsigned8_data);
    logger.LogWarn() << "BinFormat(" << unsigned16_data << "):" << BinFormat(unsigned16_data);
    logger.LogWarn() << "BinFormat(" << unsigned32_data << "):" << BinFormat(unsigned32_data);
    logger.LogWarn() << "BinFormat(" << unsigned64_data << "):" << BinFormat(unsigned64_data);

    logger.LogWarn() << "BinFormat(" << signed8_data << "):" << BinFormat(signed8_data);
    logger.LogWarn() << "BinFormat(" << signed16_data << "):" << BinFormat(signed16_data);
    logger.LogWarn() << "BinFormat(" << signed32_data << "):" << BinFormat(signed32_data);
    logger.LogWarn() << "BinFormat(" << signed64_data << "):" << BinFormat(signed64_data);

    // Hexadecimal Conversion
    logger.LogWarn() << "HexFormat(" << unsigned8_data << "):" << HexFormat(unsigned8_data);
    logger.LogWarn() << "HexFormat(" << unsigned16_data << "):" << HexFormat(unsigned16_data);
    logger.LogWarn() << "HexFormat(" << unsigned32_data << "):" << HexFormat(unsigned32_data);
    logger.LogWarn() << "HexFormat(" << unsigned64_data << "):" << HexFormat(unsigned64_data);

    logger.LogWarn() << "HexFormat(" << signed8_data << "):" << HexFormat(signed8_data);
    logger.LogWarn() << "HexFormat(" << signed16_data << "):" << HexFormat(signed16_data);
    logger.LogWarn() << "HexFormat(" << signed32_data << "):" << HexFormat(signed32_data);
    logger.LogWarn() << "HexFormat(" << signed64_data << "):" << HexFormat(signed64_data);
}

void test_conversion_edge_case() {
    Logger& logger = CreateLogger("CBTE", "Conversion of MAXIMUM/MINIMUM Values", LogLevel::kInfo);

    std::uint8_t unsigned8_data{UINT8_MAX};     // 255
    std::uint16_t unsigned16_data{UINT16_MAX};  // 65535
    std::uint32_t unsigned32_data{UINT32_MAX};  // 4294967295
    std::uint64_t unsigned64_data{UINT64_MAX};  // 18446744073709551615

    std::int8_t signed8_max_data{INT8_MAX};     // 127
    std::int16_t signed16_max_data{INT16_MAX};  // 32767
    std::int32_t signed32_max_data{INT32_MAX};  // 2147483647
    std::int64_t signed64_max_data{INT64_MAX};  // 9223372036854775807

    std::int8_t signed8_min_data{INT8_MIN};     //-128
    std::int16_t signed16_min_data{INT16_MIN};  //-32768
    std::int32_t signed32_min_data{INT32_MIN};  //-2147483648
    std::int64_t signed64_min_data{INT64_MIN};  //-9223372036854775808

    // Binary Conversion
    logger.LogWarn() << "BinFormat(" << unsigned8_data << "):" << BinFormat(unsigned8_data);
    logger.LogWarn() << "BinFormat(" << unsigned16_data << "):" << BinFormat(unsigned16_data);
    logger.LogWarn() << "BinFormat(" << unsigned32_data << "):" << BinFormat(unsigned32_data);
    logger.LogWarn() << "BinFormat(" << unsigned64_data << "):" << BinFormat(unsigned64_data);

    logger.LogWarn() << "BinFormat(" << signed8_max_data << "):" << BinFormat(signed8_max_data);
    logger.LogWarn() << "BinFormat(" << signed16_max_data << "):" << BinFormat(signed16_max_data);
    logger.LogWarn() << "BinFormat(" << signed32_max_data << "):" << BinFormat(signed32_max_data);
    logger.LogWarn() << "BinFormat(" << signed64_max_data << "):" << BinFormat(signed64_max_data);

    logger.LogWarn() << "BinFormat(" << signed8_min_data << "):" << BinFormat(signed8_min_data);
    logger.LogWarn() << "BinFormat(" << signed16_min_data << "):" << BinFormat(signed16_min_data);
    logger.LogWarn() << "BinFormat(" << signed32_min_data << "):" << BinFormat(signed32_min_data);
    logger.LogWarn() << "BinFormat(" << signed64_min_data << "):" << BinFormat(signed64_min_data);

    // Hexadecimal Conversion
    logger.LogWarn() << "HexFormat(" << unsigned8_data << "):" << HexFormat(unsigned8_data);
    logger.LogWarn() << "HexFormat(" << unsigned16_data << "):" << HexFormat(unsigned16_data);
    logger.LogWarn() << "HexFormat(" << unsigned32_data << "):" << HexFormat(unsigned32_data);
    logger.LogWarn() << "HexFormat(" << unsigned64_data << "):" << HexFormat(unsigned64_data);

    logger.LogWarn() << "HexFormat(" << signed8_max_data << "):" << HexFormat(signed8_max_data);
    logger.LogWarn() << "HexFormat(" << signed16_max_data << "):" << HexFormat(signed16_max_data);
    logger.LogWarn() << "HexFormat(" << signed32_max_data << "):" << HexFormat(signed32_max_data);
    logger.LogWarn() << "HexFormat(" << signed64_max_data << "):" << HexFormat(signed64_max_data);

    logger.LogWarn() << "HexFormat(" << signed8_min_data << "):" << HexFormat(signed8_min_data);
    logger.LogWarn() << "HexFormat(" << signed16_min_data << "):" << HexFormat(signed16_min_data);
    logger.LogWarn() << "HexFormat(" << signed32_min_data << "):" << HexFormat(signed32_min_data);
    logger.LogWarn() << "HexFormat(" << signed64_min_data << "):" << HexFormat(signed64_min_data);
}

int main() {
    ara::core::Initialize();
    
    bosch::vrte::log::heap::Tracer::Enable();

    // conversion of decimals to binary and hexadecimal
    test_conversion();

    // conversion of maximum/minimum values
    test_conversion_edge_case();

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
    return 0;
}
