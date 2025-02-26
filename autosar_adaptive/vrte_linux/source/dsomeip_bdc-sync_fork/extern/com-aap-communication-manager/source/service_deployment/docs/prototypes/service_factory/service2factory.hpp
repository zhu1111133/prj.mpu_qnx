#ifndef SERVICE2FACTORY_INCLUDED
#define SERVICE2FACTORY_INCLUDED
#include "generic-factory.hpp"

//generated factory for service 2 (for an event with datatype Bar)
namespace service2{ 

class service2factory : public genericfactory{
public:
    service2factory(hardcodedconfig* hccp = nullptr) :
            genericfactory("service2", hccp) {}
        
    template<typename ST>
    eventsender<ST>* get_event1sender();
};

        
}


#endif
