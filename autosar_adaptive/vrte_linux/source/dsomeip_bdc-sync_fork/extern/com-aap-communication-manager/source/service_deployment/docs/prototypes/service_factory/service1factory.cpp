//generated factory for service 1 (for an event with datatype Bar)
#include "service1factory.hpp"
#include "eventsender-type1.hpp"
#include "impl_type_Bar.hpp"

namespace service1{

class service1event1serializer : public serializer<Bar>{
public:
    void serialize(const Bar* sample) override {
        std::cout << "This is the first variant (defined for service1) of the Bar serializer." << std::endl;
        std::cout << "Value: a: " << sample->a << " b: " << sample->b << "\n";
    }
    ~service1event1serializer() = default;
};    

template<>
eventsender<Bar>* service1factory::get_event1sender<Bar>(){
    service1event1serializer* s1e1s = new service1event1serializer;
    eventsender<Bar>* es = new eventsendertype1<Bar>("service1::event1", s1e1s);
    return es; 
}
    
    
}
