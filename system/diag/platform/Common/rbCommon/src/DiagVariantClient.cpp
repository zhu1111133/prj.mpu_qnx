#include "DiagVariantClient.h"
#include "DiagLog.h"
#include "PromiseNoException.h"
#include "ara/core/future.h"
/* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
/* PRQA S 3803 EOF #RB_DEVIATION_PJ-W3_qacpp_3803 */
namespace diag {
namespace rbcommon {
namespace proxy {

using com::bosch::wave3::sysinfo::OutputGetSysInfo;
using com::bosch::wave3::sysinfo::OutputGetSoftwarePartNumber;
using com::bosch::wave3::sysinfo::OutputGetProductPartNumber;
using com::bosch::wave3::sysinfo::OutputGetProductSerialNumber;
using com::bosch::wave3::sysinfo::OutputGetSparePartNumber;
using com::bosch::wave3::sysinfo::OutputGetHardwareNumber;
using com::bosch::wave3::sysinfo::OutputSetProductPartNumber;
using com::bosch::wave3::sysinfo::OutputSetProductSerialNumber;
using com::bosch::wave3::sysinfo::OutputGetEcuSerialNumber;
using com::bosch::wave3::sysinfo::OutputSetEcuSerialNumber;
using com::bosch::wave3::sysinfo::OutputSetHardwareNumber;
using com::bosch::wave3::sysinfo::OutputGetVinDataIdentifier;
using com::bosch::wave3::sysinfo::OutputSetVinDataIdentifier;
using com::bosch::wave3::sysinfo::OutputSetSparePartNumber;
using com::bosch::wave3::sysinfo::OutputSetSoftwarePartNumber;
using com::bosch::wave3::persistency::OutputpsisGetByteArray;
using com::bosch::wave3::persistency::OutputpsisSetByteArray;
std::unique_ptr<com::bosch::wave3::sysinfo::proxy::SysInfoInterfaceProxy> DiagVariantClient::m_SysInfo_Proxy = nullptr;
std::unique_ptr<com::bosch::wave3::persistency::proxy::PersistencyInterfaceProxy> DiagVariantClient::m_PersistencyInterface_Proxy = nullptr; 
DiagVariantClient::DiagVariantClient()
    : m_sysInfo_ready{false}
    , m_sysInfo{}
{
}

DiagVariantClient::~DiagVariantClient()
{
    m_sysInfo_ready.store(false);

    if(m_SysInfo_Proxy != nullptr)
    {
        m_SysInfo_Proxy.reset();
    }

    if(m_PersistencyInterface_Proxy != nullptr)
    {
        m_PersistencyInterface_Proxy.reset();
    }
}

bool DiagVariantClient::findAndSubscribeVariant(void) //PRQA S 4212 #RB_DEVIATION_PJ-W3_qacpp_4212
{
    bool ret{false};

    if (m_SysInfo_Proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden("17");
        const auto serviceHandlesResult =
            com::bosch::wave3::sysinfo::proxy::SysInfoInterfaceProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                m_SysInfo_Proxy = std::make_unique<com::bosch::wave3::sysinfo::proxy::SysInfoInterfaceProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
            }
        }
        else
        {
            ret = false;
        }
    }
    else
    {
        ret = true;
    }
    return ret;
}


bool DiagVariantClient::findAndSubscribepersist(void) //PRQA S 4212 #RB_DEVIATION_PJ-W3_qacpp_4212
{
    bool ret{false};

    if (m_PersistencyInterface_Proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden("19");
        const auto serviceHandlesResult =
            com::bosch::wave3::persistency::proxy::PersistencyInterfaceProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                m_PersistencyInterface_Proxy = std::make_unique<com::bosch::wave3::persistency::proxy::PersistencyInterfaceProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
            }
        }
        else
        {
            ret = false;
        }
    }
    else
    {
        ret = true;
    }
    return ret;
}

