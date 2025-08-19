//==================================================================================
//  R E V I S I O N  I N F O R M A T I O N
//----------------------------------------------------------------------------------
/// @file          : Mock_com_someip_connection_storage_unit.hpp
/// @brief         : Mock class for /someip/source/gateway/ConnectionStorageUnit.hpp
/// @note          : Always keep in sync with the original header file!
//==================================================================================
#ifndef MOCK_COM_SOMEIP_CONNECTION_STORAGE_UNIT_HPP_INCLUDED
#define MOCK_COM_SOMEIP_CONNECTION_STORAGE_UNIT_HPP_INCLUDED

#include "ConnectionStorageUnit.hpp"

#include "gtest/gtest.h"
#include <gmock/gmock.h>

namespace com
{
namespace someip
{
namespace testing
{
class CMockConnectionStorageUnit : public ConnectionStorageUnit
{
public:
    CMockConnectionStorageUnit(uint32_t size, com::someip::SOMEIPRuntime& sipRuntime)
        : ConnectionStorageUnit(size, sipRuntime){};

    MOCK_METHOD6(createNewTXConnection,
                 uint32_t(std::string serviceID,
                          std::string instanceID,
                          std::string eventID,
                          uint16_t someIPServiceID,
                          uint16_t someIPInstanceID,
                          uint16_t someIPEventID));
    MOCK_METHOD6(createNewRXConnection,
                 uint32_t(std::string serviceID,
                          std::string instanceID,
                          std::string eventID,
                          uint16_t someIPServiceID,
                          uint16_t someIPInstanceID,
                          uint16_t someIPEventID));
    MOCK_METHOD1(destroyTXConnection, bool(uint32_t index));
    MOCK_METHOD7(renewTXConnection,
                 bool(std::string serviceID,
                      std::string instanceID,
                      std::string eventID,
                      uint16_t someIPServiceID,
                      uint16_t someIPInstanceID,
                      uint16_t someIPEventID,
                      uint32_t index));
    MOCK_METHOD1(triggerTXDiscovery, void(uint32_t index));
};

} // namespace testing
} // namespace someip
} // namespace com

#endif // MOCK_COM_SOMEIP_CONNECTION_STORAGE_UNIT_HPP_INCLUDED