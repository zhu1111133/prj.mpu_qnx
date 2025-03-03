#include <iostream>

#include "FactoryAggregator.hpp"
#include "impl_type_Bar.hpp"
//generated code in the *.so only and thus exchangable by the integrator

namespace service2{

class Service2BarSerializer : public serializer<Bar>
{
public:
    void serialize(const Bar* value) const override;
    ~Service2BarSerializer() = default;
};

class Service2BarSerializerFactory : public SerializerFactory<Bar> {
public:
    Service2BarSerializerFactory();
    virtual serializer<Bar>* get();
    private:
    Service2BarSerializer barSer;
};

static Service2BarSerializerFactory s2f{};

void Service2BarSerializer::serialize(const Bar* value) const
{
    std::cout << "This is the second variant (defined for service2) of the Bar serializer." << std::endl;
    std::cout << "Value: a: " << value->a << " b: " << value->b << "\n";
};

Service2BarSerializerFactory::Service2BarSerializerFactory() {
        std::cout << "Ctor Service2BarSerializerFactory\n";
        FactoryAggregator<Bar>& fap = FactoryAggregator<Bar>::getFactoryAggregator();
        fap.registerFactory(this, "service2");
}

serializer<Bar>* Service2BarSerializerFactory::get() {
    return &barSer;
}

}//ns
