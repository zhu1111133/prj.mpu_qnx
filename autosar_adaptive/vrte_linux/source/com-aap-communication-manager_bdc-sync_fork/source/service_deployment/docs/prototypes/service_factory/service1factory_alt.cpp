//generated factory for service 1 (for an event with datatype Bar2)
#include "service1factory_alt.hpp"
#include "impl_type_Bar2.hpp"
#include "eventsender-type1.hpp"

namespace service1{

class service1event1serializer : public serializer<Bar2>{
public:
    void serialize(const Bar2* sample) override {
        std::cout << "This is the first variant (defined for service1) of the Bar2 serializer." << std::endl;
        std::cout << "Value: a: " << sample->a << " b: " << sample->b << "\n";
    }
    ~service1event1serializer() = default;
};    

template<>
eventsender<Bar2>* service1factory::get_event1sender<Bar2>(){
    service1event1serializer* s1e1s = new service1event1serializer;
    eventsender<Bar2>* es = new eventsendertype1<Bar2>("service1::event1", s1e1s);
    return es; 
}
    
    
}
