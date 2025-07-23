#include <iostream>

#include "FactoryAggregator.hpp"
#include "impl_type_Bar2.hpp"
//generated code in the *.so only and thus exchangable by the integrator (changed datatype to the non-alt)

namespace service1{

class Service1Bar2Serializer : public serializer<Bar2>
{
public:
    void serialize(const Bar2* value) const override;
    ~Service1Bar2Serializer() = default;
};

class Service1Bar2SerializerFactory : public SerializerFactory<Bar2> {
public:
    Service1Bar2SerializerFactory();
    virtual serializer<Bar2>* get();
    private:
    Service1Bar2Serializer bar2Ser;
};

static Service1Bar2SerializerFactory s1f{};

void Service1Bar2Serializer::serialize(const Bar2* value) const
{
    std::cout << "This is the first variant (defined for service1) of the Bar2 serializer." << std::endl;
    std::cout << "Value: a: " << value->a << " b: " << value->b << "\n";
};

Service1Bar2SerializerFactory::Service1Bar2SerializerFactory() {
        std::cout << "Ctor Service1BarSerializerFactory\n";
        FactoryAggregator<Bar2>& fap = FactoryAggregator<Bar2>::getFactoryAggregator();
        fap.registerFactory(this, "service1");
}

serializer<Bar2>* Service1Bar2SerializerFactory::get() {
    return &bar2Ser;
}

}//ns