bool DiagVariantClient::fetchAndUpdateSysInfo(void)
{
    if (m_sysInfo_ready.load())
    {
        DIAG_LOG_D << "[DiagVariantClient] GetSysInfo() is already ready.";
        return true;
    }
    if (findAndSubscribeVariant())
    {
        auto sysInfoFuture = m_SysInfo_Proxy->GetSysInfo();
        OutputGetSysInfo output{};
        if (getFutureResult(output, std::move(sysInfoFuture), 20000)) /*PRQA S 3228 ++*/
        {
            m_sysInfo = output.sysinfo;
            m_sysInfo_ready.store(true);
            DIAG_LOG_D << "[DiagVariantClient] Trigger GetSysInfo is successfully.";
            return true;
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] GetSysInfo timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Read proxy ptr is nullptr";
    }
    return false;
}

std::string DiagVariantClient::getSystemSupplierECUSoftwareVersionNumber()
{
    std::string responseData;
    if (fetchAndUpdateSysInfo())
    {
        ara::core::String generalSoftwareVersion = m_sysInfo.internalBuildId;
        responseData.assign(generalSoftwareVersion.begin(), generalSoftwareVersion.end());
        DIAG_LOG_D << "[DiagVariantClient] SystemSupplierECUSoftwareVersionNumber: " << generalSoftwareVersion;
    }
    return responseData;
}

std::string DiagVariantClient::getSOCSoftwareVersionNumber()
{
    std::string responseData;
    if (fetchAndUpdateSysInfo())
    {
        ara::core::String generalSoftwareVersion = m_sysInfo.socVariant;
        responseData.assign(generalSoftwareVersion.begin(), generalSoftwareVersion.end());
        DIAG_LOG_D << "[DiagVariantClient] getSOCSoftwareVersionNumber: " << generalSoftwareVersion;
    }
    return responseData;
}

std::string DiagVariantClient::getBswSocVersion()
{
    std::string responseData;
    if (fetchAndUpdateSysInfo())
    {
        ara::core::String generalSoftwareVersion = m_sysInfo.socVersion;
        responseData.assign(generalSoftwareVersion.begin(), generalSoftwareVersion.end());
        DIAG_LOG_D << "[DiagVariantClient] master soc general sw version: " << generalSoftwareVersion;
    }
    return responseData;
}

std::vector<uint8_t> DiagVariantClient::getHwVersion()
{
    std::vector<uint8_t> responseData;
    if (fetchAndUpdateSysInfo())
    {
        DIAG_LOG_D << "[DiagVariantClient] Read() soc hw version of GetSysInfo is " << m_sysInfo.socBoardId;
        responseData.push_back(static_cast<uint8_t>(m_sysInfo.socBoardId & 0xffU));
    }
    return responseData;
}

