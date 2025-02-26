#ifndef EVENTSENDER_TYPE1_INCLUDED
#define EVENTSENDER_TYPE1_INCLUDED
//this code will NOT be generated but it might differ between services (different bindings using type1 or type2)
#include <iostream>

#include "IEventSender.hpp"
#include "Serializer-Interface.hpp"

template<typename ST>
class eventsendertype1 : public IEventSender<ST>{
    serializer<ST>* sp;
    std::string servicename;
public:
    eventsendertype1(const std::string& f_servicename, serializer<ST>* f_sp){
        servicename = f_servicename;
        sp = f_sp;
    }
    ~eventsendertype1() = default;
    void do_work(ST& sample) override {
        std::cout << "Worker Type1 for " << servicename << "\n";
        //runtime check needed as no startup-check is possible
        if(sp != nullptr)
            sp->serialize(&sample);
        else
            std::cout << "Send broken, no serializer!\n";
    }
};

#endif
