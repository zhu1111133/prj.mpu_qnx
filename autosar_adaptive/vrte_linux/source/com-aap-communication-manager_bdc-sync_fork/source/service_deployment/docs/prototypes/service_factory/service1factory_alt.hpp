#ifndef SERVICE1FACTORY_INCLUDED
#define SERVICE1FACTORY_INCLUDED
#include "generic-factory.hpp"
//generated factory for service 1 (for an event with datatype Bar2)
namespace service1{ 

class service1factory : public genericfactory{
public:
    service1factory(hardcodedconfig* hccp = nullptr) :
            genericfactory("service1", hccp) {}

    template<typename ST>
    eventsender<ST>* get_event1sender();
};

        
}


#endif