std::string DiagVariantClient::getFBLVersion()
{
    std::string responseData;
    if (fetchAndUpdateSysInfo())
    {
        ara::core::String temp = m_sysInfo.bootloaderVersion;
        responseData.assign(temp.begin(), temp.end());
        DIAG_LOG_D << "[DiagVariantClient] slave mcu bootloader version: " << temp;
    }
    return responseData;
}
std::string DiagVariantClient::getSlaveFBLVersion()
{
    std::string responseData;
    if (fetchAndUpdateSysInfo())
    {
        ara::core::String temp = m_sysInfo.bootloaderVersion_slave;
        responseData.assign(temp.begin(), temp.end());
        DIAG_LOG_D << "[DiagVariantClient] master mcu bootloader version: " << temp;
    }
    return responseData;
}
std::string DiagVariantClient::getManufacturerEcuSWVersion()
{
    std::string responseData;
    if (fetchAndUpdateSysInfo())
    {
        ara::core::String temp = m_sysInfo.manufacturerEcuSoftwareVersionNumber;
        responseData.assign(temp.begin(), temp.end());
        DIAG_LOG_D << "[DiagVariantClient] manufacturerEcuSoftwareVersionNumber: " << temp;
    }
    return responseData;
}
std::string DiagVariantClient::getManufacturerLogisticSWPartNumber()
{
    std::string responseData;

    if (findAndSubscribeVariant())
    {
        auto respFuture = m_SysInfo_Proxy->GetSoftwarePartNumber();
        OutputGetSoftwarePartNumber output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            ara::core::String temp = output.softwarePartNumber;
            responseData.assign(temp.begin(), temp.end());
            DIAG_LOG_D << "[DiagVariantClient] GetSoftwarePartNumber(): " << temp;
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] GetSoftwarePartNumber() timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Read proxy ptr is nullptr";
    }
    return responseData;
}
std::string DiagVariantClient::getSystemSupplierIdentifier()
{
    std::string responseData;
    if (fetchAndUpdateSysInfo())
    {
        ara::core::String temp = m_sysInfo.systemSupplierIdentifier;
        responseData.assign(temp.begin(), temp.end());
        DIAG_LOG_D << "[DiagVariantClient] systemSupplierIdentifier: " << temp;
    }
    return responseData;
}
std::string DiagVariantClient::getHDMapVersion()
{
    std::string responseData;
    if (fetchAndUpdateSysInfo())
    {
        ara::core::String temp = m_sysInfo.versionHDMap;
        responseData.assign(temp.begin(), temp.end());
        DIAG_LOG_D << "[DiagVariantClient] versionHDMap: " << temp;
    }
    return responseData;
}
std::string DiagVariantClient::getProductPartNumber()
{
    std::string responseData;
    if (findAndSubscribeVariant())
    {
        auto respFuture = m_SysInfo_Proxy->GetProductPartNumber();
        OutputGetProductPartNumber output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            ara::core::String temp = output.productPartNumber;
            responseData.assign(temp.begin(), temp.end());
            DIAG_LOG_D << "[DiagVariantClient] GetProductPartNumber: " << temp;
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] GetProductPartNumber timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Read proxy ptr is nullptr";
    }
    return responseData;
}
std::string DiagVariantClient::getProductSerialNumber()
{
    std::string responseData;
    if (findAndSubscribeVariant())
    {
        auto respFuture = m_SysInfo_Proxy->GetProductSerialNumber();
        OutputGetProductSerialNumber output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            ara::core::String temp = output.productSerialNumber;
            responseData.assign(temp.begin(), temp.end());
            DIAG_LOG_D << "[DiagVariantClient] GetProductSerialNumber: " << temp;
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] GetProductSerialNumber timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Read proxy ptr is nullptr";
    }
    return responseData;
}
std::string DiagVariantClient::getSparePartNumber()
{
    std::string responseData;
    if (findAndSubscribeVariant())
    {
        auto respFuture = m_SysInfo_Proxy->GetSparePartNumber();
        OutputGetSparePartNumber output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            ara::core::String temp = output.sparePartNumber;
            responseData.assign(temp.begin(), temp.end());
            DIAG_LOG_D << "[DiagVariantClient] GetSparePartNumber: " << temp;
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] GetSparePartNumber timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Read proxy ptr is nullptr";
    }
    return responseData;
}
std::string DiagVariantClient::getHardwareNumber()
{
    std::string responseData;
    if (findAndSubscribeVariant())
    {
        auto respFuture = m_SysInfo_Proxy->GetHardwareNumber();
        OutputGetHardwareNumber output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            ara::core::String temp = output.hardwareNumber;
            responseData.assign(temp.begin(), temp.end());
            DIAG_LOG_D << "[DiagVariantClient] GetHardwareNumber: " << temp;
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] GetHardwareNumber timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Read proxy ptr is nullptr";
    }
    return responseData;
}

SysInfoResult DiagVariantClient::setProductPartNumber(const std::string& in)
{
    SysInfoResult result = SysInfoResult::kUnKnown ;
    if (findAndSubscribeVariant())
    {
        ara::core::String input;
        input.assign(in.begin(),in.end());
        auto respFuture = m_SysInfo_Proxy->SetProductPartNumber(std::move(input));
        OutputSetProductPartNumber output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            result = output.result;
            DIAG_LOG_D << "[DiagVariantClient] setProductPartNumber SysInfoResult: " << static_cast<uint8_t>(result);
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] setProductPartNumber timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Write proxy ptr is nullptr";
    }
    return result;
}

