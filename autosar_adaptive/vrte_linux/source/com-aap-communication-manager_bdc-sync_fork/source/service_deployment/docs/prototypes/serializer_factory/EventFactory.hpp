#ifndef EVENTFACTORY_INCLUDED
#define EVENTFACTORY_INCLUDED

//code NOT generated
#include <vector>
#include <string>

#include "IEventSender.hpp"
#include "eventsender-type1.hpp"
#include "eventsender-type2.hpp"
#include "FactoryAggregator.hpp"

struct hardcodedconfig{
    //Configuration for one factory which means for one service
    uint16_t serviceid;
    std::vector<uint16_t> eventids;
    std::vector<uint16_t> eventbindings;
    std::vector<std::string> eventnames;
    //+ other stuff ommitted for the example
};

uint8_t getBindingForEvent(const std::string& servicename, const std::string& eventname);

template <typename T>
IEventSender<T>* getEventSenderImpl(const std::string& servicename, const std::string& eventname) {
    uint8_t bindtyp = getBindingForEvent(servicename, eventname);
    IEventSender<T>* es = nullptr;
    serializer<T>* ser = nullptr;
    switch(bindtyp){
        case 1:
            ser = FactoryAggregator<T>::getFactoryAggregator().get(servicename);
            es = new eventsendertype1<T>(servicename, ser);
            break;
        case 2:
            ser = FactoryAggregator<T>::getFactoryAggregator().get(servicename);
            es = new eventsendertype2<T>(servicename, ser);
            break;
        default:
            //Binding-type 1 is default
            ser = FactoryAggregator<T>::getFactoryAggregator().get(servicename);
            es = new eventsendertype1<T>(servicename, ser);
    }
    return es;
}

#endif
