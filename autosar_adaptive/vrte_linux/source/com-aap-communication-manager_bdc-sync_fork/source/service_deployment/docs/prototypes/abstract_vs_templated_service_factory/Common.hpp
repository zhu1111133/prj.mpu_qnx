#ifndef COMMON_HPP
#define COMMON_HPP

#include <stdint.h>
#include <string>
#include <iostream>
enum class Binding
{
    A = 0,
    B
};

class ConfigReader
{
public:
    ConfigReader(uint32_t _instanceId)
        : instanceId(_instanceId) {}

    // Retrieve the service binding, same as instanceId in this case
    Binding getServiceBinding()
    {
        return static_cast<Binding>(instanceId);
    }

private:
    uint32_t instanceId;
};

// Stubbed event class with a private member to reflect the 'PIMPL' in the real event class
template <typename StubType>
class Event
{
    // Make all templated factories friend classes
    template <Binding binding>
    friend class Factory;

public:
    // Default constructor, only needed for the template factory pattern
    Event() = default;

    // Constructor to set the private value, needed for the abstract factory pattern
    Event(std::string _value) : value(_value) {}

    // Getter function to check whether the value was successfully modified by the factory
    std::string getValue() { return value; }

private:
    // Our "pimpl", which cannot be modified by the skeleton
    // but is accessible by the templated factories
    // Actually, this would be a ISkeletonEvent*
    // ISkeletonEvent* pimpl;
    std::string value;
};

#endif //COMMON_HPP