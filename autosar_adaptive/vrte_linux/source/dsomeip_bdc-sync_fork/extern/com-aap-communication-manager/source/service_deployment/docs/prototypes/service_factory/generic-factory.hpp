#ifndef GENERIC_FACTORY_INCLUDED
#define GENERIC_FACTORY_INCLUDED
#include <string>
#include <vector>
#include <iostream>

//This code would NOT be generated for the serializer-factory usecase

/*
 * Interface for the serializer
 */

template<typename ST>
class serializer{
public:
    virtual void serialize(const ST* sample) = 0;
    virtual ~serializer() = default;
};

/*
 * Implementation for the event sender (in the real case this would be only an interface)
 */

template<typename ST>
class eventsender{
public:
    virtual void do_work(const ST& sample) = 0;
    virtual ~eventsender() = default;
};

//usually this file would be split into several ones, therefore we need this odd include place
#include "eventsender-type1.hpp"
#include "eventsender-type2.hpp"

//struct for hardcoded config
struct hardcodedconfig{
    //Configuration for one factory which means for one service
    uint16_t serviceid;
    std::vector<uint16_t> eventids;
    std::vector<uint16_t> eventbindings;
    std::vector<std::string> eventnames;
    //+ other stuff ommitted for the example
};

/*
 * Interface for the service independent parts of the factory
 */

class genericfactory{
    hardcodedconfig* hccp;
    std::string servicename;
public:
    genericfactory(const std::string& servicename, hardcodedconfig* hccp = nullptr){
        this->hccp = hccp;
        this->servicename = servicename;
    }
    void init(hardcodedconfig* hccp){ this->hccp = hccp; }
    uint8_t getConfiguration(const std::string& serviceevent); //non-generated Function
    //alternative implementation: select binding (eventsender-type) here at runtime:
    //this code can be here anyway it can be decided elsewere wether to call it
    template<typename ST>
    eventsender<ST>* getConfiguredEventsender(const std::string& serviceevent, serializer<ST>* sp){
        uint8_t binding = 1;
        if(hccp == nullptr){
            //ECUCFG not implementet use default-binding
            std::cout << "Get binding type from ECUCFG.\n";
            binding = getConfiguration(serviceevent);
        }else{
            for(int i=0;i<hccp->eventnames.size();i++){
                if(serviceevent.compare(servicename + "::" + hccp->eventnames.at(i)) == 0){
                    binding = hccp->eventbindings.at(i);
                    std::cout << "binding " << hccp->eventbindings.at(i) << " selected for " << serviceevent << "\n";
                }
            }
        }
        eventsender<ST>* es;
        switch(binding){
            case 1:
                es = new eventsendertype1<ST>(serviceevent, sp);
                break;
            case 2:
                es = new eventsendertype2<ST>(serviceevent, sp);
                break;
            default:
                std::cout << "Configuration wrong? Use default binding.\n";
                es = new eventsendertype1<ST>(serviceevent, sp);
        }
        return es;
    }
};

#endif