SysInfoResult DiagVariantClient::setProductSerialNumber(const std::string& in)
{
    SysInfoResult result = SysInfoResult::kUnKnown ;
    if (findAndSubscribeVariant())
    {
        ara::core::String input;
        input.assign(in.begin(),in.end());
        auto respFuture = m_SysInfo_Proxy->SetProductSerialNumber(std::move(input));
        OutputSetProductSerialNumber output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            result = output.result;
            DIAG_LOG_D << "[DiagVariantClient] SetProductSerialNumber SysInfoResult: " << static_cast<uint8_t>(result);
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] SetProductSerialNumber timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Write proxy ptr is nullptr";
    }
    return result;
}

std::string DiagVariantClient::getEcuSerialNumber()
{
    std::string responseData;
    if (findAndSubscribeVariant())
    {
        auto respFuture = m_SysInfo_Proxy->GetEcuSerialNumber();
        OutputGetEcuSerialNumber output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            ara::core::String temp = output.ecuSerialNumber;
            responseData.assign(temp.begin(), temp.end());
            DIAG_LOG_D << "[DiagVariantClient] GetEcuSerialNumber: " << temp;
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] GetEcuSerialNumber timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Read proxy ptr is nullptr";
    }
    return responseData;
}

SysInfoResult DiagVariantClient::setEcuSerialNumber(const std::string& in)
{
    SysInfoResult result = SysInfoResult::kUnKnown ;
    if (findAndSubscribeVariant())
    {
        ara::core::String input;
        input.assign(in.begin(),in.end());
        auto respFuture = m_SysInfo_Proxy->SetEcuSerialNumber(std::move(input));
        OutputSetEcuSerialNumber output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            result = output.result;
            DIAG_LOG_D << "[DiagVariantClient] SetEcuSerialNumber SysInfoResult: " << static_cast<uint8_t>(result);
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] SetEcuSerialNumber timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Write proxy ptr is nullptr";
    }
    return result;
}
SysInfoResult DiagVariantClient::setHardwareNumber(const std::string& in)
{
    SysInfoResult result = SysInfoResult::kUnKnown ;
    if (findAndSubscribeVariant())
    {
        ara::core::String input;
        input.assign(in.begin(),in.end());
        auto respFuture = m_SysInfo_Proxy->SetHardwareNumber(std::move(input));
        OutputSetHardwareNumber output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            result = output.result;
            DIAG_LOG_D << "[DiagVariantClient] SetHardwareNumber SysInfoResult: " << static_cast<uint8_t>(result);
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] SetHardwareNumber timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Write proxy ptr is nullptr";
    }
    return result;
}

std::string DiagVariantClient::getVinDataIdentifier()
{
    std::string responseData;
    if (findAndSubscribeVariant())
    {
        auto respFuture = m_SysInfo_Proxy->GetVinDataIdentifier();
        OutputGetVinDataIdentifier output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            ara::core::String temp = output.vinDataIdentifier;
            responseData.assign(temp.begin(), temp.end());
            DIAG_LOG_D << "[DiagVariantClient] GetVinDataIdentifier: " << temp;
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] GetVinDataIdentifier timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Read proxy ptr is nullptr";
    }
    return responseData;
}

SysInfoResult DiagVariantClient::setVinDataIdentifier(const std::string & in)
{
    SysInfoResult result = SysInfoResult::kUnKnown ;
    if (findAndSubscribeVariant())
    {
        ara::core::String input;
        input.assign(in.begin(),in.end());
        auto respFuture = m_SysInfo_Proxy->SetVinDataIdentifier(std::move(input));
        OutputSetVinDataIdentifier output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            result = output.result;
            DIAG_LOG_D << "[DiagVariantClient] SetVinDataIdentifier SysInfoResult: " << static_cast<uint8_t>(result);
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] SetVinDataIdentifier timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Write proxy ptr is nullptr";
    }
    return result; 
}

