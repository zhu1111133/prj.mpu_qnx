//This code would NOT be generated for the serializer-factory usecase
//non-generated Parts of the factory for example the ECUCFG-access

#include "generic-factory.hpp"

uint8_t genericfactory::getConfiguration(const std::string& serviceevent){
    //usually here the configuration would be read
    //without config we just do something
    if(serviceevent == "service2::event1")
        return 2;
    return 1;
};
