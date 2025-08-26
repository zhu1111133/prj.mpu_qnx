//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_S2S_TESTING_MOCK_S2S_E2E_FACTORY_HPP
#define COM_S2S_TESTING_MOCK_S2S_E2E_FACTORY_HPP

#include "s2s/s2s_types.hpp"

#include "gmock/gmock.h"

namespace com
{
namespace s2s
{
namespace mock
{
class Mock_S2S_Translation
{
public:
    MOCK_METHOD(size_t, getByteSignalSize, (const ISignalConfig& signalConfig));
    MOCK_METHOD(bool,
                getISignalDataFromPdu,
                (const uint8_t* chunkPayload, std::vector<uint8_t>& iSignalData, const ISignalConfig& signalConfig));
    MOCK_METHOD(bool,
                putISignalDataToPdu,
                (uint8_t * chunkPayload, std::vector<uint8_t>& iSignalData, const ISignalConfig& signalConfig));
};

} // namespace mock
} // namespace s2s
} // namespace com

#endif