SysInfoResult DiagVariantClient::setSparePartNumber(const std::string & in)
{
    SysInfoResult result = SysInfoResult::kUnKnown ;
    if (findAndSubscribeVariant())
    {
        ara::core::String input;
        input.assign(in.begin(),in.end());
        DIAG_LOG_D << "Write() vehicle spare part num size is: " << input.size() << " content is " << input;
        auto respFuture = m_SysInfo_Proxy->SetSparePartNumber(std::move(input));
        OutputSetSparePartNumber output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            result = output.result;
            DIAG_LOG_D << "[DiagVariantClient] setSparePartNumber SysInfoResult: " << static_cast<uint8_t>(result);
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] setSparePartNumber timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Write proxy ptr is nullptr";
    }
    return result; 
}

SysInfoResult DiagVariantClient::setSoftwarePartNumber(const std::string & in)
{
    SysInfoResult result = SysInfoResult::kUnKnown ;
    if (findAndSubscribeVariant())
    {
        ara::core::String input;
        input.assign(in.begin(),in.end());
        DIAG_LOG_D << "Write() vehicle spare part num size is: " << input.size() << " content is " << input;
        auto respFuture = m_SysInfo_Proxy->SetSoftwarePartNumber(std::move(input));
        OutputSetSoftwarePartNumber output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            result = output.result;
            DIAG_LOG_D << "[DiagVariantClient] setSoftwarePartNumber SysInfoResult: " << static_cast<uint8_t>(result);
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] setSoftwarePartNumber timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] Write proxy ptr is nullptr";
    }
    return result;
}

bool DiagVariantClient::psisGetByteArray(const std::string & in, std::vector<uint8_t>& out)
{
    bool result = false ;
    if (findAndSubscribepersist())
    {
        ara::core::String input;
        input.assign(in.begin(),in.end());
        DIAG_LOG_D << "read EDR key: content is " << input;
        auto respFuture = m_PersistencyInterface_Proxy->psisGetByteArray(std::move(input));
        OutputpsisGetByteArray output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            const auto ret = output.ret;
            DIAG_LOG_D << "[DiagVariantClient] getEdrInfo Result: " << static_cast<uint8_t>(ret.res);
            if(ret.res == opresult::kSuccess)
            {
                if(!ret.data.empty())
                {
                    out.assign(ret.data.begin(),ret.data.end());
                    result = true;
                }
                else
                {
                    DIAG_LOG_E << "[DiagVariantClient] getEdrInfo size is 0";
                }
            }
            else
            {
                DIAG_LOG_E << "[DiagVariantClient] getEdrInfo failed";
            }
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] getEdrInfo timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] getEdrInfo proxy ptr is nullptr";
    }
    return result;
}

bool DiagVariantClient::psisSetByteArray(const std::string & in, const std::vector<uint8_t>& data)
{
    bool result = false ;
    if (findAndSubscribepersist())
    {
        ara::core::String input;
        input.assign(in.begin(),in.end());

        DIAG_LOG_D << "set EDR key: content is " << input;
        auto respFuture = m_PersistencyInterface_Proxy->psisSetByteArray(std::move(input), data);
        OutputpsisSetByteArray output{};
        if (getFutureResult(output, std::move(respFuture), 20000)) /*PRQA S 3228 ++*/
        {
            const auto ret = output.res;
            DIAG_LOG_D << "[DiagVariantClient] getEdrInfo Result: " << static_cast<uint8_t>(ret);
            if(ret == opresult::kSuccess)
            {
                result = true;
            }
            else
            {
                DIAG_LOG_E << "[DiagVariantClient] getEdrInfo failed";
            }
        }
        else
        {
            DIAG_LOG_E << "[DiagVariantClient] getEdrInfo timeout";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagVariantClient] getEdrInfo proxy ptr is nullptr";
    }
    return result;
}
} //namespace proxy
} //namespace rbcommon
} //namespace diag
