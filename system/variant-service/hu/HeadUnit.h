/**
* @swcomponent
* @{
* @file  HeadUnit.h
* @brief This header file declares Implementation of the Class HeadUnit
* @copyright (C) 2019 Robert Bosch GmbH.
*                The reproduction, distribution and utilization of this file as
*                well as the communication of its contents to others without express
*                authorization is prohibited. Offenders will be held liable for the
*                payment of damages. All rights reserved in the event of the grant
*                of a patent, utility model or design.
* @}
**/
#ifndef HEAD_UNIT_H
#define HEAD_UNIT_H
#include <string>
#include <iostream>
#include <map>
#include <ara/log/logger.h>  /*PRQA S 1012 EOF*/

namespace rb
{
namespace bosch
{
namespace variant
{
namespace hu
{
typedef std::map<std::string, std::string> BuildInfoMap;
enum class bootchainType : int32_t
{
    BOOTCHAIN_UNKNOWN = -1,
    BOOTCHAIN_TYPEA = 0,
    BOOTCHAIN_TYPEB = 1
};
/**
* <Long Description >
*/
class HeadUnit
{
public:
    /**
    * <Long description>
    *
    * @param[i] <name> <description>
    * @param[o] <name> <description>
    * @param[io] <name> <description>
    * @return <description>
    * @throw <typename of exception>
    *
    * @pre <pre-condition before calling this method>
    * @post <post-condition after calling this method>
    * @bug <known issue>
    */
    HeadUnit();
    virtual ~HeadUnit() = default;

    int32_t Init();

    std::string getSocVersion();
    uint32_t getSocBoardId();
    std::string getLogisticSoftwarePartNum();   //0xF013
    std::string getManufactureEcuSoftwareVer(); //0xF189
    std::string getSystemSupplierIdentifier();  //0xF18A
    bootchainType getBootChainType();
    std::string getSocVariant() const;
    std::string getInternalBuild() const;
    std::string getHDMapVersion() const;

protected:
private:
    HeadUnit(const HeadUnit&) = delete;
    HeadUnit& operator=(const HeadUnit&) = delete;
    /**
    * <Long description>
    *
    * @param[i] <name> <description>
    * @param[o] <name> <description>
    * @param[io] <name> <description>
    * @return <description>
    * @throw <typename of exception>
    *
    * @pre <pre-condition before calling this method>
    * @post <post-condition after calling this method>
    * @bug <known issue>
    */
    /** <Short Description> */
    bool parseBuildInfo();
    bool parseHwVersion() const;
    std::string getFromBuildInfo(const std::string& key);
    void parseHDMapVersion(const std::string& pathHDMAP);
    void parseCacheFirmwareBuildVersion(const std::string& path);

    std::string mSocVersion;
    std::string mSocVariant;
    std::string mInternalBuild;
    std::string mHDMapVer;
    std::string mVehicleManufactureEcuSoftwareVer;
    uint32_t mHwVer;

    BuildInfoMap mBuildInfo;
    ara::log::Logger& m_logger;
};
} /* hu */
} /* variant */
} /* bosch */
} /* rb */
#endif /* HEAD_UNIT_H */
