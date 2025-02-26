//Part for using ECUCFG, could be encapsulated into a class, code NOT generated

#include "EventFactory.hpp"

uint8_t getBindingForEvent(const std::string& servicename, const std::string& eventname){
    //no ECUCFG in this example, use hardcoded config:
    if(servicename == "service2")
        return 2;
    
    //default
    return 1;
}
