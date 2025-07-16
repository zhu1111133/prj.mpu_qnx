#ifndef EVENTSENDER_TYPE1_INCLUDED
#define EVENTSENDER_TYPE1_INCLUDED
//this code will NOT be generated but it might differ between services (different bindings using type1 or type2)
#include "generic-factory.hpp"

template<typename ST>
class eventsendertype1 : public eventsender<ST>{
    serializer<ST>* sp;
    std::string servicename;
public:
    eventsendertype1(const std::string& f_servicename, serializer<ST>* f_sp){
        servicename = f_servicename;
        sp = f_sp;
    }
    ~eventsendertype1() = default;
    void do_work(const ST& sample) override {
        std::cout << "Worker Type1 for " << servicename << "\n";
        sp->serialize(&sample);
    }
};

#endif
