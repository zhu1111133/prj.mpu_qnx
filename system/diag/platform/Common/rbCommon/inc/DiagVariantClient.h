#ifndef DIAGVARIANTCLIENT_H_
#define DIAGVARIANTCLIENT_H_

#include "DiagBaseClient.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_proxy.h"
#include "com/bosch/wave3/persistency/persistencyinterface_proxy.h"
#include <atomic>

namespace diag
{
namespace rbcommon
{
namespace proxy
{
class DiagVariantClient
{
private:
    static std::unique_ptr<com::bosch::wave3::sysinfo::proxy::SysInfoInterfaceProxy> m_SysInfo_Proxy;   
    static std::unique_ptr<com::bosch::wave3::persistency::proxy::PersistencyInterfaceProxy> m_PersistencyInterface_Proxy; 
    DiagVariantClient();
    ~DiagVariantClient();
    DiagVariantClient(const DiagVariantClient &copy) = delete;
    DiagVariantClient &operator=(const DiagVariantClient &assign) = delete;
    bool findAndSubscribeVariant(void);
    bool findAndSubscribepersist(void);
    bool fetchAndUpdateSysInfo(void);
public:
    static DiagVariantClient& getInstance()
    {
        static DiagVariantClient instance;
        return instance;
    }
    //ADCC system ecu software version F195
    std::string getSystemSupplierECUSoftwareVersionNumber();
    //SOC software version FEA3
    std::string getSOCSoftwareVersionNumber();
    //BSW software version FEA6
    std::string getBswSocVersion();
    //SOC Hw version
    std::vector<uint8_t> getHwVersion();
    //Master MCU FBL version
    std::string getFBLVersion();
    //Slave MCU FBL version
    std::string getSlaveFBLVersion();
    //Vehicle Manufacturer ECU Software Version Number
    std::string getManufacturerEcuSWVersion();
    //Vehicle Manufacturer Logistic Software Part Number
    std::string getManufacturerLogisticSWPartNumber();
    //System supplier identifier
    std::string getSystemSupplierIdentifier();
    //HDMap version
    std::string getHDMapVersion();
    //Product Part Number
    std::string getProductPartNumber();
    //Product Serial Number
    std::string getProductSerialNumber();
    //Vehicle manufacturer spare part number
    std::string getSparePartNumber();
    //Vehicle manufacturer ECU hardware number
    std::string getHardwareNumber();
    //get VIN
    std::string getVinDataIdentifier();
    //get ecu serial number
    std::string getEcuSerialNumber();

    bool psisGetByteArray(const std::string & in, std::vector<uint8_t>& out);
    bool psisSetByteArray(const std::string & in, const std::vector<uint8_t>& data);

    SysInfoResult setProductPartNumber(const std::string & in);
    SysInfoResult setProductSerialNumber(const std::string & in);
    SysInfoResult setEcuSerialNumber(const std::string & in);
    SysInfoResult setHardwareNumber(const std::string & in);
    SysInfoResult setVinDataIdentifier(const std::string & in);
    SysInfoResult setSparePartNumber(const std::string & in);
    SysInfoResult setSoftwarePartNumber(const std::string & in);

private:
    std::atomic<bool> m_sysInfo_ready;
    SysInfo m_sysInfo;
};
} //namespace proxy
} //namespace rbcommon
} //namespace diag
#endif
