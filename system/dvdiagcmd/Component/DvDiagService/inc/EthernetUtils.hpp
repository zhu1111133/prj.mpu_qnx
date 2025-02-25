#ifndef ETHERNET_UTILS
#define ETHERNET_UTILS

#include "com/bosch/wave3/dvdiag/dvdiagcmd_proxy.h"
#include <string>

using namespace com::bosch::wave3::dvdiag;

class EthernetUtilsImpl;

class EthernetUtils
{
private:
    std::shared_ptr<EthernetUtilsImpl> mEthernetUtilsImplPtr{nullptr};

public:
    EthernetUtils();
    ~EthernetUtils() = default;
    virtual RESULT Init();
    virtual RESULT SetVlan69Ip(const string &ip);

};

#endif // ETHERNET_UTILS
