#ifndef FACTORY_HPP
#define FACTORY_HPP

/**********************************************************************************
 * 
 * STATIC CODE (not service-specific)
 * 
 ***********************************************************************************/
#include "Common.hpp"
#include <string>
#include "serializer.hpp"
// Templated Factory class
// With this mechanism we can make all factories friends with Events
template <Binding binding>
class Factory;

// Template specialization for A binding type
template <>
class Factory<Binding::A>
{
public:
    // Constructor with configuration parameters, we don't use it for now
    Factory(ConfigReader configReader)
    {
        static_cast<void>(configReader);
    }

    // Method to create the implementation object of an event
    // It gets the event by reference, so it can overwrite its pimpl member
    template <typename EventType>
    void createEvent(Event<EventType>& event, std::string name)
    {
        // Factory-specific preparation..
        std::cout << "Factory A for name: " << name << std::endl;
        // Here we would move the smart pointer into the event ..
        event.value = name.append(" (Binding A)");
    }
};

// Template specialization for B binding type.
// Requires a Serializer
template <>
class Factory<Binding::B>
{
public:
    // Constructor with configuration parameters, we don't use it for now
    Factory(ConfigReader configReader)
    {
        static_cast<void>(configReader);
    }

    // Method to create the implementation object of an event
    // It gets the event by reference, so it can overwrite its pimpl member
    template <typename EventType>
    void createEvent(Event<EventType>& event, std::string name, serializer<EventType>* serializer)
    {
        // Factory-specific preparation..
        std::cout << "Factory B for name: " << name << std::endl;
        
        //Calling the serializer is nonsense, it would be put into the specific binding.
        //Let's hope it's a number
        EventType number = 12;
        serializer->serialize(&number);

        // Here we would move the smart pointer into the event ..
        name.append("Serialized");

        event.value = name.append(" (Binding B)");
        
    }
};

#endif