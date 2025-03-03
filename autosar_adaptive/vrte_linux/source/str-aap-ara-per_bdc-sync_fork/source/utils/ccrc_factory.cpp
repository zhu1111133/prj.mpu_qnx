/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ccrc.h"
#include "ccrc_factory.h"
#include "chrono_measurement.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/result.h>

#include <memory>

namespace utils
{

using ara::per::PerErrc;

CCrcFactory::~CCrcFactory()
{ }

// std::shared_ptr<CICrc> CCrcFactory::create(std::size_t length, CrcAlgo algorithm)
ara::core::Result<std::shared_ptr<CICrc>>
CCrcFactory::create(std::size_t length, CrcAlgo algorithm)
{
    CHRONO_MEASUREMENT;
    using Result_t = ara::core::Result<std::shared_ptr<CICrc>>;
    auto result = Result_t::FromError(PerErrc::kExtGeneric);

    std::shared_ptr<CICrc> crc;

    std::size_t expectedLength = 0U;
    bool notSupported = false;

    switch (algorithm)
    {
        case CrcAlgo::CRC_J1850:
            crc = std::make_shared<CCrcJ1850>();
            result.EmplaceValue(crc);
            expectedLength = 8U;
            break;
        case CrcAlgo::CRC_8H2F:
            crc = std::make_shared<CCrc8H2F>();
            result.EmplaceValue(crc);
            expectedLength = 8U;
            break;
        case CrcAlgo::CRC_CCITT_FALSE:
            crc = std::make_shared<CCrcCCITFalse>();
            result.EmplaceValue(crc);
            expectedLength = 16U;
            break;
        case CrcAlgo::CRC_ETHERNET:
            crc = std::make_shared<CCrcEthernet>();
            result.EmplaceValue(crc);
            expectedLength = 32U;
            break;
        case CrcAlgo::CRC_32P4:
            crc = std::make_shared<CCrc32P4>();
            result.EmplaceValue(crc);
            expectedLength = 32U;
            break;
        case CrcAlgo::CRC_0x42F0E1EBA9EA3693:
            crc = std::make_shared<CCrc0x42F0E1EBA9EA3693>();
            result.EmplaceValue(crc);
            expectedLength = 64U;
            break;

        // case CrcAlgo::CRC_16ARC:
        // case CrcAlgo::CRC_H04C11DB7
        default:
            notSupported = true;
            break;
    }

    if (notSupported)
    {
        // Error algorithm not supported from Autosar
        // - given configuration is wrong
        result.EmplaceError(PerErrc::kExtGeneric);
    }
    else if (expectedLength != length)
    {
        // Error lenght and algorithm does not match
        // - given configuration is wrong
        result.EmplaceError(PerErrc::kExtParameter);
    }
    return result;
}

}  // namespace utils
