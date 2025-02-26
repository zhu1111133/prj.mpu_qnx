//==================================================================================
//  R E V I S I O N  I N F O R M A T I O N
//----------------------------------------------------------------------------------
/// @file          : Mock_com_someip_iconfig_reader.hpp
/// @brief         : Mock class for /someip/source/configReader/IConfigReader.hpp
/// @note          : Always keep in sync with the original header file!
//==================================================================================
#ifndef MOCK_COM_SOMEIP_ICONFIG_READER_HPP_INCLUDED
#define MOCK_COM_SOMEIP_ICONFIG_READER_HPP_INCLUDED

#include "IConfigReader.hpp"

#include "gtest/gtest.h"
#include <gmock/gmock.h>

namespace com
{
namespace someip
{
namespace testing
{
class CMockIConfigReader : public IConfigReader
{
public:
    // mock implemantation helper class for both optional char* parameters
    MOCK_METHOD2(prepareServiceInstances_mock,
                 ara::core::Result<void, ConfigReaderErrorCodes>(const char* rootFolderPath, const char* i));

    virtual ara::core::Result<void, ConfigReaderErrorCodes> prepareServiceInstances(const char* rootFolderPath = nullptr,
                                                                                    const char* i = nullptr)
    {
        return prepareServiceInstances_mock(rootFolderPath, i);
    };
    MOCK_METHOD0(getServiceInstances,
                 ara::core::Result<std::shared_ptr<std::vector<ServiceDefinition>>, ConfigReaderErrorCodes>());
};

} // namespace testing
} // namespace someip
} // namespace com

#endif // MOCK_COM_SOMEIP_ICONFIG_READER_HPP_INCLUDED