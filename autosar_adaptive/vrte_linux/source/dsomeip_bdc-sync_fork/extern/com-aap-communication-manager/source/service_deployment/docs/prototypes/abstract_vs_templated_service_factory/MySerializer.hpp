#ifndef MY_SERIALIZER_HPP
#define MY_SERIALIZER_HPP

#include "serializer.hpp"
#include <iostream>

class MySerializerEvent1 : public serializer<uint32_t> {
    public:
    void serialize(const uint32_t* sample) const {
        std::cout << "Serializer for Event1 called with: " << *sample << std::endl;
    }

};

class MySerializerEvent2 : public serializer<uint8_t> {
    public:
    void serialize(const uint8_t* sample) const {
        std::cout << "Serializer for Event2 called with: " << (uint32_t)*sample << std::endl;
    }

};


#endif