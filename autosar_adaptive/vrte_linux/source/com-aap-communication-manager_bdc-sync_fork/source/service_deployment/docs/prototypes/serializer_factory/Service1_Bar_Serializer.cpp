#include <iostream>

#include "FactoryAggregator.hpp"
#include "impl_type_Bar.hpp"
//generated code in the *.so only and thus exchangable by the integrator

namespace service1{

class Service1BarSerializer : public serializer<Bar>
{
public:
    void serialize(const Bar* value) const override;
    ~Service1BarSerializer() = default;
};

class Service1BarSerializerFactory : public SerializerFactory<Bar> {
public:
    Service1BarSerializerFactory();
    virtual serializer<Bar>* get();
    private:
    Service1BarSerializer barSer;
};

static Service1BarSerializerFactory s1f{};

void Service1BarSerializer::serialize(const Bar* value) const
{
    std::cout << "This is the first variant (defined for service1) of the Bar serializer." << std::endl;
    std::cout << "Value: a: " << value->a << " b: " << value->b << "\n";
};

Service1BarSerializerFactory::Service1BarSerializerFactory() {
        std::cout << "Ctor Service1BarSerializerFactory\n";
        FactoryAggregator<Bar>& fap = FactoryAggregator<Bar>::getFactoryAggregator();
        fap.registerFactory(this, "service1");
}

serializer<Bar>* Service1BarSerializerFactory::get() {
    return &barSer;
}

}//ns
