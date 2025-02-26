#include <string>
#include <iostream>


#include "Common.hpp"


/**********************************************************************************
 * 
 * USING AN ABSTRACT FACTORY TO GENERATE FACTORY CALLS
 * 
 * Pros:
 * - We can build the events directly in the initializer list
 * -> BUT what is the concrete benefit over a friend class overwriting a private
 *    member?
 * 
 * Cons:
 * - We need to generate service-specific factories, which is rather complex
 * - We have a temp variable in the Skeleton as a workaround
 * - The configuration strings are duplicated over all factories
 * - It's harder to do everything on stack, if desired
 * 
 * 
 ***********************************************************************************/



/**********************************************************************************
 * 
 * STATIC CODE (not service-specific)
 * 
 ***********************************************************************************/


// ... None ...
// We can't even implement the static GetFactory method as common part, because it
// needs to build service-specific factories. We could template it, though.


/**********************************************************************************
 * 
 * GENERATED CODE (service-specific)
 * 
 ***********************************************************************************/


// Abstract Factory, which provides the required interface
class IAbstractFactory
{
    public:
        // Create Event with configuration "MyEvent1"
        virtual std::string createEvent1() = 0;
        // Create Event with configuration "MyEvent2"
        virtual std::string createEvent2() = 0;
};


// Factory for Binding A
class FactoryA : public IAbstractFactory
{
    public:
        // Constructor with configuration parameters, we don't use it for now
        FactoryA(ConfigReader configReader)
        {
            static_cast<void>(configReader);
        }

        // Create Event with configuration "MyEvent1"
        std::string createEvent1() override
        {
            std::string name = "MyEvent1";
            // Factory-specific preparation..
            std::cout << "Factory A for name: " << name << std::endl;
            // Here we would move the smart pointer into the event ..
            return name.append(" (Binding A)");
        }
        // Create Event with configuration "MyEvent2"
        std::string createEvent2() override
        {
            std::string name = "MyEvent2";
            // Factory-specific preparation..
            std::cout << "Factory A for name: " << name << std::endl;
            // Here we would move the smart pointer into the event ..
            return name.append(" (Binding A)");
        }
};

// Factory for Binding B
class FactoryB : public IAbstractFactory
{
    public:
        // Constructor with configuration parameters, we don't use it for now
        FactoryB(ConfigReader configReader)
        {
            static_cast<void>(configReader);
        }

        // Create Event with configuration "MyEvent1"
        std::string createEvent1() override
        {
            std::string name = "MyEvent1";
            // Factory-specific preparation..
            std::cout << "Factory B for name: " << name << std::endl;
            // Here we would move the smart pointer into the event ..
            return name.append(" (Binding B)");
        }
        // Create Event with configuration "MyEvent2"
        std::string createEvent2() override
        {
            std::string name = "MyEvent2";
            // Factory-specific preparation..
            std::cout << "Factory B for name: " << name << std::endl;
            // Here we would move the smart pointer into the event ..
            return name.append(" (Binding B)");
        }
};


// Method to get the desired factory
// Needs to be outside of IAbstractFactory, because it needs to know the interface
// and the implementations
static IAbstractFactory* GetFactory(uint32_t instanceId)
{
    // If we create a configReader here, it can't be on stack because we will return from this function
    // before end of the construction of the Skeleton
    // If we want to have it on stack, we will need another temp variable in the Skeleton
    ConfigReader* configReader = new ConfigReader{instanceId};

    switch (configReader->getServiceBinding())
    {
        case Binding::A:
            return new FactoryA{*configReader};
        case Binding::B:
        default:
            return new FactoryB{*configReader};
    }
}


class MySkeleton
{
    public:
        MySkeleton(uint32_t _instanceId)
            : instanceId(_instanceId),
              factory(GetFactory(instanceId)),
              event1(factory->createEvent1()),
              event2(factory->createEvent2())
        {
            delete factory;
        }

        uint32_t instanceId;
        IAbstractFactory* factory;
        Event<uint32_t> event1;
        Event<uint8_t> event2;
};


int main()
{
    std::cout << "Hello" << std::endl;

    // Skeleton using instance ID 0 / binding A
    MySkeleton mySkeletonA{0};

    std::cout << "Skeleton with ID 0:" << std::endl;
    std::cout << "Value event1: " << mySkeletonA.event1.getValue() << std::endl;
    std::cout << "Value event2: " << mySkeletonA.event2.getValue() << std::endl;


    // Skeleton using instance ID 1 / binding B
    MySkeleton mySkeletonB{1};
    std::cout << "Skeleton with ID 1:" << std::endl;
    std::cout << "Value event1: " << mySkeletonB.event1.getValue() << std::endl;
    std::cout << "Value event2: " << mySkeletonB.event2.getValue() << std::endl;
}