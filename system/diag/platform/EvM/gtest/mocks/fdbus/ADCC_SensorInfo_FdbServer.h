#ifndef _ADCC_SENSORINFO_FDBSERVER_H_
#define _ADCC_SENSORINFO_FDBSERVER_H_
#define DEFAULT_SERVICE_PROTOCOL FDB_PROTO_FDBUS

#include <fdbus/fdbus.h>
#include <vector>
#include <string>

using namespace fdbsomeip;
namespace ipc {
namespace fdbus {

using CFdbOnlineInfo = std::string;
class ADCC_SensorInfo_FdbServer
{
public:
    ADCC_SensorInfo_FdbServer()
    {
    }
//##########################################################################################
//#                             initiate method call upon server                           #
//##########################################################################################
    void launch(){
    }

    bool NtfSensorSt(const IDT_ADAS_strt_SensorSt &tx_param){
        return true;
    }
protected:
//##########################################################################################
//#                   message handler processing method call from clients                  #
//##########################################################################################


    virtual void onOnline(const CFdbOnlineInfo &info){};
    virtual void onOffline(const CFdbOnlineInfo &info){};
};
}
}
#endif //_ADCC_SENSORINFO_FDBSERVER_H_
