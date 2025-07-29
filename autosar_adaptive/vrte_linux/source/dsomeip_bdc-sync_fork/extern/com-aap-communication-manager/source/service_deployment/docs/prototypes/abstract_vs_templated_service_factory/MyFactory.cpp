#include "MyFactory.hpp"
#include "Common.hpp"
#include "MySkeleton.hpp"
#include "Factory.hpp"
#include "MySerializer.hpp"

void MyFactory::createBindingFor(MySkeleton &skeleton)
{
    // The configReader can be created on the stack
    ConfigReader configReader{skeleton.instanceId};

    // Here we need to explicitly write the creation with all possible factories,
    // but again the factory is on the stack
    switch (configReader.getServiceBinding())
    {
    case Binding::A:
    {
        Factory<Binding::A> factory(configReader);
        factory.createEvent(skeleton.event1, "MyEvent1");
        factory.createEvent(skeleton.event2, "MyEvent2");
        break;
    }
    case Binding::B:
    {
        Factory<Binding::B> factory(configReader);
        MySerializerEvent1 mySerializer1;
        factory.createEvent(skeleton.event1, "MyEvent1", &mySerializer1);
        MySerializerEvent2 mySerializer2;
        factory.createEvent(skeleton.event2, "MyEvent2", &mySerializer2);
        break;
    }
    }
}