//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef S2S_TRANSLATION_HPP
#define S2S_TRANSLATION_HPP

#include "mocks/com/s2s/Mock_s2s_translation.hpp"

namespace com
{
namespace s2s
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
static Mock_S2S_Translation* MockS2STranslation;

} // namespace mock

inline bool getByteSignalSize(const ISignalConfig& signalConfig)
{
    return mock::MockS2STranslation->getByteSignalSize(signalConfig);
}

inline bool getISignalDataFromPdu(const uint8_t* chunkPayload,
                                  std::vector<uint8_t>& iSignalData,
                                  const ISignalConfig& signalConfig)
{
    return mock::MockS2STranslation->getISignalDataFromPdu(chunkPayload, iSignalData, signalConfig);
}

inline bool putISignalDataToPdu(uint8_t* chunkPayload,
                                std::vector<uint8_t>& iSignalData,
                                const ISignalConfig& signalConfig)
{
    return mock::MockS2STranslation->putISignalDataToPdu(chunkPayload, iSignalData, signalConfig);
}
} // namespace s2s
} // namespace com
#endif
