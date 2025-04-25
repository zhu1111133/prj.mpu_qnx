/**
* @swcomponent
* @{
* @file  HeadUnit.h
* @brief This source file defines Implementation of the Class HeadUnit
* @copyright (C) 2019 Robert Bosch GmbH.
*                The reproduction, distribution and utilization of this file as
*                well as the communication of its contents to others without express
*                authorization is prohibited. Offenders will be held liable for the
*                payment of damages. All rights reserved in the event of the grant
*                of a patent, utility model or design.
* @}
**/
#include "HeadUnit.h"

#include <sstream>
#include <iomanip>
#include <regex>
#include <vector>
#include <fstream>
#include <exception>

namespace rb
{
namespace bosch
{
namespace variant
{
namespace hu
{
static const char *gBuildInfoPath = "/opt/buildinfo.txt";
const std::string HDMAP = "/usr/data/map/navinfo/DB/database/GS_HDMAP_INFO.json";
#ifdef _VARIANT_SERVER_ORIN_
const std::string PATH_SOC_VARIANT = "/cache/firmware/buildinfo.txt";            // Orin
#else
const std::string PATH_SOC_VARIANT = "/firmware/swupdateinfo.txt";            //J6E
#endif


HeadUnit::HeadUnit()
    : mSocVersion("0.0")
    , mSocVariant("")
    , mInternalBuild("")
    , mHDMapVer("0000")
    , mVehicleManufactureEcuSoftwareVer("")
    , mHwVer(0)
    , mBuildInfo()
    , m_logger(ara::log::CreateLogger("VAR", "Head Unit", ara::log::LogLevel::kVerbose))
{

}


int32_t HeadUnit::Init()
{
    if (false == parseBuildInfo())
    {
        m_logger.LogError() << "fail to get build info from " << gBuildInfoPath;
    }
    std::ignore = parseHwVersion();
    parseHDMapVersion(HDMAP);
    return 0;
}

bool HeadUnit::parseBuildInfo()
{
    #ifdef __VARIANT_SERVICE_UT__
    const std::string path{"/tmp/buildinfo.txt"};
    #else
    const std::string path{"/opt/buildinfo.txt"};
    #endif
    std::ifstream ifs(path);
    if (!ifs.is_open()) {
        std::cout << "no file" << std::endl;
        m_logger.LogError() << "fail to open "<< path;
        return false;
    }

    const std::regex pattern("([^=\\s]+)=([^=\\s]+)?");
    std::smatch result;
    std::string line;
    while (std::getline(ifs, line))
    {
        if(std::regex_search(line, result, pattern))
        {
            std::ignore = mBuildInfo.insert({ result[1], result[2] });
        }
    }
    ifs.close();
    // read /cache/firmware/buildinfo.txt
    parseCacheFirmwareBuildVersion(PATH_SOC_VARIANT);
    /* please called in shutdown, There is system overhead */
    m_logger.LogDebug() << "finished parse buildinfo, mSocVariant:" << mSocVariant;
    return true;
}

void HeadUnit::parseCacheFirmwareBuildVersion(const std::string& path)
{
    std::ifstream ifs;  
    ifs.open(path);
    if (!ifs.is_open()) {
        m_logger.LogError() << "fail to open "<< path;
        return;
    }

    const std::regex pattern("([^=\\s]+)=([^=\\s]+)?");
    std::smatch result;
    std::string line;
    while (std::getline(ifs, line)) {
        if(std::regex_search(line, result, pattern)) {
        // #if defined(_WAVE33_P_)
            if(result[1].str() == "INTERNAL_BUILD_ID")
            {
                mInternalBuild = result[2].str();
                m_logger.LogError() << "INTERNAL_BUILD_ID= "<< mInternalBuild;
            }
            else if(result[1].str() == "SOC_P_VARIANT")
            {
                mSocVariant = result[2].str();  /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
            }else if(result[1].str() == "VEHICLE_MANUFACTURE_ECU_SOFTWARE_VER")
            {
                mVehicleManufactureEcuSoftwareVer = result[2].str(); 
            }
            else
            {

            }
        //     if(result[1].str() == "SOC_P_VARIANT")
        //     {
        //         mSocVariant = result[2].str();  /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        //         break;
        //     }
        // #else
        //     if(result[1].str() == "SOC_S_VARIANT")
        //     {
        //         mSocVariant = result[2].str();
        //         break;
        //     }
        // #endif
        }
    }
    ifs.close();
}

void HeadUnit::parseHDMapVersion(const std::string& pathHDMAP)
{
    std::ifstream ifs;
    ifs.open(pathHDMAP);
    if (!ifs.is_open()) {
        m_logger.LogError() << "fail to open "<< pathHDMAP;
        return;
    }

    const std::regex regex("\"DataVersion\"\\s*:\\s*\"([^\"]+)\"");
    std::smatch match;

    std::string line;
    while (std::getline(ifs, line)) {
        if (std::regex_search(line, match, regex) && match.size() == 2) {
            mHDMapVer = match[1].str();
            m_logger.LogInfo() << "DataVersion=" << mHDMapVer;
            break;
        }
    }
    ifs.close();
}

std::string HeadUnit::getInternalBuild() const
{
    return mInternalBuild;
}

std::string HeadUnit::getHDMapVersion() const
{
    return mHDMapVer;
}

std::string HeadUnit::getSocVariant() const
{
    return mSocVariant;
}

bool HeadUnit::parseHwVersion() const
{
    return true;
}

std::string HeadUnit::getSocVersion()
{
    const BuildInfoMap::const_iterator iter = mBuildInfo.find("VARIANT_BUILD_ID");
    if (iter != mBuildInfo.cend())
    {
        mSocVersion = iter->second;
        m_logger.LogInfo() << "SOC Version: " << mSocVersion.c_str();
    }
    else
    {
        m_logger.LogError() << "SOC_VERSION was not found";
    }
    return mSocVersion;
}

uint32_t HeadUnit::getSocBoardId()
{
#if 1
    // std::ifstream ifs("/dev/nvsku/serial_num"); //wave3
	// uint64_t serial_num;
	// if (ifs.good())
	// {
	// 	ifs >> serial_num;
	// 	ifs.close();
	// }else
    // {
    //     m_logger.LogError() << "get serial_num fail";
    //     return mHwVer;
    // }
	// mHwVer = static_cast<uint32_t>(serial_num&0xfffff); //20bit used to identify the soc board id
    // return mHwVer;
    #ifdef __VARIANT_SERVICE_UT__
    const std::string boardinfo_path = "/tmp/adc_boardid";
    #else
    const std::string boardinfo_path = "/sys/class/boardinfo/adc_boardid";
    #endif
    std::ifstream ifs(boardinfo_path); //j6e
    uint32_t serial_num = 0;
    std::string line = "";
    if (std::getline(ifs, line))
	{
        try{
            serial_num = std::stoi(line, nullptr, 16);
            m_logger.LogInfo() << "serial_num is "  << serial_num;
            ifs.close();
            mHwVer = serial_num;
        }catch(std::exception& e)
        {
            m_logger.LogInfo() << "exception: " << e.what();
        }
	}else
    {
        m_logger.LogError() << "get serial_num fail";
        return 0;
    }
    return mHwVer;
#else
    const void *nvdt_node;
    uint32_t prop_size;

    if (nvdt_open() != NVDT_SUCCESS)
    {
        m_logger.LogError() << "boardid: failed to map DTB";
        return 0;
    }

    nvdt_node = nvdt_get_node_by_path("/chosen");
    const char *prop = static_cast<const char*>(nvdt_node_get_prop(nvdt_node, "nvidia,serialnumber", &prop_size));
    static_cast<void>(prop_size);
    uint32_t boardid = static_cast<uint32_t>(atoi(prop));
    //printf("nvidia,serialnumber=%s\n", prop);
    return boardid;
#endif
}

std::string HeadUnit::getLogisticSoftwarePartNum()
{
    return getFromBuildInfo("VEHICLE_LOGISTIC_SOFTWARE_PART_NUM");
}

std::string HeadUnit::getManufactureEcuSoftwareVer()
{
    return mVehicleManufactureEcuSoftwareVer;   // OrinY and J6 reads the field from /cache/firmware/buildinfo.txt
}

std::string HeadUnit::getSystemSupplierIdentifier()
{
    return getFromBuildInfo("SYSTEM_SUPPLIER_IDENTIFIER");
}

std::string HeadUnit::getFromBuildInfo(const std::string& key)
{
    std::string val;
    const BuildInfoMap::const_iterator iter = mBuildInfo.find(key);
    if (iter != mBuildInfo.cend())
    {
        val = iter->second;
        m_logger.LogInfo() << " " << key.c_str() << " " << val.c_str();
    }
    else
    {
        m_logger.LogError() << "was not found " << key.c_str();
    }
    return val;
}

bootchainType HeadUnit::getBootChainType()
{
    return bootchainType::BOOTCHAIN_UNKNOWN;
    
    // uint8_t activeBootChain{0xff}; //0x0 for A, 0x1 for B
    // CommonIf_RET_Types ret{0};
    // ret = MCU_CommonIf_GetActive_BootChain(TEGRA_X1, &activeBootChain);

    // m_logger.LogInfo() << "get bootChainType, ret is , val is " << ret << " " << activeBootChain;

    // if(0x0 == activeBootChain)
    // {
    //     m_logger.LogInfo() << ("bootChainType: A");
    //     return BOOTCHAIN_TYPEA;
    // }else if(0x1 == activeBootChain)
    // {
    //     m_logger.LogInfo() << ("bootChainType: B");
    //     return BOOTCHAIN_TYPEB;
    // }else
    // {
    //     m_logger.LogError() << "unknown bootchain type " << activeBootChain;
    //     return BOOTCHAIN_UNKNOWN;
    // }
}


} /* hu */
} /* variant */
} /* bosch */
} /* rb */
