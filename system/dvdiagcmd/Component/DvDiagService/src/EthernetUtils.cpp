#include "EthernetUtils.hpp"

#include <unistd.h>
#include <string>
#include <iostream>
#include <ara/log/logger.h>

class EthernetUtilsImpl
{
protected:
    ara::log::Logger &myLogger;
    virtual bool SetIp(const std::string &iface, const std::string &ip);
    virtual std::string GetSocket(const std::string &iface);

public:
    EthernetUtilsImpl();
    ~EthernetUtilsImpl() = default;
    virtual bool Init();
    virtual bool SetVlan69Ip(const std::string &ip);

};

class EthernetUtilsSlaveImpl: public EthernetUtilsImpl
{

public:
    EthernetUtilsSlaveImpl()
    {

    }
    ~EthernetUtilsSlaveImpl() = default;
    virtual bool Init()
    {
        return false;
    }
    virtual bool SetVlan69Ip(const std::string &ip)
    {
        (void)ip;
        return false;
    }
};

EthernetUtilsImpl::EthernetUtilsImpl()
    :myLogger { ara::log::CreateLogger("DVDIAG", "EthernetUtilsImpl",
                                       ara::log::LogLevel::kVerbose) }
{

}

bool EthernetUtilsImpl::Init()
{
    const std::string iface {"eqos_0"};
    const std::string ip {"10.45.0.28"};
    SetIp(iface, ip);
    return true;

}

bool EthernetUtilsImpl::SetVlan69Ip(const std::string &ip)
{
    myLogger.LogInfo() << "SetVlan69Ip: " << ip;

    //remount /opt
    std::string cmd_remount = "mount -o remount,rw /opt";
    auto result = std::system(cmd_remount.c_str());
    if(result != 0)
    {
        myLogger.LogError() << "Fail to remount /opt ";
    }

    bool shallWrite = true;
    const char* ipfileName = "/opt/app/dvServer/bin/ip.txt";
    if(!access(ipfileName, F_OK))
    {
        shallWrite = false;
        remove(ipfileName);
    }
    FILE* ipfile = fopen(ipfileName, "w+");
    if (!ipfile)
    {
        myLogger.LogError() << "file open failed";
        return false;
    }
    fwrite(ip.c_str(), sizeof(char), strlen(ip.c_str()), ipfile);
    if (fsync(fileno(ipfile)) != 0)
    {
        myLogger.LogError() << "ipfile sync failed";
        return false;
    }
    fclose(ipfile);

    if(!shallWrite)
    {
        return true;
    }
    const char* fileName = "/opt/vrte/etc/startup.sh";
    FILE* file = fopen(fileName, "a+");
    if (!file)
    {
        myLogger.LogError() << "file open failed";
        return false;
    }
    //const char* cmd1 = "ip=$(cat /opt/app/dvServer/bin/dv_file/ip.txt)\nexport SOCK=/sock4\nifconfig vlan69 $ip netmask 255.255.255.0\n";
#ifdef VLAN_4
    const char* cmd1 = "ip=$(cat /opt/app/dvServer/bin/ip.txt)\nifconfig vlan4 $ip netmask 255.255.255.0\n";
#elif ETH_0
    const char* cmd1 = "ip=$(cat /opt/app/dvServer/bin/ip.txt)\nifconfig eth0 $ip netmask 255.255.255.0\n";
#else
    const char* cmd1 = "ip=$(cat /opt/app/dvServer/bin/ip.txt)\nifconfig vlan69 $ip netmask 255.255.255.0\n";
#endif
    fwrite(cmd1, sizeof(char), strlen(cmd1), file);
    if (fsync(fileno(file)) != 0)
    {
        myLogger.LogError() << "startup.sh sync failed";
        return false;
    }

    fclose(file);

    return true;

}

bool EthernetUtilsImpl::SetIp(const std::string &iface, const std::string &ip)
{
    std::string mCmd{"export SOCK="};
    mCmd.append(GetSocket(iface));
    mCmd.append("&&");
    mCmd.append("/sbin/ifconfig ");
    mCmd.append(iface);
    mCmd.append(" ");
    mCmd.append(ip);
    mCmd.append("/24");
    myLogger.LogInfo() << "SetIp: " << mCmd;
    int retVal = EXIT_SUCCESS;
    retVal = system(mCmd.c_str());
    if (EXIT_SUCCESS != retVal)
    {
        return false;
    }
    return true;
}

std::string EthernetUtilsImpl::GetSocket(const std::string &iface)
{
    if(iface == "eqos_0")
    {
        return "/";
    } else if(iface == "mgbe2_0")
    {
        return "/sock4";
    } else if(iface == "mgbe0_0")
    {
        return "/sock2";
    } else if(iface.find("vlan") != std::string::npos)
    {
        return "/sock4";
    }

    return "/";
}


EthernetUtils::EthernetUtils()
{
#ifdef WAVE3_3S
    mEthernetUtilsImplPtr = std::make_shared<EthernetUtilsSlaveImpl>();
#else
    mEthernetUtilsImplPtr = std::make_shared<EthernetUtilsImpl>();
#endif
}

RESULT EthernetUtils::Init()
{

    if(mEthernetUtilsImplPtr->Init()) {
        return RESULT::SUCCESS;
    }

    return RESULT::FAIL;

}

RESULT EthernetUtils::SetVlan69Ip(const string &ip)
{

    std::string ipstr{ip.c_str()};
    if(mEthernetUtilsImplPtr->SetVlan69Ip(ipstr)) {
        return RESULT::SUCCESS;
    }

    return RESULT::FAIL;

}


