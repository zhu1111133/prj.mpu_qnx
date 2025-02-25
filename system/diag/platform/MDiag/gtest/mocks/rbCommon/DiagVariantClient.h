#ifndef __DIAGVARIANTCLIENT_H__
#define __DIAGVARIANTCLIENT_H__

#include "gmock/gmock.h"

enum SysInfoResult{
    kUnKnown,
    SUCCESS,
};

namespace diag {
namespace rbcommon {
namespace proxy {

class DiagVariantClient
{
public:

    static DiagVariantClient& getInstance()
    {
        static DiagVariantClient instance;
        return instance;
    }
    MOCK_METHOD(std::string, getSystemSupplierECUSoftwareVersionNumber, ());
    MOCK_METHOD(std::string, getSOCSoftwareVersionNumber, ());
    MOCK_METHOD(std::string, getBswSocVersion, ());
    MOCK_METHOD(std::vector<uint8_t>, getHwVersion, ());
    MOCK_METHOD(std::string, getFBLVersion, ());
    MOCK_METHOD(std::string, getSlaveFBLVersion, ());
    MOCK_METHOD(std::string, getManufacturerEcuSWVersion, ());
    MOCK_METHOD(std::string, getManufacturerLogisticSWPartNumber, ());
    MOCK_METHOD(std::string, getSystemSupplierIdentifier, ());
    MOCK_METHOD(std::string, getHDMapVersion, ());
    MOCK_METHOD(std::string, getProductPartNumber, ());
    MOCK_METHOD(std::string, getProductSerialNumber, ());
    MOCK_METHOD(std::string, getSparePartNumber, ());
    MOCK_METHOD(std::string, getHardwareNumber, ());
    MOCK_METHOD(std::string, getVinDataIdentifier, ());
    MOCK_METHOD(std::string, getEcuSerialNumber, ());
    MOCK_METHOD(SysInfoResult, setProductPartNumber, (const std::string &));
    MOCK_METHOD(SysInfoResult, setProductSerialNumber, (const std::string &));
    MOCK_METHOD(SysInfoResult, setEcuSerialNumber, (const std::string &));
    MOCK_METHOD(SysInfoResult, setHardwareNumber, (const std::string &));
    MOCK_METHOD(SysInfoResult, setVinDataIdentifier, (const std::string &));
    MOCK_METHOD(SysInfoResult, setSparePartNumber, (const std::string &));
    MOCK_METHOD(SysInfoResult, setSoftwarePartNumber, (const std::string &));

};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif // __DIAGVARIANTCLIENT_H__