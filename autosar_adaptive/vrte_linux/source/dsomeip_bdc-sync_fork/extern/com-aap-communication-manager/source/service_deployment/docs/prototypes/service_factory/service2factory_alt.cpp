//generated factory for service 2 (for an event with datatype Bar)
#include "service2factory.hpp"
#include "impl_type_Bar.hpp"
#include "eventsender-type2.hpp"

namespace service2{

class service2event1serializer : public serializer<Bar>{
public:
    void serialize(const Bar* sample) override {
        std::cout << "This is the second variant (defined for service2) of the Bar serializer." << std::endl;
        std::cout << "Value: a: " << sample->a << " b: " << sample->b << "\n";
    }
    ~service2event1serializer() = default;
};    


template<>
eventsender<Bar>* service2factory::get_event1sender<Bar>(){
    service2event1serializer* s2e1s = new service2event1serializer;
    std::cout << "Check at runtime for binding.\n";
    eventsender<Bar>* es = this->getConfiguredEventsender<Bar>("service2::event1", s2e1s);
    return es; 
}
    
    
}
