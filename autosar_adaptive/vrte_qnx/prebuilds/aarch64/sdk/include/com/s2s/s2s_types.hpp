#ifndef S2S_TYPES_HPP
#define S2S_TYPES_HPP

#include "COMClientFlatBuffer/comclient_flatcfg_generated.h"
#include "ara/com/types.h"
#include "e2e/E2EFactory.hpp"
#include "e2e/E2EProfiles.hpp"

#include <map>
#include <string>
#include <vector>

namespace com
{
namespace s2s
{
/**
 * @brief The ISignalConfig struct
 */
struct ISignalConfig
{
    std::string iSignalName{};                             /**< Signal identifier */
    uint32_t startPosition{};                              /**< Start position of the signal in the PDU */
    uint32_t length{};                                     /**< Length of the signal */
    COMCLIENTFlatBuffer::ByteOrderEnum packingByteOrder{}; /**< Byte order of the signal */
    COMCLIENTFlatBuffer::ISignalTypeEnum iSignalType{};    /**< Type of the signal */
};

/**
 * @brief The S2SEventConfig struct
 */
struct S2SEventConfig
{
    uint32_t pduLength{};                        /**< Length of the PDU */
    uint8_t unusedBitPattern{};                  /**< Value to fill the unused area of a PDU */
    std::vector<ISignalConfig> iSignalConfigs{}; /**< List of signals that this PDU is mapped to */
    bool isConfigurationValid{};                 /**< Flag used to check if the configuration is valid */
};

/**
 * @brief The PduPosition struct
 */
struct PduPosition
{
    uint32_t PduByte{}; /**< Member to represent the byte index of a pdu */
    uint8_t PduBit{};   /**< Member to represent the bit index */
};

/**
 * @brief The S2SE2EProtectorConfig struct
 */
struct S2SE2EProtectorConfig
{
    uint32_t startPosition{};                                 /**< Start position of the signal group in the PDU */
    uint32_t length{};                                        /**< Length of the signal group */
    ara::com::UniquePtr<com::e2e::IE2EProtector> protector{}; /**< E2EProtector used by the signal group */
};

/**
 * @brief The S2SE2ECheckerConfig struct
 */
struct S2SE2ECheckerConfig
{
    uint32_t startPosition{};                             /**< Start position of the signal group in the PDU */
    uint32_t length{};                                    /**< Length of the signal group */
    ara::com::UniquePtr<com::e2e::IE2EChecker> checker{}; /**< E2EChecker used by the signal group */
};

} // namespace s2s
} // namespace com

#endif
